"""Group an apply.py log by cause: what kept, and for the restored files why the given variant failed.

usage: python tools/bighdr/causes.py <log.jsonl> [variant=ec] [--list CAUSE-PREFIX]
"""

import collections
import json
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]


def cause(r, base, variant):
    t = next((t for t in r["tried"] if t["variant"] == variant), None)
    if t is None:
        return "no " + variant
    if "skip" in t:
        return (
            variant
            + " skip: "
            + re.sub(
                r"\s+", " ", re.sub(r"member .*? is not", "member X is not", t["skip"])
            )[:70]
        )
    if not t["ok"]:
        e = " ".join(t["error"])
        m = re.search(r"error (C\d+): (.*)", e)
        return (
            variant
            + " compile "
            + (
                m.group(1) + " " + re.sub(r"'[^']*'", "'X'", m.group(2))[:60]
                if m
                else e[-60:]
            )
        )
    b = {x["address"]: x for x in base["functions"]}
    worse = [
        x
        for x in t["functions"]
        if x["address"] in b
        and (
            (b[x["address"]]["match"] and not x["match"])
            or (x["score"] or 0) > (b[x["address"]]["score"] or 0)
        )
    ]
    errs = " ".join(" ".join(x["errors"]) for x in worse)
    if "size: yours is" in errs:
        return variant + " worse: size differs"
    if "names differ" in errs:
        m = re.search(r"your (.*?) is at the address of '([^']*)'", errs)
        return (
            variant
            + " worse: name "
            + (
                re.sub(r"<.*?>", "<>", m.group(1))[:40] + " -> " + m.group(2)[:50]
                if m
                else ""
            )
        )
    return variant + " worse: " + (errs[:70] or "score")


def main():
    rows = [json.loads(line) for line in open(sys.argv[1], encoding="utf-8")]
    variant = (
        sys.argv[2] if len(sys.argv) > 2 and not sys.argv[2].startswith("--") else "ec"
    )
    base = {}
    for line in open(ROOT / "build" / "bighdr" / "baseline.jsonl", encoding="utf-8"):
        r = json.loads(line)
        base[r["file"]] = r
    c, ex, gain = collections.Counter(), {}, 0
    lst = sys.argv[sys.argv.index("--list") + 1] if "--list" in sys.argv else None
    for r in rows:
        if r["chosen"]:
            k = "KEPT " + r["chosen"]
            b = base.get(r["file"])
            if b:
                gain += sum(x["match"] for x in r["result"]["functions"]) - sum(
                    x["match"] for x in b["functions"]
                )
        else:
            k = cause(r, base[r["file"]], variant)
        c[k] += 1
        ex.setdefault(k, r["file"])
        if lst and k.startswith(lst):
            print(r["file"])
    if lst:
        return
    print("MATCH gained in kept files:", gain)
    for k, v in c.most_common(40):
        print(v, k, "|", ex.get(k, ""))


if __name__ == "__main__":
    main()
