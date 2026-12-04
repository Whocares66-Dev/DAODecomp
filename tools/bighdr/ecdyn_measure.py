"""Measure files with tools/daocheck.py, in parallel: per file, per function, MATCH and score.

usage: python tools/bighdr/ecdyn_measure.py <files.txt> <out.jsonl> [jobs]
"""

import json
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

FLAGS = 0x08000000 | 0x00004000


def check(f):
    r = subprocess.run(
        [sys.executable, "tools/daocheck.py", f, "--json"],
        capture_output=True,
        text=True,
        encoding="utf-8",
        errors="replace",
        creationflags=FLAGS,
        check=False,
    )
    try:
        res = json.loads(r.stdout[r.stdout.index("[") :])
    except ValueError:
        return dict(file=f, compiled=False, funcs={})
    return dict(
        file=f,
        compiled=True,
        funcs={x.get("address"): [bool(x.get("match")), x.get("score")] for x in res},
    )


def main(listfile, out, jobs):
    files = [line for line in Path(listfile).read_text().split() if line]
    with ThreadPoolExecutor(jobs) as ex:
        res = list(ex.map(check, files))
    Path(out).write_text("\n".join(json.dumps(r) for r in res) + "\n")
    n = sum(len(r["funcs"]) for r in res)
    m = sum(v[0] for r in res for v in r["funcs"].values())
    print(
        "files",
        len(res),
        "| compiled",
        sum(r["compiled"] for r in res),
        "| functions",
        n,
        "| MATCH",
        m,
    )


if __name__ == "__main__":
    main(sys.argv[1], sys.argv[2], int(sys.argv[3]) if len(sys.argv) > 3 else 16)
