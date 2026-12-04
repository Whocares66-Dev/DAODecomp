#!/usr/bin/env python3
"""The decompilation pipeline: a queue of open functions and a pool of agents that never waits on a batch.

usage: python tools/drive.py [--parallel 64] [--hours H | --budget-usd X | --count N] [--dry-run]

How it runs
- The queue: every open engine function (tools/next.py's candidates: not in src/, not claimed, not compiler-made),
  easiest first. Functions the coordinator sent back (build/requeue.jsonl) go to the front.
- The driver owns scheduling and completion. Each agent runs independently with a launch record and a result
  in build/jobs/active/<id>/. A replacement driver adopts these records before building its queue.
- The model is picked per function. Complexity (size, branches, calls, indirect jumps) gives a starting tier
  (--tiers, default two efforts each on haiku, sonnet and opus; thresholds --haiku-max, --sonnet-max), and every earlier give-up raises it:
  a function Haiku gave up on goes to Sonnet, then Opus, each agent reading its predecessors' notes in the packet.
- What the pipeline cannot settle goes to build/triage/<addr>.json with its context (why, every attempt's notes,
  the last agent's report): a give-up at the top tier, an agent that errs or stops without a result twice, a
  refusal. Those are not claimed again until the coordinator decides: `python tools/triage.py` lists them,
  `triage.py requeue <addr> --tier opus --hint "..."` sends one back with a hint, `triage.py drop` sets it aside.
- Edit build/control.json while running. Use CLI option names without -- (hyphens or underscores). Missing keys
  use launch defaults. Invalid entries retain their last good value. In-flight agents keep their dispatch settings.
  Scheduling: tiers, start-layer, haiku-max, sonnet-max, min, max-size, retry-penalty, requeued-only,
  requeue-skip-haiku, count, hours, budget-usd, forever, dry-run, pause, stop.
  Capacity: parallel, backend-parallel, max-parallel, cap-start, cap-max, caps, max, available, ramp-start,
  ramp-step, ramp-seconds, cpu-high, cpu-low, subscription-parallel, per-key, limit-hours.
  Agent policy: effort, kind-efforts, layer-efforts, kind-budgets, layer-budgets, deep-retry, deep-layer,
  deep-effort, deep-budget, deep-retries, subscription-timeout, api-key-env, keys, subscription-fallback.
  Completion: defer, systemic, agent-errors, continue-score, continue-checks, breaker-window, breaker-rate,
  breaker-pause, systemic-minutes, rate-pause, subscription-rate-pause, idle-seconds, refill-seconds,
  commit-every, push, sync-minutes. Use --help for CLI types and defaults.
  caps/max/backend-parallel are backend-to-count maps; available is an array of reset backend names.
  Kind/layer maps use kind names or zero-based layer numbers as JSON keys. stop drains. handoff exits with
  agents running. After a code change, --takeover inherits the saved CLI defaults.
- Circuit breaker: when more than --breaker-rate of the last --breaker-window runs fail, claiming pauses for
  --breaker-pause minutes (a systematic fault should be fixed, not paid for), then resumes.
- Commits and pushes every --commit-every matches (tools/gitsync.py, through the user's guard).

Auth: API keys from the environment or the gitignored .env: ANTHROPIC_API_KEY, then ANTHROPIC_API_KEY_2, _3 ...,
given to agents in turn (--keys round-robin) or used only once the one before runs out (--keys failover). A key out
of credit leaves the rotation and its function goes back on the queue. Once all keys are spent, subscription-fallback
selects Claude's subscription or the driver stops.
Keys are never printed or logged.

Logs: build/driver.jsonl (one line per agent run: address, tier, result, score, cost, tokens, seconds, report),
build/attempts.jsonl (accept.py's record of each finished attempt).
"""

import work_id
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
import drive_config as config
from drive_config import AGY_ALIASES, agy_model, codex_model
from drive_jobs import (
    DriverRole,
    Scheduler,
    atomic_json,
    attempt_since,
    read,
    run_child,
)

REPO = daodb.REPO
LOG = REPO / "build" / "driver.jsonl"
ATTEMPTS = REPO / "build" / "attempts.jsonl"
CLAIMS = REPO / "build" / "claims"
TRIAGE = REPO / "build" / "triage"
REQUEUE = REPO / "build" / "requeue.jsonl"
CONTROL = REPO / "build" / "control.json"
CAPS = (
    REPO / "build" / "out" / "caps.json"
)  # per subscription: the highest agent count it ran without a rate limit


def codex_no_mcp():
    """-c overrides that switch off every MCP server in ~/.codex/config.toml for our agents. `mcp_servers={}` does not:
    codex merges it with the file (2026-11-20: 16 agents started 16 housecarl-mcp, 1.8 cores); `enabled=false` per
    server does. The user's own Codex sessions keep them."""
    out = []
    try:
        text = (
            Path(os.environ.get("CODEX_HOME") or Path.home() / ".codex") / "config.toml"
        ).read_text(encoding="utf-8")
    except OSError:
        return out
    for name in sorted(
        set(re.findall(r'^\[mcp_servers\.("[^"]+"|[A-Za-z0-9_-]+)\]', text, re.M))
    ):
        out += ["-c", "mcp_servers.%s.enabled=false" % name]
    return out


def model_label(model):
    """What agents pass to accept.py --model: 'Claude Haiku 5.5', 'GPT-6.1 Terra (Codex)'."""
    slug = codex_model(model)
    if slug:
        parts = slug.split("-")  # gpt, 6.1, terra
        return "GPT-%s %s (Codex)" % (
            parts[1],
            " ".join(w.capitalize() for w in parts[2:]),
        )
    if agy_model(model):
        return "agy:" + (
            AGY_ALIASES.get(model) or model
        )  # one word: the agent's accept.py line must match exactly
    return "Claude %s" % model.capitalize()


SUB_LIMIT = re.compile(r"usage limit|limit reached|rate.?limit|too many requests", re.I)

# The subscription fallback runs agents as `claude -p` processes, allowed the project tools only.
CLI_ALLOWED = [
    "Read",
    "Glob",
    "Grep",
    "Edit(scratch/**)",
    "Write(scratch/**)",
    "Bash(python tools/packet.py:*)",
    "Bash(python tools/job_daocheck.py:*)",
    "Bash(python tools/accept.py:*)",
    "Bash(python ./tools/packet.py:*)",
    "Bash(python ./tools/job_daocheck.py:*)",
    "Bash(python ./tools/accept.py:*)",
    "Bash(cat:*)",
    "Bash(head:*)",
    "Bash(tail:*)",
    "Bash(grep:*)",
    "Bash(ls:*)",
    "Bash(wc:*)",
    "Bash(sed -n:*)",
]
CLI_PROMPT = (
    "You are decompiling one function of a game executable into C++ that compiles to byte-identical code, in the "
    "repository {repo}. Read AGENTS.md (the loop and rules) and dev/compiler_tips.md there first.\n\n"
    "Your function is {addr} ({name}, {size} bytes). It is already claimed for you: skip step 1 and start with "
    "`python tools/packet.py {addr}`. Work only in scratch/{addr}/. Budget: about {budget} daocheck runs; use them: "
    "give up only when they are spent or as AGENTS.md says. "
    'Finish with tools/accept.py as AGENTS.md says, with --model "{model_label}": on MATCH, or --giveup with notes. '
    "Your run ends the moment you reply without a command: never stop to report progress or a plan; keep running "
    "commands until accept.py has run, and only then write your final message.\n\n"
    "{commands}\n\n"
    "Your final message: one line `RESULT {addr} MATCH|GIVEUP <daocheck runs>`, then any tool problem (short)."
)
CLI_COMMANDS = {
    "claude": (
        "Commands: use the Bash tool, one command per call, from the repository root (no cd, no &&, no pipes, "
        "no PowerShell), exactly in these forms: `python tools/packet.py {addr}`, "
        "`python tools/job_daocheck.py scratch/{addr}/candidate.cpp` (add --full for the whole listing). Read and edit "
        "files with the Read, Edit and Write tools (writes only under scratch/{addr}/). To finish (instead of "
        "the accept.py forms in AGENTS.md, whose free-text notes the permission check refuses): write "
        'scratch/{addr}/result.json with the Write tool as {{"giveup": false or true, "checks": <daocheck runs>, '
        '"notes": "..."}}, then run exactly `python tools/accept.py scratch/{addr}/candidate.cpp --model '
        '"{label}" --result scratch/{addr}/result.json`.'
    ),
    "agy": (
        "Your permissions allow exactly these command lines and nothing else (no other commands, no cd, no "
        "pipes; read files with your file-viewing tool): `python tools/packet.py {addr}`, "
        "`python tools/job_daocheck.py scratch/{addr}/candidate.cpp` and "
        "`python tools/job_daocheck.py scratch/{addr}/candidate.cpp --full`. You may write only "
        "scratch/{addr}/class-files.txt, the requested scratch class files, scratch/{addr}/candidate.cpp and scratch/{addr}/result.json. To finish (instead of the accept.py forms "
        'in AGENTS.md): write scratch/{addr}/result.json as {{"giveup": false or true, "checks": <daocheck runs>, '
        '"notes": "..."}}, then run exactly `python tools/accept.py scratch/{addr}/candidate.cpp --model '
        "{label} --result scratch/{addr}/result.json`."
    ),
    "codex": (
        "Commands, from the repository root: `python tools/packet.py {addr}`, "
        "`python tools/job_daocheck.py scratch/{addr}/candidate.cpp` (add --full for the whole listing), "
        "`python tools/accept.py scratch/{addr}/candidate.cpp ...`. Write files only under scratch/{addr}/; "
        "change nothing else in the repository."
    ),
}


def local_commands(addr, label):
    candidate = "scratch/%s/candidate.cpp" % addr
    return [
        "python tools/packet.py " + addr,
        "python tools/job_daocheck.py " + candidate,
        "python tools/job_daocheck.py " + candidate + " --full",
        "python tools/accept.py %s --model %s --result scratch/%s/result.json"
        % (candidate, label, addr),
    ]


def cli_command(
    backend,
    model,
    effort,
    timeout,
    repo,
    workspace,
    prompt,
    commands,
    allowed,
    *,
    writable=None,
):
    slug = codex_model(model) or AGY_ALIASES.get(model) or model
    if backend == "codex":
        # the repo root, never a per-job folder: Codex sets its Windows sandbox up once per new working folder, and
        # class jobs each started one, all hanging at once (2026-11-22 01:57-03:00); the job folder is inside the repo
        cmd = [
            shutil.which("codex") or "codex",
            "exec",
            "-m",
            slug,
            "-c",
            "model_reasoning_effort=" + (effort or "medium"),
            *(["-c", "project_doc_max_bytes=0"] if writable else []),
            *codex_no_mcp(),
            # DAO_CODEX_SANDBOX: the cloud VM sets danger-full-access (Codex's Windows sandbox is not set up there;
            # the VM is disposable and holds nothing sensitive); everywhere else the default stands
            "-s",
            os.environ.get("DAO_CODEX_SANDBOX", "workspace-write"),
            "--skip-git-repo-check",
            # the sandbox is this project only: not the system temp folder, which Codex adds by default and whose
            # size made every session start crawl (agents' TEMP points inside the project instead)
            "-c",
            "sandbox_workspace_write.exclude_tmpdir_env_var=true",
            "-c",
            "sandbox_workspace_write.exclude_slash_tmp=true",
            "--ephemeral",
            "--json",
            "-C",
            str(repo),
            "-",
        ]
        stdin = prompt
    elif backend == "agy":
        root = repo.as_posix()
        allow = ["command(%s)" % command for command in commands]
        allow += [
            "write_file(%s/%s/%s)" % (root, workspace, name)
            for name in (
                writable
                or (
                    "candidate.cpp",
                    "result.json",
                    "class-files.txt",
                    "include/**",
                    "src/**",
                )
            )
        ]
        (repo / workspace).mkdir(parents=True, exist_ok=True)
        cmd = [
            shutil.which("agy") or "agy",
            "-p",
            prompt,
            "--model",
            agy_model(model, effort) or slug,
            "--output-format",
            "json",
            "--settings",
            json.dumps({"permissions": {"allow": allow}}),
            "--print-timeout",
            "%ds" % int(timeout),
        ]
        stdin = None
    else:
        cmd = (
            [shutil.which("claude") or "claude", "-p", prompt, "--model", slug]
            + (
                ["--effort", effort]
                if effort in ("low", "medium", "high", "xhigh", "max")
                else []
            )
            + [
                "--output-format",
                "json",
                "--permission-mode",
                "dontAsk",
                "--strict-mcp-config",
                "--no-session-persistence",
                "--disallowedTools",
                "PowerShell",
                "--allowedTools",
            ]
            + allowed
        )
        stdin = None
    return cmd, stdin


EFFORT = {"sonnet": "medium", "terra": "medium"}
CODEX_LIMIT = re.compile(
    r"usage limit|rate.?limit|too many requests|quota|try again (in|at)", re.I
)
CREDIT = re.compile(
    r"credit balance is too low|insufficient[_ ]?(credit|funds|balance)|billing", re.I
)
RATE_LIMITED = re.compile(r"rate[_ ]limit|\b429\b|overloaded|\b529\b", re.I)


QUOTA = re.compile(
    r"hit your usage limit|usage limit reached|quota reached|weekly limit|credits are depleted|"
    r"credit balance|resets? (in|at|on)|try again (in|at)|RESOURCE_EXHAUSTED",
    re.I,
)


def limit_until(report, default_hours):
    """When a subscription that hit a limit can be tried again: the reset its own message names ("Resets in 4h0m",
    "try again at 2:04 PM", "resets Nov 24, 4pm"), else default_hours from now."""
    t = time.time()
    m = re.search(r"resets? in (?:(\d+)\s*h)?\s*(?:(\d+)\s*m)?", report, re.I)
    if m and (m.group(1) or m.group(2)):
        return t + int(m.group(1) or 0) * 3600 + int(m.group(2) or 0) * 60 + 60
    m = re.search(
        r"(?:try again|resets?) at ([A-Z][a-z]{2}) (\d{1,2})(?:st|nd|rd|th)?,?(?: \d{4},?)? (\d{1,2}):(\d{2})\s*([AP]M)",
        report,
        re.I,
    )
    if m:  # "try again at Nov 20th, 2:38 AM"
        try:
            d = datetime.datetime.strptime(
                "%s %s %d %s:%s %s"
                % (
                    m.group(1),
                    m.group(2),
                    datetime.datetime.now().year,
                    m.group(3),
                    m.group(4),
                    m.group(5).upper(),
                ),
                "%b %d %Y %I:%M %p",
            )
            return d.timestamp() + 60
        except ValueError:
            pass
    m = re.search(
        r"(?:try again|resets?) at (\d{1,2}):(\d{2})\s*([AP]M)?", report, re.I
    )
    if m:
        h, mi = int(m.group(1)) % 12 if m.group(3) else int(m.group(1)), int(m.group(2))
        if m.group(3) and m.group(3).upper() == "PM":
            h += 12
        d = datetime.datetime.now().replace(hour=h, minute=mi, second=0, microsecond=0)
        if d.timestamp() <= t:
            d += datetime.timedelta(days=1)
        return d.timestamp() + 60
    m = re.search(
        r"resets? (?:on )?([A-Z][a-z]{2}) (\d{1,2}),? (\d{1,2})\s*([ap]m)", report
    )
    if m:
        try:
            d = datetime.datetime.strptime(
                "%s %s %d %s%s"
                % (
                    m.group(1),
                    m.group(2),
                    datetime.datetime.now().year,
                    m.group(3),
                    m.group(4),
                ),
                "%b %d %Y %I%p",
            )
            return d.timestamp() + 60
        except ValueError:
            pass
    return t + default_hours * 3600


def cli_limit(backend, out, err):
    own = (
        (out + "\n" + err)
        if backend == "claude"
        else "\n".join(
            [
                line
                for line in out.splitlines()
                if re.match(r'\s*\{"type":\s*"(?:turn\.failed|error)"', line)
            ]
            + err.splitlines()
        )
    )
    limited = (SUB_LIMIT if backend == "claude" else CODEX_LIMIT).search(own)
    if limited:
        # the subscription's own words, not the agent's last progress message: they say whether the quota is
        # spent and when it resets (2026-11-19: agents cut off mid-task reported progress text, and the limit
        # was taken for a concurrency one)
        said = [
            line
            for line in own.splitlines()
            if SUB_LIMIT.search(line) or CODEX_LIMIT.search(line)
        ]
        return "rate limited: %s usage limit: %s" % (
            backend,
            (said[-1] if said else err)[:600],
        )


def now():
    return datetime.datetime.now().isoformat(timespec="seconds")


def dotenv(path):
    """KEY=VALUE lines of a .env file (gitignored; holds the API keys)."""
    out = {}
    if path.exists():
        for raw_line in path.read_text(encoding="utf-8").splitlines():
            line = raw_line.strip()
            if line and not line.startswith("#") and "=" in line:
                k, v = line.split("=", 1)
                out[k.strip()] = v.strip().strip('"').strip("'")
    return out


def tier_of_label(label):
    """'Claude Haiku 5.5' -> 'haiku', 'GPT-6.1 Terra (Codex)' -> 'gpt-6.1-terra'; None for the coordinator or an
    unknown label."""
    low = (label or "").lower()
    if low.startswith("route:"):
        return low[6:]
    if low.startswith("vm:"):
        return low[3:] + "@vm"
    if low.startswith("openai:"):
        return low[len("openai:") :] + "@api"
    m = re.match(r"gpt-([\d.]+) (\w+)", low)
    if m:
        return "gpt-%s-%s" % (m.group(1), m.group(2))
    if low.startswith("gemini-api:"):
        return low[len("gemini-api:") :]
    if low.startswith("agy:"):
        return low[4:]
    return next((t for t in ("haiku", "sonnet", "opus") if t in low), None)


def read_jsonl(path):
    if not path.exists():
        return []
    out = []
    for line in path.read_text(encoding="utf-8").splitlines():
        try:
            out.append(json.loads(line))
        except ValueError:
            pass
    return out


def local_when(row):
    """A row's time as local ISO text, comparable across machines. VM rows (vm_event/host) carry naive UTC times; other
    naive times are local; aware times are converted (2026-11-22 19:55: requeues of VM-run jobs were compared as text
    against UTC attempt times, judged older, ignored, and the jobs re-triaged)."""
    import datetime as _dt

    w = row.get("when", "") if isinstance(row, dict) else ""
    if not w:
        return ""
    try:
        t = _dt.datetime.fromisoformat(w.replace("Z", "+00:00"))
    except ValueError:
        return w
    if t.tzinfo is None and (row.get("vm_event") or row.get("host")):
        t = t.replace(tzinfo=_dt.timezone.utc)
    if t.tzinfo is not None:
        t = t.astimezone().replace(tzinfo=None)
    return t.isoformat()


class Pipeline:
    def __init__(self, a):
        self.a = a
        self.settings = config.Settings(a)
        # drive_jobs still serializes this field in its job manifest.
        a.hosts = {}
        self.exhausted, self.clients, self.busy = set(), {}, {}
        self.configure_keys()
        self.configure_tiers()
        self.host_health = {}
        self.cpu_states = {}
        self.account_out = {}
        self.backend_busy, self.machine_busy, self.provider_busy = {}, {}, {}
        # every subscription scales the same way: from --cap-start, by --ramp-step a --ramp-seconds while it has work
        # waiting and no rate limit, up to its maximum (--backend-parallel, else --cap-max) and its learned ceiling
        self.cap_max = self.canonical_caps(self.settings.current["backend_parallel"])
        self.ceilings = {}
        try:
            self.ceilings = {
                config.backend(k): v["cap"]
                for k, v in json.loads(CAPS.read_text()).items()
                if v.get("reason") == "highest without a rate limit"
            }
        except (OSError, ValueError, KeyError, TypeError):
            pass
        self.caps = {}
        for g in self.groups:
            for m in g:
                b = self.member_backend(m)
                self.caps.setdefault(b, min(a.cap_start, self.limit_of(b)))
        self.wanted = {}  # backend -> a pick wanted it while it was full
        self.backed_off = {}  # backend -> when its cap was last set back
        self.cap_at = time.time()
        self.meta = {}  # addr -> its work metadata (classify())
        self.lock = (
            threading.RLock()
        )  # re-entrant: choose(), target() and the scaler nest
        self.started = time.time()
        self.cost = 0.0
        self.done = 0
        self.launched = 0
        self.stats = {}
        self.stop = threading.Event()
        self.paused_until = 0
        self.recent = []
        self.since_commit = 0
        self.resting = []  # pre-upgrade global rests, retained through handoff
        self.slot_rests = {}
        self.commit_lock = threading.Lock()
        self.commit_held = False
        self.queue = []  # [(addr, name, size, tier)] in order of priority
        self.front = []  # escalations and retries: before the queue
        self.taken = set()  # addresses handed out by this pipeline (claims guard against other processes)
        self.errors = {}  # addr -> agent errors / runs with no result, this session
        self.last_refill = 0
        self.last_requeue_check = 0
        self.requeue_mtime = REQUEUE.stat().st_mtime if REQUEUE.exists() else 0
        self.control = {}
        self.filing = None
        self.apiworker_mtime = 0
        self.apiworker = None
        self.rr = 0
        self.busy = {}
        self.backend_out = {}
        self.signatures = {}

    def configure_keys(self):
        env = dotenv(REPO / ".env")
        names = [self.a.api_key_env] + [
            "%s_%d" % (self.a.api_key_env, i) for i in range(2, 10)
        ]
        self.keys = {
            k: os.environ.get(k) or env.get(k)
            for k in names
            if os.environ.get(k) or env.get(k)
        }
        self.subscription = self.a.subscription_fallback and not (
            self.keys.keys() - self.exhausted
        )
        self.clients.clear()

    def configure_tiers(self):
        self.tiers = self.a.tiers.split(",")
        self.groups = [t.split("|") for t in self.tiers]
        self.routes = {
            m: config.resolve(m, self.subscription)
            for group in self.groups
            for m in group
        }
        self.models = [self.routes[g[0]].model for g in self.groups]
        self.model_group = {}
        for i, group in enumerate(self.groups):
            for m in group:
                r = self.routes[m]
                for k in (r.name, r.slug + ":" + r.backend, r.model + ":" + r.backend):
                    self.model_group.setdefault(k, i)
                self.model_group.setdefault(
                    r.slug + ("@api" if r.provider == "openai" else ""), i
                )
                if r.provider == "openai":
                    self.model_group.setdefault(r.model + "@api", i)
                elif (
                    r.runner == "codex"
                    and codex_model(r.model)
                    or r.runner == "agy"
                    and agy_model(r.model)
                    or r.runner == "claude"
                    and (
                        r.model in ("haiku", "sonnet", "opus")
                        or r.model.startswith("claude-")
                    )
                ):
                    self.model_group.setdefault(r.model, i)
        self.active_backends = {r.backend for r in self.routes.values()}

    def canonical_caps(self, values):
        result = {config.backend(k): v for k, v in values.items() if "@" not in k}
        # Old controls could limit the two local API providers independently.
        legacy = {
            self.legacy_provider(r)
            for r in self.routes.values()
            if r.backend == "api@local"
        }
        if legacy:
            result.pop("api@local", None)
            if legacy & values.keys():
                result["api@local"] = sum(values.get(k, self.a.cap_max) for k in legacy)
        result.update({k: v for k, v in values.items() if "@" in k})
        return result

    @staticmethod
    def legacy_provider(route):
        return "openai" if route.provider == "openai" else "claude"

    def provider_room(self, route, room):
        if route.backend != "api@local":
            return True
        for field in ("caps", "max", "backend_parallel"):
            mapping = self.settings.current[field]
            if route.backend in mapping:
                return True
            name = self.legacy_provider(route)
            if name in mapping:
                busy = (
                    self.provider_busy.get((route.backend, route.provider), 0)
                    if room
                    else 0
                )
                return busy < mapping[name]
        return True

    def dispatch_meta(self, meta, member, tier, size):
        meta = dict(meta)
        kind = meta.get("kind", "decompile")
        route = self.routes[member]
        model, effort = route.model, route.effort
        explicit = meta.get("explicit", {})
        a = self.a
        meta.update(
            layer=tier,
            effort=(
                explicit.get("effort")
                or a.kind_efforts.get(kind)
                or a.layer_efforts.get(str(tier))
                or effort
                or a.effort
                or (a.deep_effort if kind == "deep" else meta.get("effort"))
                or EFFORT.get(model)
            ),
            budget=(
                explicit.get("budget")
                or a.kind_budgets.get(kind)
                or a.layer_budgets.get(str(tier))
                or (a.deep_budget if kind == "deep" else meta.get("budget"))
                or (40 if size > 200 else 25)
            ),
        )
        return meta

    # ---------- choosing the model ----------
    def member_backend(self, member):
        return self.routes[member].backend

    def available(self, member, *, room=True):
        route = self.routes[member]
        if self.a.budget_usd and route.runner == "api":
            from apiworker import MODELS, PRICES

            if MODELS.get(route.slug, route.slug) not in PRICES:
                self.settings.warn(
                    member, "no price for API model under a dollar budget"
                )
                return False
        if (
            not self.provider_room(route, room)
            or self.account_out.get(route.account, 0) > time.time()
        ):
            return False
        if route.provider == "anthropic" and (self.keys or ":" in route.name):
            if not any(
                not room or self.busy.get(k, 0) < self.a.per_key
                for k in self.live_keys()
            ):
                return False
        return self.backend_ready(route.backend)

    def backend_ready(self, b):
        """Not out, or past the reset time its limit message named."""
        until = self.backend_out.get(b)
        if until is None:
            return True
        if time.time() >= until:
            with self.lock:
                if self.backend_out.get(b) == until:
                    del self.backend_out[b]
                    print(
                        "[%s] %s: its limit has reset; using it again"
                        % (time.strftime("%H:%M:%S"), b),
                        flush=True,
                    )
            return True
        return False

    def limit_of(self, b):
        """The most agents a subscription may grow to: its learned ceiling, its --backend-parallel maximum, --cap-max."""
        return min(self.ceilings.get(b, 10**6), self.cap_max.get(b, self.a.cap_max))

    def cap_for(self, backend):
        cap = min(self.caps.get(backend, self.a.cap_start), self.limit_of(backend))
        if backend.startswith("claude@"):
            cap = min(cap, self.a.subscription_parallel)
        rests = self.slot_rests.get(backend)
        if rests:
            now = time.time()
            self.slot_rests[backend] = [end for end in rests if end > now]
            cap = max(0, cap - len(self.slot_rests[backend]))
        return cap

    def autoscale(self):
        """Each --ramp-seconds: a subscription that had work waiting while full grows by --ramp-step, up to its limit."""
        now = time.time()
        if now - self.cap_at < self.a.ramp_seconds:
            return
        with self.lock:
            self.cap_at = now
            for b, cap in list(self.caps.items()):
                lim = self.limit_of(b)
                if (
                    self.wanted.pop(b, False)
                    and cap < lim
                    and any(
                        self.available(m)
                        for m, r in self.routes.items()
                        if r.backend == b
                    )
                ):
                    self.caps[b] = min(lim, cap + self.a.ramp_step)
                    print(
                        "[%s] %s: up to %d agents"
                        % (time.strftime("%H:%M:%S"), b, self.caps[b]),
                        flush=True,
                    )

    def hit_limit(self, b, report, account=None, reset_at=None):
        """A limit message from subscription b, handled the same for every subscription: quota spent sets it aside
        until its reset; too many at once sets its cap back one step, as its learned ceiling."""
        with self.lock:
            if QUOTA.search(report):
                until = (
                    reset_at
                    if reset_at and reset_at > time.time()
                    else limit_until(report, self.a.limit_hours)
                )
                account = account or b.split("@")[0]
                prev = self.account_out.get(account)
                self.account_out[account] = max(prev or 0, until)
                if (
                    prev is None or abs(prev - until) > 300
                ):  # once a set-aside, not once an agent already running
                    print(
                        "[%s] %s: quota spent; set aside until %s"
                        % (
                            time.strftime("%H:%M:%S"),
                            b,
                            time.strftime("%a %H:%M", time.localtime(until)),
                        ),
                        flush=True,
                    )
                return
            # one back-off an incident: the agents already running all report the same limit at once
            if time.time() - self.backed_off.get(b, 0) < max(self.a.ramp_seconds, 120):
                return
            self.backed_off[b] = time.time()
            # the ceiling comes from how many were actually running when the limit hit, not from the cap (a cap set
            # high by hand may be far above what was in use)
            cap = min(
                self.caps.get(b, self.a.cap_start), max(1, self.backend_busy.get(b, 0))
            )
            ceiling = max(1, cap - self.a.ramp_step)
            if self.ceilings.get(b) == ceiling and cap == ceiling:
                return
            self.ceilings[b] = ceiling
            if b in self.active_backends:
                self.caps[b] = ceiling
            print(
                "[%s] %s: rate limited at %d agents; ceiling %d"
                % (time.strftime("%H:%M:%S"), b, cap, ceiling),
                flush=True,
            )
            try:
                rec = json.loads(CAPS.read_text()) if CAPS.exists() else {}
                rec[b] = dict(
                    cap=ceiling, reason="highest without a rate limit", when=now()
                )
                CAPS.parent.mkdir(parents=True, exist_ok=True)
                atomic_json(CAPS, rec)
            except (OSError, ValueError):
                pass

    def choose(self, tier, job=None):
        """The member of a step to run now: its subscription not out, room under its --backend-parallel cap, the
        least loaded first (the user, 2026-11-19: Sonnet, Terra and Hydrogen are peers; so are Opus, Sol, Neon)."""
        best, free = None, []
        with self.lock:
            for m in self.groups[tier]:
                route = self.routes[m]
                b = route.backend
                if not self.available(m):
                    continue
                if self.host_busy(route.host) >= self.host_limit(route.host):
                    self.wanted[b] = True
                    continue
                cap = self.cap_for(b)
                busy = self.backend_busy.get(b, 0)
                if cap is not None and busy >= cap:
                    self.wanted[b] = True  # work waited on it: room to grow
                    continue
                free.append((max(1, (cap or 64) - busy), m, b))
            if free:
                # random among the available peers, weighted by free slots (the user, 2026-11-19: like a pool
                # whose default agent is any of Sonnet, Terra, Hydrogen that has room)
                pick = random.uniform(0, sum(w for w, _, _ in free))
                best = free[-1]
                for item in free:
                    pick -= item[0]
                    if pick <= 0:
                        best = item
                        break
                route = self.routes[best[1]]
                self.reserve(best[2], self.endpoint(route.host), route.provider)
        return (best[1], best[2]) if best else (None, None)

    def endpoint(self, host):
        return host

    def reserve(self, backend, endpoint, provider):
        for slots, key in (
            (self.backend_busy, backend),
            (self.machine_busy, endpoint),
            (self.provider_busy, (backend, provider)),
        ):
            slots[key] = slots.get(key, 0) + 1

    def done_with(self, backend, endpoint, provider):
        with self.lock:
            for slots, key in (
                (self.backend_busy, backend),
                (self.machine_busy, endpoint),
                (self.provider_busy, (backend, provider)),
            ):
                slots[key] = max(0, slots.get(key, 0) - 1)

    def base_tier(self, addr, size):
        f = daodb.facts(addr) or {}
        cx = (
            size
            + 8 * len(f.get("branches") or [])
            + 4 * len(f.get("callees") or [])
            + (200 if f.get("indirect") else 0)
        )
        if cx <= self.a.haiku_max:
            t = "haiku"
        elif cx <= self.a.sonnet_max:
            t = "sonnet"
        else:
            t = "opus"
        if any(len(g) > 1 for g in self.groups):
            # peer layers: simple functions start on the cheapest layer (the user, 2026-11-20), the rest at
            # --start-layer
            return (
                0
                if cx <= self.a.haiku_max
                else min(self.a.start_layer, len(self.tiers) - 1)
            )
        start = min(self.a.start_layer, len(self.tiers) - 1)
        return max(start, self.models.index(t)) if t in self.models else start

    def failed_tiers(self):
        """addr -> the step of --tiers its last give-up was on: one step per give-up recorded (any session), so a
        tier list may repeat a model (haiku,haiku,sonnet,opus: a second, cheap attempt that reads the first's notes)."""
        out = {}
        for r in read_jsonl(ATTEMPTS):
            if r.get("result") == "giveup" and tier_of_label(r.get("model")):
                a = work_id.key(r["address"])
                if len(self.groups) and any(len(g) > 1 for g in self.groups):
                    g = self.model_group.get(tier_of_label(r.get("model")))
                    if g is not None:
                        out[a] = max(
                            out.get(a, -1), g
                        )  # peers: a give-up moves it past its layer, no further
                else:
                    out[a] = out.get(a, -1) + 1
        return out

    # ---------- the queue ----------
    def refill(self):
        mode = self.a.work
        only = (
            dict.fromkeys(
                work_id.key(line.strip())
                for line in Path(self.a.only).read_text().splitlines()
                if line.strip()
            )
            if self.a.only
            else None
        )
        counts = (0, 0)
        if "function" in work_id.WORK[mode] and (
            only is None or any(isinstance(k, int) for k in only)
        ):
            counts = self.refill_functions()
        else:
            self.queue = []
        repairs = []
        if (
            not self.a.batch_worker
            and (REPO / "build/batch-verification/repairs").is_dir()
        ):
            from batch_verify import open_repairs, repair_request

            repairs = open_repairs(REPO)
        if mode != "functions" or repairs:
            function_jobs = self.queue
            self.queue = []
            import source_jobs

            history = REPO / (
                "build/attempts.jsonl"
                if self.a.batch_worker
                else "build/consolidate/work.jsonl"
            )
            last = {r["address"]: r for r in source_jobs.records(history)}
            forced = {r["address"]: r for r in read_jsonl(REQUEUE)}
            held = self.taken | {j[0] for j in self.front}
            inventory = (
                source_jobs.inventory(REPO, mode, only, self.a.batch_worker)
                if mode != "functions"
                else []
            )
            for job in dict.fromkeys([*repairs, *inventory]):
                key = work_id.filename(job)
                if (
                    job in held
                    or only is not None
                    and job not in only
                    or (CLAIMS / key).exists()
                    or job not in repairs
                    and self.held(job)
                ):
                    continue
                prev = last.get(job, {})
                req = forced.get(job, {})
                if job in repairs:
                    repair = repair_request(REPO, job)
                    if not repair:
                        continue
                    req = dict(kind="retry", layer=1, hint=repair["hint"])
                elif local_when(req) <= local_when(prev):
                    req = {}
                if (self.a.requeued_only and not req) or (
                    self.a.batch_worker and prev.get("result") == "match"
                ):
                    continue
                layer = min(self.a.start_layer, len(self.groups) - 1)
                if prev.get("result") == "giveup":
                    layer = max(layer, prev.get("layer", 0) + 1)
                if req:
                    layer = max(
                        0,
                        min(
                            len(self.groups) - 1,
                            req.get("layer", self.model_group.get(req.get("tier"), 0)),
                        ),
                    )
                if layer >= len(self.groups):
                    self.to_triage(
                        job,
                        job.split(":", 1)[1],
                        0,
                        self.top_reason(len(self.groups) - 1),
                        prev.get("notes", ""),
                    )
                    continue
                self.meta[job] = dict(
                    kind=req.get("kind") or work_id.kind(job),
                    layer=layer,
                    effort="medium",
                    budget=25,
                    explicit={k: req[k] for k in ("effort", "budget") if req.get(k)},
                )
                self.meta[job]["why"] = req.get("hint") or prev.get("notes", "")
                self.queue.append((job, job.split(":", 1)[1], 0, layer))
            if function_jobs:
                from itertools import zip_longest

                self.queue = [
                    job
                    for pair in zip_longest(self.queue, function_jobs)
                    for job in pair
                    if job
                ]
        self.last_refill = time.time()
        return counts

    def refill_functions(self):
        """Rebuild the queue, easiest first: by the function's own cost plus --retry-penalty for every earlier give-up,
        so a fresh easy function goes before the third try at a hard one (the user, 2026-11-19). A requeue keeps its
        tier and hint; it no longer jumps the line by itself."""
        import next as picker

        importlib.reload(picker)
        self._refill_no = getattr(self, "_refill_no", 0) + 1
        triaged = (
            {int(p.stem, 16) for p in TRIAGE.glob("0x*.json")}
            if TRIAGE.exists()
            else set()
        )
        failed = self.failed_tiers()
        req = read_jsonl(REQUEUE)
        forced = {}
        for r in req:  # the coordinator's latest decision per function wins
            forced[work_id.key(r["address"])] = r
        only = None
        if self.a.only:
            only = {
                int(line.strip(), 16)
                for line in Path(self.a.only).read_text().splitlines()
                if line.strip().startswith("0x")
            }
        rows = (
            sorted(picker.candidates(self.a.min, self.a.max_size, only=only))
            if only is not None
            else sorted(picker.candidates(self.a.min, self.a.max_size))
        )
        first, rest = [], []
        queued_front = {work_id.key(job[0]) for job in self.front}
        for cost, addr, size, _sub, name in rows:
            if addr in triaged or addr in self.taken or addr in queued_front:
                continue
            if addr in forced and local_when(forced[addr]) > self.requeue_cutoff(addr):
                want = config.split_effort(forced[addr].get("tier") or "")[0]
                if (
                    not self.a.batch_worker
                    and want
                    and want not in self.model_group
                    and (
                        codex_model(want)
                        or agy_model(want)
                        or "@" in want
                        or ":" in want
                    )
                    and "layer" not in forced[addr]
                ):
                    continue  # meant for a GPT or Gemini tier this pipeline does not run: another pipeline takes it
                meta = self.classify(addr, size, failed.get(addr, -1), forced[addr])
                self.meta[addr] = meta
                first.append(
                    (
                        cost + self.a.retry_penalty * (failed.get(addr, -1) + 1),
                        ("0x%08X" % addr, name, size, meta["layer"]),
                    )
                )
                continue
            if self.a.requeued_only:
                continue  # this pipeline works only on what the coordinator sends it
            meta = self.classify(addr, size, failed.get(addr, -1))
            t = meta["layer"]
            if t >= len(self.tiers):
                self.to_triage(
                    "0x%08X" % addr,
                    name,
                    size,
                    self.top_reason(len(self.tiers) - 1),
                    "",
                )
                continue
            self.meta[addr] = meta
            rest.append(
                (
                    cost + self.a.retry_penalty * (failed.get(addr, -1) + 1),
                    ("0x%08X" % addr, name, size, t),
                )
            )
        with self.lock:
            self.queue = [job for _, job in sorted(first + rest, key=lambda kv: kv[0])]
            self.last_refill = time.time()
        return len(first), len(rest)

    def classify(self, addr, size, failed_layer, req=None):
        """The work item's metadata. A requeue's own fields win (kind, effort, budget, layer or tier, why); otherwise
        from the function: its complexity and its history."""
        f = daodb.facts(addr) or {}
        cx = (
            size
            + 8 * len(f.get("branches") or [])
            + 4 * len(f.get("callees") or [])
            + (200 if f.get("indirect") else 0)
        )
        hard = cx > self.a.sonnet_max
        kind = "retry" if failed_layer >= 0 else "decompile"
        meta = dict(
            kind=kind,
            layer=max(self.base_tier(addr, size), failed_layer + 1),
            effort="high" if hard or failed_layer >= 0 else "medium",
            budget=40 if size > 200 else 25,
            why="%s, complexity %d%s"
            % (
                kind,
                cx,
                "" if failed_layer < 0 else ", gave up at layer %d" % failed_layer,
            ),
        )
        if req:
            k = req.get("kind")
            if k == "rename":  # bytes already match: names only
                meta.update(kind="rename", layer=0, effort="low", budget=5)
            elif k == "continue":  # a near miss: more of the same, not a stronger model
                meta.update(kind="continue", effort="medium", budget=25)
            elif k:
                meta["kind"] = k
            want = config.split_effort(req.get("tier") or "")[0]
            if "layer" in req:
                meta["layer"] = int(req["layer"])
            elif want in self.model_group:
                meta["layer"] = self.model_group[want]
            if (
                self.a.requeue_skip_haiku
                and want == "sonnet"
                and "layer" not in req
                and "sonnet" in self.model_group
            ):
                meta["layer"] = self.model_group["sonnet"]
            elif (
                want == "sonnet"
                and "haiku" in self.model_group
                and "layer" not in req
                and failed_layer < 0
                and not self.a.requeue_skip_haiku
            ):
                meta["layer"] = self.model_group["haiku"]
            meta["layer"] = max(0, min(meta["layer"], len(self.tiers) - 1))
            meta["explicit"] = {k: req[k] for k in ("effort", "budget") if req.get(k)}
            for key in ("effort", "budget"):
                if req.get(key):
                    meta[key] = req[key]
            if req.get("why") or req.get("hint"):
                meta["why"] = (req.get("why") or req.get("hint"))[:160]
        if (
            failed_layer >= 0
            and failed_layer == self.deep_layer()
            and not req
            and not self.deep_retried("0x%08X" % addr)
        ):
            meta.update(
                kind="deep",
                layer=failed_layer,
                effort=self.a.deep_effort,
                budget=self.a.deep_budget,
                why="the escalation layer again, higher effort, every earlier note",
            )
        return meta

    def requeued_since_refill(self):
        """The coordinator sent functions back (build/requeue.jsonl changed): refill so they go first. Checked at
        most every 30 s."""
        if time.time() - self.last_requeue_check < self.a.refill_seconds:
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
        if getattr(self, "_cutoffs_at", 0) != self._refill_no:
            last = {}
            for r in read_jsonl(ATTEMPTS):
                if r.get("result") == "giveup":
                    a = work_id.key(r["address"])
                    last[a] = max(last.get(a, ""), local_when(r))
            self._cutoffs, self._cutoffs_at = last, self._refill_no
        return self._cutoffs.get(addr, "")

    @staticmethod
    def held(addr):
        """A triage record (held, or settled at the top tier) or a drop: the job must not start by any path."""
        key = work_id.filename(addr) + ".json"
        return (TRIAGE / key).exists() or (TRIAGE / "dropped" / key).exists()

    def startable(self, addr):
        """The one check every launch path makes before starting a job."""
        if work_id.kind(addr) == "function" and any(
            (REPO / "src").glob("*/%s_*.cpp" % addr)
        ):
            return False  # matched since the queue was built (by another agent, a recheck or a script)
        return not self.held(addr)

    def next_job(self):
        with self.lock:
            while self.front or self.queue:
                job = self.front.pop(0) if self.front else self.queue.pop(0)
                addr = job[0]
                if not self.startable(addr):
                    continue
                try:
                    CLAIMS.mkdir(parents=True, exist_ok=True)
                    with open(CLAIMS / work_id.filename(addr), "x") as f:
                        f.write("pipeline")
                except FileExistsError:
                    continue  # another process has it
                self.taken.add(work_id.key(addr))
                return job
        return None

    def release(self, addr):
        (CLAIMS / work_id.filename(addr)).unlink(missing_ok=True)

    def examine(self, addr):
        """Why did the agent give up? Re-check its closest code and sort the answer before paying for a stronger
        model (the user, 2026-11-20: check why a tier failed before moving to the next).
        Returns (verdict, signature): 'match' (filed now), 'name' (bytes identical, only names), 'tool' (it does not
        compile, or the checker cannot judge it), 'hard' (real byte differences: escalate)."""
        best = REPO / "build" / "attempts" / (addr + ".cpp")
        cand = REPO / "scratch" / addr / "candidate.cpp"
        if (
            best.is_file()
            and b" [class-proposal " in best.read_bytes().split(b"\n", 1)[0]
        ):
            # per function, not one shared string: the systemic-failure guard held every function with a rejected
            # class proposal as if a tool were broken (2026-11-22 12:09); each escalates normally with its own reason
            return (
                "hard",
                "class proposal not accepted for %s (see its attempt notes)" % addr,
            )
        f = best if best.exists() else cand
        if not f.exists():
            return "tool", "no candidate was written"
        p = subprocess.run(
            [sys.executable, str(REPO / "tools" / "daocheck.py"), str(f), "--json"],
            cwd=REPO,
            capture_output=True,
            text=True,
            encoding="utf-8",
            errors="replace",
            creationflags=getattr(subprocess, "BELOW_NORMAL_PRIORITY_CLASS", 0),
            check=False,
        )
        out = p.stdout
        if out.startswith("COMPILE ERROR"):
            code = re.search(r"error (C\d+)", out)
            return "tool", "does not compile (%s)" % (
                code.group(1) if code else "compiler error"
            )
        try:
            res = json.loads(out[out.index("[") :])[0]
        except (ValueError, IndexError):
            first = (out.strip().splitlines() or ["the checker printed nothing"])[0]
            return "tool", "checker could not judge it: %s" % first[:80]
        if res.get("match"):
            a = subprocess.run(
                [
                    sys.executable,
                    str(REPO / "tools" / "accept.py"),
                    str(f),
                    "--model",
                    "recheck",
                    "--checks",
                    "0",
                    "--notes",
                    "matched when re-checked at give-up",
                ],
                cwd=REPO,
                capture_output=True,
                text=True,
                check=False,
            )
            if a.returncode == 0:
                return "match", ""
            if "defines its own" in a.stdout:
                return "standin", a.stdout.strip().splitlines()[-1][:300]
            return "tool", "matches but accept.py refused it"
        errs = res.get("errors") or []
        if (
            res.get("byte_diffs") == 0
            and errs
            and all("names differ" in e or "is at the address of" in e for e in errs)
        ):
            pairs = []
            for e in errs:
                m = re.search(r"your (.+?) is at the address of ['\"]([^'\"]+)['\"]", e)
                if m and (m.group(1), m.group(2)) not in pairs:
                    pairs.append((m.group(1), m.group(2)))
            return "name", "; ".join("rename %s to %s" % p for p in pairs[:8]) or errs[
                0
            ][:200]
        if res.get("byte_diffs") == 0 and any(e.startswith("size:") for e in errs):
            return "hard", "size differs"
        e0 = errs[0] if errs else ""
        generic = re.sub(
            r"[?@$]\S+",
            "SYM",
            re.sub(r"0x[0-9a-f]+", "ADDR", re.sub(r"^.*?: ", "", e0)),
        )
        kind = (
            ("reference: " + generic[:70])
            if e0 and not res.get("byte_diffs")
            else "bytes differ"
        )
        return "hard", kind

    def systemic(self, sig, addr=None):
        """The same failure signature (not plain 'bytes differ') in --systemic functions within the last 30 minutes:
        a shared cause worth fixing once, not escalating each."""
        if (
            not sig
            or sig in ("bytes differ", "size differs")
            or "fills two places" in sig
            or "two addresses" in sig
        ):
            return False  # ordinary per-function errors (a missing override), not a shared cause
        nowt = time.time()
        with self.lock:
            hits = [
                (t, a)
                for t, a in self.signatures.get(sig, [])
                if nowt - t < self.a.systemic_minutes * 60 and a != addr
            ] + [(nowt, addr)]
            self.signatures[sig] = (
                hits  # one entry per function: retries of one function are not systemic
            )
            if len(hits) == self.a.systemic:
                print(
                    '[%s] systemic failure: "%s" in %d functions in %g min; holding them in triage'
                    % (
                        time.strftime("%H:%M:%S"),
                        sig,
                        len(hits),
                        self.a.systemic_minutes,
                    ),
                    flush=True,
                )
            return len(hits) >= self.a.systemic

    def top_reason(self, tier):
        if self.a.defer:
            return (
                "deferred: %s gave up; for a stronger model later (triage.py requeue --reason deferred --tier sonnet)"
                % self.tiers[tier]
            )
        return "gave up at the top tier (%s)" % self.tiers[tier]

    def note(self, addr, text):
        job_id = self.filing.name if self.filing else None
        if job_id and any(r.get("job_id") == job_id for r in read_jsonl(ATTEMPTS)):
            return
        jsonlog.append(
            ATTEMPTS,
            json.dumps(
                dict(
                    address=addr,
                    name="",
                    job_id=job_id,
                    model="coordinator",
                    checks=0,
                    result="note",
                    score=None,
                    notes=text,
                    when=now(),
                )
            ),
        )

    def backend_of(self, tier):
        return self.member_backend(self.groups[tier][0])

    def next_available_tier(self, tier):
        """The next step after `tier` whose backend has not hit its usage limit in the last --limit-hours, or None
        (then the function waits on its own tier)."""
        for t in range(tier + 1, len(self.tiers)):
            if any(self.available(m) for m in self.groups[t]):
                return t
        return None

    def rename_in_place(self, addr):
        """Names only, bytes match: try tools/rename.py --auto on the closest code; file it on a MATCH."""
        best = REPO / "build" / "attempts" / (addr + ".cpp")
        if not best.exists():
            return False
        work = REPO / "scratch" / addr
        work.mkdir(parents=True, exist_ok=True)
        cand = work / "renamed.cpp"
        cand.write_text(
            best.read_text(encoding="utf-8", errors="replace"), encoding="utf-8"
        )
        try:
            r = subprocess.run(
                [
                    sys.executable,
                    str(REPO / "tools" / "rename.py"),
                    str(cand),
                    "--auto",
                ],
                cwd=REPO,
                capture_output=True,
                text=True,
                timeout=600,
                creationflags=getattr(subprocess, "BELOW_NORMAL_PRIORITY_CLASS", 0),
                check=False,
            )
        except subprocess.TimeoutExpired:
            return False
        if r.returncode != 0:
            return False
        a = subprocess.run(
            [
                sys.executable,
                str(REPO / "tools" / "accept.py"),
                str(cand),
                "--model",
                "rename.py",
                "--checks",
                "1",
                "--notes",
                "names fixed in place by tools/rename.py",
            ],
            cwd=REPO,
            capture_output=True,
            text=True,
            check=False,
        )
        return "MATCH" in a.stdout

    def last_giveup(self, addr):
        last = {}
        for r in read_jsonl(ATTEMPTS):
            if (
                r.get("address", "").upper() == addr.upper()
                and r.get("result") == "giveup"
            ):
                last = r
        return last

    def close_and_early(self, addr):
        """The last give-up was within 20 points (one or two instructions) after fewer than 15 checks."""
        r = self.last_giveup(addr)
        return (
            r.get("score") is not None
            and r["score"] <= self.a.continue_score
            and (r.get("checks") or 0) < self.a.continue_checks
        )

    def continued(self, addr):
        """Sent back once already to continue (one CONTINUE a function; after that it escalates or is parked)."""
        return any(
            r.get("address", "").upper() == addr.upper()
            and (not self.filing or r.get("job_id") != self.filing.name)
            and (r.get("notes") or "").startswith("CONTINUE")
            for r in read_jsonl(ATTEMPTS)
        )

    def deep_layer(self):
        """The layer whose give-ups get one deeper retry before the last layer (the user, 2026-11-20: Sol again on a
        higher effort with more context, and only then Astra): the second-to-last, when there are three or more."""
        if not self.a.deep_retry or self.a.deep_retries == 0:
            return None
        if self.a.deep_layer >= 0:
            return min(self.a.deep_layer, len(self.tiers) - 1)
        return len(self.tiers) - 2 if len(self.tiers) >= 3 else None

    def deep_retried(self, addr):
        return (
            sum(
                1
                for r in read_jsonl(ATTEMPTS)
                if r.get("address", "").upper() == addr.upper()
                and (not self.filing or r.get("job_id") != self.filing.name)
                and (r.get("notes") or "").startswith("DEEP RETRY")
            )
            >= self.a.deep_retries
        )

    def deep_context(self, addr):
        """Every earlier give-up on addr in one note: who tried, how close, what they found."""
        rows = [
            r
            for r in read_jsonl(ATTEMPTS)
            if r.get("address", "").upper() == addr.upper()
            and r.get("result") == "giveup"
        ]
        best = min(
            (r["score"] for r in rows if r.get("score") is not None), default=None
        )
        parts = [
            "%s (score %s, %s checks): %s"
            % (
                (r.get("model") or "?").split(" (")[0],
                r.get("score"),
                r.get("checks"),
                " ".join((r.get("notes") or "").split())[:500],
            )
            for r in rows[-6:]
        ]
        return (
            "DEEP RETRY (coordinator): %d earlier attempts gave up; the best reached score %s (its code is the closest "
            "earlier attempt, start from it). Read every note below before the first check: each found something, and "
            "together they rule out what not to try again. Then read the callers in the packet and the matched callees, "
            "take the time for a thorough plan, and spend up to %d checks; keep the best version.\n- %s"
            % (
                len(rows),
                best,
                self.dispatch_meta(
                    {"kind": "deep"},
                    self.groups[self.deep_layer()][0],
                    self.deep_layer(),
                    0,
                )["budget"],
                "\n- ".join(parts),
            )
        )

    def name_retried(self, addr):
        return any(
            r.get("address", "").upper() == addr.upper()
            and (not self.filing or r.get("job_id") != self.filing.name)
            and (r.get("notes") or "").startswith("NAME RETRY")
            for r in read_jsonl(ATTEMPTS)
        )

    def marked(self, addr, marker):
        """The last give-up's notes carry marker: NAME: (bytes match, only a name is in the way) or SAMEUNIT: (a custom
        calling convention: the partner function's body belongs in the same file)."""
        last = None
        for r in read_jsonl(ATTEMPTS):
            if (
                r.get("address", "").upper() == addr.upper()
                and r.get("result") == "giveup"
            ):
                last = r
        return bool(last and marker in (last.get("notes") or ""))

    def to_triage(self, addr, name, size, reason, report):
        TRIAGE.mkdir(parents=True, exist_ok=True)
        path = (
            ATTEMPTS
            if work_id.kind(addr) == "function" or self.a.batch_worker
            else REPO / "build/consolidate/work.jsonl"
        )
        hist = [r for r in read_jsonl(path) if r.get("address") == addr]
        runs = [
            r for r in read_jsonl(LOG) if r.get("address", "").upper() == addr.upper()
        ][-6:]
        rec = dict(
            address=addr,
            name=name,
            size=size,
            reason=reason,
            when=now(),
            attempts=[
                dict(
                    model=h.get("model"),
                    result=h.get("result"),
                    score=h.get("score"),
                    checks=h.get("checks"),
                    notes=h.get("notes"),
                )
                for h in hist
            ],
            runs=[
                dict(
                    tier=r.get("model"),
                    result=r.get("result"),
                    cost=r.get("cost_usd"),
                    report=(r.get("report") or "")[:1500],
                )
                for r in runs
            ],
            last_report=report[:3000],
            best_code=("build/attempts/%s.cpp" % addr)
            if work_id.kind(addr) == "function"
            and (REPO / "build" / "attempts" / (addr + ".cpp")).exists()
            else None,
        )
        if work_id.kind(addr) != "function":
            import source_jobs

            rec.update(source_jobs.triage_details(REPO, addr))
        atomic_json(TRIAGE / (work_id.filename(addr) + ".json"), rec)
        print(
            "[%s] triage %s %s: %s" % (time.strftime("%H:%M:%S"), addr, name, reason),
            flush=True,
        )

    # ---------- keys and the agent ----------
    def live_keys(self):
        return [
            k
            for k in self.keys
            if k not in self.exhausted
            and self.account_out.get("key:" + k, 0) <= time.time()
        ]

    def pick_key(self):
        live = self.live_keys()
        if self.a.keys == "round-robin" and live:
            i = self.rr % len(live)
            live = live[i:] + live[:i]
        for key in live:
            if self.busy.get(key, 0) < self.a.per_key:
                self.busy[key] = self.busy.get(key, 0) + 1
                self.rr += 1
                return key
        return None

    def free(self, key):
        if key is not None:
            with self.lock:
                self.busy[key] = max(0, self.busy.get(key, 0) - 1)

    def worker_module(self):
        """tools/apiworker.py, reloaded when it changes, so a fix reaches the next agent without a restart."""
        p = REPO / "tools" / "apiworker.py"
        m = p.stat().st_mtime
        with self.lock:
            if self.apiworker is None or m != self.apiworker_mtime:
                import apiworker

                self.apiworker = (
                    importlib.reload(apiworker) if self.apiworker else apiworker
                )
                self.apiworker_mtime = m
            return self.apiworker

    def run(self, addr, name, size, tier):
        member, backend = self.choose(tier, addr)
        if (
            member is None
        ):  # every member of this step is out or full: back in line, try again shortly
            with self.lock:
                self.taken.discard(work_id.key(addr))
                self.front.insert(0, (addr, name, size, tier))
            self.release(addr)
            time.sleep(20)
            return None
        meta = self.dispatch_meta(
            self.meta.get(work_id.key(addr), {}), member, tier, size
        )
        route = self.routes[member]
        endpoint = self.endpoint(route.host)
        key = self.pick_key() if route.provider == "anthropic" else None
        try:
            import uuid

            event = uuid.uuid4().hex
            try:
                row = self.run_agent(addr, name, size, member, meta, key, event)
            except Exception as exc:
                if work_id.kind(addr) == "function":
                    raise
                import source_jobs

                state, _ = source_jobs.paths(REPO, addr)
                if source_jobs.read(state / "active-attempt.json") != event:
                    raise
                row = dict(
                    address=addr,
                    name=name,
                    size=size,
                    model=member,
                    result="error",
                    report=str(exc),
                    when=now(),
                    checks=0,
                    seconds=0,
                    cost_usd=0,
                    auth=backend,
                    backend=backend,
                    score=None,
                )
            if work_id.kind(addr) != "function":
                import source_jobs

                row["layer"] = tier
                source_jobs.finish(REPO, row, event, batch=self.a.batch_worker)
            jsonlog.append(LOG, json.dumps(row))
            self.after(row, tier, key)
            return row
        finally:
            self.free(key)
            self.done_with(backend, endpoint, route.provider)

    def filed_attempt(self, addr, since):
        if hasattr(self, "attempt_offset"):
            return attempt_since(ATTEMPTS, self.attempt_offset, addr)
        return next(
            (
                r
                for r in reversed(read_jsonl(ATTEMPTS))
                if r.get("address", "").upper() == addr.upper()
                and r.get("when", "") >= since
                and r.get("result") in ("match", "giveup")
            ),
            None,
        )

    def prepare_result(self, row):
        # Slow compiler/rename work belongs to the detached agent. The driver only applies its routing policy.
        addr = row["address"]
        if work_id.kind(addr) != "function":
            return
        if row["result"] == "giveup" and not any(
            self.marked(addr, marker) for marker in ("COMPILER:",)
        ):
            verdict, detail = self.examine(addr)
            if verdict == "name" and self.rename_in_place(addr):
                verdict = "match"
            row["inspection"] = [verdict, detail]
        elif row["result"] not in ("match", "giveup") and row["auth"] != "vm":
            self.salvage(row)
            row["salvaged"] = True

    def run_agent(self, addr, name, size, member, meta, key, event=None):
        route = self.routes[member]
        model = route.model
        effort, budget = meta["effort"], meta["budget"]
        if work_id.kind(addr) != "function":
            import source_jobs

            source_jobs.prepare(REPO, addr, delivered=self.a.batch_worker)
            if meta.get("why"):
                source_jobs.retry_context(REPO, addr, meta["why"])
            if event:
                atomic_json(
                    source_jobs.paths(REPO, addr)[0] / "active-attempt.json", event
                )
        label = (
            "route:" + route.slug + ":" + route.backend if ":" in route.name else None
        )
        if route.runner in ("codex", "claude", "agy"):
            row = self.run_cli(addr, name, size, model, meta, route.runner, label)
            row.update(model=route.name, backend=route.backend, account=route.account)
            return row
        gapi = route.slug if route.runner == "gemini-api" else None
        oapi = route.slug if route.provider == "openai" else None
        if oapi:
            worker, key, wmodel = self.worker_module(), None, oapi
            client = worker.openai_client(
                os.environ.get("OPENAI_API_KEY")
                or dotenv(REPO / ".env").get("OPENAI_API_KEY")
            )
        elif gapi:
            # Gemini on Google's API with the user's key (tools/geminiworker.py): only reached by a hop from a
            # subscription that ran out (next_available_tier), never by escalation
            import geminiworker

            worker, client, key, wmodel = (
                importlib.reload(geminiworker),
                None,
                None,
                gapi,
            )
        else:
            with self.lock:
                client = self.clients.get(key)
                if client is None:
                    import anthropic

                    client = anthropic.Anthropic(
                        api_key=self.keys[key] if key is not None else None,
                        max_retries=6,
                    )
                    self.clients[key] = client
            worker, wmodel = self.worker_module(), model
        since = now()
        t0 = time.time()
        try:
            options = dict(provider="openai", log=self.openai_wait) if oapi else {}
            if label and not gapi:
                options["label"] = label
            r = worker.work(
                client,
                addr,
                name,
                size,
                wmodel,
                budget=budget,
                effort=effort,
                **options,
            )
            text, err = r["result_text"], ""
            if (
                gapi
                and re.search(
                    r"credits are depleted|RESOURCE_EXHAUSTED|quota", text, re.I
                )
                and not text.startswith("rate limited")
            ):
                # out of prepaid credit or quota: a usage limit like a subscription's, not an error (2026-11-19: 194
                # quick errors parked functions in triage before this)
                text = "rate limited: gemini-api usage limit: " + text
        except Exception as e:  # one agent never takes the pipeline down
            r, text, err = (
                dict(cost_usd=0, usage={}, turns=0, checks=0),
                "",
                "worker error: %r" % e,
            )
        secs = time.time() - t0
        rec = (
            self.filed_attempt(addr, since)
            if work_id.kind(addr) == "function"
            else source_jobs.verdict(addr, text)
        )
        result = (
            rec["result"]
            if rec
            else (
                "error"
                if (err or text.startswith("API error"))
                else "refused"
                if "(refused)" in text
                else "no-result"
            )
        )
        report = text or err
        if work_id.kind(addr) != "function" and r.get("notes"):
            report += "\n" + r["notes"]
        u = r.get("usage") or {}
        row = dict(
            address=addr,
            name=name,
            size=size,
            model=model,
            result=result,
            score=rec.get("score") if rec else None,
            checks=r.get("checks"),
            cost_usd=r.get("cost_usd"),
            turns=r.get("turns"),
            input_tokens=u.get("input_tokens"),
            output_tokens=u.get("output_tokens"),
            cache_read=u.get("cache_read_input_tokens"),
            cache_write=u.get("cache_creation_input_tokens"),
            seconds=round(secs),
            report=report[:3000] if work_id.kind(addr) == "function" else report,
            when=since,
            kind=meta.get("kind"),
            effort=effort,
            auth="openai"
            if oapi
            else "gemini-api"
            if gapi
            else (
                "api-key-" + key.rsplit("_", 1)[-1]
                if key.rsplit("_", 1)[-1].isdigit()
                else "api-key-1"
            )
            if key is not None
            else "account",
        )
        row.update(model=route.name, backend=route.backend, account=route.account)
        return row

    def openai_wait(self, report):
        """A 429 can recover in the same agent turn. Tell the scaler while its slot is still occupied."""
        print("[%s] %s" % (time.strftime("%H:%M:%S"), report), flush=True)
        with self.lock:
            self.hit_limit("api@local", report, "openai")
            wait = re.search(r"wait ([0-9.e+]+) s", report)
            if wait:
                self.backend_out["api@local"] = max(
                    self.backend_out.get("api@local", 0),
                    time.time() + float(wait.group(1)),
                )

    def all_keys_spent(self):
        """Every API key is out of credit (the user, 2026-11-20: switch to the subscription only then)."""
        if self.subscription:
            return
        if not any(
            r.provider == "anthropic" and ":" not in r.name and "@" not in r.name
            for r in self.routes.values()
        ):
            return  # explicit API routes wait for a key; other subscriptions can continue
        if not self.a.subscription_fallback:
            print(
                "[%s] every API key is out of credit: stopping"
                % time.strftime("%H:%M:%S"),
                flush=True,
            )
            self.stop.set()
            return
        self.subscription = True
        self.refresh_routes()
        print(
            "[%s] every API key is out of credit: switching to the Claude subscription (claude -p on the logged-in "
            "account), %d agents"
            % (time.strftime("%H:%M:%S"), self.a.subscription_parallel),
            flush=True,
        )

    def run_cli(self, addr, name, size, model, meta, backend, label=None):
        """One agent as a command-line process on a logged-in account: `claude -p` (the Claude subscription, once
        every API key is spent) or `codex exec` (an OpenAI model on the ChatGPT login). No API key in its
        environment; same prompt, same tools, same bookkeeping as an API agent."""
        effort, budget = meta["effort"], meta["budget"]
        label = label or (
            model_label(model) + (" (subscription)" if backend == "claude" else "")
        )
        env = {
            k: v
            for k, v in os.environ.items()
            if k not in self.keys
            and not k.startswith(("ANTHROPIC_API_KEY", "OPENAI_API_KEY"))
        }
        if backend == "codex":
            # Codex's Windows sandbox grants itself write access to TEMP at every session start: with the user's
            # temp folder that took minutes each and 60 at once hung every launch (2026-11-22 01:57-03:30); a small
            # folder of our own keeps it instant
            tmp = REPO / "build/out/codex-tmp"
            tmp.mkdir(parents=True, exist_ok=True)
            env["TEMP"] = env["TMP"] = str(tmp)
        if work_id.kind(addr) == "function":
            prompt = CLI_PROMPT.format(
                repo=str(REPO),
                addr=addr,
                name=name,
                size=size,
                budget=budget,
                model_label=label,
                commands=CLI_COMMANDS[backend].format(addr=addr, label=label),
            )
            workspace, commands, allowed, writable = (
                "scratch/" + addr,
                local_commands(addr, label),
                CLI_ALLOWED,
                None,
            )
        else:
            import source_jobs

            plan, workspace, command, prompt = source_jobs.assignment(
                REPO, addr, budget
            )
            writable = source_jobs.writable(plan)
            if addr.startswith("adopt:src/"):
                writable += ["class-files.txt", "include/**", "src/**"]
            if backend == "codex":
                env["DAO_CHECK_WORK"] = str(REPO / workspace / ".checker")
                prompt += (
                    "\nRepository root is "
                    + str(REPO)
                    + ". Resolve the listed paths and run the checker from that root."
                )
            commands = [command]
            allowed = ["Read", "Glob", "Grep", "Bash(" + command + ")"] + [
                tool + "(" + workspace + "/" + p + ")"
                for tool in ("Edit", "Write")
                for p in writable
            ]
        cmd, stdin = cli_command(
            backend,
            model,
            effort,
            self.a.subscription_timeout * 60,
            REPO,
            workspace,
            prompt,
            commands,
            allowed,
            writable=writable,
        )
        since, t0 = now(), time.time()
        out = err = ""
        try:
            p = subprocess.run(
                cmd,
                cwd=REPO,
                env=env,
                input=stdin,
                capture_output=True,
                text=True,
                encoding="utf-8",
                errors="replace",
                timeout=self.a.subscription_timeout * 60,
                stdin=None if stdin is not None else subprocess.DEVNULL,
                creationflags=getattr(subprocess, "BELOW_NORMAL_PRIORITY_CLASS", 0),
                check=False,
            )
            out, err = p.stdout, p.stderr
        except subprocess.TimeoutExpired as e:
            out = (
                e.stdout.decode("utf-8", errors="replace")
                if isinstance(e.stdout, bytes)
                else e.stdout or ""
            )
            err = "timed out after %g min" % self.a.subscription_timeout
        text, usage, turns = self.parse_cli(backend, out)
        if backend == "codex" and not text and '"turn.failed"' in out:
            err = (err + " " + out[-1500:]).strip()
        rec = (
            self.filed_attempt(addr, since)
            if work_id.kind(addr) == "function"
            else source_jobs.verdict(addr, text or "")
        )
        text = text or err or out[-500:]
        ran = usage.get("_checks_run")
        if (
            work_id.kind(addr) == "function"
            and rec is None
            and re.search(r"RESULT %s GIVEUP" % re.escape(addr), text or "", re.I)
        ):
            # the agent decided but did not file (2026-11-20: Luna's usual ending): file the give-up for it, so its
            # best code and notes are kept and the function escalates as any give-up does
            src = (
                REPO
                / "scratch"
                / addr
                / (
                    "best.cpp"
                    if (REPO / "scratch" / addr / "best.cpp").exists()
                    else "candidate.cpp"
                )
            )
            if src.exists():
                subprocess.run(
                    [
                        sys.executable,
                        str(REPO / "tools" / "accept.py"),
                        str(src),
                        "--giveup",
                        "--model",
                        label,
                        "--checks",
                        str(ran or 0),
                        "--notes",
                        "(filed by the pipeline from the agent's RESULT line) "
                        + " ".join(text.split())[-900:],
                    ],
                    cwd=REPO,
                    capture_output=True,
                    text=True,
                    timeout=600,
                    check=False,
                )
                rec = self.filed_attempt(addr, since)
        if rec and ran is not None and rec.get("checks") and rec["checks"] > ran + 2:
            text = (
                "[driver: the agent reported %s daocheck runs but ran %d] "
                % (rec["checks"], ran)
            ) + text
        # only the CLI's own error events count, never what the agent's commands printed (2026-11-20: a packet that
        # mentioned a quota was read as Codex's usage limit and set a ceiling of 19)
        limited = cli_limit(backend, out, err) if rec is None else None
        if limited:
            text = limited + (
                "\n" + text
                if work_id.kind(addr) != "function" and text != limited
                else ""
            )
        elif (
            err.startswith("timed out")
            and work_id.kind(addr) != "function"
            and err != text
        ):
            text = err + "\n" + text
        row = dict(
            address=addr,
            name=name,
            size=size,
            model=model,
            result=rec["result"]
            if rec
            else ("no-result" if limited or not err else "error"),
            score=rec.get("score") if rec else None,
            checks=ran if ran is not None else (rec.get("checks") if rec else None),
            cost_usd=0.0,
            turns=turns,
            input_tokens=usage.get("input_tokens"),
            output_tokens=usage.get("output_tokens"),
            cache_read=usage.get(
                "cache_read_input_tokens", usage.get("cached_input_tokens")
            ),
            cache_write=usage.get("cache_creation_input_tokens"),
            seconds=round(time.time() - t0),
            report=text[:3000] if work_id.kind(addr) == "function" else text,
            when=since,
            kind=meta.get("kind"),
            effort=effort,
            auth={"claude": "subscription"}.get(backend, backend),
        )
        return row

    @staticmethod
    def parse_cli(backend, out):
        """(final message, usage, turns) from a CLI agent's output: claude -p prints one JSON object, codex exec
        --json one event a line."""
        if backend == "agy":
            try:
                info = json.loads(out[out.index("{") :]) if out.strip() else {}
            except ValueError:
                info = {}
            u = info.get("usage") or {}
            return (
                info.get("response") or "",
                dict(
                    input_tokens=u.get("input_tokens"),
                    output_tokens=u.get("output_tokens"),
                    cache_read_input_tokens=u.get("cache_read_tokens"),
                ),
                info.get("num_turns"),
            )
        if backend == "claude":
            try:
                info = json.loads(out[out.index("{") :]) if out.strip() else {}
            except ValueError:
                info = {}
            return (
                info.get("result") or "",
                info.get("usage") or {},
                info.get("num_turns"),
            )
        text, usage, turns = "", {}, 0
        for line in out.splitlines():
            try:
                ev = json.loads(line)
            except ValueError:
                continue
            it = ev.get("item") or {}
            if ev.get("type") == "item.completed" and it.get("type") == "agent_message":
                text = it.get("text") or text
            elif (
                ev.get("type") == "item.completed"
                and it.get("type") == "command_execution"
            ):
                turns += 1
                if re.search(
                    r"(?:dao|class|source_)check\.py", it.get("command") or ""
                ):
                    usage["_checks_run"] = usage.get("_checks_run", 0) + 1
            elif ev.get("type") == "turn.completed":
                usage = dict(
                    ev.get("usage") or {}, _checks_run=usage.get("_checks_run", 0)
                )
        return text, usage, turns

    def salvage(self, row):
        """A run that ended without filing (timed out, refused, crashed, stopped by a usage limit, or just stopped):
        keep what it reached so the next agent starts from it (the user, 2026-11-19). Its best code (best.cpp, kept
        by daocheck, or its last candidate) becomes build/attempts/<addr>.cpp when it beats what is there, and its
        last words become a note in build/attempts.jsonl."""
        addr = row["address"].upper().replace("0X", "0x")
        d = REPO / "scratch" / addr
        src = d / "best.cpp" if (d / "best.cpp").exists() else d / "candidate.cpp"
        if not src.exists() or "FUNCTION:" not in src.read_text(
            encoding="utf-8", errors="replace"
        ):
            return
        try:
            r = subprocess.run(
                [
                    sys.executable,
                    str(REPO / "tools" / "daocheck.py"),
                    str(src),
                    "--json",
                ],
                cwd=REPO,
                capture_output=True,
                text=True,
                timeout=600,
                creationflags=getattr(subprocess, "BELOW_NORMAL_PRIORITY_CLASS", 0),
                check=False,
            )
            res = json.loads(r.stdout[r.stdout.index("[") :])
            score = sum(x["score"] for x in res)
        except (ValueError, subprocess.TimeoutExpired, KeyError):
            return  # does not compile or cannot be judged: nothing worth keeping
        keep = REPO / "build" / "attempts" / (addr + ".cpp")
        old = None
        if keep.exists():
            m = re.search(
                r"score (\d+)", keep.read_text(errors="replace").split("\n", 1)[0]
            )
            old = int(m.group(1)) if m else None
        when = now()
        why = row["result"] + (
            ": " + row["report"][:120].replace("\n", " ") if row.get("report") else ""
        )
        if old is None or score < old:
            keep.parent.mkdir(parents=True, exist_ok=True)
            keep.write_text(
                "// best attempt, score %d (0 = match), %s, from a run that did not finish (%s)\n"
                % (score, row["model"], why[:200])
                + src.read_text(encoding="utf-8", errors="replace"),
                encoding="utf-8",
            )
        note = (
            "Unfinished %s run (%s), its best code scored %d%s. Its last words: %s"
            % (
                row["model"],
                row["result"],
                score,
                "" if old is None or score < old else " (an earlier attempt is better)",
                (row.get("report") or "")[:600].replace("\n", " "),
            )
        )
        jsonlog.append(
            ATTEMPTS,
            json.dumps(
                dict(
                    address=addr,
                    name=row["name"],
                    model="coordinator",
                    checks=row.get("checks"),
                    result="note",
                    score=score,
                    notes=note,
                    when=when,
                )
            ),
        )

    def after(self, row, tier, key):
        """Decide what happens to the function, and keep the counts."""
        addr, name, size, result = (
            row["address"],
            row["name"],
            row["size"],
            row["result"],
        )
        report = row["report"] or ""
        backend = row.get("backend") or config.backend(row.get("auth", ""))
        account = row.get("account") or (
            "openai" if backend.startswith("api@") else backend.partition("@")[0]
        )
        if (
            work_id.kind(addr) == "function"
            and result not in ("match", "giveup")
            and row.get("auth") != "vm"
            and not row.get("salvaged")
        ):
            try:
                self.salvage(row)
            except (
                Exception
            ) as e:  # salvaging is a courtesy: never let it lose the run's record
                print(
                    "[%s] salvage of %s failed: %r"
                    % (time.strftime("%H:%M:%S"), addr, e),
                    flush=True,
                )
        requeue = triage = None
        if result == "match":
            pass
        elif work_id.kind(addr) != "function" and row.get("batch_repair_failed"):
            triage = "batch verification: fix-up failed"
        elif result == "giveup" and work_id.kind(addr) != "function":
            if tier + 1 < len(self.tiers):
                self.meta[addr].update(layer=tier + 1, effort="high", why=report[-600:])
                requeue = (addr, name, size, tier + 1)
            else:
                triage = self.top_reason(tier)
        elif result == "giveup" and self.marked(addr, "COMPILER:"):
            triage = (
                "compiler-generated (no source of its own; check its name upstream)"
            )
        elif result == "giveup" and self.marked(addr, "SAMEUNIT:"):
            # a register convention is local to one object file,
            # so the function needs its partner's body in its own file. Escalate with that, never set it aside.
            if tier + 1 < len(self.tiers):
                self.note(
                    addr,
                    "SAME FILE (coordinator): VC8 gives a call a "
                    "custom register convention when the callee is defined earlier in the same file. Put the "
                    "partner function's body in your candidate, before its caller (neighbouring addresses show "
                    "which functions shared the original file). Only your function carries a // FUNCTION: line "
                    "(accept.py files one function a file); see AGENTS.md.",
                )
                self.meta[work_id.key(addr)] = dict(
                    kind="retry",
                    layer=tier + 1,
                    effort="high",
                    budget=25,
                    why="custom register convention: partner body in the same file",
                )
                requeue = (addr, name, size, tier + 1)
            else:
                triage = "same file: needs its partner function in one source file (SAMEUNIT)"
        elif result == "giveup":
            verdict, sig = row.get("inspection") or self.examine(addr)
            if verdict == "match":
                pass  # the closest code matches now (a fix landed meanwhile): examine() filed it
            elif verdict == "standin" and tier + 1 < len(self.tiers):
                self.note(
                    addr,
                    "HEADERS (coordinator): your code matches but defines its own classes, which AGENTS.md "
                    "forbids: "
                    + sig
                    + ". Take each class from its header in include/; a class with no header gets "
                    "a new include/<Namespace>/<Class>.h built from the exe. Keep the function as it is.",
                )
                self.meta[work_id.key(addr)] = dict(
                    kind="continue",
                    layer=tier + 1,
                    effort="high",
                    budget=15,
                    why="matches on its own classes: move them into headers",
                )
                requeue = (addr, name, size, tier + 1)
            elif (
                verdict == "name"
                and "inspection" not in row
                and self.rename_in_place(addr)
            ):
                pass  # a pure rename: tools/rename.py fixed the closest code and it is filed
            elif verdict == "name" and not self.name_retried(addr):
                self.note(
                    addr,
                    "NAME RETRY (coordinator): your bytes match; only names differ. The address library is "
                    "the source of truth for names: declare exactly these, as written (a template class as a "
                    "template, a free function as free, the real base class, never an invented one): "
                    + sig,
                )
                # the rename tool could not do it, so it is structural (a base-class method, member vs free, a
                # static's scope): a layer-1 model, not the cheap layer (6% there on 2026-11-19)
                self.meta[work_id.key(addr)] = dict(
                    kind="fix-names",
                    layer=min(1, len(self.tiers) - 1),
                    effort="medium",
                    budget=15,
                    why="bytes match; names only, structural: " + sig[:120],
                )
                requeue = (addr, name, size, min(1, len(self.tiers) - 1))
            elif verdict == "name":
                triage = "name problem (bytes match; %s)" % sig[:300]
            elif self.close_and_early(addr) and not self.continued(addr):
                # within 20 points after few checks: the same model goes on from its best code before anything is
                # escalated or parked (agents tend to stop at a median of 5 checks however close they are)
                last = self.last_giveup(addr)
                self.note(
                    addr,
                    "CONTINUE (coordinator): the last attempt stopped at score %s after %s checks; that is "
                    "one or two instructions. Start from the closest earlier attempt, spend at least %d checks, "
                    'and work through dev/compiler_tips.md "Only one register differs" one item per check. '
                    "Its notes: %s"
                    % (
                        last.get("score"),
                        last.get("checks"),
                        self.a.continue_checks,
                        (last.get("notes") or "")[:300],
                    ),
                )
                self.meta[work_id.key(addr)] = dict(
                    kind="continue",
                    layer=tier,
                    effort="medium",
                    budget=25,
                    why="within %s points after %s checks"
                    % (self.a.continue_score, last.get("checks")),
                )
                requeue = (addr, name, size, tier)
            elif verdict == "tool":
                triage = "tool problem (%s)" % sig
            elif self.systemic(sig, addr):
                triage = (
                    "held: %s (the same failure in several functions: fix the cause, then requeue)"
                    % sig
                )
            elif tier == self.deep_layer() and not self.deep_retried(addr):
                self.note(addr, self.deep_context(addr))
                self.meta[work_id.key(addr)] = dict(
                    kind="deep",
                    layer=tier,
                    effort=self.a.deep_effort,
                    budget=self.a.deep_budget,
                    why="the escalation layer again, higher effort, every earlier note",
                )
                requeue = (addr, name, size, tier)
            elif (
                tier + 1 < len(self.tiers)
                and self.backend_of(tier + 1) != "gemini-api@local"
            ):
                # (escalation stops before the paid API tiers: those are only reached when a subscription ran out)
                self.meta[work_id.key(addr)] = dict(
                    kind="escalate",
                    layer=tier + 1,
                    effort="high",
                    budget=40 if size > 200 else 25,
                    why="escalated after give-up",
                )
                requeue = (addr, name, size, tier + 1)
            else:
                triage = self.top_reason(tier)
        elif CREDIT.search(report) and key is not None:
            with self.lock:
                if key in self.keys and key not in self.exhausted:
                    self.exhausted.add(key)
                    left = len(self.keys.keys() - self.exhausted)
                    print(
                        "[%s] API key %s is out of credit; %d left"
                        % (time.strftime("%H:%M:%S"), key, left),
                        flush=True,
                    )
                    if not left:
                        self.all_keys_spent()
            requeue = (addr, name, size, tier)
        elif RATE_LIMITED.search(report):
            # a subscription's usage limit lasts hours: hand the function to the next tier that runs on another
            # backend (GPT out: Terra's functions go to Hydrogen) rather than wait (the user, 2026-11-19)
            m = re.match(
                r"rate limited: (codex|agy|claude|gemini-api|openai) usage limit",
                report,
            )
            if m or (account == "anthropic" and key):
                self.hit_limit(backend, report, account if not key else "key:" + key)
            if any(self.available(m) for m in self.groups[tier]):
                requeue = (addr, name, size, tier)  # a peer of the same layer takes it
            else:
                nxt = self.next_available_tier(tier)
                requeue = (addr, name, size, tier if nxt is None else nxt)
        else:  # error, refusal, or an agent that stopped without finishing
            n = self.errors[addr] = self.errors.get(addr, 0) + 1
            if result == "refused" or n >= self.a.agent_errors:
                triage = "%s (%d time%s)" % (result, n, "" if n == 1 else "s")
            else:
                requeue = (addr, name, size, tier)
        if triage:
            if not row.get("batch_repair_failed"):
                self.to_triage(addr, name, size, triage, report)
        if not self.filing and (
            row.get("auth") != "vm" or result not in ("match", "giveup")
        ):
            self.release(addr)
        with self.lock:
            if requeue:
                self.taken.discard(work_id.key(addr))
                self.front.append(requeue)
            self.cost += row["cost_usd"] or 0
            self.done += 1
            s = self.stats.setdefault(
                row["model"], dict(runs=0, match=0, cost=0.0, secs=0)
            )
            s["runs"] += 1
            s["match"] += result == "match"
            s["cost"] += row["cost_usd"] or 0
            s["secs"] += row["seconds"]
            # the breaker watches for broken infrastructure (crashes, errors, agents stopping without a result); a
            # give-up is a normal outcome now that every function starts on Haiku, and examine() sorts those
            # an agent that wrote its RESULT line but did not file it, or a dropped connection, is not broken
            # infrastructure (2026-11-20: Luna's unfiled endings tripped it twice); salvage keeps their code
            finished = re.search(
                r"RESULT 0x[0-9A-Fa-f]{8} (?:GIVEUP|MATCH)", report
            ) or re.search(r"stream disconnected|network error|Transport error", report)
            if (
                result != "giveup"
                and not finished
                and not RATE_LIMITED.search(report)
                and not CREDIT.search(report)
            ):
                self.recent = (self.recent + [result == "match"])[
                    -self.a.breaker_window :
                ]
                if (
                    len(self.recent) >= self.a.breaker_window
                    and self.recent.count(False) / len(self.recent)
                    > self.a.breaker_rate
                    and time.time() > self.paused_until
                ):
                    self.paused_until = time.time() + self.a.breaker_pause * 60
                    print(
                        "[%s] circuit breaker: %d of the last %d runs failed; no new agents for %g min. Read the "
                        "reports (build/driver.jsonl, build/triage/) and fix the cause."
                        % (
                            time.strftime("%H:%M:%S"),
                            self.recent.count(False),
                            len(self.recent),
                            self.a.breaker_pause,
                        ),
                        flush=True,
                    )
                    self.recent = []
            self.since_commit += result == "match"
            commit = self.a.commit_every and self.since_commit >= self.a.commit_every
            if commit:
                self.since_commit = 0
            charge = (
                "unpriced" if row["cost_usd"] is None else "$%.4f" % row["cost_usd"]
            )
            print(
                "[%s] %s %-7s %4dB %-9s %-9s %s %3ds  (%d done, $%.2f)"
                % (
                    time.strftime("%H:%M:%S"),
                    addr,
                    row["model"],
                    size,
                    result,
                    ("score %s" % row["score"]) if row["score"] is not None else "",
                    charge,
                    row["seconds"],
                    self.done,
                    self.cost,
                ),
                flush=True,
            )
            if RATE_LIMITED.search(report) and not QUOTA.search(report):
                delay = (
                    self.a.subscription_rate_pause
                    if self.subscription and all(len(g) == 1 for g in self.groups)
                    else self.a.rate_pause
                )
                self.slot_rests.setdefault(backend, []).append(time.time() + delay)
                print(
                    "[%s] rate limited (%s): slot rests for %g s"
                    % (time.strftime("%H:%M:%S"), row["auth"], delay),
                    flush=True,
                )
        if commit and not self.a.dry_run:
            self.commit()

    def commit(self):
        if not self.commit_held and self.commit_lock.acquire(blocking=False):
            try:
                import gitsync

                if (
                    gitsync.commit_and_push(
                        push=self.a.push, log=lambda m: print(m, flush=True)
                    )
                    == "held"
                ):
                    self.commit_held = True
            finally:
                self.commit_lock.release()

    # ---------- control ----------
    def read_control(self):
        path = Path(self.a.control) if self.a.control else CONTROL
        changes = self.settings.read(path)
        self.apply_control(changes)
        return changes

    def apply_control(self, changes):
        for k, (_, value) in changes.items():
            if k not in config.EXTRA:
                setattr(self.a, k, value)
        self.control = self.settings.overrides
        if "commit_every" in changes:
            self.commit_held = False
        if {"api_key_env", "subscription_fallback"} & changes.keys():
            self.configure_keys()
        if {"tiers", "api_key_env", "subscription_fallback"} & changes.keys():
            self.configure_tiers()
        if {
            "tiers",
            "api_key_env",
            "subscription_fallback",
            "cap_start",
            "cap_max",
            "backend_parallel",
            "max",
            "caps",
        } & changes.keys():
            self.cap_max = {
                **self.canonical_caps(self.settings.current["backend_parallel"]),
                **self.canonical_caps(self.control.get("caps", {})),
                **self.canonical_caps(self.control.get("max", {})),
            }
            old_caps = self.caps
            self.caps = {}
            for b in self.active_backends:
                cap = old_caps.get(b, self.a.cap_start)
                if "cap_start" in changes:
                    cap = self.a.cap_start
                for k in ("max", "caps"):
                    before, after = (
                        self.canonical_caps(v) for v in changes.get(k, ({}, {}))
                    )
                    if b in after and before.get(b) != after[b]:
                        self.ceilings.pop(b, None)
                        if k == "caps":
                            cap = after[b]
                if b not in old_caps:
                    cap = self.canonical_caps(self.control.get("caps", {})).get(b, cap)
                self.caps[b] = min(cap, self.limit_of(b))
        if "available" in changes:
            for raw_b in changes["available"][1]:
                b = config.backend(raw_b)
                self.backend_out.pop(b, None)
                self.slot_rests.pop(b, None)
                for r in self.routes.values():
                    if r.backend == b:
                        self.account_out.pop(r.account, None)
                        if r.provider == "anthropic":
                            for key in self.keys:
                                self.account_out.pop("key:" + key, None)
        if "ramp_start" in changes:
            self._effective = min(self.a.ramp_start, self.target())
            self._ramp_at = time.time()
        if self.control.get("stop"):
            self.stop.set()

    def should_stop(self):
        a = self.a
        return (
            self.stop.is_set()
            or (a.count and self.launched >= a.count)
            or (a.hours and time.time() - self.started > a.hours * 3600)
            or (a.budget_usd and self.cost >= a.budget_usd)
        )

    def target(self):
        """The agents wanted: build/control.json's "parallel" when it says; otherwise --parallel, or
        --subscription-parallel on the subscription."""
        self.autoscale()
        capacity = {}
        for member, route in self.routes.items():
            if self.available(member, room=False):
                capacity.setdefault(route.host, {})[route.backend] = self.cap_for(
                    route.backend
                )
        total = sum(
            min(sum(slots.values()), self.host_limit(host))
            for host, slots in capacity.items()
        )
        return min(self.a.parallel, total, self.a.max_parallel)

    def refresh_routes(self):
        self.apply_control({"tiers": (self.a.tiers, self.a.tiers)})

    def host_busy(self, host):
        return self.machine_busy.get(self.endpoint(host), 0)

    def host_limit(self, host):
        now = time.time()
        endpoint = self.endpoint(host)
        state = self.cpu_states.setdefault(endpoint, {})
        lim = min(state.get("limit", self.a.max_parallel), self.a.max_parallel)
        if now - state.get("at", 0) < self.a.ramp_seconds:
            return lim
        state["at"] = now
        try:
            import psutil

            times = psutil.cpu_times()
            sample = (sum(times), times.idle)
        except (ImportError, OSError):
            return lim
        prev = state.get("sample")
        state["sample"] = sample
        if not prev or sample[0] <= prev[0]:
            return lim
        cpu = 100 * (1 - (sample[1] - prev[1]) / (sample[0] - prev[0]))
        ema = state["ema"] = (cpu + state.get("ema", cpu)) / 2
        running = self.host_busy(host)
        state["hot"] = state.get("hot", 0) + 1 if ema >= self.a.cpu_high else 0
        state["cool"] = state.get("cool", 0) + 1 if ema < self.a.cpu_low else 0
        if state["hot"] >= 2 and running > self.a.ramp_step:
            lim = max(self.a.ramp_step, min(lim, running) - self.a.ramp_step)
        elif self.a.cpu_low <= ema < self.a.cpu_high:
            lim = min(lim, max(self.a.ramp_step, running))
        elif state["cool"] and (state["cool"] >= 3 or ema < 50):
            lim = min(self.a.max_parallel, lim + self.a.ramp_step)
            state["cool"] = 0
        if lim != state.get("limit"):
            print(
                "[%s] %s CPU %.0f%%, machine limit %d"
                % (time.strftime("%H:%M:%S"), host, ema, lim),
                flush=True,
            )
        state["limit"] = lim
        return lim

    def effective(self):
        """The agents allowed now: moves toward target() by at most --ramp-step every --ramp-seconds, up or down
        (the user, 2026-11-19: reach a new value gradually, not at once). Going down sheds agents as they finish:
        an agent at work is never stopped, it just takes no next function."""
        now = time.time()
        with self.lock:
            cur = getattr(self, "_effective", None)
            if cur is None:
                cur = self._effective = min(self.target(), self.a.ramp_start)
                self._ramp_at = now
            t = self.target()
            if cur != t and now - self._ramp_at >= self.a.ramp_seconds:
                step = min(self.a.ramp_step, abs(t - cur))
                self._effective = cur = cur + step if t > cur else cur - step
                self._ramp_at = now
                print(
                    "[%s] agents: %d (moving to %d)"
                    % (time.strftime("%H:%M:%S"), cur, t),
                    flush=True,
                )
            return cur

    def summary(self):
        print(
            "\n== %d runs in %.1f min, $%.2f reported =="
            % (self.done, (time.time() - self.started) / 60, self.cost)
        )
        for m, s in self.stats.items():
            print(
                "  %-7s %d/%d matched, $%.2f, %.0f s per run, %s per match"
                % (
                    m,
                    s["match"],
                    s["runs"],
                    s["cost"],
                    s["secs"] / max(1, s["runs"]),
                    "$%.4f" % (s["cost"] / s["match"]) if s["match"] else "-",
                )
            )
        n = len(list(TRIAGE.glob("*.json"))) if TRIAGE.exists() else 0
        print("  %d job(s) wait in build/triage/ (python tools/triage.py)" % n)


def parser():
    ap = argparse.ArgumentParser(
        description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter
    )
    ap.add_argument("--work", choices=sorted(work_id.WORK), default="functions")
    ap.add_argument(
        "--only",
        help="restrict work to listed function, class or adoption identifiers, one per line",
    )
    ap.add_argument(
        "--batch-worker",
        action="store_true",
        help="local runners only, disable repository maintenance",
    )
    ap.add_argument(
        "--parallel",
        type=int,
        default=64,
        help="total agent target before the machine and backend limits",
    )
    ap.add_argument(
        "--count",
        type=int,
        default=0,
        help="stop after this many agent runs (0: no limit)",
    )
    ap.add_argument("--hours", type=float, default=0.0)
    ap.add_argument(
        "--budget-usd",
        type=float,
        default=0.0,
        help="stop once agents report this much spent (0: no limit)",
    )
    ap.add_argument(
        "--forever",
        action="store_true",
        help="when the queue is empty, wait for requeues instead of exiting",
    )
    ap.add_argument(
        "--tiers",
        default="haiku,haiku:high,sonnet,sonnet:high,opus,opus:high",
        help="comma-separated layers of pipe-separated model[:runner] members, optionally "
        "followed by :effort. Runners: codex, claude, agy, api.",
    )
    ap.add_argument(
        "--haiku-max",
        type=int,
        default=130,
        help="complexity up to which a function starts on haiku "
        "(default 130: about 100 bytes, where Haiku matched 60-87%% of fresh functions; measured 2026-11-20)",
    )
    ap.add_argument(
        "--sonnet-max",
        type=int,
        default=10**9,
        help="complexity up to which it starts on sonnet",
    )
    ap.add_argument(
        "--requeue-skip-haiku",
        action="store_true",
        help="coordinator requeues on sonnet skip the haiku retry",
    )
    ap.add_argument("--min", type=int, default=8, help="smallest function size")
    ap.add_argument(
        "--max-size", type=int, default=4000, help="largest function size queued"
    )
    ap.add_argument(
        "--effort",
        default="",
        help="output_config.effort for every agent (default: each model's own)",
    )
    ap.add_argument("--api-key-env", default="ANTHROPIC_API_KEY")
    ap.add_argument(
        "--keys", choices=["round-robin", "failover"], default="round-robin"
    )
    ap.add_argument(
        "--per-key",
        type=int,
        default=36,
        help="agents at once on one key (accounts cap concurrent requests)",
    )
    ap.add_argument(
        "--commit-every",
        type=int,
        default=50,
        help="commit after this many matches (0: never)",
    )
    ap.add_argument("--push", action=argparse.BooleanOptionalAction, default=True)
    ap.add_argument(
        "--defer",
        action="store_true",
        help="a give-up at the last tier is parked as deferred (for a stronger pass later), not triaged",
    )
    ap.add_argument(
        "--systemic",
        type=int,
        default=4,
        help="hold a failure signature (not plain byte differences) seen in this many functions in 30 min",
    )
    ap.add_argument("--breaker-window", type=int, default=40)
    ap.add_argument(
        "--breaker-rate",
        type=float,
        default=0.3,
        help="share of non-give-up runs that may fail",
    )
    ap.add_argument(
        "--breaker-pause",
        type=float,
        default=10.0,
        help="minutes without new agents after a trip",
    )
    ap.add_argument(
        "--dry-run",
        action="store_true",
        help="print what would run, claim nothing for long",
    )
    ap.add_argument(
        "--subscription-fallback",
        action=argparse.BooleanOptionalAction,
        default=True,
        help="once every API key is out of credit, go on with claude -p on the logged-in subscription",
    )
    ap.add_argument(
        "--control", help="the control file to poll (default build/control.json)"
    )
    ap.add_argument(
        "--requeued-only",
        action="store_true",
        help="work only on functions requeued for these tiers",
    )
    ap.add_argument(
        "--limit-hours",
        type=float,
        default=5.0,
        help="how long a subscription that hit its usage limit is skipped for later tiers",
    )
    ap.add_argument(
        "--retry-penalty",
        type=float,
        default=150.0,
        help="queue cost added per earlier give-up (the cost of a function is about its size in bytes)",
    )
    ap.add_argument(
        "--cpu-high",
        type=float,
        default=90.0,
        help="CPU %% at which the pipeline sheds agents",
    )
    ap.add_argument(
        "--cpu-low",
        type=float,
        default=75.0,
        help="CPU %% under which it may add them again",
    )
    ap.add_argument(
        "--start-layer",
        type=int,
        default=0,
        help="the layer of --tiers new work starts at; earlier (cheaper) layers take only requeues sent to them",
    )
    ap.add_argument(
        "--cap-start",
        type=int,
        default=16,
        help="agents a subscription starts at; it grows from there",
    )
    ap.add_argument(
        "--cap-max",
        type=int,
        default=64,
        help="the most a subscription grows to unless --backend-parallel says",
    )
    ap.add_argument(
        "--backend-parallel",
        default="",
        help="agents at once per subscription, e.g. claude=32,codex=8,agy=8 (with peer layers in --tiers)",
    )
    ap.add_argument(
        "--ramp-start",
        type=int,
        default=16,
        help="agents at start (or the target, if lower); then ramp",
    )
    ap.add_argument(
        "--ramp-step",
        type=int,
        default=4,
        help="agents added or shed at a time on the way to a new count",
    )
    ap.add_argument(
        "--ramp-seconds", type=float, default=60.0, help="seconds between steps"
    )
    ap.add_argument(
        "--max-parallel",
        type=int,
        default=128,
        help="the most agents build/control.json can scale to while running (idle workers cost nothing)",
    )
    ap.add_argument(
        "--subscription-parallel",
        type=int,
        default=16,
        help="agents at once on the subscription",
    )
    ap.add_argument(
        "--subscription-timeout",
        type=float,
        default=20.0,
        help="minutes per subscription agent",
    )
    ap.add_argument(
        "--sync-minutes",
        type=float,
        default=10.0,
        help="how often to check for upstream changes (0: never)",
    )
    ap.add_argument(
        "--takeover",
        action="store_true",
        help="request the active driver to hand off and adopt its jobs",
    )
    ap.add_argument("--deep-retry", action=argparse.BooleanOptionalAction, default=True)
    ap.add_argument(
        "--deep-layer",
        type=int,
        default=-1,
        help="layer for one deep retry (-1: automatic)",
    )
    ap.add_argument("--deep-retries", type=int, default=1)
    ap.add_argument(
        "--rate-pause",
        type=float,
        default=60.0,
        help="seconds a slot rests after a rate limit",
    )
    ap.add_argument(
        "--subscription-rate-pause",
        type=float,
        default=600.0,
        help="slot rest on single-member subscription tiers",
    )
    ap.add_argument("--systemic-minutes", type=float, default=30.0)
    ap.add_argument(
        "--idle-seconds",
        type=float,
        default=120.0,
        help="empty queue wait before exiting unless --forever",
    )
    ap.add_argument(
        "--refill-seconds",
        type=float,
        default=30.0,
        help="interval for idle queue and requeue checks",
    )
    ap.add_argument("--deep-budget", type=int, default=40)
    ap.add_argument("--deep-effort", default="xhigh")
    ap.add_argument("--agent-errors", type=int, default=2, help="errors before triage")
    ap.add_argument("--continue-score", type=int, default=20)
    ap.add_argument("--continue-checks", type=int, default=15)
    for key in config.MAPS:
        ap.add_argument(
            "--" + key.replace("_", "-"),
            type=json.loads,
            default={},
            help="JSON object",
        )
    return ap


def main():
    if len(sys.argv) == 3 and sys.argv[1] == "--run-job":
        return run_child(Path(sys.argv[2]), Pipeline, parser)
    ap = parser()
    a = ap.parse_args()
    try:
        with DriverRole(REPO / "build", a.takeover) as role:
            if a.takeover:
                previous = read(role.build / "driver-defaults.json", {})
                defaults = argparse.Namespace(
                    **{k: v for k, v in previous.items() if k in vars(a)}
                )
                a = ap.parse_args(namespace=defaults)
            print(
                "Tier defaults: terra = terra:codex@local, terra@api = terra:api@local",
                flush=True,
            )
            p = Pipeline(a)
            atomic_json(
                role.build / "driver-defaults.json",
                {k: v for k, v in vars(a).items() if k != "takeover"},
            )
            Scheduler(p, role).serve()
    except (ImportError, ValueError, RuntimeError) as exc:
        ap.exit(2, str(exc) + "\\n")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
