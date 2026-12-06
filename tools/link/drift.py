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


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("map")
    ap.add_argument("--manifest", default=str(ROOT / "build" / "link" / "plain" / "manifest.json"))
    ap.add_argument("--top", type=int, default=20)
    ap.add_argument("--json", default=None)
    a = ap.parse_args()
    pairs = load(a.map, a.manifest)
    d, base, out = drifts(pairs)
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
