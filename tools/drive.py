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
import random
import re
import shutil
import subprocess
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
CAPS = REPO / 'build' / 'out' / 'caps.json'  # per subscription: the highest agent count it ran without a rate limit

# Escalated agents start from their predecessors' code and notes: fewer checks, and Sonnet at medium effort
# (its default is high), measured 2026-11-20 at $0.18-0.31 a 30-byte function otherwise.
CHECKS = {'haiku': 25, 'sonnet': 15, 'opus': 12}
# OpenAI models through the Codex CLI on the logged-in ChatGPT account (the user, 2026-11-19): a tier name that is an
# alias here or a `gpt-` slug runs as `codex exec`; everything else about the pipeline is the same.
CODEX_ALIASES = {'terra': 'gpt-6.1-terra', 'sol': 'gpt-6.1-sol', 'luna': 'gpt-6-luna', 'astra': 'gpt-6.2-astra'}
CODEX_CHECKS = 25
# Gemini through the Antigravity CLI (`agy -p`) on the logged-in Google account (the user, 2026-11-19: the fallback
# if ChatGPT's limits run out). Its headless mode allows only exact command lines and exact file paths, so each agent
# gets its own allow-list: its packet, its checks, its two files, and one fixed accept.py line reading result.json.
AGY_ALIASES = {'hydrogen': 'gemini-4-hydrogen', 'neon': 'gemini-4-neon', 'argon': 'gemini-4-argon',
               'flash': 'gemini-3.8-flash'}


GEMINI_API = {'hydrogen-api': 'gemini-4-hydrogen', 'neon-api': 'gemini-4-neon', 'argon-api': 'gemini-4-argon'}


def gemini_api_model(model):
    """The Gemini API model for a tier's model ('neon-api' -> 'gemini-4-neon'), or None."""
    return GEMINI_API.get(model)


def agy_model(model, effort=None):
    """The Antigravity model id for a tier's model ('hydrogen', effort 'high' -> 'gemini-4-hydrogen-high'), or None."""
    base = AGY_ALIASES.get(model) or (model if model.startswith('gemini-') else None)
    if not base:
        return None
    return base if base.rsplit('-', 1)[-1] in ('low', 'medium', 'high', 'xhigh') else '%s-%s' % (base, effort or 'medium')



def codex_no_mcp():
    """-c overrides that switch off every MCP server in ~/.codex/config.toml for our agents. `mcp_servers={}` does not:
    codex merges it with the file (2026-11-20: 16 agents started 16 housecarl-mcp, 1.8 cores); `enabled=false` per
    server does. The user's own Codex sessions keep them."""
    out = []
    try:
        text = (Path.home() / '.codex' / 'config.toml').read_text(encoding='utf-8')
    except OSError:
        return out
    for name in sorted(set(re.findall(r'^\[mcp_servers\.("[^"]+"|[A-Za-z0-9_-]+)\]', text, re.M))):
        out += ['-c', 'mcp_servers.%s.enabled=false' % name]
    return out


def codex_model(model):
    """The Codex slug for a tier's model, or None for a Claude model."""
    if model.endswith(('@api', '@vm')):
        return None
    return CODEX_ALIASES.get(model) or (model if model.startswith('gpt-') else None)


def model_label(model):
    """What agents pass to accept.py --model: 'Claude Haiku 5.5', 'GPT-6.1 Terra (Codex)'."""
    slug = codex_model(model)
    if slug:
        parts = slug.split('-')  # gpt, 6.1, terra
        return 'GPT-%s %s (Codex)' % (parts[1], ' '.join(w.capitalize() for w in parts[2:]))
    if agy_model(model):
        return 'agy:' + (AGY_ALIASES.get(model) or model)  # one word: the agent's accept.py line must match exactly
    return 'Claude %s' % model.capitalize()
SUB_LIMIT = re.compile(r'usage limit|limit reached|rate.?limit|too many requests', re.I)

# The subscription fallback runs agents as `claude -p` processes, allowed the project tools only.
CLI_ALLOWED = [
    'Read', 'Glob', 'Grep', 'Edit(scratch/**)', 'Write(scratch/**)',
    'Bash(python tools/packet.py:*)', 'Bash(python tools/daocheck.py:*)', 'Bash(python tools/accept.py:*)',
    'Bash(python ./tools/packet.py:*)', 'Bash(python ./tools/daocheck.py:*)', 'Bash(python ./tools/accept.py:*)',
    'Bash(cat:*)', 'Bash(head:*)', 'Bash(tail:*)', 'Bash(grep:*)', 'Bash(ls:*)', 'Bash(wc:*)', 'Bash(sed -n:*)',
]
CLI_PROMPT = (
    'You are decompiling one function of a game executable into C++ that compiles to byte-identical code, in the '
    'repository {repo}. Read AGENTS.md (the loop and rules) and docs/compiler_tips.md there first.\n\n'
    'Your function is {addr} ({name}, {size} bytes). It is already claimed for you: skip step 1 and start with '
    '`python tools/packet.py {addr}`. Work only in scratch/{addr}/. Budget: about {budget} daocheck runs; use them: '
    'give up only when they are spent or AGENTS.md says the function cannot be matched in one file (LTCG:, '
    'COMPILER:). '
    'Finish with tools/accept.py as AGENTS.md says, with --model "{model_label}": on MATCH, or --giveup with notes. '
    'Your run ends the moment you reply without a command: never stop to report progress or a plan; keep running '
    'commands until accept.py has run, and only then write your final message.\n\n'
    '{commands}\n\n'
    'Your final message: one line `RESULT {addr} MATCH|GIVEUP <daocheck runs>`, then any tool problem (short).')
CLI_COMMANDS = {
    'claude': ('Commands: use the Bash tool, one command per call, from the repository root (no cd, no &&, no pipes, '
               'no PowerShell), exactly in these forms: `python tools/packet.py {addr}`, '
               '`python tools/daocheck.py scratch/{addr}/candidate.cpp` (add --full for the whole listing). Read and edit '
               'files with the Read, Edit and Write tools (writes only under scratch/{addr}/). To finish (instead of '
               'the accept.py forms in AGENTS.md, whose free-text notes the permission check refuses): write '
               'scratch/{addr}/result.json with the Write tool as {{"giveup": false or true, "checks": <daocheck runs>, '
               '"notes": "..."}}, then run exactly `python tools/accept.py scratch/{addr}/candidate.cpp --model '
               '"{label}" --result scratch/{addr}/result.json`.'),
    'agy': ('Your permissions allow exactly these command lines and nothing else (no other commands, no cd, no '
            'pipes; read files with your file-viewing tool): `python tools/packet.py {addr}`, '
            '`python tools/daocheck.py scratch/{addr}/candidate.cpp` and '
            '`python tools/daocheck.py scratch/{addr}/candidate.cpp --full`. You may write only '
            'scratch/{addr}/candidate.cpp and scratch/{addr}/result.json. To finish (instead of the accept.py forms '
            'in AGENTS.md): write scratch/{addr}/result.json as {{"giveup": false or true, "checks": <daocheck runs>, '
            '"notes": "..."}}, then run exactly `python tools/accept.py scratch/{addr}/candidate.cpp --model '
            '{label} --result scratch/{addr}/result.json`.'),
    'codex': ('Commands, from the repository root: `python tools/packet.py {addr}`, '
              '`python tools/daocheck.py scratch/{addr}/candidate.cpp` (add --full for the whole listing), '
              '`python tools/accept.py scratch/{addr}/candidate.cpp ...`. Write files only under scratch/{addr}/; '
              'change nothing else in the repository.'),
}
EFFORT = {'sonnet': 'medium', 'terra': 'medium'}
CODEX_LIMIT = re.compile(r'usage limit|rate.?limit|too many requests|quota|try again (in|at)', re.I)
CREDIT = re.compile(r'credit balance is too low|insufficient[_ ]?(credit|funds|balance)|billing', re.I)
RATE_LIMITED = re.compile(r'rate[_ ]limit|\b429\b|overloaded|\b529\b', re.I)


QUOTA = re.compile(r'hit your usage limit|usage limit reached|quota reached|weekly limit|credits are depleted|'
                   r'credit balance|resets? (in|at|on)|try again (in|at)|RESOURCE_EXHAUSTED', re.I)


def limit_until(report, default_hours):
    """When a subscription that hit a limit can be tried again: the reset its own message names ("Resets in 4h0m",
    "try again at 2:04 PM", "resets Nov 24, 4pm"), else default_hours from now."""
    t = time.time()
    m = re.search(r'resets? in (?:(\d+)\s*h)?\s*(?:(\d+)\s*m)?', report, re.I)
    if m and (m.group(1) or m.group(2)):
        return t + int(m.group(1) or 0) * 3600 + int(m.group(2) or 0) * 60 + 60
    m = re.search(r'(?:try again|resets?) at ([A-Z][a-z]{2}) (\d{1,2})(?:st|nd|rd|th)?,?(?: \d{4},?)? (\d{1,2}):(\d{2})\s*([AP]M)',
                  report, re.I)
    if m:  # "try again at Nov 20th, 2:38 AM"
        try:
            d = datetime.datetime.strptime('%s %s %d %s:%s %s' % (m.group(1), m.group(2), datetime.datetime.now().year,
                                                                   m.group(3), m.group(4), m.group(5).upper()),
                                           '%b %d %Y %I:%M %p')
            return d.timestamp() + 60
        except ValueError:
            pass
    m = re.search(r'(?:try again|resets?) at (\d{1,2}):(\d{2})\s*([AP]M)?', report, re.I)
    if m:
        h, mi = int(m.group(1)) % 12 if m.group(3) else int(m.group(1)), int(m.group(2))
        if m.group(3) and m.group(3).upper() == 'PM':
            h += 12
        d = datetime.datetime.now().replace(hour=h, minute=mi, second=0, microsecond=0)
        if d.timestamp() <= t:
            d += datetime.timedelta(days=1)
        return d.timestamp() + 60
    m = re.search(r'resets? (?:on )?([A-Z][a-z]{2}) (\d{1,2}),? (\d{1,2})\s*([ap]m)', report)
    if m:
        try:
            d = datetime.datetime.strptime('%s %s %d %s%s' % (m.group(1), m.group(2), datetime.datetime.now().year,
                                                               m.group(3), m.group(4)), '%b %d %Y %I%p')
            return d.timestamp() + 60
        except ValueError:
            pass
    return t + default_hours * 3600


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
    """'Claude Haiku 5.5' -> 'haiku', 'GPT-6.1 Terra (Codex)' -> 'gpt-6.1-terra'; None for the coordinator or an
    unknown label."""
    low = (label or '').lower()
    if low.startswith('vm:'):
        return low[3:] + '@vm'
    if low.startswith('openai:'):
        return low[len('openai:'):] + '@api'
    m = re.match(r'gpt-([\d.]+) (\w+)', low)
    if m:
        return 'gpt-%s-%s' % (m.group(1), m.group(2))
    if low.startswith('gemini-api:'):
        return low[len('gemini-api:'):]
    if low.startswith('agy:'):
        return low[4:]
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
        self.tiers = a.tiers.split(',')                       # steps: model[:effort], or peers a|b|c (one is picked)
        self.groups = [t.split('|') for t in self.tiers]
        self.models = [g[0].split(':')[0] for g in self.groups]
        self.model_group = {}                                  # any name a model goes by -> its step
        self.openai_models = {}
        self.vm_models = {}
        for i, g in enumerate(self.groups):
            for m in g:
                base = m.split(':')[0]
                if base.endswith(('@api', '@vm')):
                    from apiworker import resolve_openai
                    alias, suffix = base.split('@')
                    slug = resolve_openai(alias)
                    models = self.vm_models if suffix == 'vm' else self.openai_models
                    models[base] = slug
                    self.model_group.setdefault(slug + '@' + suffix, i)
                for k in (base, codex_model(base), AGY_ALIASES.get(base), gemini_api_model(base)):
                    if k:
                        self.model_group.setdefault(k, i)
        if self.vm_models:
            from cloud.remote import Remote
            self.vm = Remote()
        self.caps = {}
        for kv in (a.backend_parallel or '').split(','):
            if '=' in kv:
                k, v = kv.split('=', 1)
                self.caps[k.strip()] = int(v)
        self.backend_busy = {}
        # every subscription scales the same way: from --cap-start, by --ramp-step a --ramp-seconds while it has work
        # waiting and no rate limit, up to its maximum (--backend-parallel, else --cap-max) and its learned ceiling
        self.cap_max = dict(self.caps)
        self.ceilings = {}
        try:
            self.ceilings = {k: v['cap'] for k, v in json.loads(CAPS.read_text()).items()
                             if v.get('reason') == 'highest without a rate limit'}
        except (OSError, ValueError, KeyError, TypeError):
            pass
        self.caps = {}
        for g in self.groups:
            for m in g:
                b = self.member_backend(m)
                self.caps.setdefault(b, min(a.cap_start, self.limit_of(b)))
        self.wanted = {}                                       # backend -> a pick wanted it while it was full
        self.backed_off = {}                                   # backend -> when its cap was last set back
        self.cap_at = time.time()
        self.chosen = {}                                       # thread -> the member of its step it runs
        self.meta = {}                                         # addr -> its work metadata (classify())
        self.running_meta = {}                                 # thread -> the metadata of the job it runs
        self.lock = threading.RLock()  # re-entrant: choose(), target() and the scaler nest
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
        self.last_requeue_check = 0
        self.requeue_mtime = REQUEUE.stat().st_mtime if REQUEUE.exists() else 0
        self.control = {}
        self.apiworker_mtime = 0
        self.apiworker = None
        env_file = dotenv(REPO / '.env')
        if self.openai_models and not a.dry_run:
            from apiworker import openai_client
            self.openai = openai_client(env_file.get('OPENAI_API_KEY') or os.getenv('OPENAI_API_KEY'))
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
        # no API key at all (the user, 2026-11-19: the credits are used up for the month, keys commented out in .env):
        # Claude tiers run on the subscription from the start
        self.backend_out = {}  # backend -> when its usage limit was last hit
        self.subscription = not self.keys and a.subscription_fallback
        if self.subscription:
            print('no API keys: Claude agents run on the subscription (claude -p), %d at once' % a.subscription_parallel,
                  flush=True)
        self.signatures = {}

    # ---------- choosing the model ----------
    def step(self, tier):
        """(model, effort) of a step of --tiers: 'sonnet:high' -> ('sonnet', 'high'); no effort part means --effort,
        else the default for the model (EFFORT)."""
        group = self.groups[tier]
        member = self.chosen.get(threading.get_ident())
        member = member if member in group else group[0]
        model, _, effort = member.partition(':')
        job = self.running_meta.get(threading.get_ident()) or {}
        return model, (job.get('effort') or effort or self.a.effort or EFFORT.get(model.partition('@')[0]))

    def member_backend(self, member):
        model, _, effort = member.partition(':')
        if model.endswith('@vm'):
            return 'vm'
        if model.endswith('@api'):
            return 'openai'
        return ('codex' if codex_model(model) else 'agy' if agy_model(model, effort or None) else
                'gemini-api' if gemini_api_model(model) else 'claude')

    def available(self, member):
        return self.backend_ready(self.member_backend(member))

    def backend_ready(self, b):
        """Not out, or past the reset time its limit message named."""
        until = self.backend_out.get(b)
        if until is None:
            return True
        if time.time() >= until:
            with self.lock:
                if self.backend_out.get(b) == until:
                    del self.backend_out[b]
                    print('[%s] %s: its limit has reset; using it again' % (time.strftime('%H:%M:%S'), b), flush=True)
            return True
        return False

    def limit_of(self, b):
        """The most agents a subscription may grow to: its learned ceiling, its --backend-parallel maximum, --cap-max."""
        return min(self.ceilings.get(b, 10 ** 6), self.cap_max.get(b, self.a.cap_max))

    def autoscale(self):
        """Each --ramp-seconds: a subscription that had work waiting while full grows by --ramp-step, up to its limit."""
        now = time.time()
        if now - self.cap_at < self.a.ramp_seconds:
            return
        with self.lock:
            self.cap_at = now
            for b, cap in list(self.caps.items()):
                lim = self.limit_of(b)
                if self.wanted.pop(b, False) and cap < lim and self.backend_ready(b):
                    self.caps[b] = min(lim, cap + self.a.ramp_step)
                    print('[%s] %s: up to %d agents' % (time.strftime('%H:%M:%S'), b, self.caps[b]), flush=True)

    def hit_limit(self, b, report):
        """A limit message from subscription b, handled the same for every subscription: quota spent sets it aside
        until its reset; too many at once sets its cap back one step, as its learned ceiling."""
        with self.lock:
            if QUOTA.search(report):
                until = limit_until(report, self.a.limit_hours)
                prev = self.backend_out.get(b)
                self.backend_out[b] = until
                if prev is None or abs(prev - until) > 300:  # once a set-aside, not once an agent already running
                    print('[%s] %s: quota spent; set aside until %s' % (
                        time.strftime('%H:%M:%S'), b, time.strftime('%a %H:%M', time.localtime(until))), flush=True)
                return
            # one back-off an incident: the agents already running all report the same limit at once
            if time.time() - self.backed_off.get(b, 0) < max(self.a.ramp_seconds, 120):
                return
            self.backed_off[b] = time.time()
            # the ceiling comes from how many were actually running when the limit hit, not from the cap (a cap set
            # high by hand may be far above what was in use)
            cap = min(self.caps.get(b, self.a.cap_start), max(1, self.backend_busy.get(b, 0)))
            ceiling = max(1, cap - self.a.ramp_step)
            if self.ceilings.get(b) == ceiling and cap == ceiling:
                return
            self.caps[b] = self.ceilings[b] = ceiling
            print('[%s] %s: rate limited at %d agents; ceiling %d' % (time.strftime('%H:%M:%S'), b, cap, ceiling), flush=True)
            try:
                rec = json.loads(CAPS.read_text()) if CAPS.exists() else {}
                rec[b] = dict(cap=ceiling, reason='highest without a rate limit', when=now())
                CAPS.parent.mkdir(parents=True, exist_ok=True)
                CAPS.write_text(json.dumps(rec, indent=1))
            except (OSError, ValueError):
                pass

    def choose(self, tier):
        """The member of a step to run now: its subscription not out, room under its --backend-parallel cap, the
        least loaded first (the user, 2026-11-19: Sonnet, Terra and Hydrogen are peers; so are Opus, Sol, Neon)."""
        best, free = None, []
        with self.lock:
            local_full = self.vm_models and sum(n for b, n in self.backend_busy.items() if b != 'vm') >= self.machine_limit()
            for m in self.groups[tier]:
                b = self.member_backend(m)
                if (local_full and b != 'vm') or not self.available(m):
                    continue
                cap = self.caps.get(b)
                busy = self.backend_busy.get(b, 0)
                if cap is not None and busy >= cap:
                    self.wanted[b] = True  # work waited on it: room to grow
                    continue
                free.append((max(1, (cap or 64) - busy), m, b))
            if free:
                # random among the available peers, weighted by free slots (the user, 2026-11-19: like a pool
                # whose default agent is any of Sonnet, Terra, Hydrogen that has room)
                pick = random.uniform(0, sum(w for w, _, _ in free))
                for w, m, b in free:
                    pick -= w
                    if pick <= 0:
                        break
                best = (w, m, b)
                self.backend_busy[b] = self.backend_busy.get(b, 0) + 1
        return (best[1], best[2]) if best else (None, None)

    def done_with(self, backend):
        with self.lock:
            self.backend_busy[backend] = max(0, self.backend_busy.get(backend, 0) - 1)

    def base_tier(self, addr, size):
        f = daodb.facts(addr) or {}
        cx = size + 8 * len(f.get('branches') or []) + 4 * len(f.get('callees') or []) + (200 if f.get('indirect') else 0)
        if cx <= self.a.haiku_max:
            t = 'haiku'
        elif cx <= self.a.sonnet_max:
            t = 'sonnet'
        else:
            t = 'opus'
        if any(len(g) > 1 for g in self.groups):
            # peer layers: simple functions start on the cheapest layer (the user, 2026-11-20), the rest at
            # --start-layer
            return 0 if cx <= self.a.haiku_max else self.a.start_layer
        return self.models.index(t) if t in self.models else len(self.tiers) - 1

    def failed_tiers(self):
        """addr -> the step of --tiers its last give-up was on: one step per give-up recorded (any session), so a
        tier list may repeat a model (haiku,haiku,sonnet,opus: a second, cheap attempt that reads the first's notes)."""
        out = {}
        for r in read_jsonl(ATTEMPTS):
            if r.get('result') == 'giveup' and tier_of_label(r.get('model')):
                a = int(r['address'], 16)
                if len(self.groups) and any(len(g) > 1 for g in self.groups):
                    g = self.model_group.get(tier_of_label(r.get('model')))
                    if g is not None:
                        out[a] = max(out.get(a, -1), g)  # peers: a give-up moves it past its layer, no further
                else:
                    out[a] = out.get(a, -1) + 1
        return out

    # ---------- the queue ----------
    def refill(self):
        """Rebuild the queue, easiest first: by the function's own cost plus --retry-penalty for every earlier give-up,
        so a fresh easy function goes before the third try at a hard one (the user, 2026-11-19). A requeue keeps its
        tier and hint; it no longer jumps the line by itself."""
        import next as picker
        importlib.reload(picker)
        self._refill_no = getattr(self, '_refill_no', 0) + 1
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
                want = (forced[addr].get('tier') or '').partition(':')[0]
                if want and want not in self.model_group and (codex_model(want) or agy_model(want) or want.endswith(('@api', '@vm'))) \
                        and 'layer' not in forced[addr]:
                    continue  # meant for a GPT or Gemini tier this pipeline does not run: another pipeline takes it
                meta = self.classify(addr, size, failed.get(addr, -1), forced[addr])
                self.meta[addr] = meta
                first.append((cost + self.a.retry_penalty * (failed.get(addr, -1) + 1),
                              ('0x%08X' % addr, name, size, meta['layer'])))
                continue
            if self.a.requeued_only:
                continue  # this pipeline works only on what the coordinator sends it
            meta = self.classify(addr, size, failed.get(addr, -1))
            t = meta['layer']
            if t >= len(self.tiers):
                self.to_triage('0x%08X' % addr, name, size, self.top_reason(len(self.tiers) - 1), '')
                continue
            self.meta[addr] = meta
            rest.append((cost + self.a.retry_penalty * (failed.get(addr, -1) + 1), ('0x%08X' % addr, name, size, t)))
        with self.lock:
            self.queue = [job for _, job in sorted(first + rest, key=lambda kv: kv[0])]
            self.last_refill = time.time()
        return len(first), len(rest)

    def classify(self, addr, size, failed_layer, req=None):
        """The work item's metadata. A requeue's own fields win (kind, effort, budget, layer or tier, why); otherwise
        from the function: its complexity and its history."""
        f = daodb.facts(addr) or {}
        cx = size + 8 * len(f.get('branches') or []) + 4 * len(f.get('callees') or []) + (200 if f.get('indirect') else 0)
        hard = cx > self.a.sonnet_max
        kind = 'retry' if failed_layer >= 0 else 'decompile'
        meta = dict(kind=kind, layer=max(self.base_tier(addr, size), failed_layer + 1),
                    effort='high' if hard or failed_layer >= 0 else 'medium',
                    budget=40 if size > 200 else 25,
                    why='%s, complexity %d%s' % (kind, cx, '' if failed_layer < 0 else ', gave up at layer %d' % failed_layer))
        if req:
            k = req.get('kind')
            if k == 'rename':      # bytes already match: names only
                meta.update(kind='rename', layer=0, effort='low', budget=5)
            elif k == 'continue':  # a near miss: more of the same, not a stronger model
                meta.update(kind='continue', effort='medium', budget=25)
            elif k:
                meta['kind'] = k
            want = (req.get('tier') or '').partition(':')[0]
            if 'layer' in req:
                meta['layer'] = int(req['layer'])
            elif want in self.model_group:
                meta['layer'] = self.model_group[want]
            for key in ('effort', 'budget'):
                if req.get(key):
                    meta[key] = req[key]
            if req.get('why') or req.get('hint'):
                meta['why'] = (req.get('why') or req.get('hint'))[:160]
        if failed_layer >= 0 and failed_layer == self.deep_layer() and not req                 and not self.deep_retried('0x%08X' % addr):
            meta.update(kind='deep', layer=failed_layer, effort='xhigh', budget=40,
                        why='the escalation layer again, higher effort, every earlier note')
        meta['layer'] = min(meta['layer'], len(self.tiers) - 1) if meta['layer'] < len(self.tiers) else meta['layer']
        return meta

    def requeued_since_refill(self):
        """The coordinator sent functions back (build/requeue.jsonl changed): refill so they go first. Checked at
        most every 30 s."""
        if time.time() - self.last_requeue_check < 30:
            return False
        self.last_requeue_check = time.time()
        m = REQUEUE.stat().st_mtime if REQUEUE.exists() else 0
        if m > self.requeue_mtime:
            self.requeue_mtime = m
            return True
        return False

    def requeue_cutoff(self, addr):
        """The time of the last give-up on addr: a requeue decision counts only if it is newer. The log is read once
        per refill (once per function took 10 minutes with 2,000 requeued, 2026-11-20)."""
        if getattr(self, '_cutoffs_at', 0) != self._refill_no:
            last = {}
            for r in read_jsonl(ATTEMPTS):
                if r.get('result') == 'giveup':
                    a = int(r['address'], 16)
                    last[a] = max(last.get(a, ''), r.get('when', ''))
            self._cutoffs, self._cutoffs_at = last, self._refill_no
        return self._cutoffs.get(addr, '')

    def next_job(self):
        with self.lock:
            while self.front or self.queue:
                job = self.front.pop(0) if self.front else self.queue.pop(0)
                addr = job[0]
                if any((REPO / 'src').glob('*/%s_*.cpp' % addr)):
                    continue  # matched since the queue was built (by another agent, a recheck or a script)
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

    def examine(self, addr):
        """Why did the agent give up? Re-check its closest code and sort the answer before paying for a stronger
        model (the user, 2026-11-20: check why a tier failed before moving to the next).
        Returns (verdict, signature): 'match' (filed now), 'name' (bytes identical, only names), 'tool' (it does not
        compile, or the checker cannot judge it), 'hard' (real byte differences: escalate)."""
        best = REPO / 'build' / 'attempts' / (addr + '.cpp')
        cand = REPO / 'scratch' / addr / 'candidate.cpp'
        f = best if best.exists() else cand
        if not f.exists():
            return 'tool', 'no candidate was written'
        p = subprocess.run([sys.executable, str(REPO / 'tools' / 'daocheck.py'), str(f), '--json'], cwd=REPO,
                           capture_output=True, text=True, encoding='utf-8', errors='replace',
                           creationflags=getattr(subprocess, 'BELOW_NORMAL_PRIORITY_CLASS', 0))
        out = p.stdout
        if out.startswith('COMPILE ERROR'):
            code = re.search(r'error (C\d+)', out)
            return 'tool', 'does not compile (%s)' % (code.group(1) if code else 'compiler error')
        try:
            res = json.loads(out[out.index('['):])[0]
        except (ValueError, IndexError):
            first = (out.strip().splitlines() or ['the checker printed nothing'])[0]
            return 'tool', 'checker could not judge it: %s' % first[:80]
        if res.get('match'):
            a = subprocess.run([sys.executable, str(REPO / 'tools' / 'accept.py'), str(f), '--model', 'recheck',
                                '--checks', '0', '--notes', 'matched when re-checked at give-up'], cwd=REPO,
                               capture_output=True, text=True)
            return ('match', '') if a.returncode == 0 else ('tool', 'matches but accept.py refused it')
        errs = res.get('errors') or []
        if res.get('byte_diffs') == 0 and errs and all('names differ' in e or 'is at the address of' in e for e in errs):
            pairs = []
            for e in errs:
                m = re.search(r"your (.+?) is at the address of ['\"]([^'\"]+)['\"]", e)
                if m and (m.group(1), m.group(2)) not in pairs:
                    pairs.append((m.group(1), m.group(2)))
            return 'name', '; '.join('rename %s to %s' % p for p in pairs[:8]) or errs[0][:200]
        if res.get('byte_diffs') == 0 and any(e.startswith('size:') for e in errs):
            return 'hard', 'size differs'
        e0 = errs[0] if errs else ''
        generic = re.sub(r'[?@$]\S+', 'SYM', re.sub(r'0x[0-9a-f]+', 'ADDR', re.sub(r'^.*?: ', '', e0)))
        kind = ('reference: ' + generic[:70]) if e0 and not res.get('byte_diffs') else 'bytes differ'
        return 'hard', kind

    def systemic(self, sig, addr=None):
        """The same failure signature (not plain 'bytes differ') in --systemic functions within the last 30 minutes:
        a shared cause worth fixing once, not escalating each."""
        if not sig or sig in ('bytes differ', 'size differs') or 'fills two places' in sig or 'two addresses' in sig:
            return False  # ordinary per-function errors (a missing override), not a shared cause
        nowt = time.time()
        with self.lock:
            hits = [(t, a) for t, a in self.signatures.get(sig, []) if nowt - t < 1800 and a != addr] + [(nowt, addr)]
            self.signatures[sig] = hits  # one entry per function: retries of one function are not systemic
            if len(hits) == self.a.systemic:
                print('[%s] systemic failure: "%s" in %d functions in 30 min; holding them in triage' % (
                    time.strftime('%H:%M:%S'), sig, len(hits)), flush=True)
            return len(hits) >= self.a.systemic

    def top_reason(self, tier):
        if self.a.defer:
            return 'deferred: %s gave up; for a stronger model later (triage.py requeue --reason deferred --tier sonnet)' % self.tiers[tier]
        return 'gave up at the top tier (%s)' % self.tiers[tier]

    def note(self, addr, text):
        jsonlog.append(ATTEMPTS, json.dumps(dict(address=addr, name='', model='coordinator', checks=0, result='note',
                                                 score=None, notes=text, when=now())))

    def backend_of(self, tier):
        model, effort = self.step(tier)
        return self.member_backend(model + (':' + effort if effort else ''))

    def next_available_tier(self, tier):
        """The next step after `tier` whose backend has not hit its usage limit in the last --limit-hours, or None
        (then the function waits on its own tier)."""
        for t in range(tier + 1, len(self.tiers)):
            if any(self.available(m) for m in self.groups[t]):
                return t
        return None

    def rename_in_place(self, addr):
        """Names only, bytes match: try tools/rename.py --auto on the closest code; file it on a MATCH."""
        best = REPO / 'build' / 'attempts' / (addr + '.cpp')
        if not best.exists():
            return False
        work = REPO / 'scratch' / addr
        work.mkdir(parents=True, exist_ok=True)
        cand = work / 'renamed.cpp'
        cand.write_text(best.read_text(encoding='utf-8', errors='replace'), encoding='utf-8')
        try:
            r = subprocess.run([sys.executable, str(REPO / 'tools' / 'rename.py'), str(cand), '--auto'], cwd=REPO,
                               capture_output=True, text=True, timeout=600,
                               creationflags=getattr(subprocess, 'BELOW_NORMAL_PRIORITY_CLASS', 0))
        except subprocess.TimeoutExpired:
            return False
        if r.returncode != 0:
            return False
        (CLAIMS / addr).write_text('rename.py')
        a = subprocess.run([sys.executable, str(REPO / 'tools' / 'accept.py'), str(cand), '--model', 'rename.py',
                            '--checks', '1', '--notes', 'names fixed in place by tools/rename.py'],
                           cwd=REPO, capture_output=True, text=True)
        return 'MATCH' in a.stdout

    def last_giveup(self, addr):
        last = {}
        for r in read_jsonl(ATTEMPTS):
            if r.get('address', '').upper() == addr.upper() and r.get('result') == 'giveup':
                last = r
        return last

    def close_and_early(self, addr):
        """The last give-up was within 20 points (one or two instructions) after fewer than 15 checks."""
        r = self.last_giveup(addr)
        return r.get('score') is not None and r['score'] <= 20 and (r.get('checks') or 0) < 15

    def continued(self, addr):
        """Sent back once already to continue (one CONTINUE a function; after that it escalates or is parked)."""
        return any(r.get('address', '').upper() == addr.upper() and (r.get('notes') or '').startswith('CONTINUE')
                   for r in read_jsonl(ATTEMPTS))

    def deep_layer(self):
        """The layer whose give-ups get one deeper retry before the last layer (the user, 2026-11-20: Sol again on a
        higher effort with more context, and only then Astra): the second-to-last, when there are three or more."""
        return len(self.tiers) - 2 if len(self.tiers) >= 3 else None

    def deep_retried(self, addr):
        return any(r.get('address', '').upper() == addr.upper() and (r.get('notes') or '').startswith('DEEP RETRY')
                   for r in read_jsonl(ATTEMPTS))

    def deep_context(self, addr):
        """Every earlier give-up on addr in one note: who tried, how close, what they found."""
        rows = [r for r in read_jsonl(ATTEMPTS) if r.get('address', '').upper() == addr.upper()
                and r.get('result') == 'giveup']
        best = min((r['score'] for r in rows if r.get('score') is not None), default=None)
        parts = ['%s (score %s, %s checks): %s' % ((r.get('model') or '?').split(' (')[0], r.get('score'),
                                                    r.get('checks'), ' '.join((r.get('notes') or '').split())[:500])
                 for r in rows[-6:]]
        return ('DEEP RETRY (coordinator): %d earlier attempts gave up; the best reached score %s (its code is the closest '
                'earlier attempt, start from it). Read every note below before the first check: each found something, and '
                'together they rule out what not to try again. Then read the callers in the packet and the matched callees, '
                'take the time for a thorough plan, and spend up to 40 checks; keep the best version.\n- %s'
                % (len(rows), best, '\n- '.join(parts)))

    def name_retried(self, addr):
        return any(r.get('address', '').upper() == addr.upper() and (r.get('notes') or '').startswith('NAME RETRY')
                   for r in read_jsonl(ATTEMPTS))

    def marked(self, addr, marker):
        """The last give-up's notes carry marker: NAME: (bytes match, only a name is in the way) or LTCG: (a custom
        calling convention from link-time code generation). No stronger model fixes either."""
        last = None
        for r in read_jsonl(ATTEMPTS):
            if r.get('address', '').upper() == addr.upper() and r.get('result') == 'giveup':
                last = r
        return bool(last and marker in (last.get('notes') or ''))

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
        member, backend = self.choose(tier)
        if member is None:  # every member of this step is out or full: back in line, try again shortly
            with self.lock:
                self.taken.discard(int(addr, 16))
                self.front.insert(0, (addr, name, size, tier))
            self.release(addr)
            time.sleep(20)
            return None
        self.chosen[threading.get_ident()] = member
        meta = dict(self.meta.get(int(addr, 16)) or {})
        if meta.get('layer') != tier:  # escalated or moved since it was classified: the step decides
            meta.update(layer=tier, effort=None if meta.get('kind') == 'rename' else meta.get('effort'))
        self.running_meta[threading.get_ident()] = meta
        try:
            return self._run(addr, name, size, tier)
        finally:
            self.chosen.pop(threading.get_ident(), None)
            self.running_meta.pop(threading.get_ident(), None)
            self.done_with(backend)

    def _run(self, addr, name, size, tier):
        model, effort = self.step(tier)
        if model in self.vm_models:
            from cloud import vmjob
            since = now()
            meta = self.running_meta.get(threading.get_ident()) or {}
            budget = meta.get('budget') or (40 if size > 200 else 25)
            row = vmjob.run(self.vm, addr, self.vm_models[model], effort, budget,
                            max(1, int(self.a.subscription_timeout * 60)))
            row.update(address=addr, name=name, size=size, model=model, when=since, effort=effort, kind=meta.get('kind'))
            if row.get('vm_rate_limit'):
                self.hit_limit('vm', row['vm_rate_limit'])
            jsonlog.append(LOG, json.dumps(row))
            self.after(row, tier, None)
            return row
        if codex_model(model):
            return self.run_cli(addr, name, size, tier, 'codex')
        if agy_model(model, effort):
            return self.run_cli(addr, name, size, tier, 'agy')
        gapi = gemini_api_model(model)
        oapi = self.openai_models.get(model)
        if oapi:
            worker, client, key, wmodel = self.worker_module(), self.openai, None, oapi
        elif gapi:
            # Gemini on Google's API with the user's key (tools/geminiworker.py): only reached by a hop from a
            # subscription that ran out (next_available_tier), never by escalation
            import geminiworker
            worker, client, key, wmodel = importlib.reload(geminiworker), None, None, gapi
        else:
            if self.subscription:
                return self.run_cli(addr, name, size, tier, 'claude')
            key = self.pick_key()
            if self.keys and key is None:
                self.all_keys_spent()
                if self.subscription:
                    return self.run_cli(addr, name, size, tier, 'claude')
                self.release(addr)
                return None
            with self.lock:
                client = self.clients.get(key)
                if client is None:
                    import anthropic
                    client = anthropic.Anthropic(api_key=self.keys[key] if key is not None else None, max_retries=6)
                    self.clients[key] = client
            worker, wmodel = self.worker_module(), model
        since = now()
        t0 = time.time()
        try:
            budget = int((self.running_meta.get(threading.get_ident()) or {}).get('budget')
                         or CHECKS.get(model, 25) * (1.6 if size > 200 else 1))
            options = dict(provider='openai', log=self.openai_wait) if oapi else {}
            r = worker.work(client, addr, name, size, wmodel, budget=budget, effort=effort, **options)
            text, err = r['result_text'], ''
            if gapi and re.search(r'credits are depleted|RESOURCE_EXHAUSTED|quota', text, re.I) \
                    and not text.startswith('rate limited'):
                # out of prepaid credit or quota: a usage limit like a subscription's, not an error (2026-11-19: 194
                # quick errors parked functions in triage before this)
                text = 'rate limited: gemini-api usage limit: ' + text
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
        row = dict(address=addr, name=name, size=size, model=self.step(tier)[0], result=result,
                   score=rec.get('score') if rec else None, checks=r.get('checks'), cost_usd=r.get('cost_usd'),
                   turns=r.get('turns'), input_tokens=u.get('input_tokens'), output_tokens=u.get('output_tokens'),
                   cache_read=u.get('cache_read_input_tokens'), cache_write=u.get('cache_creation_input_tokens'),
                   seconds=round(secs), report=report[:3000], when=since, kind=(self.running_meta.get(threading.get_ident()) or {}).get('kind'),
                   effort=self.step(tier)[1],
                   auth='openai' if oapi else 'gemini-api' if gapi else ('api-key-%d' % (key + 1)) if key is not None else 'account')
        jsonlog.append(LOG, json.dumps(row))
        self.after(row, tier, key)
        return row

    def openai_wait(self, report):
        """A 429 can recover in the same agent turn. Tell the scaler while its slot is still occupied."""
        print('[%s] %s' % (time.strftime('%H:%M:%S'), report), flush=True)
        with self.lock:
            self.hit_limit('openai', report)
            wait = re.search(r'wait ([0-9.e+]+) s', report)
            if wait:
                self.backend_out['openai'] = max(self.backend_out.get('openai', 0),
                                                 time.time() + float(wait.group(1)))

    def all_keys_spent(self):
        """Every API key is out of credit (the user, 2026-11-20: switch to the subscription only then)."""
        if self.subscription:
            return
        if not self.a.subscription_fallback:
            print('[%s] every API key is out of credit: stopping' % time.strftime('%H:%M:%S'), flush=True)
            self.stop.set()
            return
        self.subscription = True
        self.control['parallel'] = min(self.a.parallel, self.a.subscription_parallel)
        print('[%s] every API key is out of credit: switching to the Claude subscription (claude -p on the logged-in '
              'account), %d agents' % (time.strftime('%H:%M:%S'), self.control['parallel']), flush=True)

    def run_cli(self, addr, name, size, tier, backend):
        """One agent as a command-line process on a logged-in account: `claude -p` (the Claude subscription, once
        every API key is spent) or `codex exec` (an OpenAI model on the ChatGPT login). No API key in its
        environment; same prompt, same tools, same bookkeeping as an API agent."""
        model, effort = self.step(tier)
        slug = codex_model(model)
        budget = int((self.running_meta.get(threading.get_ident()) or {}).get('budget')
                     or (CODEX_CHECKS if slug else CHECKS.get(model, 25)) * (1.6 if size > 200 else 1))
        prompt = CLI_PROMPT.format(repo=str(REPO), addr=addr, name=name, size=size, budget=budget,
                                   model_label=model_label(model) + ('' if slug or backend == 'agy' else ' (subscription)'),
                                   commands=CLI_COMMANDS[backend].format(
                                       addr=addr, label=model_label(model) + ('' if slug or backend == 'agy' else ' (subscription)')))
        env = {k: v for k, v in os.environ.items() if not k.startswith(('ANTHROPIC_API_KEY', 'OPENAI_API_KEY'))}
        if backend == 'codex':
            cmd = [shutil.which('codex') or 'codex', 'exec', '-m', slug, '-c',
                   'model_reasoning_effort=' + (effort or 'medium'),
                   *codex_no_mcp(),  # no MCP servers: the user's global ones (e.g. Skyrim tools) cost CPU per agent
                   '-s', 'workspace-write', '--skip-git-repo-check',
                   '--ephemeral', '--json', '-C', str(REPO), '-']
            stdin = prompt
        elif backend == 'agy':
            root = REPO.as_posix()
            allow = ['command(python tools/packet.py %s)' % addr,
                     'command(python tools/daocheck.py scratch/%s/candidate.cpp)' % addr,
                     'command(python tools/daocheck.py scratch/%s/candidate.cpp --full)' % addr,
                     'command(python tools/accept.py scratch/%s/candidate.cpp --model %s --result scratch/%s/result.json)'
                     % (addr, model_label(model), addr),
                     'write_file(%s/scratch/%s/candidate.cpp)' % (root, addr),
                     'write_file(%s/scratch/%s/result.json)' % (root, addr)]
            (REPO / 'scratch' / addr).mkdir(parents=True, exist_ok=True)
            cmd = [shutil.which('agy') or 'agy', '-p', prompt, '--model', agy_model(model, effort), '--output-format',
                   'json', '--settings', json.dumps({'permissions': {'allow': allow}}),
                   '--print-timeout', '%ds' % int(self.a.subscription_timeout * 60)]
            stdin = None
        else:
            cmd = [shutil.which('claude') or 'claude', '-p', prompt, '--model', model] + (
                ['--effort', effort] if effort in ('low', 'medium', 'high', 'xhigh', 'max') else []) + ['--output-format', 'json',
                   '--permission-mode', 'dontAsk', '--strict-mcp-config', '--no-session-persistence',
                   '--disallowedTools', 'PowerShell', '--allowedTools'] + CLI_ALLOWED
            stdin = None
        since, t0 = now(), time.time()
        out = err = ''
        try:
            p = subprocess.run(cmd, cwd=REPO, env=env, input=stdin, capture_output=True, text=True, encoding='utf-8',
                               errors='replace', timeout=self.a.subscription_timeout * 60,
                               stdin=None if stdin is not None else subprocess.DEVNULL,
                               creationflags=getattr(subprocess, 'BELOW_NORMAL_PRIORITY_CLASS', 0))
            out, err = p.stdout, p.stderr
        except subprocess.TimeoutExpired as e:
            out = e.stdout if isinstance(e.stdout, str) else ''
            err = 'timed out after %g min' % self.a.subscription_timeout
        text, usage, turns = self.parse_cli(backend, out)
        if backend == 'codex' and not text and '"turn.failed"' in out:
            err = (err + ' ' + out[-1500:]).strip()
        rec = None
        for x in read_jsonl(ATTEMPTS):
            if x.get('address', '').upper() == addr.upper() and x.get('when', '') >= since and x.get('result') != 'note':
                rec = x
        text = text or err or out[-500:]
        ran = usage.get('_checks_run')
        if rec is None and re.search(r'RESULT %s GIVEUP' % re.escape(addr), text or '', re.I):
            # the agent decided but did not file (2026-11-20: Luna's usual ending): file the give-up for it, so its
            # best code and notes are kept and the function escalates as any give-up does
            src = REPO / 'scratch' / addr / ('best.cpp' if (REPO / 'scratch' / addr / 'best.cpp').exists() else 'candidate.cpp')
            if src.exists():
                subprocess.run([sys.executable, str(REPO / 'tools' / 'accept.py'), str(src), '--giveup',
                                '--model', model_label(self.step(tier)[0]), '--checks', str(ran or 0),
                                '--notes', '(filed by the pipeline from the agent\'s RESULT line) ' + ' '.join(text.split())[-900:]],
                               cwd=REPO, capture_output=True, text=True, timeout=600)
                for x in read_jsonl(ATTEMPTS):
                    if x.get('address', '').upper() == addr.upper() and x.get('when', '') >= since and x.get('result') != 'note':
                        rec = x
        if rec and ran is not None and rec.get('checks') and rec['checks'] > ran + 2:
            text = ('[driver: the agent reported %s daocheck runs but ran %d] ' % (rec['checks'], ran)) + text
        # only the CLI's own error events count, never what the agent's commands printed (2026-11-20: a packet that
        # mentioned a quota was read as Codex's usage limit and set a ceiling of 19)
        own = (out + '\n' + err) if backend == 'claude' else '\n'.join(
            [l for l in out.splitlines() if re.match(r'\s*\{"type":\s*"(?:turn\.failed|error)"', l)] + err.splitlines())
        limited = rec is None and (SUB_LIMIT if backend == 'claude' else CODEX_LIMIT).search(own)
        if limited:
            # the subscription's own words, not the agent's last progress message: they say whether the quota is
            # spent and when it resets (2026-11-19: agents cut off mid-task reported progress text, and the limit
            # was taken for a concurrency one)
            said = [l for l in own.splitlines() if SUB_LIMIT.search(l) or CODEX_LIMIT.search(l)]
            text = 'rate limited: %s usage limit: %s' % (backend, (said[-1] if said else text)[:600])
        row = dict(address=addr, name=name, size=size, model=self.step(tier)[0],
                   result=rec['result'] if rec else ('no-result' if limited or not err else 'error'),
                   score=rec.get('score') if rec else None,
                   checks=ran if ran is not None else (rec.get('checks') if rec else None),
                   cost_usd=0.0, turns=turns, input_tokens=usage.get('input_tokens'),
                   output_tokens=usage.get('output_tokens'),
                   cache_read=usage.get('cache_read_input_tokens', usage.get('cached_input_tokens')),
                   cache_write=usage.get('cache_creation_input_tokens'), seconds=round(time.time() - t0),
                   report=text[:3000], when=since, kind=(self.running_meta.get(threading.get_ident()) or {}).get('kind'),
                   effort=self.step(tier)[1], auth={'claude': 'subscription'}.get(backend, backend))
        jsonlog.append(LOG, json.dumps(row))
        self.after(row, tier, None)
        return row

    @staticmethod
    def parse_cli(backend, out):
        """(final message, usage, turns) from a CLI agent's output: claude -p prints one JSON object, codex exec
        --json one event a line."""
        if backend == 'agy':
            try:
                info = json.loads(out[out.index('{'):]) if out.strip() else {}
            except ValueError:
                info = {}
            u = info.get('usage') or {}
            return info.get('response') or '', dict(input_tokens=u.get('input_tokens'),
                                                    output_tokens=u.get('output_tokens'),
                                                    cache_read_input_tokens=u.get('cache_read_tokens')), info.get('num_turns')
        if backend == 'claude':
            try:
                info = json.loads(out[out.index('{'):]) if out.strip() else {}
            except ValueError:
                info = {}
            return info.get('result') or '', info.get('usage') or {}, info.get('num_turns')
        text, usage, turns = '', {}, 0
        for line in out.splitlines():
            try:
                ev = json.loads(line)
            except ValueError:
                continue
            it = ev.get('item') or {}
            if ev.get('type') == 'item.completed' and it.get('type') == 'agent_message':
                text = it.get('text') or text
            elif ev.get('type') == 'item.completed' and it.get('type') == 'command_execution':
                turns += 1
                if 'daocheck.py' in (it.get('command') or ''):
                    usage['_checks_run'] = usage.get('_checks_run', 0) + 1
            elif ev.get('type') == 'turn.completed':
                usage = dict(ev.get('usage') or {}, _checks_run=usage.get('_checks_run', 0))
        return text, usage, turns

    def salvage(self, row):
        """A run that ended without filing (timed out, refused, crashed, stopped by a usage limit, or just stopped):
        keep what it reached so the next agent starts from it (the user, 2026-11-19). Its best code (best.cpp, kept
        by daocheck, or its last candidate) becomes build/attempts/<addr>.cpp when it beats what is there, and its
        last words become a note in build/attempts.jsonl."""
        addr = row['address'].upper().replace('0X', '0x')
        d = REPO / 'scratch' / addr
        src = d / 'best.cpp' if (d / 'best.cpp').exists() else d / 'candidate.cpp'
        if not src.exists() or 'FUNCTION:' not in src.read_text(encoding='utf-8', errors='replace'):
            return
        try:
            r = subprocess.run([sys.executable, str(REPO / 'tools' / 'daocheck.py'), str(src), '--json'], cwd=REPO,
                               capture_output=True, text=True, timeout=600,
                               creationflags=getattr(subprocess, 'BELOW_NORMAL_PRIORITY_CLASS', 0))
            res = json.loads(r.stdout[r.stdout.index('['):])
            score = sum(x['score'] for x in res)
        except (ValueError, subprocess.TimeoutExpired, KeyError):
            return  # does not compile or cannot be judged: nothing worth keeping
        keep = REPO / 'build' / 'attempts' / (addr + '.cpp')
        old = None
        if keep.exists():
            m = re.search(r'score (\d+)', keep.read_text(errors='replace').split('\n', 1)[0])
            old = int(m.group(1)) if m else None
        when = now()
        why = row['result'] + (': ' + row['report'][:120].replace('\n', ' ') if row.get('report') else '')
        if old is None or score < old:
            keep.parent.mkdir(parents=True, exist_ok=True)
            keep.write_text('// best attempt, score %d (0 = match), %s, from a run that did not finish (%s)\n'
                            % (score, row['model'], why[:200]) + src.read_text(encoding='utf-8', errors='replace'),
                            encoding='utf-8')
        note = ('Unfinished %s run (%s), its best code scored %d%s. Its last words: %s'
                % (row['model'], row['result'], score, '' if old is None or score < old else ' (an earlier attempt is better)',
                   (row.get('report') or '')[:600].replace('\n', ' ')))
        jsonlog.append(ATTEMPTS, json.dumps(dict(address=addr, name=row['name'], model='coordinator', checks=row.get('checks'),
                                                 result='note', score=score, notes=note, when=when)))

    def after(self, row, tier, key):
        """Decide what happens to the function, and keep the counts."""
        addr, name, size, result = row['address'], row['name'], row['size'], row['result']
        report = row['report'] or ''
        vm_error = row.get('auth') == 'vm' and result == 'error'
        if result not in ('match', 'giveup') and not vm_error:
            try:
                self.salvage(row)
            except Exception as e:  # salvaging is a courtesy: never let it lose the run's record
                print('[%s] salvage of %s failed: %r' % (time.strftime('%H:%M:%S'), addr, e), flush=True)
        requeue = triage = None
        if result == 'match':
            pass
        elif result == 'giveup' and self.marked(addr, 'COMPILER:'):
            triage = 'compiler-generated (no source of its own; check its name upstream)'
        elif result == 'giveup' and self.marked(addr, 'LTCG:'):
            triage = 'LTCG convention (set aside for a whole-program build)'
        elif result == 'giveup':
            verdict, sig = self.examine(addr)
            if verdict == 'match':
                pass  # the closest code matches now (a fix landed meanwhile): examine() filed it
            elif verdict == 'name' and self.rename_in_place(addr):
                pass  # a pure rename: tools/rename.py fixed the closest code and it is filed
            elif verdict == 'name' and not self.name_retried(addr):
                self.note(addr, 'NAME RETRY (coordinator): your bytes match; only names differ. The address library is '
                          'the source of truth for names: declare exactly these, as written (a template class as a '
                          'template, a free function as free, the real base class, never an invented one): ' + sig)
                # the rename tool could not do it, so it is structural (a base-class method, member vs free, a
                # static's scope): a layer-1 model, not the cheap layer (6% there on 2026-11-19)
                self.meta[int(addr, 16)] = dict(kind='fix-names', layer=min(1, len(self.tiers) - 1), effort='medium',
                                                budget=15, why='bytes match; names only, structural: ' + sig[:120])
                requeue = (addr, name, size, min(1, len(self.tiers) - 1))
            elif verdict == 'name':
                triage = 'name problem (bytes match; %s)' % sig[:300]
            elif self.close_and_early(addr) and not self.continued(addr):
                # within 20 points after few checks: the same model goes on from its best code before anything is
                # escalated or parked (agents tend to stop at a median of 5 checks however close they are)
                last = self.last_giveup(addr)
                self.note(addr, 'CONTINUE (coordinator): the last attempt stopped at score %s after %s checks; that is '
                          'one or two instructions. Start from the closest earlier attempt, spend at least 15 checks, '
                          'and work through docs/compiler_tips.md "Only one register differs" one item per check. '
                          'Its notes: %s' % (last.get('score'), last.get('checks'), (last.get('notes') or '')[:300]))
                self.meta[int(addr, 16)] = dict(kind='continue', layer=tier, effort='medium', budget=25,
                                                why='within 20 points after %s checks' % last.get('checks'))
                requeue = (addr, name, size, tier)
            elif verdict == 'tool':
                triage = 'tool problem (%s)' % sig
            elif self.systemic(sig, addr):
                triage = 'held: %s (the same failure in several functions: fix the cause, then requeue)' % sig
            elif tier == self.deep_layer() and not self.deep_retried(addr):
                self.note(addr, self.deep_context(addr))
                self.meta[int(addr, 16)] = dict(kind='deep', layer=tier, effort='xhigh', budget=40,
                                                why='the escalation layer again, higher effort, every earlier note')
                requeue = (addr, name, size, tier)
            elif tier + 1 < len(self.tiers) and self.backend_of(tier + 1) != 'gemini-api':
                # (escalation stops before the paid API tiers: those are only reached when a subscription ran out)
                requeue = (addr, name, size, tier + 1)
            else:
                triage = self.top_reason(tier)
        elif vm_error:
            # Lost SSH, a stale RESULT or a dead VM says nothing about this function.
            with self.lock:
                if report.startswith('rate limited: vm usage limit'):
                    self.hit_limit('vm', report)
                wait = re.search(r'HTTP 429, wait ([0-9.e+-]+) s', report)
                delay = max(60, float(wait.group(1))) if wait else 60
                self.backend_out['vm'] = max(self.backend_out.get('vm', 0), time.time() + delay)
            requeue = (addr, name, size, tier)
        elif CREDIT.search(report) and key is not None:
            with self.lock:
                if key not in self.exhausted:
                    self.exhausted.add(key)
                    left = len(self.keys) - len(self.exhausted)
                    print('[%s] API key %d is out of credit; %d left' % (time.strftime('%H:%M:%S'), key + 1, left), flush=True)
                    if not left:
                        self.all_keys_spent()
            requeue = (addr, name, size, tier)
        elif RATE_LIMITED.search(report):
            # a subscription's usage limit lasts hours: hand the function to the next tier that runs on another
            # backend (GPT out: Terra's functions go to Hydrogen) rather than wait (the user, 2026-11-19)
            m = re.match(r'rate limited: (codex|agy|claude|gemini-api|openai) usage limit', report)
            if m:
                self.hit_limit(m.group(1), report)
            if any(self.available(m) for m in self.groups[tier]):
                requeue = (addr, name, size, tier)  # a peer of the same layer takes it
            else:
                nxt = self.next_available_tier(tier)
                requeue = (addr, name, size, tier if nxt is None else nxt)
        else:  # error, refusal, or an agent that stopped without finishing
            n = self.errors[addr] = self.errors.get(addr, 0) + 1
            if result == 'refused' or n >= 2:
                triage = '%s (%d time%s)' % (result, n, '' if n == 1 else 's')
            else:
                requeue = (addr, name, size, tier)
        if triage:
            self.to_triage(addr, name, size, triage, report)
        if row.get('auth') != 'vm' or vm_error:  # accept already released a filed VM claim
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
            # the breaker watches for broken infrastructure (crashes, errors, agents stopping without a result); a
            # give-up is a normal outcome now that every function starts on Haiku, and examine() sorts those
            # an agent that wrote its RESULT line but did not file it, or a dropped connection, is not broken
            # infrastructure (2026-11-20: Luna's unfiled endings tripped it twice); salvage keeps their code
            finished = (re.search(r'RESULT 0x[0-9A-Fa-f]{8} (?:GIVEUP|MATCH)', report)
                        or re.search(r'stream disconnected|network error|Transport error', report))
            if not vm_error and result != 'giveup' and not finished and not RATE_LIMITED.search(report) and not CREDIT.search(report):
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
            control = Path(self.a.control) if self.a.control else CONTROL
            self.control = json.loads(control.read_text(encoding='utf-8')) if control.exists() else {}
        except ValueError:
            pass
        if self.control.get('stop'):
            self.stop.set()
        # {"available": ["codex"]}: that subscription is back (its quota reset): use it again now rather than after
        # --limit-hours (the user, 2026-11-19)
        # {"caps": {"codex": 48}}: agents per subscription, live (the user, 2026-11-19: raise until a rate limit)
        for b, n in (self.control.get('caps') or {}).items():
            try:
                if self.caps.get(b) != int(n):
                    self.caps[b] = self.cap_max[b] = int(n)
                    self.ceilings.pop(b, None)  # an explicit number from the coordinator replaces a learned one
                    print('[%s] %s: up to %d agents' % (time.strftime('%H:%M:%S'), b, int(n)), flush=True)
            except (TypeError, ValueError):
                pass
        # {"max": {"codex": 128}}: how far a subscription may grow (the scaler grows toward it while work waits)
        for b, n in (self.control.get('max') or {}).items():
            try:
                if self.cap_max.get(b) != int(n):
                    self.cap_max[b] = int(n)
                    self.ceilings.pop(b, None)
                    print('[%s] %s: may grow to %d agents' % (time.strftime('%H:%M:%S'), b, int(n)), flush=True)
            except (TypeError, ValueError):
                pass
        for b in self.control.get('available') or []:
            if self.backend_out.pop(b, None) is not None:
                print('[%s] %s is available again' % (time.strftime('%H:%M:%S'), b), flush=True)

    def should_stop(self):
        a = self.a
        return (self.stop.is_set() or (a.count and self.launched >= a.count)
                or (a.hours and time.time() - self.started > a.hours * 3600)
                or (a.budget_usd and self.cost >= a.budget_usd))

    def target(self):
        """The agents wanted: build/control.json's "parallel" when it says; otherwise --parallel, or
        --subscription-parallel on the subscription."""
        self.autoscale()
        total = sum(c for b, c in self.caps.items() if self.backend_ready(b)) if self.caps else None
        want = self.control.get('parallel')
        if want is None:
            want = total if total is not None else (
                min(self.a.parallel, self.a.subscription_parallel) if self.subscription else self.a.parallel)
        elif total is not None:
            want = min(int(want), total)
        vm_slots = self.caps.get('vm', 0) if self.vm_models and self.backend_ready('vm') else 0
        want = min(int(want), self.machine_limit() + vm_slots)
        return max(0, min(int(want), self.a.max_parallel))

    def machine_limit(self):
        """This machine's share of the limit (the user, 2026-11-19: 128 agents saturated 20 cores, every run took 6x
        as long and throughput barely rose). Sampled each --ramp-seconds: CPU over --cpu-high for two samples in a
        row lowers the limit by --ramp-step below the agents running; under --cpu-low raises it by a step."""
        if not hasattr(self, '_cpu_lock'):
            self._cpu_lock = threading.Lock()
        # one reader at a time: worker threads call this together, and a second reading milliseconds after the first
        # measured an empty interval (2026-11-20: it read 6% at 100% and let the pool grow to 88)
        if not self._cpu_lock.acquire(blocking=False):
            return getattr(self, '_machine_lim', None) or self.a.max_parallel
        try:
            return self._machine_limit()
        finally:
            self._cpu_lock.release()

    def _machine_limit(self):
        now = time.time()
        lim = getattr(self, '_machine_lim', None)
        if lim is None:
            lim = self._machine_lim = self.a.max_parallel
            self._cpu_at, self._cpu_hot = 0, 0
        if now - self._cpu_at < self.a.ramp_seconds:
            return lim
        try:
            import psutil
            times = psutil.cpu_times()
        except Exception:
            return lim
        prev = getattr(self, '_cpu_times', None)
        self._cpu_at, self._cpu_times = now, times
        if prev is None:
            return lim
        total = sum(times) - sum(prev)
        if total <= 0:
            return lim
        cpu = 100.0 * (1 - (times.idle - prev.idle) / total)  # busy share since the last reading, by this method only
        running = sum(n for b, n in self.backend_busy.items() if b != 'vm')
        # smoothed, so a brief lull (several agents finishing at once) does not read as spare capacity
        ema = getattr(self, '_cpu_ema', None)
        self._cpu_ema = ema = cpu if ema is None else 0.5 * ema + 0.5 * cpu
        if ema >= self.a.cpu_high:
            self._cpu_hot += 1
            self._cpu_cool = 0
            if self._cpu_hot >= 2 and running > self.a.ramp_step:
                new = max(self.a.ramp_step, min(lim, running) - self.a.ramp_step)
                if new < lim:
                    print('[%s] machine: CPU %d%%; agents limited to %d' % (time.strftime('%H:%M:%S'), ema, new), flush=True)
                self._machine_lim = lim = new
        else:
            self._cpu_hot = 0
            if ema >= self.a.cpu_low and running < lim:
                # between the two marks: hold at the agents running, so the subscriptions' ramps cannot push the
                # machine into saturation before it sheds (2026-11-20: 108 agents, packet.py hung)
                self._machine_lim = lim = max(self.a.ramp_step, running)
            # room to add agents only after three cool readings in a row
            self._cpu_cool = getattr(self, '_cpu_cool', 0) + 1 if ema < self.a.cpu_low else 0
            # far below the mark (under 50%), one cool reading is enough: after a spike from outside the pipeline the
            # limit was at 4 and took ~25 minutes of an idle machine to recover (2026-11-20)
            if (self._cpu_cool >= 3 or (ema < 50 and self._cpu_cool >= 1)) and lim < self.a.max_parallel:
                self._cpu_cool = 0
                self._machine_lim = lim = min(self.a.max_parallel, lim + self.a.ramp_step)
                print('[%s] machine: CPU %d%%; agents may grow to %d' % (time.strftime('%H:%M:%S'), ema, lim), flush=True)
        return lim

    def effective(self):
        """The agents allowed now: moves toward target() by at most --ramp-step every --ramp-seconds, up or down
        (the user, 2026-11-19: reach a new value gradually, not at once). Going down sheds agents as they finish:
        an agent at work is never stopped, it just takes no next function."""
        now = time.time()
        with self.lock:
            cur = getattr(self, '_effective', None)
            if cur is None:
                cur = self._effective = min(self.target(), self.a.ramp_start)
                self._ramp_at = now
            t = self.target()
            if cur != t and now - self._ramp_at >= self.a.ramp_seconds:
                step = min(self.a.ramp_step, abs(t - cur))
                self._effective = cur = cur + step if t > cur else cur - step
                self._ramp_at = now
                print('[%s] agents: %d (moving to %d)' % (time.strftime('%H:%M:%S'), cur, t), flush=True)
            return cur

    def may_start(self, wid):
        return wid < self.effective() and not self.control.get('pause') and time.time() > self.paused_until

    def worker(self, wid):
        """One pool thread; an unexpected error is logged and the thread carries on (2026-11-20: a file renamed
        under a refill killed a thread)."""
        while not self.should_stop():
            try:
                return self._worker(wid)
            except Exception:
                import traceback
                print('[%s] worker %d: %s' % (time.strftime('%H:%M:%S'), wid, traceback.format_exc(limit=3)), flush=True)
                time.sleep(15)

    def _worker(self, wid):
        idle_since = None
        while not self.should_stop():
            if not self.may_start(wid):
                time.sleep(5)
                continue
            job = self.next_job()
            if job is None or self.requeued_since_refill():
                if job is not None:
                    with self.lock:
                        self.queue.insert(0, job)
                        self.taken.discard(int(job[0], 16))
                    self.release(job[0])
                    self.refill()
                    continue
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
            try:
                row = self.run(*job)
            except Exception as e:  # a worker never dies: log, give the function back, go on
                print('[%s] worker %d: %r while running %s; released' % (time.strftime('%H:%M:%S'), wid, e, job[0]), flush=True)
                self.release(job[0])
                row = None
            if row and RATE_LIMITED.search(row.get('report') or ''):
                # a subscription limit lasts longer than a burst; with peer layers a peer takes over, so only a short pause
                time.sleep(60 if any(len(g) > 1 for g in self.groups) else 600 if self.subscription else 60)

    def summary(self):
        print('\n== %d runs in %.1f min, $%.2f reported ==' % (self.done, (time.time() - self.started) / 60, self.cost))
        for m, s in self.stats.items():
            print('  %-7s %d/%d matched, $%.2f, %.0f s per run, %s per match' % (
                m, s['match'], s['runs'], s['cost'], s['secs'] / max(1, s['runs']),
                '$%.4f' % (s['cost'] / s['match']) if s['match'] else '-'))
        n = len(list(TRIAGE.glob('0x*.json'))) if TRIAGE.exists() else 0
        print('  %d function(s) wait in build/triage/ (python tools/triage.py)' % n)


def parser():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--parallel', type=int, default=64, help='agents at most (build/control.json can lower it live)')
    ap.add_argument('--count', type=int, default=0, help='stop after this many agent runs (0: no limit)')
    ap.add_argument('--hours', type=float, default=0)
    ap.add_argument('--budget-usd', type=float, default=0, help='stop once agents report this much spent (0: no limit)')
    ap.add_argument('--forever', action='store_true', help='when the queue is empty, wait for requeues instead of exiting')
    ap.add_argument('--tiers', default='haiku,haiku:high,sonnet,sonnet:high,opus,opus:high',
                    help='steps in escalation order, model or model:effort. Models: haiku, sonnet, opus (Claude: API keys, '
                         'then the subscription) or terra, sol, luna, astra, gpt-<slug> (OpenAI through codex exec on '
                         'the ChatGPT login), terra@api, sol@api, astra@api, luna@api (OpenAI API), terra@vm (OpenAI API on the worker VM) or hydrogen, neon, argon, '
                         'flash, gemini-<id> (Gemini through agy on the Google login), '
                         'e.g. --tiers terra or haiku,terra:high (one step per give-up; the user, 2026-11-20: '
                         'a higher effort on the same model before escalating to the next)')
    ap.add_argument('--haiku-max', type=int, default=130, help='complexity up to which a function starts on haiku '
                    '(default 130: about 100 bytes, where Haiku matched 60-87%% of fresh functions; measured 2026-11-20)')
    ap.add_argument('--sonnet-max', type=int, default=10**9, help='complexity up to which it starts on sonnet')
    ap.add_argument('--requeue-skip-haiku', action='store_true', help='coordinator requeues on sonnet skip the haiku retry')
    ap.add_argument('--min', type=int, default=8, help='smallest function size')
    ap.add_argument('--max-size', type=int, default=4000, help='largest function size queued')
    ap.add_argument('--effort', default='', help='output_config.effort for every agent (default: each model\'s own)')
    ap.add_argument('--api-key-env', default='ANTHROPIC_API_KEY')
    ap.add_argument('--keys', choices=['round-robin', 'failover'], default='round-robin')
    ap.add_argument('--per-key', type=int, default=36, help='agents at once on one key (accounts cap concurrent requests)')
    ap.add_argument('--commit-every', type=int, default=50, help='commit after this many matches (0: never)')
    ap.add_argument('--push', action=argparse.BooleanOptionalAction, default=True)
    ap.add_argument('--defer', action='store_true',
                    help='a give-up at the last tier is parked as deferred (for a stronger pass later), not triaged')
    ap.add_argument('--systemic', type=int, default=4,
                    help='hold a failure signature (not plain byte differences) seen in this many functions in 30 min')
    ap.add_argument('--breaker-window', type=int, default=40)
    ap.add_argument('--breaker-rate', type=float, default=0.3, help='share of non-give-up runs that may fail')
    ap.add_argument('--breaker-pause', type=float, default=10, help='minutes without new agents after a trip')
    ap.add_argument('--dry-run', action='store_true', help='print what would run, claim nothing for long')
    ap.add_argument('--subscription-fallback', action=argparse.BooleanOptionalAction, default=True,
                    help='once every API key is out of credit, go on with claude -p on the logged-in subscription')
    ap.add_argument('--control', help='the control file to read (default build/control.json): one a pipeline when several run')
    ap.add_argument('--requeued-only', action='store_true',
                    help='work only on functions requeued for the tiers of this pipeline (a second pipeline for hard functions)')
    ap.add_argument('--limit-hours', type=float, default=5,
                    help='how long a subscription that hit its usage limit is skipped for later tiers')
    ap.add_argument('--retry-penalty', type=float, default=150,
                    help='queue cost added per earlier give-up (the cost of a function is about its size in bytes)')
    ap.add_argument('--cpu-high', type=float, default=90, help='CPU %% at which the pipeline sheds agents')
    ap.add_argument('--cpu-low', type=float, default=75, help='CPU %% under which it may add them again')
    ap.add_argument('--start-layer', type=int, default=0,
                    help='the layer of --tiers new work starts at; earlier (cheaper) layers take only requeues sent to them')
    ap.add_argument('--cap-start', type=int, default=16, help='agents a subscription starts at; it grows from there')
    ap.add_argument('--cap-max', type=int, default=64, help='the most a subscription grows to unless --backend-parallel says')
    ap.add_argument('--backend-parallel', default='',
                    help='agents at once per subscription, e.g. claude=32,codex=8,agy=8 (with peer layers in --tiers)')
    ap.add_argument('--ramp-start', type=int, default=16, help='agents at start (or the target, if lower); then ramp')
    ap.add_argument('--ramp-step', type=int, default=4, help='agents added or shed at a time on the way to a new count')
    ap.add_argument('--ramp-seconds', type=float, default=60, help='seconds between steps')
    ap.add_argument('--max-parallel', type=int, default=128,
                    help='the most agents build/control.json can scale to while running (idle workers cost nothing)')
    ap.add_argument('--subscription-parallel', type=int, default=16, help='agents at once on the subscription')
    ap.add_argument('--subscription-timeout', type=float, default=20, help='minutes per subscription agent')
    ap.add_argument('--sync-minutes', type=float, default=10, help='how often to check for upstream changes (0: never)')
    return ap


def main():
    ap = parser()
    a = ap.parse_args()
    try:
        p = Pipeline(a)
    except (ImportError, ValueError) as exc:
        ap.exit(2, str(exc) + '\n')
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
    p.read_control()  # the ramp starts from control.json's count, not the default
    # a pool as large as control.json may ask for: idle workers only sleep, so scaling up needs no restart
    threads = [threading.Thread(target=p.worker, args=(i,), daemon=True) for i in range(max(a.parallel, a.max_parallel))]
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
