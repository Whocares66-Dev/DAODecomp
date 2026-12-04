"""Stage 1's files: the units whose stand-in string is ECBase::ECString / the pool string by the exe's evidence.

A unit is in stage 1 when, in the baseline, one of its stand-in std::wstring / basic_string symbols is bound to an exe
function of ECString's own or of the pool-allocator basic_string (build/bighdr/string-members.tsv, from the address
library), or it carries its own `class ECString` copy.
usage: python tools/bighdr/stage1_select.py -> build/bighdr/stage1-files.txt (+ counts by reason)
"""

import csv
import json
import re
from collections import Counter
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
B = ROOT / "build" / "bighdr"


def main():
    fam = {}
    for r in csv.DictReader(
        open(B / "string-members.tsv", encoding="utf-8"), delimiter="\t"
    ):
        fam[int(r["address"], 16)] = r["family"]
    changed = json.load(open(B / "changed.json"))
    copies = {f for f, w in changed["sources"].items() if "copy:ECString" in w}
    why = {}
    for line in open(B / "baseline.jsonl", encoding="utf-8"):
        r = json.loads(line)
        for fn in r["functions"]:
            for sym, addr in (fn.get("learned") or {}).items():
                if not re.search(r"wstring@std|basic_string@_W", sym):
                    continue
                if "StringAllocator" in sym:
                    continue  # already the pool string
                f = fam.get(int(addr, 16))
                if f in ("ecstring", "pool"):
                    why.setdefault(r["file"], set()).add("stand-in bound to " + f)
            for e in fn.get("errors") or []:
                m = re.search(
                    r"your (.*?) is at the address of '[^']*' \((0x[0-9a-fA-F]+)\)", e
                )
                if not m:
                    continue
                ours, addr = m.group(1), int(m.group(2), 16)
                f = fam.get(addr)
                if (
                    re.search(r"wstring|basic_string", ours)
                    and "StringAllocator" not in ours
                    and f in ("ecstring", "pool")
                ):
                    why.setdefault(r["file"], set()).add("stand-in named at " + f)
                elif "ECString" in ours and f in ("std", "std-free"):
                    why.setdefault(r["file"], set()).add(
                        "ECString named at std (reverse)"
                    )
    for f in copies:
        why.setdefault(f, set()).add("ECString copy")
    files = sorted(why)
    (B / "stage1-files.txt").write_text("\n".join(files) + "\n", encoding="utf-8")
    c = Counter(k for w in why.values() for k in w)
    print("stage 1 files:", len(files), dict(c))


if __name__ == "__main__":
    main()
