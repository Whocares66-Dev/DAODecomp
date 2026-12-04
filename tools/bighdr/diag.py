"""Show, for one file and one variant, what the transform does and how its check differs from the baseline.

usage: python tools/bighdr/diag.py <file> <variant> [--keep]   (restores the file unless --keep)
"""

import difflib
import json
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).parent))
import destandin  # noqa: E402

ROOT = Path(__file__).resolve().parents[2]


def main():
    f, v = sys.argv[1], sys.argv[2]
    p = ROOT / f
    orig = p.read_bytes()
    text = orig.decode("utf-8", "surrogateescape")
    new, note = destandin.transform(text, v)
    print("note:", note)
    if new is None:
        return
    for line in difflib.unified_diff(
        text.splitlines(), new.splitlines(), lineterm="", n=1
    ):
        print(line)
    base = None
    for line in open(ROOT / "build" / "bighdr" / "baseline.jsonl", encoding="utf-8"):
        r = json.loads(line)
        if r["file"] == f:
            base = r
    p.write_bytes(new.encode("utf-8", "surrogateescape"))
    try:
        out = subprocess.run(
            [sys.executable, "tools/daocheck.py", f],
            capture_output=True,
            text=True,
            cwd=ROOT,
            check=False,
        ).stdout
        print(out[:6000])
    finally:
        if "--keep" not in sys.argv:
            p.write_bytes(orig)
    if base:
        print(
            "baseline:",
            [
                (x["address"], x["match"], x["score"], [e[:160] for e in x["errors"]])
                for x in base["functions"]
            ],
        )


if __name__ == "__main__":
    main()
