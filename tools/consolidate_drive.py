#!/usr/bin/env python3
"""Mechanical consolidation, recheck and adoption. Agent jobs run through tools/drive.py.

usage: python tools/consolidate_drive.py script [--limit N]      the script pass (no model): every complete class in
                                                                  hierarchy order, consolidated where it verifies
       python tools/consolidate_drive.py status                  what the log says so far

Script pass: `tools/hierarchy.py --order` lists complete classes, bases before derived classes. For each one with
matched functions, `tools/consolidate_class.py <Class>` builds its header and class .cpp and runs the 4-part class
check (functions, vftables, RTTI, size); only on a full pass does it replace the class's function files (staged in
git; the decompilation pipeline's next commit carries it). A class that fails is left as it is, with its draft and
classcheck.json under build/consolidate/<Class>/, for the agent pass. One line per class in
build/consolidate/log.jsonl. Sequential, since the tool stages files in git while the pipeline commits too.
"""

import argparse
import collections
import datetime
import json
import subprocess
import sys
import time
from pathlib import Path

REPO = Path(__file__).resolve().parent.parent
LOG = REPO / "build" / "consolidate" / "log.jsonl"
LOW = getattr(subprocess, "BELOW_NORMAL_PRIORITY_CLASS", 0)


def done_classes():
    out = {}
    if LOG.exists():
        for line in LOG.read_text(encoding="utf-8").splitlines():
            try:
                r = json.loads(line)
                out[r["class"]] = r
            except (ValueError, KeyError):
                pass
    return out


def safe_dir(cls):
    return (
        cls.replace("::", "__")
        .replace("<", "_")
        .replace(">", "_")
        .replace(",", "_")
        .replace(" ", "")
    )


def one(cls):
    for attempt in range(3):
        t0 = time.time()
        r = subprocess.run(
            [sys.executable, str(REPO / "tools" / "consolidate_class.py"), cls],
            cwd=REPO,
            capture_output=True,
            text=True,
            timeout=1800,
            creationflags=LOW,
            check=False,
        )
        out = (r.stdout + r.stderr).strip()
        if "index.lock" in out and attempt < 2:
            time.sleep(10)  # the pipeline is committing: try again
            continue
        rep = {}
        p = REPO / "build" / "consolidate" / safe_dir(cls) / "classcheck.json"
        try:
            rep = json.loads(p.read_text(encoding="utf-8"))
        except (OSError, ValueError):
            pass
        funcs = rep.get("functions") or {}
        return dict(
            cls=cls,
            status="replaced" if r.returncode == 0 else "failed",
            verified=bool(rep.get("verified")),
            compile=(rep.get("compile") or {}).get("status"),
            functions=funcs.get("status")
            if isinstance(funcs, dict)
            else str(funcs)[:40],
            summary=out.splitlines()[0][:200] if out else "",
            seconds=round(time.time() - t0),
        )
    return dict(cls=cls, status="failed", summary="git index locked three times")


def script_pass(limit=None):
    order = subprocess.run(
        [sys.executable, str(REPO / "tools" / "hierarchy.py"), "--order"],
        cwd=REPO,
        capture_output=True,
        text=True,
        timeout=1800,
        check=False,
    ).stdout.splitlines()
    seen = done_classes()
    # real classes only: a vftable, a base, or a known layout (a namespace of free functions is not a class)
    sys.path.insert(0, str(REPO / "tools"))
    import daodb

    h = json.loads(
        (REPO / "build" / "out" / "hierarchy.json").read_text(encoding="utf-8")
    )
    layouts = set(daodb.structs())

    def is_class(c):
        e = h.get(c) or {}
        return bool(e.get("vftables") or e.get("bases") or c in layouts)

    todo = [
        c.strip()
        for c in order
        if c.strip()
        and not c.startswith((".?", "?"))
        and c.strip() not in seen
        and is_class(c.strip())
    ]
    if limit:
        todo = todo[:limit]
    print("%d classes to try" % len(todo), flush=True)
    LOG.parent.mkdir(parents=True, exist_ok=True)
    n = collections.Counter()
    for cls in todo:
        rec = one(cls)
        rec = dict(
            **{"class": rec.pop("cls")},
            **rec,
            when=datetime.datetime.now().isoformat(timespec="seconds"),
        )
        with open(LOG, "a", encoding="utf-8") as f:
            f.write(json.dumps(rec) + "\n")
        n[rec["status"]] += 1
        print(
            "%-8s %-50s %s"
            % (rec["status"], rec["class"][:50], rec.get("summary", "")[:90]),
            flush=True,
        )
    print(dict(n))


def status():
    rs = list(done_classes().values())
    c = collections.Counter(r["status"] for r in rs)
    why = collections.Counter(
        "compile" if r.get("compile") not in ("pass", None) else "checks"
        for r in rs
        if r["status"] == "failed"
    )
    print("%d classes tried: %s; failures: %s" % (len(rs), dict(c), dict(why)))


AGENTS_LOG = LOG.with_name("agents.jsonl")


def apply_draft(cls, rep):
    """Replace the class's function files with its verified draft (staged; the pipeline's next commit carries it)."""
    d = REPO / "build" / "consolidate" / safe_dir(cls)
    import shutil

    for rel in (rep["header"], rep["source"]):
        dest = REPO / rel
        dest.parent.mkdir(parents=True, exist_ok=True)
        shutil.copyfile(d / rel, dest)
    subprocess.run(
        ["git", "rm", "-q", "--cached", "--ignore-unmatch"] + rep["inputs"],
        cwd=REPO,
        capture_output=True,
        check=False,
    )
    for rel in rep["inputs"]:
        (REPO / rel).unlink(missing_ok=True)
    subprocess.run(
        ["git", "add", rep["header"], rep["source"]],
        cwd=REPO,
        capture_output=True,
        check=False,
    )


def recheck_pass():
    """Re-check every failed draft that compiled (only the extra checks failed) with the current classcheck, and
    replace the ones that verify now (no model: after a classcheck fix)."""
    seen = done_classes()
    agents = {}
    if AGENTS_LOG.exists():
        for line in AGENTS_LOG.read_text(encoding="utf-8").splitlines():
            try:
                r = json.loads(line)
                agents[r["class"]] = r
            except (ValueError, KeyError):
                pass
    todo = [
        c
        for c, r in seen.items()
        if r["status"] == "failed" and not (c in agents and agents[c].get("verified"))
    ]
    n = collections.Counter()
    for cls in todo:
        d = REPO / "build" / "consolidate" / safe_dir(cls)
        try:
            rep = json.loads((d / "classcheck.json").read_text(encoding="utf-8"))
        except (OSError, ValueError):
            continue
        if not rep.get("source") or (rep.get("compile") or {}).get("status") != "pass":
            continue
        from source_jobs import filing_lock

        with filing_lock(REPO):
            if any(not (REPO / p).exists() for p in rep.get("inputs") or []):
                continue  # its function files changed meanwhile
            chk = subprocess.run(
                [
                    sys.executable,
                    str(REPO / "tools" / "classcheck.py"),
                    str(d / rep["source"]),
                    "--json",
                ],
                cwd=REPO,
                capture_output=True,
                text=True,
                timeout=1800,
                creationflags=LOW,
                check=False,
            )
            try:
                res = json.loads(chk.stdout[chk.stdout.index("{") :])
            except ValueError:
                continue
            if res.get("verified"):
                apply_draft(cls, rep)
                n["replaced"] += 1
                with open(LOG, "a", encoding="utf-8") as f:
                    f.write(
                        json.dumps(
                            {
                                "class": cls,
                                "status": "replaced",
                                "verified": True,
                                "summary": "recheck after classcheck v2",
                                "when": datetime.datetime.now().isoformat(
                                    timespec="seconds"
                                ),
                            }
                        )
                        + "\n"
                    )
                print("replaced", cls, flush=True)
            else:
                n["still failing"] += 1
    print(dict(n))


def cycle(every):
    """Forever: newly complete classes go through the script pass, failed drafts are re-checked, and mechanical adoption runs;
    then wait --every seconds. Each verified class's header reaches the decompilation packets at once
    (tools/packet_extras.verified_headers reads the logs)."""
    while True:
        t0 = time.time()
        print(
            "[%s] cycle: hierarchy, script pass, recheck, adoption"
            % time.strftime("%H:%M:%S"),
            flush=True,
        )
        try:
            subprocess.run(
                [sys.executable, str(REPO / "tools" / "hierarchy.py")],
                cwd=REPO,
                capture_output=True,
                timeout=3600,
                creationflags=LOW,
                check=False,
            )  # refresh: classes completed since the last cycle
            script_pass()
            recheck_pass()
            # adoption: files using a verified class include its header instead of their stand-in (tools/adopt.py;
            # kept only where the file still matches). Each file is tried once per class (adopt.jsonl).
            subprocess.run(
                [
                    sys.executable,
                    str(REPO / "tools" / "adopt.py"),
                    "--all",
                    "--min-files",
                    "2",
                ],
                cwd=REPO,
                timeout=6 * 3600,
                creationflags=LOW,
                check=False,
            )
        except Exception as e:  # noqa: BLE001  (a failed cycle waits for the next)
            print("cycle failed: %r" % e, flush=True)
        time.sleep(max(60, every - (time.time() - t0)))


def main():
    ap = argparse.ArgumentParser(
        description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter
    )
    ap.add_argument("mode", choices=["script", "adopt", "recheck", "cycle", "status"])
    ap.add_argument(
        "--every", type=int, default=3600, help="cycle: seconds between cycles"
    )
    ap.add_argument("--limit", type=int)
    a = ap.parse_args()
    if a.mode == "script":
        script_pass(a.limit)
    elif a.mode == "cycle":
        cycle(a.every)
    elif a.mode == "recheck":
        recheck_pass()
    elif a.mode == "adopt":
        return subprocess.call(
            [sys.executable, str(REPO / "tools/adopt.py"), "--all", "--min-files", "2"],
            cwd=REPO,
        )
    else:
        status()


if __name__ == "__main__":
    raise SystemExit(main())
