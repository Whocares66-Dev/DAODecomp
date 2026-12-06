"""Where a linked image's code drifts from GOG's addresses, front to back.

usage: python tools/link/drift.py MAP [--manifest build/link/plain/manifest.json] [--top N] [--json OUT]

Pairs every annotated function's exe address (manifest results: address + mangled symbol) with its address in the
linked image's map, takes the shift (ours - GOG) and its BASELINE (median over a window of 9 functions in exe order, so
single functions the linker folded into a copy elsewhere don't count), and lists every point where the baseline
changes: the GOG address, the change in bytes, the baseline after it, and the src file there. A function counts as
exact when its own shift is 0. Fix drifts front-first: each closed drift moves everything after it by its size.
"""

import argparse
import json
import re
import statistics
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
TEXT_END = 0x00A6E9A0  # .text$x and later


def load(map_path, manifest):
    man = json.loads(Path(manifest).read_text(encoding="utf-8"))
    sym = {}
    for f, row in man.items():
        for r in row.get("results") or []:
            if r.get("symbol") and r.get("address"):
                sym[r["symbol"]] = (int(str(r["address"]), 16), f, r.get("name") or "")
    ours = {}
    rx_seg, rx_va = re.compile(r"^[0-9a-f]{4}:[0-9a-f]{8}$"), re.compile(r"^[0-9a-f]{8}$")
    for line in open(map_path, encoding="latin-1"):
        p = line.split()
        if len(p) >= 4 and rx_seg.match(p[0]) and rx_va.match(p[2]) and p[1] in sym:
            ours.setdefault(p[1], int(p[2], 16))
    return sorted((sym[s][0], ours[s] - sym[s][0], sym[s][1], sym[s][2]) for s in ours if sym[s][0] < TEXT_END)


def drifts(pairs, w=4):
    d = [x for _, x, _, _ in pairs]
    base = [statistics.median(d[max(0, i - w): i + w + 1]) for i in range(len(d))]
    out = []
    for i in range(1, len(base)):
        if base[i] != base[i - 1]:
            g, _, f, n = pairs[i]
            out.append(dict(gog="0x%08X" % g, change=int(base[i] - base[i - 1]), baseline=int(base[i]), file=f, name=n))
    return d, base, out


def gog_functions():
    """GOG function starts and names from the address library (read-only)."""
    import csv

    out = []
    p = Path(r"C:\project\DAOAddressLibrary\data\addresses.csv")
    with p.open(encoding="utf-8", errors="replace", newline="") as fh:
        for r in csv.DictReader(fh):
            if r.get("kind") == "function" and r.get("gog-1.05"):
                try:
                    out.append((int(r["gog-1.05"], 16), r["name"]))
                except ValueError:
                    pass
    return sorted(out)


def map_symbols(map_path):
    """Every symbol of the linked image in address order: (va, name, object)."""
    rx_seg, rx_va = re.compile(r"^[0-9a-f]{4}:[0-9a-f]{8}$"), re.compile(r"^[0-9a-f]{8}$")
    out = []
    for line in open(map_path, encoding="latin-1"):
        p = line.split()
        if len(p) >= 4 and rx_seg.match(p[0]) and rx_va.match(p[2]) and p[0].startswith("0001:"):
            out.append((int(p[2], 16), p[1], p[-1]))
    return sorted(out)


def explain(pairs, base, out, map_path, annotated):
    """For each drift: the GOG functions and our linked symbols between the previous drift and this one, marking
    which side has functions the other lacks (by address-library name vs our map; annotated ones pair by address)."""
    import bisect

    gog = gog_functions()
    gstarts = [g for g, _ in gog]
    ours = map_symbols(map_path)
    ostarts = [o for o, _, _ in ours]
    idx = {g: i for i, (g, _, _, _) in enumerate(pairs)}
    prev_g, prev_o = 0x00401000, 0x00401000
    for x in out:
        g = int(x["gog"], 16)
        i = idx.get(g)
        o = pairs[i][0] + pairs[i][1] if i is not None else None
        gl = [(a, n) for a, n in gog[bisect.bisect_left(gstarts, prev_g): bisect.bisect_left(gstarts, g)]]
        ol = ours[bisect.bisect_left(ostarts, prev_o): bisect.bisect_left(ostarts, o)] if o else []
        gog_unannotated = [(a, n) for a, n in gl if a not in annotated]
        x["gog_region"] = "0x%08X..0x%08X" % (prev_g, g)
        x["gog_unannotated"] = ["0x%08X %s" % (a, n) for a, n in gog_unannotated][:40]
        x["our_symbols"] = ["0x%08X %s %s" % (v, s, ob) for v, s, ob in ol][:60]
        x["gog_bytes"] = g - prev_g
        x["our_bytes"] = (o - prev_o) if o else None
        prev_g, prev_o = g, (o if o else prev_o)
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("map")
    ap.add_argument("--manifest", default=str(ROOT / "build" / "link" / "plain" / "manifest.json"))
    ap.add_argument("--top", type=int, default=20)
    ap.add_argument("--json", default=None)
    ap.add_argument("--explain", action="store_true", help="per drift: GOG's functions vs our linked symbols there")
    a = ap.parse_args()
    pairs = load(a.map, a.manifest)
    d, base, out = drifts(pairs)
    if a.explain:
        explain(pairs, base, out, a.map, {g for g, _, _, _ in pairs})
    exact = sum(1 for x in d if x == 0)
    first = next((i for i, b in enumerate(base) if b != 0), len(base))
    print("annotated .text functions %d, exact %d, exact prefix %d (to GOG 0x%08X), baseline changes %d"
          % (len(d), exact, first, pairs[first][0] if first < len(pairs) else 0, len(out)))
    for x in out[: a.top]:
        print("  at %s %+9d B -> baseline %+d  %s  %s" % (x["gog"], x["change"], x["baseline"], x["file"], x["name"][:50]))
    if a.json:
        Path(a.json).write_text(json.dumps(dict(exact=exact, prefix=first, drifts=out), indent=1))


if __name__ == "__main__":
    sys.exit(main())
