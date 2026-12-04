"""usage: python tools/headers_report.py [--since ISO]     does showing verified class headers help?

Among the runs since --since (default build/out/headers-ab-start.txt) whose function would get a verified-headers
section in its packet (a consolidated class among its class, bases or callees), compares the half that is shown the
headers with the half that is not (tools/packet_extras.header_group): match rate and checks, by size. Functions with
no relevant header are counted apart, for scale.
"""

import argparse
import collections
import json
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import daodb  # noqa: E402
import packet_extras  # noqa: E402


_ELIGIBLE_CACHE = {}


def eligible(addr, cache=None):
    if cache is None:
        cache = _ELIGIBLE_CACHE
    if addr not in cache:
        name = (daodb.table().get(addr) or {}).get("name") or ""
        cls = (
            "::".join(daodb.strip_templates(name).split("::")[:-1])
            if "::" in name
            else ""
        )
        f = daodb.facts(addr) or {}
        callees = [
            (daodb.table().get(int(c["address"], 16)) or {}).get("name") or ""
            for c in f.get("callees", [])
            if not c.get("external")
        ]
        cache[addr] = bool(packet_extras.header_section(cls, callees, daodb))
    return cache[addr]


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--since")
    a = ap.parse_args()
    since = (
        a.since
        or (daodb.REPO / "build" / "out" / "headers-ab-start.txt")
        .read_text()
        .strip()[:19]
    )
    t = collections.defaultdict(lambda: [0, 0, 0])
    for line in (
        (daodb.REPO / "build" / "driver.jsonl")
        .read_text(encoding="utf-8", errors="replace")
        .splitlines()
    ):
        try:
            r = json.loads(line)
        except ValueError:
            continue
        if r.get("when", "") < since or r.get("result") not in ("match", "giveup"):
            continue
        addr = int(r["address"], 16)
        g = packet_extras.header_group(addr) if eligible(addr) else "no header"
        c = t[g]
        c[0] += 1
        c[1] += r["result"] == "match"
        c[2] += r.get("checks") or 0
    print("runs since %s (match or give-up only)\n" % since)
    for g in ("show", "hide", "no header"):
        n, m, ch = t[g]
        print(
            "%-10s %4d runs  %3s%% match  %4.1f checks"
            % (g, n, 100 * m // n if n else "-", ch / n if n else 0)
        )


if __name__ == "__main__":
    main()
