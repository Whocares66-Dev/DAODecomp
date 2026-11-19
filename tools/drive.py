#!/usr/bin/env python3
"""The decompilation pipeline: a queue of open functions and a pool of agents that never waits on a batch.

usage: python tools/drive.py [--parallel 64] [--hours H | --budget-usd X | --count N] [--dry-run]

How it runs
- The queue: every open engine function (tools/next.py's candidates: not in src/, not claimed, not compiler-made),
  easiest first. Functions the coordinator sent back (build/requeue.jsonl) go to the front.
- Each worker takes the next function when it has none, runs one agent on it (tools/apiworker.py, a Messages API
  loop in this process) and files the result. Workers are threads; the CPU they use is the compiler's.
- The model is picked per function. Complexity (size, branches, calls, indirect jumps) gives a starting tier
  (--tiers, default haiku,sonnet,opus; thresholds --haiku-max, --sonnet-max), and every earlier give-up raises it:
  a function Haiku gave up on goes to Sonnet, then Opus, each agent reading its predecessors' notes in the packet.
- What the pipeline cannot settle goes to build/triage/<addr>.json with its context (why, every attempt's notes,
  the last agent's report): a give-up at the top tier, an agent that errs or stops without a result twice, a
  refusal. Those are not claimed again until the coordinator decides: `python tools/triage.py` lists them,
  `triage.py requeue <addr> --tier opus --hint "..."` sends one back with a hint, `triage.py drop` sets it aside.
- Live control without a restart: build/control.json, read every few seconds:
    {"parallel": 48}   change how many agents run (up to the --parallel the pipeline started with)
    {"pause": true}    finish running agents, start no new ones
    {"stop": true}     finish running agents, then exit
  Edits to AGENTS.md, docs/, tools/apiworker.py and the check tools reach the next agent started.
- Circuit breaker: when more than --breaker-rate of the last --breaker-window runs fail, claiming pauses for
  --breaker-pause minutes (a systematic fault should be fixed, not paid for), then resumes.
- Commits and pushes every --commit-every matches (tools/gitsync.py, through the user's guard).

Auth: API keys from the environment or the gitignored .env: ANTHROPIC_API_KEY, then ANTHROPIC_API_KEY_2, _3 ...,
given to agents in turn (--keys round-robin) or used only once the one before runs out (--keys failover). A key out
of credit leaves the rotation and its function goes back on the queue; with every key spent the pipeline stops.
Keys are never printed or logged.

Logs: build/driver.jsonl (one line per agent run: address, tier, result, score, cost, tokens, seconds, report),
build/attempts.jsonl (accept.py's record of each finished attempt).
"""
import argparse
import datetime
import importlib
import json
import os
import re
import sys
import threading
import time
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import daodb  # noqa: E402
import jsonlog  # noqa: E402

REPO = daodb.REPO
LOG = REPO / 'build' / 'driver.jsonl'
ATTEMPTS = REPO / 'build' / 'attempts.jsonl'
CLAIMS = REPO / 'build' / 'claims'
TRIAGE = REPO / 'build' / 'triage'
REQUEUE = REPO / 'build' / 'requeue.jsonl'
CONTROL = REPO / 'build' / 'control.json'

# Escalated agents start from their predecessors' code and notes: fewer checks, and Sonnet at medium effort
# (its default is high), measured 2026-11-20 at $0.18-0.31 a 30-byte function otherwise.
CHECKS = {'haiku': 25, 'sonnet': 15, 'opus': 12}
EFFORT = {'sonnet': 'medium'}
CREDIT = re.compile(r'credit balance is too low|insufficient[_ ]?(credit|funds|balance)|billing', re.I)
RATE_LIMITED = re.compile(r'rate[_ ]limit|\b429\b|overloaded|\b529\b', re.I)


def now():
    return datetime.datetime.now().isoformat(timespec='seconds')


def dotenv(path):
    """KEY=VALUE lines of a .env file (gitignored; holds the API keys)."""
    out = {}
    if path.exists():
        for line in path.read_text(encoding='utf-8').splitlines():
            line = line.strip()
            if line and not line.startswith('#') and '=' in line:
                k, v = line.split('=', 1)
                out[k.strip()] = v.strip().strip('"').strip("'")
    return out


def tier_of_label(label):
    """'Claude Haiku 5.5' -> 'haiku'; None for the coordinator or an unknown label."""
    low = (label or '').lower()
    return next((t for t in ('haiku', 'sonnet', 'opus') if t in low), None)


def read_jsonl(path):
    if not path.exists():
        return []
    out = []
    for line in path.read_text(encoding='utf-8').splitlines():
        try:
            out.append(json.loads(line))
        except ValueError:
            pass
    return out


class Pipeline:
    def __init__(self, a):
        self.a = a
        self.tiers = a.tiers.split(',')
        self.lock = threading.Lock()
        self.started = time.time()
        self.cost = 0.0
        self.done = 0
        self.launched = 0
        self.stats = {}
        self.stop = threading.Event()
        self.paused_until = 0
        self.recent = []
        self.since_commit = 0
        self.commit_lock = threading.Lock()
        self.queue = []          # [(addr, name, size, tier)] in order of priority
        self.front = []          # escalations and retries: before the queue
        self.taken = set()       # addresses handed out by this pipeline (claims guard against other processes)
        self.errors = {}         # addr -> agent errors / runs with no result, this session
        self.last_refill = 0
        self.requeue_seen = 0
        self.control = {}
        self.apiworker_mtime = 0
        self.apiworker = None
        env_file = dotenv(REPO / '.env')
        self.keys = []
        for n in range(1, 10):
            var = a.api_key_env if n == 1 else '%s_%d' % (a.api_key_env, n)
            k = os.environ.get(var) or env_file.get(var)
            if k:
                self.keys.append(k)
        self.exhausted = set()
        self.clients = {}
        self.rr = 0
        self.busy = {}

    # ---------- choosing the model ----------
    def base_tier(self, addr, size):
        f = daodb.facts(addr) or {}
        cx = size + 8 * len(f.get('branches') or []) + 4 * len(f.get('callees') or []) + (200 if f.get('indirect') else 0)
        if cx <= self.a.haiku_max:
            t = 'haiku'
        elif cx <= self.a.sonnet_max:
            t = 'sonnet'
        else:
            t = 'opus'
        return self.tiers.index(t) if t in self.tiers else min(len(self.tiers) - 1, ['haiku', 'sonnet', 'opus'].index(t))

    def failed_tiers(self):
        """addr -> highest tier index that gave up on it (from every earlier attempt, any session)."""
        out = {}
        for r in read_jsonl(ATTEMPTS):
            if r.get('result') != 'giveup':
                continue
            t = tier_of_label(r.get('model'))
            if t in self.tiers:
                a = int(r['address'], 16)
                out[a] = max(out.get(a, -1), self.tiers.index(t))
        return out

    # ---------- the queue ----------
    def refill(self):
        """Rebuild the queue: requeued functions first, then everything open, easiest first."""
        import next as picker
        importlib.reload(picker)
        triaged = {int(p.stem, 16) for p in TRIAGE.glob('0x*.json')} if TRIAGE.exists() else set()
        failed = self.failed_tiers()
        req = read_jsonl(REQUEUE)
        forced = {}
        for r in req:  # the coordinator's latest decision per function wins
            forced[int(r['address'], 16)] = r
        rows = sorted(picker.candidates(self.a.min, self.a.max_size))
        first, rest = [], []
        for cost, addr, size, sub, name in rows:
            if addr in triaged or addr in self.taken:
                continue
            if addr in forced and forced[addr].get('when', '') > self.requeue_cutoff(addr):
                t = self.tiers.index(forced[addr]['tier']) if forced[addr].get('tier') in self.tiers else self.base_tier(addr, size)
                first.append(('0x%08X' % addr, name, size, t))
                continue
            t = max(self.base_tier(addr, size), failed.get(addr, -1) + 1)
            if t >= len(self.tiers):
                self.to_triage('0x%08X' % addr, name, size, 'gave up at every tier (%s)' % ','.join(self.tiers), '')
                continue
            rest.append(('0x%08X' % addr, name, size, t))
        with self.lock:
            self.queue = first + rest
            self.last_refill = time.time()
        return len(first), len(rest)

    def requeue_cutoff(self, addr):
        """The time of the last give-up on addr: a requeue decision counts only if it is newer."""
        last = ''
        for r in read_jsonl(ATTEMPTS):
            if r.get('result') == 'giveup' and int(r['address'], 16) == addr:
                last = max(last, r.get('when', ''))
        return last

    def next_job(self):
        with self.lock:
            while self.front or self.queue:
                job = self.front.pop(0) if self.front else self.queue.pop(0)
                addr = job[0]
                if int(addr, 16) in self.taken and job not in self.front:
                    pass
                try:
                    CLAIMS.mkdir(parents=True, exist_ok=True)
                    with open(CLAIMS / addr, 'x') as f:
                        f.write('pipeline')
                except FileExistsError:
                    continue  # another process has it
                self.taken.add(int(addr, 16))
                return job
        return None

    def release(self, addr):
        (CLAIMS / addr).unlink(missing_ok=True)

    def name_problem(self, addr):
        """The last give-up says its bytes match and only a name is in the way: no stronger model fixes that."""
        last = None
        for r in read_jsonl(ATTEMPTS):
            if r.get('address', '').upper() == addr.upper() and r.get('result') == 'giveup':
                last = r
        return bool(last and 'NAME:' in (last.get('notes') or ''))

    def to_triage(self, addr, name, size, reason, report):
        TRIAGE.mkdir(parents=True, exist_ok=True)
        hist = [r for r in read_jsonl(ATTEMPTS) if r.get('address', '').upper() == addr.upper()]
        runs = [r for r in read_jsonl(LOG) if r.get('address', '').upper() == addr.upper()][-6:]
        rec = dict(address=addr, name=name, size=size, reason=reason, when=now(),
                   attempts=[dict(model=h.get('model'), result=h.get('result'), score=h.get('score'),
                                  checks=h.get('checks'), notes=h.get('notes')) for h in hist],
                   runs=[dict(tier=r.get('model'), result=r.get('result'), cost=r.get('cost_usd'),
                              report=(r.get('report') or '')[:1500]) for r in runs],
                   last_report=report[:3000],
                   best_code=('build/attempts/%s.cpp' % addr) if (REPO / 'build' / 'attempts' / (addr + '.cpp')).exists() else None)
        (TRIAGE / (addr + '.json')).write_text(json.dumps(rec, indent=1), encoding='utf-8')
        print('[%s] triage %s %s: %s' % (time.strftime('%H:%M:%S'), addr, name, reason), flush=True)

    # ---------- keys and the agent ----------
    def pick_key(self):
        """A key with credit and with room under --per-key concurrent agents (each account caps concurrent
        requests); waits for room. The caller releases it with self.free(key)."""
        if not self.keys:
            return None
        while not self.stop.is_set():
            with self.lock:
                live = [i for i in range(len(self.keys)) if i not in self.exhausted]
                if not live:
                    return None
                order = live if self.a.keys == 'failover' else live[self.rr % len(live):] + live[:self.rr % len(live)]
                self.rr += 1
                for i in order:
                    if self.busy.get(i, 0) < self.a.per_key:
                        self.busy[i] = self.busy.get(i, 0) + 1
                        return i
            time.sleep(2)
        return None

    def free(self, key):
        if key is not None:
            with self.lock:
                self.busy[key] = max(0, self.busy.get(key, 0) - 1)

    def worker_module(self):
        """tools/apiworker.py, reloaded when it changes, so a fix reaches the next agent without a restart."""
        p = REPO / 'tools' / 'apiworker.py'
        m = p.stat().st_mtime
        with self.lock:
            if self.apiworker is None or m != self.apiworker_mtime:
                import apiworker
                self.apiworker = importlib.reload(apiworker) if self.apiworker else apiworker
                self.apiworker_mtime = m
            return self.apiworker

    def run(self, addr, name, size, tier):
        import anthropic
        model = self.tiers[tier]
        key = self.pick_key()
        if self.keys and key is None:
            if not self.stop.is_set():
                self.stop.set()
            self.release(addr)
            return None
        with self.lock:
            client = self.clients.get(key)
            if client is None:
                client = anthropic.Anthropic(api_key=self.keys[key] if key is not None else None, max_retries=6)
                self.clients[key] = client
        since = now()
        t0 = time.time()
        try:
            budget = int(CHECKS.get(model, 25) * (1.6 if size > 200 else 1))
            effort = self.a.effort or EFFORT.get(model)
            r = self.worker_module().work(client, addr, name, size, model, budget=budget, effort=effort)
            text, err = r['result_text'], ''
        except Exception as e:  # one agent never takes the pipeline down
            r, text, err = dict(cost_usd=0, usage={}, turns=0, checks=0), '', 'worker error: %r' % e
        finally:
            self.free(key)
        secs = time.time() - t0
        rec = None
        for x in read_jsonl(ATTEMPTS):
            if x.get('address', '').upper() == addr.upper() and x.get('when', '') >= since and x.get('result') != 'note':
                rec = x
        result = rec['result'] if rec else ('error' if (err or text.startswith('API error')) else
                                            'refused' if '(refused)' in text else 'no-result')
        report = text or err
        u = r.get('usage') or {}
        row = dict(address=addr, name=name, size=size, model=model, result=result,
                   score=rec.get('score') if rec else None, checks=r.get('checks'), cost_usd=r.get('cost_usd'),
                   turns=r.get('turns'), input_tokens=u.get('input_tokens'), output_tokens=u.get('output_tokens'),
                   cache_read=u.get('cache_read_input_tokens'), cache_write=u.get('cache_creation_input_tokens'),
                   seconds=round(secs), report=report[:3000], when=since,
                   auth=('api-key-%d' % (key + 1)) if key is not None else 'account')
        jsonlog.append(LOG, json.dumps(row))
        self.after(row, tier, key)
        return row

    def after(self, row, tier, key):
        """Decide what happens to the function, and keep the counts."""
        addr, name, size, result = row['address'], row['name'], row['size'], row['result']
        report = row['report'] or ''
        requeue = triage = None
        if result == 'match':
            pass
        elif result == 'giveup' and self.name_problem(addr):
            triage = 'name problem (bytes match; a name the checker wants cannot be declared)'
        elif result == 'giveup':
            if tier + 1 < len(self.tiers):
                requeue = (addr, name, size, tier + 1)
            else:
                triage = 'gave up at the top tier (%s)' % self.tiers[tier]
        elif CREDIT.search(report) and key is not None:
            with self.lock:
                if key not in self.exhausted:
                    self.exhausted.add(key)
                    left = len(self.keys) - len(self.exhausted)
                    print('[%s] API key %d is out of credit; %d left' % (time.strftime('%H:%M:%S'), key + 1, left), flush=True)
                    if not left:
                        print('[%s] every API key is out of credit: stopping' % time.strftime('%H:%M:%S'), flush=True)
                        self.stop.set()
            requeue = (addr, name, size, tier)
        elif RATE_LIMITED.search(report):
            requeue = (addr, name, size, tier)
        else:  # error, refusal, or an agent that stopped without finishing
            n = self.errors[addr] = self.errors.get(addr, 0) + 1
            if result == 'refused' or n >= 2:
                triage = '%s (%d time%s)' % (result, n, '' if n == 1 else 's')
            else:
                requeue = (addr, name, size, tier)
        if triage:
            self.to_triage(addr, name, size, triage, report)
        self.release(addr)
        with self.lock:
            if requeue:
                self.taken.discard(int(addr, 16))
                self.front.append(requeue)
            self.cost += row['cost_usd'] or 0
            self.done += 1
            s = self.stats.setdefault(row['model'], dict(runs=0, match=0, cost=0.0, secs=0))
            s['runs'] += 1
            s['match'] += result == 'match'
            s['cost'] += row['cost_usd'] or 0
            s['secs'] += row['seconds']
            if not RATE_LIMITED.search(report) and not CREDIT.search(report):
                self.recent = (self.recent + [result == 'match'])[-self.a.breaker_window:]
                if len(self.recent) >= self.a.breaker_window and self.recent.count(False) / len(self.recent) > self.a.breaker_rate \
                        and time.time() > self.paused_until:
                    self.paused_until = time.time() + self.a.breaker_pause * 60
                    print('[%s] circuit breaker: %d of the last %d runs failed; no new agents for %g min. Read the '
                          'reports (build/driver.jsonl, build/triage/) and fix the cause.' % (
                              time.strftime('%H:%M:%S'), self.recent.count(False), len(self.recent), self.a.breaker_pause), flush=True)
                    self.recent = []
            self.since_commit += result == 'match'
            commit = self.a.commit_every and self.since_commit >= self.a.commit_every
            if commit:
                self.since_commit = 0
            print('[%s] %s %-7s %4dB %-9s %-9s $%.4f %3ds  (%d done, $%.2f)' % (
                time.strftime('%H:%M:%S'), addr, row['model'], size, result,
                ('score %s' % row['score']) if row['score'] is not None else '', row['cost_usd'] or 0, row['seconds'],
                self.done, self.cost), flush=True)
            if RATE_LIMITED.search(report):
                print('[%s] rate limited or overloaded (%s): this worker pauses 60 s' % (time.strftime('%H:%M:%S'), row['auth']), flush=True)
        if commit:
            self.commit()

    def commit(self):
        if self.commit_lock.acquire(blocking=False):
            try:
                import gitsync
                if gitsync.commit_and_push(push=self.a.push, log=lambda m: print(m, flush=True)) == 'held':
                    self.a.commit_every = 0  # a person has to look first
            finally:
                self.commit_lock.release()

    # ---------- control ----------
    def read_control(self):
        try:
            self.control = json.loads(CONTROL.read_text(encoding='utf-8')) if CONTROL.exists() else {}
        except ValueError:
            pass
        if self.control.get('stop'):
            self.stop.set()

    def should_stop(self):
        a = self.a
        return (self.stop.is_set() or (a.count and self.launched >= a.count)
                or (a.hours and time.time() - self.started > a.hours * 3600)
                or (a.budget_usd and self.cost >= a.budget_usd))

    def may_start(self, wid):
        active = min(self.a.parallel, int(self.control.get('parallel', self.a.parallel)))
        return wid < active and not self.control.get('pause') and time.time() > self.paused_until

    def worker(self, wid):
        idle_since = None
        while not self.should_stop():
            if not self.may_start(wid):
                time.sleep(5)
                continue
            job = self.next_job()
            if job is None:
                if time.time() - self.last_refill > 30:
                    self.refill()
                    continue
                idle_since = idle_since or time.time()
                if not self.a.forever and time.time() - idle_since > 120:
                    return
                time.sleep(15)
                continue
            idle_since = None
            with self.lock:
                self.launched += 1
            if self.a.dry_run:
                print('[dry-run] %s %s (%s, %d bytes)' % (self.tiers[job[3]], job[0], job[1], job[2]), flush=True)
                self.release(job[0])
                with self.lock:
                    self.done += 1
                continue
            row = self.run(*job)
            if row and RATE_LIMITED.search(row.get('report') or ''):
                time.sleep(60)

    def summary(self):
        print('\n== %d runs in %.1f min, $%.2f reported ==' % (self.done, (time.time() - self.started) / 60, self.cost))
        for m, s in self.stats.items():
            print('  %-7s %d/%d matched, $%.2f, %.0f s per run, %s per match' % (
                m, s['match'], s['runs'], s['cost'], s['secs'] / max(1, s['runs']),
                '$%.4f' % (s['cost'] / s['match']) if s['match'] else '-'))
        n = len(list(TRIAGE.glob('0x*.json'))) if TRIAGE.exists() else 0
        print('  %d function(s) wait in build/triage/ (python tools/triage.py)' % n)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--parallel', type=int, default=64, help='agents at most (build/control.json can lower it live)')
    ap.add_argument('--count', type=int, default=0, help='stop after this many agent runs (0: no limit)')
    ap.add_argument('--hours', type=float, default=0)
    ap.add_argument('--budget-usd', type=float, default=0, help='stop once agents report this much spent (0: no limit)')
    ap.add_argument('--forever', action='store_true', help='when the queue is empty, wait for requeues instead of exiting')
    ap.add_argument('--tiers', default='haiku,sonnet,opus', help='models in escalation order')
    ap.add_argument('--haiku-max', type=int, default=220, help='complexity up to which a function starts on haiku')
    ap.add_argument('--sonnet-max', type=int, default=1200, help='complexity up to which it starts on sonnet')
    ap.add_argument('--min', type=int, default=8, help='smallest function size')
    ap.add_argument('--max-size', type=int, default=4000, help='largest function size queued')
    ap.add_argument('--effort', default='', help='output_config.effort for every agent (default: each model\'s own)')
    ap.add_argument('--api-key-env', default='ANTHROPIC_API_KEY')
    ap.add_argument('--keys', choices=['round-robin', 'failover'], default='round-robin')
    ap.add_argument('--per-key', type=int, default=36, help='agents at once on one key (accounts cap concurrent requests)')
    ap.add_argument('--commit-every', type=int, default=50, help='commit after this many matches (0: never)')
    ap.add_argument('--push', action=argparse.BooleanOptionalAction, default=True)
    ap.add_argument('--breaker-window', type=int, default=40)
    ap.add_argument('--breaker-rate', type=float, default=0.6)
    ap.add_argument('--breaker-pause', type=float, default=10, help='minutes without new agents after a trip')
    ap.add_argument('--dry-run', action='store_true', help='print what would run, claim nothing for long')
    ap.add_argument('--sync-minutes', type=float, default=10, help='how often to check for upstream changes (0: never)')
    a = ap.parse_args()
    p = Pipeline(a)
    first, rest = p.refill()
    print('pipeline: up to %d agents, tiers %s, %d API key(s) %s; queue: %d requeued, %d open' % (
        a.parallel, a.tiers, len(p.keys), a.keys, first, rest), flush=True)
    def upstream():
        # what addr-lib-agent and Ghidra change reaches finished work too (tools/sync_upstream.py)
        import sync_upstream
        while not p.stop.is_set():
            try:
                r = importlib.reload(sync_upstream).run(log=lambda m: print(m, flush=True))
                if r.get('changed'):
                    p.refill()
            except Exception as e:
                print('[%s] upstream sync failed: %r' % (time.strftime('%H:%M:%S'), e), flush=True)
            p.stop.wait(a.sync_minutes * 60)
    if a.sync_minutes and not a.dry_run:
        threading.Thread(target=upstream, daemon=True).start()
    threads = [threading.Thread(target=p.worker, args=(i,), daemon=True) for i in range(a.parallel)]
    for t in threads:
        t.start()
        time.sleep(0.3)
    try:
        while any(t.is_alive() for t in threads):
            p.read_control()
            time.sleep(3)
    except KeyboardInterrupt:
        print('stopping: no new agents; waiting for running ones (Ctrl+C again to abandon them)', flush=True)
        p.stop.set()
        try:
            while any(t.is_alive() for t in threads):
                time.sleep(1)
        except KeyboardInterrupt:
            pass
    if a.commit_every and not a.dry_run:
        p.commit()
    p.summary()
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
