#!/usr/bin/env python3
"""Keep N agents decompiling: claim a function, have a headless Claude Code agent work it (AGENTS.md), file the
result, repeat. Functions a small model gives up on are escalated once to the large model.

usage: python tools/drive.py --parallel 4 [--count 50] [--hours 2] [--budget-usd 20]
                             [--small haiku --small-max 160] [--large sonnet --large-max 400] [--min 8]
                             [--api-key-env ANTHROPIC_API_KEY | --api-key-file PATH] [--dry-run]

Auth: with an API key (the variable named by --api-key-env, default ANTHROPIC_API_KEY, from the environment or the
repository's gitignored .env file, or --api-key-file),
each agent runs `claude --bare -p` billed to that key, with no CLAUDE.md, hooks or MCP servers loaded. More keys
<name>_2, <name>_3 ... are given to agents in turn (--keys round-robin, the default) or used only once the one
before is out of credit (--keys failover); a key out of credit leaves the rotation. Without one,
agents run `claude -p` on the logged-in Claude account. The key is passed to agents in their environment only; it is
never printed or logged. --no-api-key forces the logged-in account even when the variable is set.

Work: functions up to --small-max bytes go to --small, larger ones up to --large-max to --large. A give-up by
--small is retried once by --large (with the first agent's notes in the packet). Each function gets --timeout
minutes. Stops after --count functions, --hours, or --budget-usd (as reported by the agents), whichever is first;
Ctrl+C stops claiming and waits for running agents.

Log: build/driver.jsonl, one line per agent run (address, model, result, score, cost, tokens, seconds).
"""
import argparse
import datetime
import json
import os
import queue
import re
import shutil
import subprocess
import sys
import threading
import time
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import daodb  # noqa: E402

REPO = daodb.REPO
LOG = REPO / 'build' / 'driver.jsonl'
ATTEMPTS = REPO / 'build' / 'attempts.jsonl'
CLAIMS = REPO / 'build' / 'claims'

ALLOWED = [
    'Read', 'Glob', 'Grep',
    'Edit(scratch/**)', 'Write(scratch/**)',
    'Bash(python tools/packet.py:*)', 'Bash(python tools/daocheck.py:*)', 'Bash(python tools/accept.py:*)',
    'Bash(python ./tools/packet.py:*)', 'Bash(python ./tools/daocheck.py:*)', 'Bash(python ./tools/accept.py:*)',
    'Bash(cat:*)', 'Bash(head:*)', 'Bash(tail:*)', 'Bash(grep:*)', 'Bash(ls:*)', 'Bash(wc:*)', 'Bash(sed -n:*)',
]

PROMPT = """You are decompiling one function of a game executable into C++ that compiles to byte-identical code, in the
repository {repo}. Read {repo}\\AGENTS.md (the loop and rules) and {repo}\\docs\\compiler_tips.md first.

Your function is {addr} ({name}, {size} bytes). It is already claimed for you: skip step 1 and start with
`python tools/packet.py {addr}`. Work only in scratch/{addr}/. Budget: about {budget} daocheck runs.
Finish with tools/accept.py as AGENTS.md says, with --model "{model_label}": on MATCH, or --giveup with notes for the
next agent. Do not claim other functions.

Commands: use the Bash tool, one command per call, from the repository root (no cd, no &&, no pipes, no
PowerShell), exactly in these forms: `python tools/packet.py {addr}`, `python tools/daocheck.py scratch/{addr}/candidate.cpp`
(add --full for the whole listing), `python tools/accept.py scratch/{addr}/candidate.cpp ...`. Read and edit files with
the Read, Edit and Write tools (writes only under scratch/{addr}/). Other commands are denied.

Your final message: one line `RESULT {addr} MATCH|GIVEUP <daocheck runs>`, then any problem with the tools,
packet or instructions (specific, short), then source-shape rules worth adding to docs/compiler_tips.md (address
and offset). Nothing else."""

LABELS = {'haiku': 'Claude Haiku', 'sonnet': 'Claude Sonnet', 'opus': 'Claude Opus'}


RATE_LIMITED = re.compile(r'rate[_ ]limit|\b429\b|overloaded', re.I)


def cpu_percent():
    """Total CPU use over the last second (0 when psutil is not installed: no throttling)."""
    try:
        import psutil
        return psutil.cpu_percent(interval=1)
    except ImportError:
        return 0


def dotenv(path):
    """KEY=VALUE lines of a .env file (gitignored; holds the API key)."""
    out = {}
    if path.exists():
        for line in path.read_text(encoding='utf-8').splitlines():
            line = line.strip()
            if line and not line.startswith('#') and '=' in line:
                k, v = line.split('=', 1)
                out[k.strip()] = v.strip().strip('"').strip("'")
    return out


def label(model):
    return next((v for k, v in LABELS.items() if k in model.lower()), model)


def last_attempt(addr, since):
    """The newest attempts.jsonl record for addr written after `since` (an ISO time), or None."""
    if not ATTEMPTS.exists():
        return None
    best = None
    for line in ATTEMPTS.read_text(encoding='utf-8').splitlines():
        try:
            r = json.loads(line)
        except ValueError:
            continue
        if r.get('address', '').upper() == addr.upper() and r.get('when', '') >= since and r.get('result') != 'note':
            best = r
    return best


class Driver:
    def __init__(self, a):
        self.a = a
        self.lock = threading.Lock()
        self.escalate = queue.Queue()
        self.started = time.time()
        self.cost = 0.0
        self.done = 0
        self.stats = {}
        self.stop = threading.Event()
        self.pool = None
        self.dry = []
        self.launched = 0
        self.recent = []
        self.commit_lock = threading.Lock()
        self.since_commit = 0
        self.taken = set()
        self.env = os.environ.copy()
        self.bare = False
        # Keys in order of use: the named variable, then <name>_2, <name>_3 ... (environment first, then .env).
        # The next one is used only when the current one reports it is out of credit.
        self.keys = []
        if not a.no_api_key:
            if a.api_key_file:
                self.keys = [Path(a.api_key_file).read_text(encoding='utf-8').strip()]
            else:
                env_file = dotenv(REPO / '.env')
                for n in range(1, 10):
                    var = a.api_key_env if n == 1 else '%s_%d' % (a.api_key_env, n)
                    k = os.environ.get(var) or env_file.get(var)
                    if k:
                        self.keys.append(k)
        self.exhausted = set()
        self.clients = {}
        self.rr = 0
        if self.keys:
            self.env['ANTHROPIC_API_KEY'] = self.keys[0]
            self.bare = True
        else:
            self.env.pop('ANTHROPIC_API_KEY', None)  # use the logged-in account
        self.claude = shutil.which('claude') or 'claude'

    # --- picking work ---
    def claim(self, lo, hi, who):
        """Claim the easiest open function in [lo, hi]; returns (addr, name, size) or None."""
        import next as picker
        with self.lock:
            if self.pool is None:  # computed once: next.py's ranking over the whole size range
                self.pool = sorted(picker.candidates(self.a.min, max(self.a.small_max, self.a.large_max)))
            CLAIMS.mkdir(parents=True, exist_ok=True)
            for _, addr, size, sub, name in self.pool:
                if not lo <= size <= hi or addr in self.taken:
                    continue
                self.taken.add(addr)
                try:
                    with open(CLAIMS / ('0x%08X' % addr), 'x') as f:
                        f.write(who)
                except FileExistsError:
                    continue
                return '0x%08X' % addr, name, size
        return None

    def next_job(self, wid):
        try:
            return self.escalate.get_nowait()
        except queue.Empty:
            pass
        a = self.a
        got = self.claim(a.min, a.small_max, 'driver-%d' % wid)
        if got:
            return got + (a.small,)
        if a.large_max > a.small_max:
            got = self.claim(a.small_max + 1, a.large_max, 'driver-%d' % wid)
            if got:
                return got + (a.large,)
        return None

    def should_stop(self):
        a = self.a
        if self.stop.is_set():
            return True
        if a.count and self.launched >= a.count:
            return True
        if a.hours and time.time() - self.started > a.hours * 3600:
            return True
        if a.budget_usd and self.cost >= a.budget_usd:
            return True
        return False

    def run_cli(self, cmd):
        """One agent as a `claude -p` process. Returns (stdout, stderr, key index, timed out)."""
        used_key = self.pick_key()
        env = dict(self.env)
        if used_key is not None:
            env['ANTHROPIC_API_KEY'] = self.keys[used_key]
        try:
            # below-normal priority: the agent and everything it starts (compiler, checks) inherit it on Windows
            p = subprocess.run(cmd, cwd=REPO, env=env, capture_output=True, text=True, encoding='utf-8',
                               errors='replace', timeout=self.a.timeout * 60, stdin=subprocess.DEVNULL,
                               creationflags=getattr(subprocess, 'BELOW_NORMAL_PRIORITY_CLASS', 0))
            return p.stdout, p.stderr, used_key, False
        except subprocess.TimeoutExpired as e:
            out = (e.stdout or b'').decode('utf-8', 'replace') if isinstance(e.stdout, bytes) else (e.stdout or '')
            return out, '', used_key, True

    def run_api(self, addr, name, size, model):
        """One agent as a Messages API loop in this process (tools/apiworker.py). Returns (json text shaped like
        claude -p's, error text, key index)."""
        import anthropic
        import apiworker
        used_key = self.pick_key()
        with self.lock:
            client = self.clients.get(used_key)
            if client is None:
                client = anthropic.Anthropic(api_key=self.keys[used_key] if used_key is not None else None, max_retries=6)
                self.clients[used_key] = client
        try:
            r = apiworker.work(client, addr, name, size, model, effort=self.a.effort or None)
        except Exception as e:  # never let one agent take the driver down
            return '', 'worker error: %r' % e, used_key
        u = r['usage']
        info = dict(total_cost_usd=r['cost_usd'], num_turns=r['turns'], result=r['result_text'], usage=u)
        return json.dumps(info), ('' if not r['result_text'].startswith('API error') else r['result_text']), used_key

    def pick_key(self):
        """Index of the key for the next agent: in turn over the keys with credit (round-robin), or the first with
        credit (failover). None on the logged-in account."""
        if not self.keys:
            return None
        with self.lock:
            live = [i for i in range(len(self.keys)) if i not in self.exhausted] or [len(self.keys) - 1]
            if self.a.keys == 'failover':
                return live[0]
            self.rr += 1
            return live[self.rr % len(live)]

    # --- running one agent ---
    def run_agent(self, addr, name, size, model):
        budget = 25 if size <= 200 else 40
        prompt = PROMPT.format(repo=str(REPO), addr=addr, name=name, size=size, budget=budget, model_label=label(model))
        cmd = [self.claude]
        if self.bare:
            cmd.append('--bare')
        cmd += ['-p', prompt, '--model', model, '--output-format', 'json', '--permission-mode', 'dontAsk',
                '--strict-mcp-config', '--no-session-persistence', '--disallowedTools', 'PowerShell',
                '--allowedTools'] + ALLOWED
        if self.a.agent_budget_usd:
            cmd += ['--max-budget-usd', str(self.a.agent_budget_usd)]
        since = datetime.datetime.now().isoformat(timespec='seconds')
        t0 = time.time()
        out, err, timed_out = '', '', False
        if self.a.runner == 'api':
            out, err, used_key = self.run_api(addr, name, size, model)
        else:
            out, err, used_key, timed_out = self.run_cli(cmd)
        secs = time.time() - t0
        info = {}
        try:
            info = json.loads(out[out.index('{'):]) if out.strip() else {}
        except ValueError:
            pass
        if self.bare and re.search(r'credit balance is too low|insufficient[_ ]?(credit|funds|balance)|billing', out + err, re.I)                 and last_attempt(addr, since) is None:
            with self.lock:
                if used_key not in self.exhausted:
                    self.exhausted.add(used_key)
                    left = len(self.keys) - len(self.exhausted)
                    print('[%s] API key %d is out of credit; %d key(s) left' % (time.strftime('%H:%M:%S'), used_key + 1, left), flush=True)
                    if not left:
                        print('[%s] every API key is out of credit: stopping' % time.strftime('%H:%M:%S'), flush=True)
                        self.stop.set()
                self.launched -= 1
            if len(self.exhausted) < len(self.keys):
                self.escalate.put((addr, name, size, model))  # run it again on another key
            else:
                (CLAIMS / addr).unlink(missing_ok=True)
            return None
        rec = last_attempt(addr, since)
        if rec is None:
            # the agent never filed a result: record a give-up so the function is not lost
            subprocess.run([sys.executable, str(REPO / 'tools' / 'next.py'), '--release', addr], capture_output=True)
            result = 'timeout' if timed_out else 'no-result'
        else:
            result = rec['result']
        usage = info.get('usage') or {}
        row = dict(address=addr, name=name, size=size, model=model, result=result,
                   score=rec.get('score') if rec else None, checks=rec.get('checks') if rec else None,
                   cost_usd=info.get('total_cost_usd'), turns=info.get('num_turns'),
                   input_tokens=usage.get('input_tokens'), output_tokens=usage.get('output_tokens'),
                   cache_read=usage.get('cache_read_input_tokens'), cache_write=usage.get('cache_creation_input_tokens'),
                   seconds=round(secs), report=(info.get('result') or err[-500:] or '')[:3000],
                   when=since, auth=('api-key-%d' % (used_key + 1)) if self.bare else 'account')
        with self.lock:
            import jsonlog
            jsonlog.append(LOG, json.dumps(row))
            self.recent = (self.recent + [result])[-self.a.breaker_window:]
            fails = sum(r != 'match' for r in self.recent)
            if len(self.recent) >= self.a.breaker_window and fails / len(self.recent) > self.a.breaker_rate                     and not self.stop.is_set():
                print('[%s] circuit breaker: %d of the last %d runs did not match; stopping new claims. '
                      'Read the reports in build/driver.jsonl, fix the cause, then restart.' % (
                          time.strftime('%H:%M:%S'), fails, len(self.recent)), flush=True)
                self.stop.set()
            self.cost += row['cost_usd'] or 0
            self.done += 1
            s = self.stats.setdefault(model, dict(runs=0, match=0, cost=0.0, secs=0))
            s['runs'] += 1
            s['match'] += result == 'match'
            s['cost'] += row['cost_usd'] or 0
            s['secs'] += secs
            self.since_commit += result == 'match'
            commit_now = self.a.commit_every and self.since_commit >= self.a.commit_every
            if commit_now:
                self.since_commit = 0
            print('[%s] %s %-10s %4dB %-7s %-9s $%.3f %ds  (%d done, $%.2f)' % (
                time.strftime('%H:%M:%S'), addr, model, size, result, ('score %s' % row['score']) if row['score'] is not None else '',
                row['cost_usd'] or 0, secs, self.done, self.cost), flush=True)
        if commit_now:
            self.commit_progress()
        if result != 'match' and model == self.a.small and size <= self.a.large_max and self.a.large != self.a.small:
            # escalate once: re-claim for the large model
            with self.lock:
                try:
                    with open(CLAIMS / addr, 'x') as f:
                        f.write('escalated')
                    self.escalate.put((addr, name, size, self.a.large))
                except FileExistsError:
                    pass
        return row

    def worker(self, wid):
        while True:
            with self.lock:
                if self.should_stop():
                    return
                self.launched += 1
            while self.a.max_cpu and cpu_percent() > self.a.max_cpu and not self.stop.is_set():
                time.sleep(5)  # leave the machine's other work its cores
            job = self.next_job(wid)
            if job is None:
                print('[worker %d] nothing left to claim' % wid, flush=True)
                return
            if self.a.dry_run:
                addr = job[0]
                print('[dry-run] worker %d would run %s on %s (%s, %d bytes)' % (wid, job[3], addr, job[1], job[2]))
                with self.lock:
                    self.done += 1
                self.dry.append(addr)
                continue
            row = self.run_agent(*job)
            if row and RATE_LIMITED.search(row.get('report') or ''):
                print('[worker %d] rate limited or overloaded: pausing 60 s' % wid, flush=True)
                time.sleep(60)

    def commit_progress(self, final=False):
        """Commit and push what the agents filed (src/, build/attempts*, build/driver.jsonl). The user's guard hook
        cannot see git run from here, so the staged diff goes through its --check first; anything flagged is left
        uncommitted for a person to look at."""
        with self.commit_lock:
            paths = ['src', 'build/attempts', 'build/attempts.jsonl', 'build/driver.jsonl', 'docs']
            subprocess.run(['git', 'add', '--'] + [p for p in paths if (REPO / p).exists()], cwd=REPO, capture_output=True)
            staged = subprocess.run(['git', 'diff', '--cached', '--name-only'], cwd=REPO, capture_output=True, text=True).stdout.split()
            if not staged:
                return
            guard = Path(os.path.expanduser('~')) / '.claude' / 'hooks' / 'pii_guard.py'
            if guard.exists():
                diff = subprocess.run(['git', 'diff', '--cached'], cwd=REPO, capture_output=True, text=True,
                                      encoding='utf-8', errors='replace').stdout
                tmp = REPO / 'build' / 'out' / 'staged.diff'
                tmp.parent.mkdir(parents=True, exist_ok=True)
                tmp.write_text(diff, encoding='utf-8')
                g = subprocess.run([sys.executable, str(guard), '--check', str(tmp)], capture_output=True, text=True, stdin=subprocess.DEVNULL)
                tmp.unlink(missing_ok=True)
                if g.returncode != 0:
                    print('[%s] commit skipped: the guard flagged the staged changes; left staged for a person to check:\n%s'
                          % (time.strftime('%H:%M:%S'), (g.stdout + g.stderr)[-800:]), flush=True)
                    self.a.commit_every = 0  # stop trying until someone looks
                    return
            n = sum(1 for f in staged if f.startswith('src/'))
            msg = ('Add %d matched function%s' % (n, '' if n == 1 else 's') if n else 'Record agent attempts') + \
                '\n\nFiled by tools/drive.py agents; every function in src/ compiles to the original bytes.\n\n' + \
                'Co-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>\n' + \
                'Claude-Session: https://claude.ai/code/session_01NEsERDsaEVQcDRpiNjhLou\n'
            c = subprocess.run(['git', 'commit', '-q', '-F', '-'], cwd=REPO, input=msg, capture_output=True, text=True)
            if c.returncode != 0:
                print('[%s] commit failed: %s' % (time.strftime('%H:%M:%S'), (c.stdout + c.stderr)[-400:]), flush=True)
                return
            if self.a.push and guard.exists():
                # the user's rule: a commit with personal data is fixed before it is pushed. Check what would go out.
                out = subprocess.run(['git', 'log', '-p', '@{u}..HEAD'], cwd=REPO, capture_output=True, text=True,
                                     encoding='utf-8', errors='replace').stdout
                tmp = REPO / 'build' / 'out' / 'outgoing.diff'
                tmp.write_text(out, encoding='utf-8')
                g = subprocess.run([sys.executable, str(guard), '--check', str(tmp)], capture_output=True, text=True,
                                   stdin=subprocess.DEVNULL)
                tmp.unlink(missing_ok=True)
                if g.returncode != 0:
                    print('[%s] push held: the guard flagged an outgoing commit; fix it in a new commit before pushing'
                          % time.strftime('%H:%M:%S'), flush=True)
                    self.a.push = False
            if self.a.push:
                p = subprocess.run(['git', 'push', '-q'], cwd=REPO, capture_output=True, text=True)
                print('[%s] committed %d functions%s' % (time.strftime('%H:%M:%S'), n,
                      ' and pushed' if p.returncode == 0 else '; push failed: ' + (p.stderr or '')[-300:]), flush=True)

    def summary(self):
        print('\n== summary: %d runs in %.1f min, $%.2f reported ==' % (self.done, (time.time() - self.started) / 60, self.cost))
        for m, s in self.stats.items():
            print('  %-10s %d/%d matched, $%.2f, %.0f s per run, %s per match' % (
                m, s['match'], s['runs'], s['cost'], s['secs'] / max(1, s['runs']),
                '$%.3f' % (s['cost'] / s['match']) if s['match'] else '-'))
        print('  details: build/driver.jsonl; matched files: src/; verify with python tools/verify.py')


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--parallel', type=int, default=2, help='agents running at once')
    ap.add_argument('--count', type=int, default=0, help='stop after this many agent runs (0: no limit)')
    ap.add_argument('--hours', type=float, default=0)
    ap.add_argument('--budget-usd', type=float, default=0, help='stop claiming once agents report this much spent')
    ap.add_argument('--agent-budget-usd', type=float, default=0, help='cap per agent run (claude --max-budget-usd)')
    ap.add_argument('--runner', choices=['api', 'cli'], default='api',
                    help='api: agents are Messages API loops in this process (light); cli: one claude -p process each')
    ap.add_argument('--effort', default='', help='api runner: output_config.effort (default: the model own default)')
    ap.add_argument('--small', default='haiku')
    ap.add_argument('--small-max', type=int, default=160)
    ap.add_argument('--large', default='sonnet')
    ap.add_argument('--large-max', type=int, default=400)
    ap.add_argument('--min', type=int, default=8)
    ap.add_argument('--timeout', type=float, default=20, help='minutes per agent run')
    ap.add_argument('--api-key-env', default='ANTHROPIC_API_KEY', help='environment variable holding the API key')
    ap.add_argument('--api-key-file', help='file holding the API key (instead of the variable)')
    ap.add_argument('--keys', choices=['round-robin', 'failover'], default='round-robin',
                    help='with several keys: give agents each key in turn (default), or use the next only when one runs out')
    ap.add_argument('--no-api-key', action='store_true', help='use the logged-in Claude account even if a key is set')
    ap.add_argument('--dry-run', action='store_true', help='claim and print what would run, then release')
    ap.add_argument('--max-cpu', type=float, default=0, help='hold new launches while total CPU is above this percent (default 0: off; agents run at below-normal priority instead)')
    ap.add_argument('--commit-every', type=int, default=50, help='commit (and push with --push) after this many matches (0: never)')
    ap.add_argument('--push', action=argparse.BooleanOptionalAction, default=True, help='push after each commit (default on)')
    ap.add_argument('--breaker-window', type=int, default=30, help='circuit breaker: judge the last N runs')
    ap.add_argument('--breaker-rate', type=float, default=0.6, help='stop claiming when more than this share of them failed')
    a = ap.parse_args()
    d = Driver(a)
    print('driver: %d agents, %s up to %d B, %s up to %d B, auth: %s' % (
        a.parallel, a.small, a.small_max, a.large, a.large_max,
        ('%d API key(s), %s (--bare)' % (len(d.keys), a.keys)) if d.bare else 'logged-in account'), flush=True)
    threads = [threading.Thread(target=d.worker, args=(i,), daemon=True) for i in range(a.parallel)]
    for i, t in enumerate(threads):
        t.start()
        time.sleep(2)  # stagger claims
    try:
        while any(t.is_alive() for t in threads):
            time.sleep(1)
    except KeyboardInterrupt:
        print('stopping: no new claims; waiting for running agents (Ctrl+C again to abandon them)', flush=True)
        d.stop.set()
        try:
            while any(t.is_alive() for t in threads):
                time.sleep(1)
        except KeyboardInterrupt:
            pass
    for addr in d.dry:
        (CLAIMS / addr).unlink(missing_ok=True)
    if a.commit_every and not a.dry_run:
        d.commit_progress(final=True)
    d.summary()
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
