#!/usr/bin/env python3
"""Re-check recorded give-ups after a checker fix: every best attempt in build/attempts/<addr>.cpp whose function is
not yet in src/ is checked again, and filed with accept.py if it now matches.

usage: python tools/recheck.py [--max-score 8] [--jobs 8]

--max-score: only attempts whose recorded score is at most this (byte-identical attempts blocked by a reference
problem score 4 per problem).
"""

import argparse
import json
import re
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import daodb  # noqa: E402
from next import matched  # noqa: E402

REPO = daodb.REPO
BELOW_NORMAL = getattr(subprocess, "BELOW_NORMAL_PRIORITY_CLASS", 0)


def one(path):
    head = path.read_text(encoding="utf-8", errors="replace").split("\n", 1)[0]
    model = re.search(r"score \d+ \(0 = match\), ([^:]+):", head)
    p = subprocess.run(
        [sys.executable, str(REPO / "tools" / "daocheck.py"), str(path), "--json"],
        cwd=REPO,
        capture_output=True,
        text=True,
        creationflags=BELOW_NORMAL,
        check=False,
    )
    try:
        res = json.loads(p.stdout[p.stdout.index("[") :])[0]
    except (ValueError, IndexError):
        return path.stem, "error"
    if not res.get("match"):
        return path.stem, "still differs (score %s)" % res.get("score")
    a = subprocess.run(
        [
            sys.executable,
            str(REPO / "tools" / "accept.py"),
            str(path),
            "--model",
            (model.group(1).strip() if model else "unknown"),
            "--checks",
            "0",
            "--notes",
            "matched on re-check after a checker fix",
        ],
        cwd=REPO,
        capture_output=True,
        text=True,
        creationflags=BELOW_NORMAL,
        check=False,
    )
    return path.stem, "MATCH, filed" if a.returncode == 0 and a.stdout.startswith(
        "MATCH:"
    ) else a.stdout[-200:]


def main():
    ap = argparse.ArgumentParser(
        description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter
    )
    ap.add_argument("--max-score", type=int, default=8)
    ap.add_argument("--jobs", type=int, default=8)
    a = ap.parse_args()
    done = matched()
    todo = []
    for p in sorted((REPO / "build" / "attempts").glob("0x*.cpp")):
        if int(p.stem, 16) in done:
            continue
        m = re.search(
            r"score (\d+)",
            p.read_text(encoding="utf-8", errors="replace").split("\n", 1)[0],
        )
        if m and int(m.group(1)) <= a.max_score:
            todo.append(p)
    print("%d give-ups to re-check" % len(todo))
    filed = 0
    with ThreadPoolExecutor(a.jobs) as ex:
        for addr, r in ex.map(one, todo):
            filed += r.startswith("MATCH")
            print(addr, r)
    print("%d filed" % filed)


if __name__ == "__main__":
    raise SystemExit(main())
