"""Measure every unit a set of headers (and/or source files) reaches against a baseline; list what is worse/better.

usage: python tools/bighdr/hdr_check.py <baseline.jsonl> <threads> <header-or-src>...
"""

import json
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path.insert(0, str(Path(__file__).parent))
import apply  # noqa: E402
from group_units import includer_index, reach  # noqa: E402
from measure import check  # noqa: E402

ROOT = Path(__file__).resolve().parents[2]


def summary(r):
    if not r or not r.get("ok"):
        return "no compile"
    return "%d/%d" % (sum(f["match"] for f in r["functions"]), len(r["functions"]))


def main():
    base = {}
    for line in open(sys.argv[1], encoding="utf-8"):
        r = json.loads(line)
        base[r["file"]] = r
    threads = int(sys.argv[2])
    items = sys.argv[3:]
    heads = [i for i in items if i.startswith("include/")]
    units = set(i for i in items if i.startswith("src/"))
    if heads:
        units |= reach(heads, includer_index())
    units = sorted(units)
    with ThreadPoolExecutor(threads) as ex:
        res = dict(
            zip(units, ex.map(lambda u: check(str(ROOT), u), units), strict=True)
        )
    worse, better, gained = [], [], 0
    for u in units:
        b, a = base.get(u), res[u]
        if not apply.no_worse(a, b):
            worse.append(u)
        bm = sum(f["match"] for f in b["functions"]) if b and b.get("ok") else 0
        am = sum(f["match"] for f in a["functions"]) if a.get("ok") else 0
        if am > bm:
            better.append(u)
        gained += am - bm
    print(
        "units %d | worse %d | better %d | MATCH gained %+d"
        % (len(units), len(worse), len(better), gained)
    )
    for u in worse:
        print(
            "  WORSE",
            u,
            summary(base.get(u)),
            "->",
            summary(res[u]),
            (res[u].get("error") or [""])[0][:160] if not res[u].get("ok") else "",
        )
    for u in better:
        print("  better", u, summary(base.get(u)), "->", summary(res[u]))
    with open("build/grpA/last-check.jsonl", "w", encoding="utf-8") as fo:
        for r in res.values():
            fo.write(json.dumps(r) + chr(10))


if __name__ == "__main__":
    main()
