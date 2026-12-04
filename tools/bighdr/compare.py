"""Compare a measurement with the baseline, per function: MATCH lost, score worse, gained, and the stage-1 target.

usage: python tools/bighdr/compare.py <baseline.jsonl> <now.jsonl> [--list worse|gained|target-left]
Target: functions that in the full check of master were byte-identical and failed only on an ECString/pool-string name
(C:\\project\\DAODecomp\\build\\link\\check-master2.jsonl, problems naming ECString::/ECDynArray is excluded).
"""

import json
import re
import sys
from collections import Counter

TARGET_SRC = r"C:\project\DAODecomp\build\link\check-master2.jsonl"
STRING_NAME = re.compile(r"at the address of 'ECBase::ECString::")


def load(p):
    out = {}
    for line in open(p, encoding="utf-8"):
        r = json.loads(line)
        out[r["file"]] = r
    return out


def funcs(r):
    if not r or not r.get("ok"):
        return None
    return {f["address"].lower(): f for f in r.get("functions", [])}


def target():
    t = set()
    for line in open(TARGET_SRC, encoding="utf-8"):
        r = json.loads(line)
        for x in r["results"]:
            if x.get("match") or x.get("byte_diffs") != 0:
                continue
            errs = " ".join(
                str(e) for e in (x.get("errors") or x.get("problems") or [])
            )
            if STRING_NAME.search(errs):
                t.add((r["file"], str(x.get("address")).lower()))
    return t


def main():
    base, now = load(sys.argv[1]), load(sys.argv[2])
    c = Counter()
    worse, gained = [], []
    for f, rn in now.items():
        fb, fn = funcs(base.get(f)), funcs(rn)
        if fb is None and fn is None:
            continue
        if fn is None:
            worse.append((f, "no longer compiles"))
            continue
        if fb is None:
            c["newly compiling"] += 1
            fb = {}
        for a, x in fn.items():
            b = fb.get(a)
            if b is None:
                c["new annotation"] += 1
                continue
            if b["match"] and not x["match"]:
                worse.append((f, a + " MATCH lost"))
            elif not b["match"] and x["match"]:
                gained.append((f, a))
            elif not x["match"] and (x.get("score") or 0) > (b.get("score") or 0):
                worse.append(
                    (f, "%s score %s -> %s" % (a, b.get("score"), x.get("score")))
                )
        worse.extend((f, a + " annotation lost") for a in fb if a not in fn)
    tot = sum(len(funcs(r) or {}) for r in now.values())
    m = sum(
        sum(1 for x in (funcs(r) or {}).values() if x["match"]) for r in now.values()
    )
    mb = sum(
        sum(1 for x in (funcs(r) or {}).values() if x["match"]) for r in base.values()
    )
    t = target()
    nowmatch = {
        (f, a)
        for f, r in now.items()
        for a, x in (funcs(r) or {}).items()
        if x["match"]
    }
    reached = t & nowmatch
    print(
        "units %d | functions %d | MATCH %d (baseline %d) | gained %d | worse %d | target %d, reached %d"
        % (len(now), tot, m, mb, len(gained), len(worse), len(t), len(reached))
    )
    if "--list" in sys.argv:
        what = sys.argv[sys.argv.index("--list") + 1]
        rows = {"worse": worse, "gained": gained, "target-left": sorted(t - nowmatch)}[
            what
        ]
        for r in rows:
            print(r)


if __name__ == "__main__":
    main()
