"""Verify a VM reply in a new local scratch directory and file it using the coordinator's checker."""

import json
import math
import re
import subprocess
import sys
import tempfile
import time
from pathlib import Path

import daodb

ANNOT = re.compile(r"//\s*FUNCTION:\s*(0x[0-9a-fA-F]+)")


def context(repo, addr):
    # Only this function's history crosses the wire. The VM never maintains a claims/attempts database.
    log = repo / "build/attempts.jsonl"
    notes = []
    if log.exists():
        with log.open(encoding="utf-8") as f:
            for line in f:
                if addr in line:
                    r = json.loads(line)
                    if r["address"] == addr:
                        notes.append(
                            "- {result}, {model}, score {score} after {checks} checks: {notes}".format(
                                **r
                            )
                        )
    best = repo / "build/attempts" / (addr + ".cpp")
    history = (
        "\n## Earlier attempts (hypotheses, not facts)\n" + "\n".join(notes)
        if notes
        else ""
    )
    if best.exists():
        history += (
            "\n## Closest earlier attempt (start from it)\n\n```cpp\n"
            + best.read_text(errors="replace")
            + "\n```\n"
        )
    return history


def tool(repo, name, *args):
    return subprocess.run(
        [sys.executable, str(repo / "tools" / (name + ".py")), *map(str, args)],
        cwd=repo,
        capture_output=True,
        text=True,
        encoding="utf-8",
        errors="replace",
        timeout=600,
        check=False,
    )


def check(repo, folder, addr, filename, code):
    if not isinstance(code, str) or [int(a, 16) for a in ANNOT.findall(code)] != [
        int(addr, 16)
    ]:
        raise ValueError("wrong or missing candidate annotation")
    path = folder / filename
    path.write_text(code, encoding="utf-8")
    p = tool(
        repo,
        "job_daocheck" if (folder / ".class-bases.json").exists() else "daocheck",
        path,
        "--json",
    )
    # An early give-up can have only a starter. A checker traceback is an infrastructure failure.
    if (p.returncode == 2 and p.stdout.startswith("COMPILE ERROR")) or (
        p.returncode == 1
        and p.stdout.startswith("NOT FOUND")
        and p.stdout.rstrip().endswith("[]")
    ):
        return path, dict(match=False, score=None)
    rows = json.loads(p.stdout)
    if (
        len(rows) != 1
        or int(rows[0]["address"], 16) != int(addr, 16)
        or type(rows[0]["match"]) is not bool
        or p.returncode != int(not rows[0]["match"])
    ):
        raise ValueError("invalid local checker verdict")
    return path, rows[0]


def run(
    remote,
    addr,
    model,
    effort,
    budget,
    timeout,
    *,
    trial=False,
    repo=None,
    runner="api",
    provider="openai",
    key_env=None,
    member=None,
):
    repo = repo or daodb.REPO
    start = time.perf_counter()
    row = dict(
        result="error", report="", score=None, checks=0, cost_usd=0, auth="vm", turns=0
    )
    try:
        import class_edits

        bases = class_edits.function_bases(repo, addr)
        pins = (
            class_edits.dispatch_hashes(repo)
            if (repo / "build/consolidate").is_dir()
            else {}
        )
        dispatch = {"class_bases": bases} if bases else {}
        r = remote.run(
            **dispatch,
            address=addr,
            model=model,
            effort=effort,
            budget=budget,
            timeout=timeout,
            context=None if trial else context(repo, addr),
            runner=runner,
            provider=provider,
            key_env=key_env,
        )
        if (
            r["address"] != addr
            or r["model"] != model
            or r.get("runner", "api") != runner
            or r.get("provider", "openai") != provider
        ):
            raise ValueError("wrong VM function or model")
        usd, worker = r["cost_usd"], r["worker_seconds"]
        numbers = [worker, usd]
        if usd is None and runner == "api":
            from apiworker import MODELS, PRICES

            if MODELS.get(model, model) not in PRICES:
                numbers = [worker]
        if not all(
            type(v) in (int, float) and math.isfinite(v) and v >= 0 for v in numbers
        ):
            raise ValueError("invalid VM accounting")
        u = r["usage"]
        row.update(
            cost_usd=usd,
            worker_seconds=worker,
            turns=r["turns"],
            checks=r["checks"],
            input_tokens=u.get("input_tokens"),
            output_tokens=u.get("output_tokens"),
            cache_read=u.get("cache_read_input_tokens"),
            cache_write=u.get("cache_creation_input_tokens"),
        )
        if r.get("rate_limit"):
            row["vm_rate_limit"] = r["rate_limit"]
        if not r["finished"]:
            if r["result_text"].startswith("rate limited:"):
                row["report"] = r["result_text"]
                reset = r.get("reset_at")
                if isinstance(reset, (float, int)) and math.isfinite(reset):
                    row["reset_at"] = reset
                return row
            row.update(transport_error=False, report="VM agent ended without RESULT")
            return row
        if (
            type(r["checks"]) is not int
            or not 0 <= r["checks"] <= budget
            or r["finished"] not in ("match", "giveup")
            or r["result_text"]
            != "RESULT %s %s %d" % (addr, r["finished"].upper(), r["checks"])
            or not isinstance(r["notes"], str)
        ):
            raise ValueError("inconsistent VM RESULT")
        root = repo / "scratch/vm-results" / addr
        root.mkdir(parents=True, exist_ok=True)
        folder = Path(tempfile.mkdtemp(dir=root))
        row.update(scratch=folder.relative_to(repo).as_posix(), notes=r["notes"][:2000])
        changes = r.get("class_edits", {})
        if changes:
            if not isinstance(changes, dict):
                raise ValueError("invalid VM class proposal")
            bases = class_edits.returned_bases(bases, changes, pins)
            class_edits.checkout(folder, bases)
            for rel, edit in changes.items():
                if (
                    rel in bases
                    and isinstance(edit, dict)
                    and edit.get("base") == bases[rel]
                    and edit.get("base_hash") == class_edits.digest(bases[rel].encode())
                    and isinstance(edit.get("edited"), str)
                ):
                    class_edits.jobs.put(folder / rel, edit["edited"].encode())
                # The locked review records any invalid proposal and its reason on the attempt.
            pin = repo / "build/vm-returns" / addr / (folder.name + ".json")
            class_edits.jobs.put(
                pin, class_edits.encode(dict(changes=changes, bases=bases))
            )
        path, v = check(repo, folder, addr, "candidate.cpp", r["candidate"])
        if r["finished"] == "match" and not v["match"] and not changes:
            raise ValueError("VM MATCH failed the local check")
        if r.get("best") and not v["match"] and r["best"] != r["candidate"]:
            other, bv = check(repo, folder, addr, "remote-best.cpp", r["best"])
            if bv["match"] or (
                bv["score"] is not None
                and (v["score"] is None or bv["score"] < v["score"])
            ):
                path, v = other, bv
        result = "match" if v["match"] else "giveup"
        if not trial:
            args = [
                path,
                "--model",
                ("route:" + member) if member else "vm:" + model,
                "--checks",
                r["checks"],
                "--notes=" + row["notes"],
            ]
            if changes:
                args += ["--class-result", pin]
            if result == "giveup" and not (changes and r["finished"] == "match"):
                args.append("--giveup")
            accepted = tool(repo, "accept", *args)
            if accepted.returncode or not (
                accepted.stdout.startswith("MATCH:")
                or "recorded the give-up" in accepted.stdout
            ):
                raise ValueError("local accept failed")
            result = "match" if accepted.stdout.startswith("MATCH:") else "giveup"
        row.update(
            result=result,
            score=0 if result == "match" else v["score"],
            report=accepted.stdout.strip()
            if changes and not trial
            else r["result_text"],
        )
    except Exception as exc:
        # Tool subprocess exceptions can include their command line. Only report controlled diagnostics.
        from cloud.remote import RemoteError

        reason = (
            str(exc)
            if isinstance(exc, (RemoteError, ValueError))
            else type(exc).__name__
        )
        row["transport_error"] = True
        row["report"] = "VM job error: " + reason[:250]
    finally:
        row["seconds"] = round(time.perf_counter() - start, 3)
        if "worker_seconds" in row:
            row["overhead_seconds"] = round(row["seconds"] - row["worker_seconds"], 3)
    return row
