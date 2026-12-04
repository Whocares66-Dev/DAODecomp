"""Compare before/after measurements; keep a changed file only if none of its functions got worse.

A function is worse when it matched before and not after, or its score rose, or it disappeared, or the file stopped
compiling. Files not kept are restored from git (HEAD). Prints counts; writes the kept list.
usage: python tools/bighdr/ecdyn_keep.py <before.jsonl> <after.jsonl> <kept.txt>
"""

import json
import subprocess
import sys
from pathlib import Path


def load(p):
    return {
        r["file"]: r
        for r in (json.loads(line) for line in Path(p).read_text().splitlines() if line)
    }


def main(b, a, kept_out):
    before, after = load(b), load(a)
    kept, dropped, gained = [], [], 0
    for f, ra in after.items():
        rb = before.get(f, dict(compiled=False, funcs={}))
        worse = rb["compiled"] and not ra["compiled"]
        g = 0
        for addr, (m, s) in rb["funcs"].items():
            x = ra["funcs"].get(addr)
            if x is None:
                worse = True
                break
            if m and not x[0]:
                worse = True
                break
            if s is not None and x[1] is not None and x[1] > s:
                worse = True
                break
            g += (not m) and x[0]
        if worse:
            dropped.append(f)
        else:
            kept.append(f)
            gained += g
    for f in dropped:
        subprocess.run(
            ["git", "checkout", "HEAD", "--", f], capture_output=True, check=False
        )
    Path(kept_out).write_text("\n".join(kept) + "\n")
    print(
        "files",
        len(after),
        "| kept",
        len(kept),
        "| restored",
        len(dropped),
        "| functions gained",
        gained,
    )


if __name__ == "__main__":
    main(*sys.argv[1:4])
