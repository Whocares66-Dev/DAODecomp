#!/usr/bin/env python3
"""Check every file in src/ against the exe and print a summary. Exit code 0 only if all match.

usage: python tools/verify.py [--jobs 4] [filter]
"""

import argparse
import json
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import daodb  # noqa: E402


def check(p):
    r = subprocess.run(
        [sys.executable, str(daodb.REPO / "tools" / "daocheck.py"), str(p), "--json"],
        capture_output=True,
        text=True,
        check=False,
    )
    try:
        return p, json.loads(r.stdout[r.stdout.index("[") :])
    except ValueError:
        return p, [dict(match=False, address="?", errors=[r.stdout.strip()[:300]])]


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("filter", nargs="?", default="")
    ap.add_argument("--jobs", type=int, default=4)
    a = ap.parse_args()
    files = [
        p
        for p in sorted((daodb.REPO / "src").rglob("*.cpp"))
        if a.filter in p.as_posix()
    ]
    ok = n = size = 0
    with ThreadPoolExecutor(a.jobs) as ex:
        for p, res in ex.map(check, files):
            for r in res:
                n += 1
                if r.get("match"):
                    ok += 1
                    size += r.get("size", 0)
                else:
                    print(
                        "DIFFERS %s %s %s"
                        % (
                            r.get("address"),
                            p.relative_to(daodb.REPO).as_posix(),
                            (r.get("errors") or [""])[0],
                        )
                    )
    print("%d of %d functions match (%d bytes)" % (ok, n, size))
    return 0 if ok == n else 1


if __name__ == "__main__":
    raise SystemExit(main())
