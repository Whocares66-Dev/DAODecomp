"""One progress number set for address parity, measured from the tree (never from agent reports).

usage: python tools/link/parity_metric.py [--report build/pure-exe/no-order/<strategy>/report.json]
                                          [--tu-map build/tu/map.json] [--json OUT]

1. TU placement (from build/tu/map.json + the src annotations): an original object is PLACED when all its annotated
   functions sit in one src file and that file holds no other object's annotated functions. Counted in objects and
   in functions (engine objects; third-party objects counted separately).
2. In-file order (from no_order_audit's report.json per_object): linked functions minus those out of order inside
   their own object (in_file_oob).
3. Addresses (same report, zero-/ORDER link): exact annotated VAs and the exact prefix from 0x00401000.
Run tools/tu_map.py and tools/link/no_order_audit.py first for fresh inputs; the script prints their age.
"""

import argparse
import collections
import json
import re
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
FUNC = re.compile(r"//\s*FUNCTION:\s*0x([0-9A-Fa-f]+)")


def annotations():
    where = {}
    for p in (ROOT / "src").rglob("*.cpp"):
        rel = p.relative_to(ROOT).as_posix()
        for a in FUNC.findall(p.read_text(encoding="utf-8", errors="replace")):
            where[int(a, 16)] = rel
    return where


def placement(tu_map):
    m = json.loads(tu_map.read_text(encoding="utf-8"))
    where = annotations()
    objs = sorted(((int(o["start"], 16), int(o["end"], 16)) for o in m["objects"]), key=lambda o: o[0])
    starts = [s for s, _ in objs]
    import bisect

    def obj_of(a):
        i = bisect.bisect_right(starts, a) - 1
        return i if i >= 0 and a < objs[i][1] else None

    by_obj = collections.defaultdict(list)
    for a, f in where.items():
        i = obj_of(a)
        if i is not None:
            by_obj[i].append(f)
    file_objs = collections.defaultdict(set)
    for i, fs in by_obj.items():
        for f in fs:
            file_objs[f].add(i)
    out = {}
    for kind in ("engine", "third_party"):
        n_obj = n_fn = p_obj = p_fn = 0
        for i, fs in by_obj.items():
            tp = all("/ThirdParty_" in f for f in fs)
            if (kind == "third_party") != tp:
                continue
            n_obj += 1
            n_fn += len(fs)
            files = set(fs)
            if len(files) == 1 and file_objs[next(iter(files))] == {i}:
                p_obj += 1
                p_fn += len(fs)
        out[kind] = dict(objects=n_obj, placed_objects=p_obj, functions=n_fn, placed_functions=p_fn)
    return out


def order_and_addresses(report):
    r = json.loads(report.read_text(encoding="utf-8"))
    per = r.get("per_object", [])
    linked = sum(x["linked_fns"] for x in per)
    oob = sum(x["in_file_oob"] for x in per)
    g = r.get("global_annotated", {})
    return dict(
        linked_functions=linked,
        in_file_order_ok=linked - oob,
        in_file_oob=oob,
        exact_vas=g.get("exact"),
        in_order=g.get("in_order"),
        runs_ge16=g.get("in_runs_ge16"),
        prefix_all_fns=r.get("prefix", {}).get("all_fns") if isinstance(r.get("prefix"), dict) else None,
        raw_prefix=r.get("prefix"),
    )


def age(p):
    return "%.0f min old" % ((time.time() - p.stat().st_mtime) / 60) if p.exists() else "missing"


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--tu-map", type=Path, default=ROOT / "build" / "tu" / "map.json")
    ap.add_argument("--report", type=Path, default=None)
    ap.add_argument("--json", type=Path, default=None)
    a = ap.parse_args()
    res = {}
    print("tu map: %s (%s)" % (a.tu_map, age(a.tu_map)))
    res["placement"] = placement(a.tu_map)
    for k, v in res["placement"].items():
        print(
            "TU placement %-11s objects %5d/%5d (%5.1f%%)   functions %6d/%6d (%5.1f%%)"
            % (k, v["placed_objects"], v["objects"], 100.0 * v["placed_objects"] / max(1, v["objects"]),
               v["placed_functions"], v["functions"], 100.0 * v["placed_functions"] / max(1, v["functions"]))
        )
    rep = a.report
    if rep is None:
        cands = sorted((ROOT / "build").rglob("report.json"), key=lambda p: p.stat().st_mtime)
        rep = cands[-1] if cands else None
    if rep and rep.exists():
        print("audit report: %s (%s)" % (rep, age(rep)))
        o = order_and_addresses(rep)
        res["order"] = o
        print(
            "in-file order   %6d/%6d linked functions in emitted order (%5.1f%%), %d out of order"
            % (o["in_file_order_ok"], o["linked_functions"], 100.0 * o["in_file_order_ok"] / max(1, o["linked_functions"]),
               o["in_file_oob"])
        )
        print("addresses       exact %s, in_order %s, runs>=16 %s, prefix %s" % (o["exact_vas"], o["in_order"], o["runs_ge16"], o["raw_prefix"]))
    else:
        print("no no_order_audit report.json found: run tools/link/no_order_audit.py --objs build/link/plain")
    if a.json:
        a.json.write_text(json.dumps(res, indent=1), encoding="utf-8")


if __name__ == "__main__":
    sys.exit(main())
