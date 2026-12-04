"""usage: python tools/ab_report.py [--since ISO]      the 2026-11-20 packet experiment, group A vs group B

Group B (tools/packet_extras.ab_group: half the functions by a hash of their address) gets a stack map and inline
candidates in its packet and likely causes in daocheck; group A gets neither. Compares the runs started after
--since (default: build/out/ab-start.txt) by size: match rate, checks spent, time.
"""

import argparse
import collections
import json
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import daodb  # noqa: E402
import packet_extras  # noqa: E402


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--since")
    a = ap.parse_args()
    three = daodb.REPO / "build" / "out" / "ab3-start.txt"
    since = (
        a.since
        or (three if three.exists() else daodb.REPO / "build" / "out" / "ab-start.txt")
        .read_text()
        .strip()[:19]
    )
    group = (
        packet_extras.ab3_group
        if three.exists() and not a.since
        else packet_extras.ab_group
    )
    names = "ABC" if group is packet_extras.ab3_group else "AB"
    rows = []
    for line in (
        (daodb.REPO / "build" / "driver.jsonl")
        .read_text(encoding="utf-8", errors="replace")
        .splitlines()
    ):
        try:
            r = json.loads(line)
        except ValueError:
            continue
        if r.get("when", "") >= since and r.get("result") in ("match", "giveup"):
            rows.append(r)
    t = collections.defaultdict(lambda: collections.defaultdict(lambda: [0, 0, 0, 0.0]))
    for r in rows:
        g = group(int(r["address"], 16))
        s = r.get("size") or 0
        b = "<100" if s < 100 else "100-300" if s <= 300 else ">300"
        for key in (b, "all"):
            c = t[key][g]
            c[0] += 1
            c[1] += r["result"] == "match"
            c[2] += r.get("checks") or 0
            c[3] += r.get("seconds") or 0
    print("runs since %s (match or give-up only)\n" % since)
    labels = {
        "A": "A (plain)",
        "B": "B (stack map, inline)",
        "C": "C (neighbours, near twins)",
    }
    print("%-8s  " % "size" + "  ".join("%-30s" % labels[g] for g in names))
    for key in ("<100", "100-300", ">300", "all"):
        cells = []
        for g in names:
            n, m, ch, sec = t[key][g]
            cells.append(
                "%4d runs %3d%% match %4.1f checks" % (n, 100 * m // n, ch / n)
                if n
                else "-"
            )
        print("%-8s  " % key + "  ".join("%-30s" % c for c in cells))


if __name__ == "__main__":
    main()
