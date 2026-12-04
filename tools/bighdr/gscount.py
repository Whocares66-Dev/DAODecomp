"""For files whose real-string variant is worse by size: does our compile add a /GS buffer cookie the original lacks?

Reads daocheck's side-by-side listing: original on the left, ours on the right; counts __security_cookie loads.
usage: python tools/bighdr/gscount.py <files.txt> <variant> -> build/bighdr/gs-<variant>.json and counts
"""

import json
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path.insert(0, str(Path(__file__).parent))
import destandin  # noqa: E402

ROOT = Path(__file__).resolve().parents[2]


def one(f, variant):
    p = ROOT / f
    orig = p.read_bytes()
    new, _ = destandin.transform(orig.decode("utf-8", "surrogateescape"), variant)
    if new is None:
        return f, None
    try:
        p.write_bytes(new.encode("utf-8", "surrogateescape"))
        out = subprocess.run(
            [sys.executable, "tools/daocheck.py", f],
            capture_output=True,
            text=True,
            cwd=ROOT,
            encoding="utf-8",
            errors="replace",
            creationflags=0x08000000 | 0x00004000,
            check=False,
        ).stdout
    finally:
        p.write_bytes(orig)
    left = right = 0
    for line in out.splitlines():
        if "|" not in line:
            continue
        lhs, rhs = line.split("|", 1)
        left += "security_cook" in lhs
        right += "security_cook" in rhs
    return f, {"left": left, "right": right, "extra_gs": right > left}


def main():
    files = [
        line.strip() for line in open(sys.argv[1], encoding="utf-8") if line.strip()
    ]
    v = sys.argv[2]
    with ThreadPoolExecutor(12) as ex:
        res = dict(ex.map(lambda f: one(f, v), files))
    json.dump(res, open(ROOT / "build" / "bighdr" / ("gs-%s.json" % v), "w"), indent=1)
    n = sum(1 for r in res.values() if r and r["extra_gs"])
    print("files", len(files), "| extra /GS buffer cookie in ours:", n)


if __name__ == "__main__":
    main()
