"""RTTI ledger (.rdata$r records and .data type descriptors) by class name, GOG vs pure.

usage: python rtti.py PURE_DIR
"""

import json
import struct
import sys
from collections import Counter
from pathlib import Path

from common import Image, gog


def parse(im, rr):
    d0, dvs, _ = im.sec[".data"]
    lo, hi = rr
    raw = im.b(d0, dvs)
    # type descriptors: vftable ptr (reloc), 0, ".?A"
    tds = {}
    i = raw.find(b".?A")
    while i >= 0:
        a = d0 + i - 8
        if a in im.relocs and im.d(a + 4) == 0:
            j = raw.find(b"\0", i)
            tds[a] = raw[i:j].decode("latin-1")
        i = raw.find(b".?A", i + 1)
    used = bytearray(hi - lo)

    def mark(a, n):
        for q in range(a - lo, a - lo + n):
            if 0 <= q < len(used):
                used[q] = 1

    chds = {}
    bcds = {}
    for a in range(lo, hi - 16, 4):
        v = struct.unpack_from("<7I", im.img, a - im.ib) if a + 28 <= hi else None
        if v is None:
            break
        # BCD: pTD, numContained, mdisp, pdisp, vdisp, attributes, pCHD
        if (
            v[0] in tds
            and v[1] < 1000
            and a in im.relocs
            and lo <= v[6] < hi
            and (a + 24) in im.relocs
        ):
            bcds[a] = v
    for a in range(lo, hi - 16, 4):
        s, attr, n, pbca = struct.unpack_from("<4I", im.img, a - im.ib)
        if (
            s == 0
            and attr < 16
            and 0 < n < 200
            and (a + 12) in im.relocs
            and lo <= pbca < hi
        ):
            first = im.d(pbca)
            if first in bcds:
                chds[a] = (attr, n, pbca, tds[bcds[first][0]])
    cols = {}
    for a in range(lo, hi - 20, 4):
        s, off, cdo, ptd, pchd = struct.unpack_from("<5I", im.img, a - im.ib)
        if s == 0 and ptd in tds and pchd in chds and (a + 12) in im.relocs:
            cols[a] = (off, cdo, tds[ptd])
    out = Counter()
    sizes = {}
    for a, (off, cdo, name) in cols.items():
        k = ("COL", name, off, cdo)
        out[k] += 1
        sizes[k] = 20
        mark(a, 20)
    for a, (attr, n, pbca, name) in chds.items():
        k = ("CHD", name, attr, n)
        out[k] += 1
        sizes[k] = 16
        mark(a, 16)
        k2 = ("BCA", name, n)
        out[k2] += 1
        sizes[k2] = 4 * n + 1
        mark(pbca, 4 * n + 1)
    for a, v in bcds.items():
        chd = chds.get(v[6])
        k = ("BCD", tds[v[0]], v[1], v[2], v[3], v[4], v[5], chd[3] if chd else None)
        out[k] += 1
        sizes[k] = 28
        mark(a, 28)
    tdc = Counter()
    for a, n in tds.items():
        tdc[n] += 1
    other = bytes(im.b(lo, hi - lo)[q] for q in range(hi - lo) if not used[q])
    return out, sizes, tdc, len(used) - sum(used), sum(1 for x in other if x)


def main():
    pure_dir = Path(sys.argv[1])
    secs = {
        r["name"]: r for r in json.load(open(pure_dir / "rdl_sections.json"))["rows"]
    }
    res = {}
    for side, im in (("gog", gog()), ("pure", Image(pure_dir / "DAOrigins.exe"))):
        res[side] = parse(im, secs[".rdata$r"][side])
        o, sz, tdc, unused, nz = res[side]
        print(
            "%s: %d records (%d B), %d type descriptors, unparsed bytes %d (non-zero %d)"
            % (
                side,
                sum(o.values()),
                sum(sz[k] * v for k, v in o.items()),
                sum(tdc.values()),
                unused,
                nz,
            )
        )
    og, sg, tg, _, _ = res["gog"]
    op, sp, tp, _, _ = res["pure"]
    rows = []
    for k in set(og) | set(op):
        dlt = op.get(k, 0) - og.get(k, 0)
        if dlt:
            rows.append((dlt * (sp.get(k) or sg.get(k)), dlt, k))
    rows.sort(key=lambda r: (r[2][1], r[2][0]))
    tot = sum(r[0] for r in rows)
    print("record delta (pure - GOG): %+d B in %d keys" % (tot, len(rows)))
    for r in rows:
        print("  %+5d B %+d %s" % r)
    tdrows = [
        (n, tp.get(n, 0) - tg.get(n, 0))
        for n in set(tg) | set(tp)
        if tp.get(n, 0) != tg.get(n, 0)
    ]
    print("type descriptor count differences:", len(tdrows))
    for n, dd in sorted(tdrows):
        print("  %+d %s" % (dd, n))
    json.dump(
        dict(rows=[(a, b, list(k)) for a, b, k in rows], td=tdrows),
        open(pure_dir / "rdl_rtti.json", "w"),
        indent=0,
    )


if __name__ == "__main__":
    main()
