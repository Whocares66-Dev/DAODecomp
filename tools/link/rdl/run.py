"""The .rdata/.data/.bss closure ledger of the pure link against GOG 1.05 (dev/rdata-data-final-closure.md).

Needs the plain objects and manifest (tools/link/build_objs.py --set plain), the pure link
(tools/link/pure_link.py) and data_compare's items (tools/link/data_compare.py). Writes rdl_*.json and
rdl_ledger.tsv next to the pure exe and prints the per-section sums.

usage: python tools/link/rdl/run.py [--pure-dir build/pure-exe] [--min-gap 8]
"""

import argparse
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]


def main():
    ap = argparse.ArgumentParser(
        description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter
    )
    ap.add_argument("--pure-dir", default=str(ROOT / "build" / "pure-exe"))
    ap.add_argument("--min-gap", default="8")
    a = ap.parse_args()
    p, r = a.pure_dir, str(ROOT)
    steps = [
        ["sections.py", p],
        ["pairing.py", p, r],
        ["crt.py", p, r],
        ["crt_report.py", p],
        ["ehtrees.py", p, r],
        ["rtti.py", p],
        ["coverage.py", p, r],
        ["gaps.py", p, r],
        ["ledger.py", p, str(Path(p) / "rdl_ledger.tsv"), a.min_gap],
    ]
    for s in steps:
        print("== " + s[0], flush=True)
        out = subprocess.run(
            [sys.executable, str(HERE / s[0])] + s[1:],
            cwd=str(HERE),
            capture_output=True,
            text=True,
            check=False,
        )
        if out.returncode:
            print(out.stdout[-2000:], out.stderr[-2000:])
            raise SystemExit("%s failed" % s[0])
        if s[0] == "crt_report.py":
            (Path(p) / "rdl_crt_report.txt").write_text(out.stdout, encoding="utf-8")
        lines = out.stdout.strip().splitlines()
        print(
            "\n".join(lines if s[0] in ("sections.py", "ledger.py") else lines[-4:]),
            flush=True,
        )


if __name__ == "__main__":
    main()
