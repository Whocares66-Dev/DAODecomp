"""Pair the pure link's map symbols with GOG addresses beyond our objects' items: seeds from learned/annotated names
and address-library function names, then relocation targets at equal offsets of paired functions and data, to a
fixed point. Writes PURE_DIR/rdl_pairs.json {pure va: gog va}.

usage: python pairing.py PURE_DIR ROOT
"""

import bisect
import json
import sys
from collections import Counter, defaultdict
from pathlib import Path

from common import Image, MapFile, addrlib_functions, daodb, gog, learned, load_manifest


def main():
    pure_dir, root = Path(sys.argv[1]), Path(sys.argv[2])
    g = gog()
    p = Image(pure_dir / "DAOrigins.exe")
    mp = MapFile(pure_dir / "DAOrigins.map")
    man = load_manifest(root)
    lrn = learned(man)
    af = addrlib_functions()
    gstarts = sorted(a for a, _n, _i in af)
    by_alname = defaultdict(list)
    for a, n, _i in af:
        if n:
            by_alname[n].append(a)
    pvas = mp.vas
    # pure symbol starts (unique va)
    votes = defaultdict(Counter)

    def add(pv, gv, w=1):
        votes[pv][gv] += w

    uniq = defaultdict(list)
    for s in mp.syms:
        uniq[s[1]].append(s)
    for n, ads in lrn.items():
        if len(ads) != 1:
            continue
        c = uniq.get(n)
        if c and len(c) == 1:
            add(c[0][0], next(iter(ads)), 100)
    # address-library names for library functions
    for s in mp.syms:
        if not s[3] or s[2].endswith(".cpp.obj"):
            continue
        n = s[1]
        cands = []
        if n.startswith("?"):
            try:
                dn = daodb.demangle(n)
            except Exception:  # noqa: BLE001
                dn = None
            if dn:
                cands.append(dn)
        else:
            b = n.lstrip("@")
            if b.startswith("_"):
                b = b[1:]
            cands.append(b.split("@")[0])
            cands.append(n.split("@")[0])
        for c in cands:
            if c and len(by_alname.get(c, ())) == 1:
                add(s[0], by_alname[c][0], 10)
                break

    def pext(pv):
        i = bisect.bisect_right(pvas, pv)
        return pvas[i] if i < len(pvas) else pv + 4

    def gext(gv):
        i = bisect.bisect_right(gstarts, gv)
        return gstarts[i] if i < len(gstarts) else gv + 64

    done = set()
    for it in range(6):
        resolved = {pv: c.most_common(1)[0][0] for pv, c in votes.items()}
        new = 0
        for pv, gv in resolved.items():
            if (pv, gv) in done:
                continue
            done.add((pv, gv))
            sec = p.section_of(pv)
            if sec is None or g.section_of(gv) is None:
                continue
            pe = pext(pv)
            n = pe - pv
            if sec == ".text":
                ge = gext(gv)
                if ge - gv != n and not (0 < n <= ge - gv + 16):
                    continue
                n = min(n, ge - gv)
            if n > 0x20000:
                continue
            po = [k for k in range(n - 3) if pv + k in p.relocs]
            go = [k for k in range(n - 3) if gv + k in g.relocs]
            if po != go:
                continue
            for k in po:
                pt, gt = p.d(pv + k), g.d(gv + k)
                s = mp.at_or_before(pt)
                if s is None:
                    continue
                off = pt - s[0]
                tgv = gt - off
                if s[0] not in resolved or resolved[s[0]] != tgv:
                    add(s[0], tgv, 1)
                    new += 1
        print("round %d: %d symbols paired, %d new votes" % (it, len(resolved), new))
        if not new:
            break
    resolved = {pv: c.most_common(1)[0][0] for pv, c in votes.items()}
    json.dump(
        {"%08X" % k: "%08X" % v for k, v in resolved.items()},
        open(pure_dir / "rdl_pairs.json", "w"),
    )
    secs = Counter(p.section_of(k) for k in resolved)
    print("paired by section", dict(secs))


if __name__ == "__main__":
    main()
