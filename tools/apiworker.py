#!/usr/bin/env python3
"""One decompilation agent over Anthropic Messages or OpenAI Responses: the light-weight alternative to a `claude -p` process per
agent. tools/drive.py runs many of these as threads in one process (--runner api); the CPU they need is the
compiler's, not an agent harness's.

usage (one function, for trying it): python tools/apiworker.py 0x004517F0 [--model claude-haiku-5-5]
    python tools/apiworker.py 0x004517F0 --provider openai --model terra
    python tools/apiworker.py --provider openai --list-models

The agent gets AGENTS.md and dev/compiler_tips.md as its system prompt (cached), the function's packet as its first
message, and these tools, all pinned to its own function:
  read_file(path)              any file in the repository except .env and the game files
  list_dir(path)               a directory's entries
  write_file(path, content)    only under scratch/<address>/
  edit_file(path, old, new)    only under scratch/<address>/, old must occur exactly once
  check(full)                  python tools/daocheck.py scratch/<address>/candidate.cpp [--full]
  finish(result, notes)        accept (MATCH) or give up, through tools/accept.py, with the harness's own check count
The harness enforces the check budget: past it, only finish is allowed.
"""

import argparse
import json
import os
import re
import subprocess
import sys
import time
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import daodb  # noqa: E402

REPO = daodb.REPO
BELOW_NORMAL = getattr(subprocess, "BELOW_NORMAL_PRIORITY_CLASS", 0)
MODELS = {
    "haiku": "claude-haiku-5-5",
    "sonnet": "claude-sonnet-5-5",
    "opus": "claude-opus-5-5",
}
OPENAI_MODELS = {
    "terra": "gpt-6.1-terra",
    "sol": "gpt-6.1-sol",
    "astra": "gpt-6.2-astra",
    "luna": "gpt-6-luna",
}
# USD/M tokens: uncached input, output (includes reasoning), cache read, default cache write.
# Claude rates from the existing worker. OpenAI Standard, 30-minute writes, 2026-11-21:
# https://developers.openai.com/api/docs/pricing
PRICES = {
    "claude-haiku-5-5": (0.10, 0.50, 0.01, 0.125),
    "claude-sonnet-5-5": (2.0, 10.0, 0.10, 2.5),
    "claude-opus-5-5": (4.0, 20.0, 0.20, 5.0),
    "gpt-6.1-terra": (1.0, 5.0, 0.05, 1.25),
    "gpt-6.1-sol": (2.0, 10.0, 0.10, 2.5),
    "gpt-6.2-astra": (8.0, 40.0, 0.40, 10.0),
    "gpt-6-luna": (0.10, 0.50, 0.01, 0.125),
}
LABELS = {
    "claude-haiku-5-5": "Claude Haiku 5.5",
    "claude-sonnet-5-5": "Claude Sonnet 5.5",
    "claude-opus-5-5": "Claude Opus 5.5",
}

TOOLS = [
    {
        "name": "read_file",
        "description": "Read a text file of the repository (path relative to the repository root).",
        "input_schema": {
            "type": "object",
            "properties": {"path": {"type": "string"}},
            "required": ["path"],
            "additionalProperties": False,
        },
        "strict": True,
    },
    {
        "name": "list_dir",
        "description": "List a directory of the repository (path relative to the root).",
        "input_schema": {
            "type": "object",
            "properties": {"path": {"type": "string"}},
            "required": ["path"],
            "additionalProperties": False,
        },
        "strict": True,
    },
    {
        "name": "write_file",
        "description": "Write a whole file under scratch/<your address>/ (usually candidate.cpp).",
        "input_schema": {
            "type": "object",
            "properties": {"path": {"type": "string"}, "content": {"type": "string"}},
            "required": ["path", "content"],
            "additionalProperties": False,
        },
        "strict": True,
    },
    {
        "name": "edit_file",
        "description": "Replace one exact occurrence of old_text with new_text in a file under scratch/<your address>/.",
        "input_schema": {
            "type": "object",
            "properties": {
                "path": {"type": "string"},
                "old_text": {"type": "string"},
                "new_text": {"type": "string"},
            },
            "required": ["path", "old_text", "new_text"],
            "additionalProperties": False,
        },
        "strict": True,
    },
    {
        "name": "check",
        "description": "Compile scratch/<your address>/candidate.cpp and compare it with the original "
        "(tools/daocheck.py). full=true prints the whole aligned listing.",
        "input_schema": {
            "type": "object",
            "properties": {"full": {"type": "boolean"}},
            "required": ["full"],
            "additionalProperties": False,
        },
        "strict": True,
    },
    {
        "name": "finish",
        "description": 'End the task through tools/accept.py. result "match" files the candidate (it must '
        'MATCH); "giveup" records your best candidate and notes for the next agent. '
        "notes: one line on what made it match, or score, where it still differs, what "
        "you tried, what you suspect (a NAME: note if a library name cannot be right).",
        "input_schema": {
            "type": "object",
            "properties": {
                "result": {"type": "string", "enum": ["match", "giveup"]},
                "notes": {"type": "string"},
            },
            "required": ["result", "notes"],
            "additionalProperties": False,
        },
        "strict": True,
    },
]

SYSTEM_HEAD = """You decompile one function of Dragon Age: Origins (DAOrigins.exe) into C++ that compiles to exactly the
same bytes, by trial and error against a checker. Below are the project's instructions (AGENTS.md) and what is known
about the compiler (dev/compiler_tips.md). In this harness you do not run shell commands: the packet is already in
your first message, `check` runs daocheck.py on your candidate, and `finish` runs accept.py (MATCH or give-up). Write
your candidate to scratch/<address>/candidate.cpp. Be brief in your text; spend your effort on the code.

"""


def system_prompt(task=None):
    if getattr(task, "plan", None):
        return (
            task.instructions
            + "\nUse check to run the assigned checker and finish to return your verdict."
        )

    return (
        SYSTEM_HEAD
        + "# AGENTS.md\n\n"
        + (REPO / "AGENTS.md").read_text(encoding="utf-8")
        + "\n\n# dev/compiler_tips.md\n\n"
        + (REPO / "dev" / "compiler_tips.md").read_text(encoding="utf-8")
    )


def task_tools(task):
    if not getattr(task, "plan", None):
        return TOOLS
    import copy

    tools = copy.deepcopy(TOOLS)
    descriptions = dict(
        check="Run the assigned byte verifier on your scratch candidate.",
        finish="Return the candidate for coordinator verification.",
        write_file="Write an assigned scratch source or header.",
        edit_file="Replace one exact occurrence in an assigned scratch file.",
    )
    for spec in tools:
        if spec["name"] in descriptions:
            spec["description"] = descriptions[spec["name"]]
        if spec["name"] == "finish":
            spec["input_schema"]["properties"]["result"]["enum"] = [
                "verified",
                "giveup",
            ]
    return tools


def run_py(args, timeout=300):
    p = subprocess.run(
        [sys.executable] + args,
        cwd=REPO,
        capture_output=True,
        text=True,
        encoding="utf-8",
        errors="replace",
        timeout=timeout,
        creationflags=BELOW_NORMAL,
        check=False,
    )
    return (p.stdout + p.stderr).strip(), p.returncode


class Task:
    def __init__(self, addr, model, budget, scratch_output=None, label=None):
        self.label = label
        self.addr, self.model, self.budget = addr, model, budget
        self.plan = None
        if ":" in addr:
            import source_jobs

            self.plan, workspace, _, self.instructions = source_jobs.assignment(
                REPO, addr, budget
            )
            self.logical = (REPO / workspace).resolve()
        else:
            self.logical = (REPO / "scratch" / addr).resolve()
        self.scratch = self.logical
        self.trial = scratch_output is not None
        if self.trial:
            self.scratch = Path(scratch_output).resolve()
            if (
                REPO / "scratch"
            ).resolve() not in self.scratch.parents or self.scratch == self.logical:
                raise ValueError(
                    "choose a new trial directory under scratch, separate from the live candidate"
                )
            self.scratch.mkdir(parents=True, exist_ok=False)
        self.read_dirs = ("docs", "include")
        self.checks = 0
        self.finished = None
        self.notes = ""
        self.best = None

    def path(self, p, write=False):
        q = (REPO / p).resolve()
        if not q.is_relative_to(REPO.resolve()):
            raise ValueError("outside the repository")
        if q.name.lower().split(":")[0].rstrip(". ") == ".env" or q.suffix.lower() in (
            ".exe",
            ".dll",
            ".obj",
            ".pdb",
        ):
            raise ValueError("not readable")
        if self.trial and q.is_relative_to(self.logical):
            q = (self.scratch / q.relative_to(self.logical)).resolve()
        if (
            self.trial
            and not q.is_relative_to(self.scratch)
            and not any(q.is_relative_to(REPO / d) for d in self.read_dirs)
            and q != REPO / "AGENTS.md"
        ):
            raise ValueError("outside the permitted scratch and reference directories")
        if self.plan and not (
            q.is_relative_to(self.scratch)
            or any(q.is_relative_to(REPO / d) for d in ("src", "include", "docs"))
        ):
            raise ValueError("outside the assigned draft and reference directories")
        if self.plan and write:
            import source_jobs

            allowed = source_jobs.writable(self.plan)
            if self.addr.startswith("adopt:"):
                import class_edits

                allowed += [
                    class_edits.REQUEST,
                    *class_edits.read(self.scratch / class_edits.BASES, {}),
                ]
            if q not in {self.scratch / p for p in allowed}:
                raise ValueError("write outside assigned files")
        if write and not q.is_relative_to(self.scratch):
            raise ValueError("you may only write under scratch/%s/" % self.addr)
        return q

    def tool(self, name, inp):
        if self.checks >= self.budget and name not in ("finish", "read_file"):
            return (
                'Check budget used up (%d). Call finish now: "match" if the last check matched, else "giveup" with notes.'
                % self.budget,
                True,
            )
        try:
            if name == "read_file":
                t = self.path(inp["path"]).read_text(encoding="utf-8", errors="replace")
                return (
                    t
                    if len(t) < 60000
                    else t[:60000] + "\n... (cut at 60000 characters)"
                ), False
            if name == "list_dir":
                d = self.path(inp["path"])
                return "\n".join(
                    sorted(x.name + ("/" if x.is_dir() else "") for x in d.iterdir())[
                        :300
                    ]
                ), False
            if name == "write_file":
                q = self.path(inp["path"], write=True)
                q.parent.mkdir(parents=True, exist_ok=True)
                q.write_text(inp["content"], encoding="utf-8")
                return "wrote %d characters" % len(inp["content"]), False
            if name == "edit_file":
                q = self.path(inp["path"], write=True)
                t = q.read_text(encoding="utf-8")
                n = t.count(inp["old_text"])
                if n != 1:
                    return (
                        "old_text occurs %d times; it must occur exactly once" % n,
                        True,
                    )
                q.write_text(
                    t.replace(inp["old_text"], inp["new_text"]), encoding="utf-8"
                )
                return "edited", False
            if name == "check":
                self.checks += 1
                args = [
                    str(REPO / "tools" / "job_daocheck.py"),
                    str(self.scratch / "candidate.cpp"),
                ] + (["--full"] if inp.get("full") else [])
                if self.plan:
                    args = [str(REPO / "tools/source_check.py"), self.addr]
                for _ in range(
                    10
                ):  # a traceback from inside tools/ is the checker's fault (say, mid-edit): wait it out
                    out, _ = run_py(args)
                    if (
                        "Traceback (most recent call last)" not in out
                        or "tools" not in out
                    ):
                        break
                    time.sleep(30)
                else:
                    self.checks -= 1
                    return (
                        'The checker itself is failing right now (not your code). Call finish with "giveup" and the note "TOOL: checker outage".',
                        True,
                    )
                left = self.budget - self.checks
                return out[:30000] + "\n[check %d of %d%s]" % (
                    self.checks,
                    self.budget,
                    "" if left else "; budget used: call finish",
                ), False
            if name == "finish":
                if self.plan:
                    self.finished = (
                        "verified"
                        if inp["result"] in ("verified", "match")
                        else "giveup"
                    )
                    self.notes = inp["notes"]
                    return "RESULT %s %s %d" % (
                        self.addr,
                        self.finished.upper(),
                        self.checks,
                    ), False
                candidate = self.scratch / "candidate.cpp"
                annotations = re.findall(
                    r"//\s*FUNCTION:\s*(0x[0-9a-fA-F]+)",
                    candidate.read_text(encoding="utf-8"),
                )
                if [int(a, 16) for a in annotations] != [int(self.addr, 16)]:
                    return (
                        "The candidate must annotate exactly your assigned function.",
                        True,
                    )
                if self.trial:
                    out, code = run_py(
                        [
                            str(REPO / "tools" / "job_daocheck.py"),
                            str(candidate),
                            "--json",
                        ]
                    )
                    matched = False
                    if code == 0:
                        rows = json.loads(out)
                        matched = (
                            len(rows) == 1
                            and rows[0]["match"]
                            and int(rows[0]["address"], 16) == int(self.addr, 16)
                        )
                    if not matched and inp["result"] == "match":
                        return "Candidate did not match: " + out[:2000], True
                    self.notes = inp["notes"][:2000]
                    self.finished = "match" if matched else "giveup"
                    return "Trial complete.", False
                label = LABELS.get(self.model, self.model)
                if self.model in OPENAI_MODELS.values():
                    label = "openai:" + self.model
                args = [
                    str(REPO / "tools" / "accept.py"),
                    str(candidate),
                    "--model",
                    self.label or label,
                    "--checks",
                    str(self.checks),
                    "--notes",
                    inp["notes"][:2000],
                ]
                if inp["result"] == "giveup":
                    args.append("--giveup")
                out, code = run_py(args)
                if code == 0:
                    self.finished = "match" if out.startswith("MATCH:") else "giveup"
                    return (
                        out
                        + "\nDone. Reply with one line: RESULT %s %s %d, then any tool problem (short)."
                        % (self.addr, self.finished.upper(), self.checks),
                        False,
                    )
                return (
                    out + '\n(not accepted: keep working, or finish with "giveup")',
                    True,
                )
        except (
            Exception
        ) as e:  # a bad path or a tool failure goes back to the agent, not up the stack
            return "error: %s" % e, True
        return "unknown tool", True


def work(
    client,
    addr,
    name,
    size,
    model,
    budget=None,
    max_turns=60,
    effort=None,
    log=None,
    *,
    provider="anthropic",
    scratch_output=None,
    budget_usd=None,
    job_context=None,
    label=None,
):
    """Run one agent on addr (see _work); a crash comes back with its traceback, so its cause is in the log."""
    import traceback

    try:
        return _work(
            client,
            addr,
            name,
            size,
            model,
            budget,
            max_turns,
            effort,
            log,
            provider,
            scratch_output,
            budget_usd,
            job_context,
            label,
        )
    except Exception as exc:
        raise RuntimeError(traceback.format_exc()[-900:]) from exc


def prepare_packet(task, addr, job_context):
    if task.plan:
        return (task.scratch / "packet.md").read_text(encoding="utf-8")
    packet_args = [str(REPO / "tools" / "packet.py"), addr, "--out", str(task.scratch)]
    p = task.scratch / "packet.md"
    for _attempt in range(
        3
    ):  # under load packet.py can fail transiently: retry, and say why if it keeps failing
        out, code = run_py(packet_args)
        if code == 0 and p.exists():
            break
        time.sleep(3)
    else:
        raise RuntimeError("packet.py failed (exit %s): %s" % (code, out[-600:]))
    packet = p.read_text(encoding="utf-8", errors="replace")
    if job_context is not None:
        task.read_dirs += ("src",)
        # Replace just this address's history, keeping the packet builder's twins and neighbours.
        history = re.search(
            r"^## (?:Earlier attempts|Closest earlier attempt)\b", packet, re.M
        )
        examples = re.search(
            r"^## (?:Same instruction shape|Already matched)\b", packet, re.M
        )
        end = examples.start() if examples else len(packet)
        start = history.start() if history else end
        packet = (
            packet[:start].rstrip()
            + "\n"
            + Path(job_context).read_text(encoding="utf-8")
            + "\n"
            + packet[end:]
        )
        p.write_text(packet, encoding="utf-8")
    elif task.trial:
        # The packet builder can embed the filed solution and this address's earlier attempts.
        packet = re.split(
            r"^## (?:Earlier attempts|Closest earlier attempt|Same instruction shape|Already matched)\b",
            packet,
            maxsplit=1,
            flags=re.M,
        )[0]
        packet = re.sub(
            r"```cpp\n(?:(?!```).)*?//\s*FUNCTION:\s*" + re.escape(addr) + r"\b.*?```",
            "[target example withheld]",
            packet,
            flags=re.I | re.S,
        )
        p.write_text(packet, encoding="utf-8")
    return packet


def _work(
    client,
    addr,
    name,
    size,
    model,
    budget,
    max_turns,
    effort,
    log,
    provider,
    scratch_output,
    budget_usd,
    job_context=None,
    label=None,
):
    """Run one agent on addr. Returns dict(result_text, cost_usd, usage, turns, finished, checks)."""
    model = resolve_openai(model) if provider == "openai" else MODELS.get(model, model)
    budget = budget or (25 if size <= 200 else 40)
    task = Task(addr, model, budget, scratch_output, label)
    packet = prepare_packet(task, addr, job_context)
    first = (
        "Your function is %s (%s, %d bytes). Check budget: %d. Its packet follows; the starter candidate is at "
        "scratch/%s/candidate.cpp.\n\n%s" % (addr, name, size, budget, addr, packet)
    )
    if task.plan:
        first = task.instructions + "\n\n" + packet
    messages = [{"role": "user", "content": first}]
    if provider == "openai":
        return openai_loop(client, task, messages, effort, max_turns, log, budget_usd)
    system = [
        {
            "type": "text",
            "text": system_prompt(task),
            "cache_control": {"type": "ephemeral"},
        }
    ]
    usage = dict(
        input_tokens=0,
        output_tokens=0,
        cache_read_input_tokens=0,
        cache_creation_input_tokens=0,
    )
    text, turns = "", 0
    kw = {}
    if effort:
        kw["output_config"] = {"effort": effort}
    import anthropic

    while turns < max_turns:
        turns += 1
        resp = None
        for attempt in range(
            8
        ):  # a rate limit or overload costs time, not the agent's progress: wait, same request
            try:
                resp = client.messages.create(
                    model=model,
                    max_tokens=16000,
                    system=system,
                    tools=task_tools(task),
                    messages=messages,
                    cache_control={"type": "ephemeral"},
                    **kw,
                )
                break
            except anthropic.BadRequestError as e:
                text = "API error (bad request): %s" % e.message
                break
            except anthropic.RateLimitError as e:
                text = "API error: %s" % getattr(e, "message", e)
                if "credit" in text.lower():
                    break
                time.sleep(min(120, 15 * (attempt + 1)))
            except anthropic.APIStatusError as e:
                text = "API error: %s" % getattr(e, "message", e)
                if e.status_code < 500:
                    break
                time.sleep(min(120, 15 * (attempt + 1)))
            except anthropic.APIConnectionError as e:
                text = "API error: %s" % e
                time.sleep(min(120, 15 * (attempt + 1)))
        if resp is None:
            break
        for k in usage:
            usage[k] += getattr(resp.usage, k, 0) or 0
        messages.append({"role": "assistant", "content": resp.content})
        text = "\n".join(b.text for b in resp.content if b.type == "text") or text
        if resp.stop_reason == "refusal":
            text += "\n(refused)"
            break
        calls = [b for b in resp.content if b.type == "tool_use"]
        if not calls:
            if task.finished:
                break
            messages.append(
                {
                    "role": "user",
                    "content": "You have not called finish yet. Continue, or call finish.",
                }
            )
            continue
        results = []
        for b in calls:
            r, err = task.tool(b.name, b.input)
            results.append(
                {
                    "type": "tool_result",
                    "tool_use_id": b.id,
                    "content": r,
                    "is_error": err,
                }
            )
        messages.append({"role": "user", "content": results})
    p = PRICES.get(model, (0, 0, 0, 0))
    cost = (
        None
        if model not in PRICES
        else (
            usage["input_tokens"] * p[0]
            + usage["output_tokens"] * p[1]
            + usage["cache_read_input_tokens"] * p[2]
            + usage["cache_creation_input_tokens"] * p[3]
        )
        / 1e6
    )
    if (task.trial or task.plan) and task.finished:
        text = "RESULT %s %s %d" % (addr, task.finished.upper(), task.checks)
    return dict(
        result_text=text,
        cost_usd=cost,
        usage=usage,
        turns=turns,
        finished=task.finished,
        checks=task.checks,
        notes=task.notes,
    )


def resolve_openai(name):
    model = OPENAI_MODELS.get(name, name)
    if not re.fullmatch(r"gpt-[A-Za-z0-9][\w.-]*", model):
        raise ValueError("unknown OpenAI model " + name)
    return model


def openai_client(key):
    if not key:
        raise ValueError("add OPENAI_API_KEY to the repository .env")
    from openai import OpenAI

    return OpenAI(api_key=key, max_retries=0)


def openai_catalog(client):
    import openai

    try:
        return sorted(m.id for m in client.with_options(max_retries=3).models.list())
    except openai.APIError as exc:
        # Authentication errors can echo part of a key. Never log the raw error or request.
        raise ValueError(
            "OpenAI models.list failed (%s, HTTP %s)"
            % (type(exc).__name__, getattr(exc, "status_code", "unavailable"))
        ) from None


def openai_charge(usage, total, model):
    details = usage.input_tokens_details
    read = details.cached_tokens
    written = getattr(details, "cache_write_tokens", 0) or 0
    plain = usage.input_tokens - read - written
    total["input_tokens"] += plain
    total["cache_read_input_tokens"] += read
    total["cache_creation_input_tokens"] += written
    total["output_tokens"] += usage.output_tokens
    if model not in PRICES:
        return None
    ip, op, rp, wp = PRICES[model]
    long = usage.input_tokens > 272000
    return (
        (plain * ip + read * rp + written * wp) * (2 if long else 1)
        + usage.output_tokens * op * (1.5 if long else 1)
    ) / 1e6


def openai_request(client, params, log):
    import openai

    for attempt in range(8):
        delay = min(120, 2 ** (attempt + 1))
        try:
            return client.responses.create(**params), ""
        except openai.APIConnectionError:
            report = "API error: OpenAI connection failed"
        except openai.APIStatusError as exc:
            body = exc.body if isinstance(exc.body, dict) else {}
            reason = str(exc.code or body.get("type") or "").lower()
            if (
                exc.status_code == 402
                or reason
                in (
                    "insufficient_quota",
                    "billing_hard_limit_reached",
                    "billing_not_active",
                    "billing_limit_exceeded",
                    "usage_limit_reached",
                    "quota_exceeded",
                )
                or re.search(
                    r"insufficient quota|exceeded your current quota|credits? (?:are )?depleted|credit balance",
                    exc.message,
                    re.I,
                )
            ):
                return None, "rate limited: openai usage limit: credits are depleted"
            if exc.status_code == 429:
                try:
                    headers = exc.response.headers
                    delay = max(
                        0,
                        float(headers["retry-after-ms"]) / 1000
                        if "retry-after-ms" in headers
                        else float(headers.get("retry-after", delay)),
                    )
                except ValueError:
                    pass
                report = "rate limited: openai usage limit: HTTP 429, wait %g s" % delay
                if log:
                    log(report)
                if delay > 120:
                    return None, report
            else:
                report = "API error: OpenAI HTTP %d" % exc.status_code
                if re.fullmatch("[a-z_]{1,60}", reason):
                    report += " (" + reason + ")"
                if exc.status_code < 500:
                    return None, report
        if attempt < 7:
            time.sleep(delay)
    return None, report


def openai_loop(client, task, messages, effort, max_turns, log, budget_usd):
    tools = [
        dict(
            type="function",
            name=t["name"],
            description=t["description"],
            parameters=t["input_schema"],
            strict=t["strict"],
        )
        for t in task_tools(task)
    ]
    prefix = dict(
        type="input_text",
        text=system_prompt(task),
        prompt_cache_breakpoint={"mode": "explicit"},
    )
    params = dict(
        model=task.model,
        tools=tools,
        max_output_tokens=16000,
        service_tier="default",
        input=[{"role": "developer", "content": [prefix]}, *messages],
    )
    if effort:
        params["reasoning"] = {"effort": effort}
    usage = dict(
        input_tokens=0,
        cache_read_input_tokens=0,
        cache_creation_input_tokens=0,
        output_tokens=0,
    )
    if budget_usd is not None and task.model not in PRICES:
        raise ValueError("a dollar budget requires a price for " + task.model)
    cost, turns, text = (0.0 if task.model in PRICES else None), 0, ""
    while turns < max_turns:
        if budget_usd is not None and cost >= budget_usd:
            text = "Stopped at the trial spending limit."
            break
        if turns == max_turns - 1:
            # Reserve the final turn for filing the result and the agent's notes.
            params["tool_choice"] = {"type": "function", "name": "finish"}
        resp, error = openai_request(client, params, log)
        if error:
            text = error
            break
        turns += 1
        if resp.usage:
            charge = openai_charge(resp.usage, usage, task.model)
            if charge is not None:
                cost += charge
        if resp.status != "completed":
            code = resp.error.code if resp.error else resp.status
            text = (
                "rate limited: openai usage limit: HTTP 429"
                if code == "rate_limit_exceeded"
                else "API error: OpenAI response " + code
            )
            break
        if any(
            c.type == "refusal"
            for item in resp.output
            if item.type == "message"
            for c in item.content
        ):
            text = "(refused)"
            break
        outputs = []
        for call in resp.output:
            if call.type != "function_call":
                continue
            try:
                result, err = task.tool(call.name, json.loads(call.arguments))
            except ValueError:
                result, err = "Invalid JSON tool arguments.", True
            outputs.append(
                dict(
                    type="function_call_output",
                    call_id=call.call_id,
                    output=("Tool error: " if err else "") + result,
                )
            )
            if task.finished:
                break
        if task.finished:
            text = "RESULT %s %s %d" % (task.addr, task.finished.upper(), task.checks)
            break
        text = resp.output_text or text
        # The response ID preserves assistant reasoning and function calls along with the initial instructions.
        params["previous_response_id"] = resp.id
        params["input"] = outputs or [
            {"role": "user", "content": "Continue, or call finish."}
        ]
    return dict(
        result_text=text,
        cost_usd=cost,
        usage=usage,
        turns=turns,
        finished=task.finished,
        checks=task.checks,
        notes=getattr(task, "notes", ""),
    )


def main():
    ap = argparse.ArgumentParser(
        description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter
    )
    ap.add_argument("address", nargs="?")
    ap.add_argument("--provider", choices=("anthropic", "openai"), default="anthropic")
    ap.add_argument(
        "--list-models",
        action="store_true",
        help="list the models the OpenAI key can access",
    )
    ap.add_argument("--model", help="model ID or tier alias (defaults: haiku / terra)")
    ap.add_argument("--effort")
    ap.add_argument(
        "--scratch-output",
        help="fresh trial directory under scratch/; verify locally, skip filing",
    )
    ap.add_argument(
        "--budget-usd",
        type=float,
        help="OpenAI trial: stop before another turn after this cost",
    )
    ap.add_argument(
        "--budget", type=int, help="daocheck runs allowed for this function"
    )
    ap.add_argument(
        "--job-context",
        help="include coordinator retry notes in a scratch-only worker job",
    )
    ap.add_argument(
        "--json", action="store_true", help="emit one machine-readable run summary"
    )
    a = ap.parse_args()
    if a.job_context and not a.scratch_output:
        ap.error("--job-context requires --scratch-output")
    sys.path.insert(0, str(REPO / "tools"))
    from drive import dotenv

    env = dotenv(REPO / ".env")
    if not a.address and not a.list_models:
        ap.error("provide a function address or --list-models")
    if a.provider == "openai":
        try:
            client = openai_client(
                env.get("OPENAI_API_KEY") or os.getenv("OPENAI_API_KEY")
            )
            if a.list_models:
                ids = openai_catalog(client)
                print("\n".join(ids))
                for tier, model in OPENAI_MODELS.items():
                    print(
                        "%s -> %s (%s)"
                        % (tier, model, "available" if model in ids else "missing")
                    )
                return 0
            model = resolve_openai(a.model or "terra")
        except (ImportError, ValueError) as exc:
            ap.exit(2, str(exc) + "\n")
    else:
        if a.list_models or a.budget_usd is not None:
            ap.error("--list-models and --budget-usd require --provider openai")
        import anthropic

        key = os.environ.get("ANTHROPIC_API_KEY") or env.get("ANTHROPIC_API_KEY")
        client = anthropic.Anthropic(api_key=key, max_retries=5)
        model = a.model or "haiku"
    addr = "0x%08X" % int(a.address, 16)
    t = daodb.table().get(int(addr, 16), {})
    t0 = time.time()
    r = work(
        client,
        addr,
        t.get("name", ""),
        daodb.extent(int(addr, 16)) or 0,
        model,
        effort=a.effort,
        budget=a.budget,
        job_context=a.job_context,
        provider=a.provider,
        scratch_output=a.scratch_output,
        budget_usd=a.budget_usd,
        log=lambda m: print(m, file=sys.stderr, flush=True),
    )
    if a.json:
        print(
            json.dumps(
                dict(r, address=addr, model=model, seconds=round(time.time() - t0, 2))
            )
        )
        return 0 if r["finished"] else 1
    charge = "cost unknown" if r["cost_usd"] is None else "$%.4f" % r["cost_usd"]
    print(
        "%s %s checks=%d turns=%d %s %.0fs"
        % (addr, r["finished"], r["checks"], r["turns"], charge, time.time() - t0)
    )
    print(r["usage"])
    print(r["result_text"][:1500])
    if a.provider == "openai" and not r["finished"]:
        return 1


if __name__ == "__main__":
    raise SystemExit(main())
