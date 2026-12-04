"""Validation for the driver's CLI defaults and live control document."""

import json
import math
import re
from typing import NamedTuple

EFFORTS = {"low", "medium", "high", "xhigh", "max"}
KINDS = {
    "class",
    "adopt",
    "decompile",
    "retry",
    "rename",
    "fix-names",
    "continue",
    "deep",
    "escalate",
}
STARTUP = {"takeover", "control", "only", "batch_worker"}
EXTRA = dict(pause=False, stop=False, handoff=False, caps={}, max={}, available=[])
MAPS = ("kind_efforts", "layer_efforts", "kind_budgets", "layer_budgets")


DEFAULT_HOSTS = {"vm": "dao-worker-1"}
RUNNERS = {"codex", "claude", "agy", "api"}
HOST = r"[a-z][a-z0-9-]{0,61}[a-z0-9]|[a-z]"
ALIASES = {
    "vm": "api@vm",
    "openai": "api@local",
    "gemini-api": "gemini-api@local",
    **{k: k + "@local" for k in ("agy", "claude", "codex")},
}


# OpenAI models through the Codex CLI on the logged-in ChatGPT account (the user, 2026-11-19): a tier name that is an
# alias here or a `gpt-` slug runs as `codex exec`; everything else about the pipeline is the same.
CODEX_ALIASES = {
    "terra": "gpt-6.1-terra",
    "sol": "gpt-6.1-sol",
    "luna": "gpt-6-luna",
    "astra": "gpt-6.2-astra",
}
# Gemini through the Antigravity CLI (`agy -p`) on the logged-in Google account (the user, 2026-11-19: the fallback
# if ChatGPT's limits run out). Its headless mode allows only exact command lines and exact file paths, so each agent
# gets its own allow-list: its packet, its checks, its two files, and one fixed accept.py line reading result.json.
AGY_ALIASES = {
    "hydrogen": "gemini-4-hydrogen",
    "neon": "gemini-4-neon",
    "argon": "gemini-4-argon",
    "flash": "gemini-3.8-flash",
}


GEMINI_API = {
    "hydrogen-api": "gemini-4-hydrogen",
    "neon-api": "gemini-4-neon",
    "argon-api": "gemini-4-argon",
}


def gemini_api_model(model):
    """The Gemini API model for a tier's model ('neon-api' -> 'gemini-4-neon'), or None."""
    return GEMINI_API.get(model)


def agy_model(model, effort=None):
    """The Antigravity model id for a tier's model ('hydrogen', effort 'high' -> 'gemini-4-hydrogen-high'), or None."""
    base = AGY_ALIASES.get(model) or (model if model.startswith("gemini-") else None)
    if not base:
        return None
    return (
        base
        if base.rsplit("-", 1)[-1] in ("low", "medium", "high", "xhigh")
        else "%s-%s" % (base, effort or "medium")
    )


def codex_model(model):
    """The Codex slug for a tier's model, or None for a Claude model."""
    if model.endswith(("@api", "@vm")):
        return None
    return CODEX_ALIASES.get(model) or (model if model.startswith("gpt-") else None)


def vm_target(value):
    """VM instance in the original zone, or zone/instance for another location."""
    if not isinstance(value, str):
        raise ValueError("expected an instance name or zone/instance")
    zone, sep, name = value.rpartition("/")
    if not re.fullmatch(HOST, name) or (sep and not re.fullmatch(HOST, zone)):
        raise ValueError("invalid VM instance or zone")
    return zone or "us-central1-a", name


def backend(name):
    return ALIASES.get(name, name)


def valid_backend(name):
    runner, _, host = backend(name).partition("@")
    return runner in RUNNERS | {"gemini-api"} and re.fullmatch(HOST, host)


def split_effort(member):
    name, sep, effort = member.rpartition(":")
    return (name, effort) if sep and effort in EFFORTS else (member, None)


def resolve(member, subscription=True):
    name, effort = split_effort(member)
    left, at, host = name.partition("@")
    model, colon, runner = left.partition(":")
    if not re.fullmatch(r"[A-Za-z0-9][\w.-]*", model) or (
        at and not re.fullmatch(HOST, host)
    ):
        raise ValueError("invalid tier member " + member)
    gpt = codex_model(model)
    gemini = AGY_ALIASES.get(model) or (model if model.startswith("gemini-") else None)
    anthropic = model in ("sonnet", "haiku", "opus") or model.startswith("claude-")
    if colon and runner not in RUNNERS:
        raise ValueError("unknown runner " + runner)
    if not colon and host in ("api", "vm"):
        runner = "api"
        host = "local" if host == "api" else host
    host = host or "local"
    if not runner:
        runner = (
            "codex"
            if gpt
            else "agy"
            if gemini
            else "gemini-api"
            if model in GEMINI_API
            else ("claude" if subscription else "api")
            if anthropic
            else None
        )
    if not runner or host == "api":
        raise ValueError("unknown model or host in " + member)
    provider = None
    slug = gpt or gemini or GEMINI_API.get(model) or model
    if runner == "api":
        if anthropic:
            provider = "anthropic"
        else:
            from apiworker import resolve_openai

            slug, provider = resolve_openai(model), "openai"
    if runner == "gemini-api" and host != "local":
        raise ValueError("legacy Gemini API requires local host")
    return Route(name, model, runner, host, slug, provider, effort)


class Route(NamedTuple):
    name: str
    model: str
    runner: str
    host: str
    slug: str
    provider: str | None
    effort: str | None

    @property
    def backend(self):
        return self.runner + "@" + self.host

    @property
    def account(self):
        return self.provider or self.runner


def integer(value, minimum=0):
    if type(value) is not int or value < minimum:
        raise ValueError("expected an integer >= %d" % minimum)
    return value


def backend_caps(value):
    if type(value) is not dict or any(not valid_backend(k) for k in value):
        raise ValueError("expected a map of backend names to counts")
    return {k: integer(v) for k, v in value.items()}


def validate(key, value, default):
    if key == "work":
        import work_id

        if not isinstance(value, str) or value not in work_id.WORK:
            raise ValueError("unknown work selection")
        return value
    if key == "backend_parallel":
        if isinstance(value, str):
            items = value.split(",") if value else []
            pairs = {}
            for item in items:
                name, _, count = item.strip().partition("=")
                if not count.isdecimal() or name in pairs:
                    raise ValueError("expected backend=count")
                pairs[name] = int(count)
            value = pairs
        return backend_caps(value)
    if key in ("caps", "max"):
        return backend_caps(value)
    if key == "available":
        if type(value) is not list or any(
            type(v) is not str or not valid_backend(v) for v in value
        ):
            raise ValueError("expected an array of backend names")
        return sorted(set(value))
    if key in MAPS:
        if type(value) is not dict:
            raise ValueError("expected an object")
        for k, v in value.items():
            if not (
                (key.startswith("kind") and k in KINDS)
                or (key.startswith("layer") and re.fullmatch(r"0|[1-9][0-9]*", k))
            ):
                raise ValueError("unknown kind or invalid layer number")
            if key.endswith("efforts"):
                if type(v) is not str or v not in EFFORTS:
                    raise ValueError("invalid effort")
            else:
                integer(v, 1)
        return value
    if key == "hosts":
        if not isinstance(value, dict) or any(
            k in ("local", "api") or not re.fullmatch(HOST, k) for k in value
        ):
            raise ValueError("expected host aliases mapped to VM instance names")
        if len({vm_target(v) for v in value.values()}) != len(value):
            raise ValueError("duplicate VM instance")
        return value
    if key == "tiers":
        if not isinstance(value, str):
            raise ValueError("expected tiers string")
        for layer in value.split(","):
            for member in layer.split("|"):
                resolve(member)
        return value
    if key == "api_key_env":
        if not isinstance(value, str) or not re.fullmatch(
            r"[A-Za-z_][A-Za-z_0-9]*", value
        ):
            raise ValueError("expected an environment variable name")
    elif key in ("effort", "deep_effort"):
        if type(value) is not str or value not in (
            EFFORTS | ({""} if key == "effort" else set())
        ):
            raise ValueError("invalid effort")
    elif key == "keys":
        if value not in ("round-robin", "failover"):
            raise ValueError("expected round-robin or failover")
    elif type(default) is bool:
        if type(value) is not bool:
            raise ValueError("expected true or false")
    elif type(default) is int:
        positive = {
            "breaker_window",
            "ramp_step",
            "per_key",
            "systemic",
            "deep_budget",
            "agent_errors",
        }
        return integer(value, -1 if key == "deep_layer" else int(key in positive))
    elif type(default) is float:
        if type(value) not in (int, float) or not math.isfinite(value) or value < 0:
            raise ValueError("expected a finite nonnegative number")
        if (
            key
            in (
                "subscription_timeout",
                "breaker_pause",
                "hours",
                "limit_hours",
                "sync_minutes",
                "systemic_minutes",
                "rate_pause",
                "subscription_rate_pause",
                "refill_seconds",
                "idle_seconds",
                "ramp_seconds",
            )
            and value > 10**7
        ):
            raise ValueError("interval exceeds supported clock range")
        if (
            key.startswith("cpu_")
            and value > 100
            or key == "breaker_rate"
            and value > 1
            or key in ("subscription_timeout", "ramp_seconds", "refill_seconds")
            and value == 0
        ):
            raise ValueError("out of range")
    return value


def check_hosts(values):
    hosts = set(values.get("hosts", DEFAULT_HOSTS)) | {"local"}
    for group in values["tiers"].split(","):
        for member in group.split("|"):
            if resolve(member).host not in hosts:
                raise ValueError("undefined host in " + member)


class Settings:
    def __init__(self, args):
        self.local_only = getattr(args, "batch_worker", False)
        self.defaults = {
            k: validate(k, v, v)
            for k, v in {**vars(args), **EXTRA}.items()
            if k not in STARTUP
        }
        check_hosts(self.defaults)
        self.current = dict(self.defaults)
        self.errors = set()
        self.overrides = {}

    def warn(self, key, message):
        issue = (key, message)
        if issue not in self.errors:
            self.errors.add(issue)
            print("control: ignored %s (%s)" % issue, flush=True)

    def read(self, path):
        try:
            raw = json.loads(path.read_text(encoding="utf-8-sig"))
            if not isinstance(raw, dict):
                raise ValueError("expected a JSON object")
        except FileNotFoundError:
            raw = {}
        except (OSError, ValueError, RecursionError) as exc:
            self.warn("document", str(exc))
            return {}
        overrides = {}
        for spelling, value in raw.items():
            key = spelling.replace("-", "_")
            if key not in self.defaults:
                self.warn(spelling, "unknown or startup-only key")
                continue
            try:
                overrides[key] = validate(key, value, self.defaults[key])
            except (ValueError, TypeError, OverflowError) as exc:
                self.warn(spelling, str(exc))
                if key in self.overrides:
                    overrides[key] = self.overrides[key]
        values = {**self.defaults, **overrides}
        try:
            check_hosts(values)
            if self.local_only and any(
                resolve(m).host != "local"
                for g in values["tiers"].split(",")
                for m in g.split("|")
            ):
                raise ValueError("batch workers require local runners")
        except ValueError as exc:
            self.warn("hosts/tiers", str(exc))
            for k in ("hosts", "tiers"):
                values[k] = self.current[k]
                overrides.pop(k, None)
                if k in self.overrides:
                    overrides[k] = self.overrides[k]
        for lo, hi in [("cpu_low", "cpu_high"), ("min", "max_size")]:
            if values[lo] > values[hi]:
                self.warn(lo + "/" + hi, "lower bound exceeds upper bound")
                for k in (lo, hi):
                    values[k] = self.current[k]
                    overrides.pop(k, None)
                    if k in self.overrides:
                        overrides[k] = self.overrides[k]
        changes = {
            k: (self.current[k], v) for k, v in values.items() if v != self.current[k]
        }
        self.current, self.overrides = values, overrides
        for k, (old, new) in changes.items():
            print("control: %s: %s -> %s" % (k.replace("_", "-"), old, new), flush=True)
        return changes
