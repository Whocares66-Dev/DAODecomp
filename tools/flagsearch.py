#!/usr/bin/env python3
"""Do some near misses match under other compiler flags? (a per-file flag set: some of the game's .cpp files may
have been built with /O1, /Ob2, /Oi, /GS-, /arch:SSE2 ...)

usage: python tools/flagsearch.py [--max-score 60] [--jobs 4] [--limit N]

For each saved best attempt (build/attempts/<addr>.cpp) scoring at most --max-score whose bytes still differ, it
compiles the code under each variant below (one change from the standard flags at a time) and records the score.
A variant that matches is evidence, not a fix: the file is NOT filed, since the final build must use one flag set per
original source file. Results: build/out/flagsearch.jsonl, one line per function: the base score and each variant's.
"""

import argparse
import concurrent.futures as cf
import json
import re
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import daodb  # noqa: E402

REPO = daodb.REPO
LOG = REPO / "build" / "out" / "flagsearch.jsonl"
WORK = REPO / "scratch" / "flagsearch"
BASE = "/O2 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR"
VARIANTS = {
    "O1": BASE.replace("/O2", "/O1"),
    "Os": BASE.replace("/O2", "/O2 /Os"),
    "Ob2": BASE.replace("/Ob1", "/Ob2"),
    "Ob0": BASE.replace("/Ob1", "/Ob0"),
    "Oi-": BASE + " /Oi-",
    "Oy-": BASE.replace("/Oy", "/Oy-"),
    "GS-": BASE.replace("/GS", "/GS-"),
    "fp:fast": BASE + " /fp:fast",
    "arch:SSE": BASE + " /arch:SSE",
    "arch:SSE2": BASE + " /arch:SSE2",
    "Oxs": BASE.replace("/O2", "/Ox /Os"),
    "Ob2+Oi": BASE.replace("/Ob1", "/Ob2") + " /Oi",
}


def score(path, flags):
    r = subprocess.run(
        [
            sys.executable,
            str(REPO / "tools" / "daocheck.py"),
            str(path),
            "--json",
            "--flags",
            flags,
        ],
        cwd=REPO,
        capture_output=True,
        text=True,
        timeout=300,
        creationflags=getattr(subprocess, "BELOW_NORMAL_PRIORITY_CLASS", 0),
        check=False,
    )
    try:
        res = json.loads(r.stdout[r.stdout.index("[") :])
    except ValueError:
        return None
    return dict(
        score=sum(x["score"] for x in res),
        byte_diffs=sum(x.get("byte_diffs") or 0 for x in res),
        match=all(x.get("match") for x in res),
    )


def file_match(addr, src, variant):
    """File a match with its flags in the file (// FLAGS:, which daocheck honours)."""
    d = WORK / ("0x%08X" % addr)
    p = d / "match.cpp"
    p.write_text("// FLAGS: %s\n%s" % (VARIANTS[variant], src), encoding="utf-8")
    r = subprocess.run(
        [
            sys.executable,
            str(REPO / "tools" / "accept.py"),
            str(p),
            "--model",
            "flagsearch",
            "--checks",
            "1",
            "--notes",
            "matches under %s (per-file flags: tools/flagsearch.py)" % variant,
        ],
        cwd=REPO,
        capture_output=True,
        text=True,
        check=False,
    )
    return r.returncode == 0


def one(addr, src, only=None):
    d = WORK / ("0x%08X" % addr)
    d.mkdir(parents=True, exist_ok=True)
    p = d / "candidate.cpp"
    p.write_text(src, encoding="utf-8")
    base = score(p, BASE)
    rec = dict(address="0x%08X" % addr, base=base, variants={})
    if not base or base["match"] or base["byte_diffs"] == 0:
        rec["skipped"] = (
            "matches"
            if base and base["match"]
            else ("names-only" if base else "does-not-compile")
        )
        return rec
    for name, flags in VARIANTS.items():
        if only and name not in only:
            continue
        rec["variants"][name] = score(p, flags)
        if rec["variants"][name] and rec["variants"][name]["match"] and only:
            break  # one matching variant is enough when filing
    return rec


def targets(max_score, lib_only=False):
    import next as nx

    done = set(nx.matched())
    seen = set()
    if LOG.exists():
        for line in LOG.read_text(encoding="utf-8").splitlines():
            try:
                seen.add(int(json.loads(line)["address"], 16))
            except (ValueError, KeyError):
                pass
    out = []
    for p in (REPO / "build" / "attempts").glob("0x*.cpp"):
        try:
            addr = int(p.stem, 16)
        except ValueError:
            continue
        if addr in done or addr in seen:
            continue
        head, _, src = p.read_text(encoding="utf-8", errors="replace").partition("\n")
        m = re.search(r"score (\d+)", head)
        sub = daodb.subsystem(addr)
        if lib_only == "crt" and not (
            sub == "ThirdParty:CRT"
            or (sub == "ThirdParty:STL" and 0x008E0000 <= addr < 0x00910000)
        ):
            continue  # the C runtime and its C++ library: the only code found built for size (/O1)
        if lib_only is True and not sub.startswith("ThirdParty:"):
            continue
        if m and 0 < int(m.group(1)) <= max_score:
            out.append((int(m.group(1)), addr, src))
    return sorted(out)


def main():
    ap = argparse.ArgumentParser(
        description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter
    )
    ap.add_argument("--max-score", type=int, default=60)
    ap.add_argument("--jobs", type=int, default=4)
    ap.add_argument("--limit", type=int)
    ap.add_argument(
        "--lib", action="store_true", help="library functions only (ThirdParty:)"
    )
    ap.add_argument(
        "--crt",
        action="store_true",
        help="the C runtime and its C++ library only (built /O1)",
    )
    ap.add_argument(
        "--variants", help="comma-separated variant names to try (default: all)"
    )
    ap.add_argument(
        "--file", action="store_true", help="file a match, with its flags in the file"
    )
    a = ap.parse_args()
    only = set(a.variants.split(",")) if a.variants else None
    todo = targets(a.max_score, "crt" if a.crt else a.lib)
    if a.limit is not None:
        todo = todo[: a.limit]
    print(
        "%d near misses, %d flag variants each" % (len(todo), len(VARIANTS)), flush=True
    )
    LOG.parent.mkdir(parents=True, exist_ok=True)
    better = matched = 0
    with cf.ThreadPoolExecutor(a.jobs) as ex:
        for (_sc, ad_, src_), rec in zip(
            todo, ex.map(lambda t: one(t[1], t[2], only), todo), strict=True
        ):
            with open(LOG, "a", encoding="utf-8") as f:
                f.write(json.dumps(rec) + "\n")
            b = (rec.get("base") or {}).get("score")
            wins = {
                k: v["score"]
                for k, v in rec["variants"].items()
                if v and b is not None and v["score"] < b
            }
            hits = [k for k, v in rec["variants"].items() if v and v["match"]]
            better += bool(wins)
            matched += bool(hits)
            if hits and a.file:
                rec["filed"] = file_match(ad_, src_, hits[0])
            if wins or hits:
                print(
                    "%s base %s: %s%s"
                    % (
                        rec["address"],
                        b,
                        wins,
                        ("  MATCH under " + ", ".join(hits)) if hits else "",
                    ),
                    flush=True,
                )
    print(
        "done: %d functions; %d closer under some variant, %d match under one"
        % (len(todo), better, matched)
    )


if __name__ == "__main__":
    raise SystemExit(main())
