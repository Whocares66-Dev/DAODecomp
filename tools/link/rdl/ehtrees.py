""".xdata$x and .rdata$sxdata ledger: C++ EH FuncInfo trees of GOG and pure, paired through their functions.

usage: python ehtrees.py PURE_DIR ROOT
"""

import bisect
import json
import struct
import sys
from collections import defaultdict
from pathlib import Path

from common import (
    Image,
    MapFile,
    addrlib_functions,
    annotated,
    gog,
    learned,
    load_manifest,
)

MAGIC = (0x19930520, 0x19930521, 0x19930522)


def trees(im, lo, hi):
    """{funcinfo va: (size of the tree's own bytes, [ranges])}"""
    out = {}
    for a in range(lo, hi - 4, 4):
        m = im.d(a)
        if m not in MAGIC:
            continue
        max_state, p_unwind, n_try, p_try = struct.unpack_from(
            "<IIII", im.img, a + 4 - im.ib
        )
        if max_state > 100000 or n_try > 10000:
            continue
        if max_state and not (lo <= p_unwind < hi):
            continue
        fsz = 36 if m == 0x19930522 else 32
        if m == 0x19930520:
            fsz = 28
        rng = [(a, a + fsz)]
        if max_state:
            rng.append((p_unwind, p_unwind + 8 * max_state))
        if n_try and lo <= p_try < hi:
            rng.append((p_try, p_try + 20 * n_try))
            for t in range(n_try):
                ncatch, parr = struct.unpack_from(
                    "<II", im.img, p_try + 20 * t + 12 - im.ib
                )
                if ncatch and lo <= parr < hi:
                    rng.append((parr, parr + 16 * ncatch))
        out[a] = rng
    return out


def stubs(im, text_lo, text_hi, fis):
    """{funcinfo: [handler stub va]} from 'mov eax, imm32' (B8) with a reloc; {stub: [function va]} from push imm32."""
    fi_stub = defaultdict(list)
    for a in im.relocs:
        if text_lo < a < text_hi and im.img[a - 1 - im.ib] == 0xB8:
            t = im.d(a)
            if t in fis:
                fi_stub[t].append(a - 1)
    return fi_stub


def stub_users(im, text_lo, text_hi, stubset):
    use = defaultdict(list)
    for a in im.relocs:
        if text_lo < a < text_hi and im.img[a - 1 - im.ib] == 0x68:
            t = im.d(a)
            if t in stubset:
                use[t].append(a - 1)
    return use


def main():
    pure_dir = Path(sys.argv[1])
    root = Path(sys.argv[2])
    g = gog()
    p = Image(pure_dir / "DAOrigins.exe")
    mp = MapFile(pure_dir / "DAOrigins.map")
    secs = {
        r["name"]: r for r in json.load(open(pure_dir / "rdl_sections.json"))["rows"]
    }
    man = load_manifest(root)
    ann, _ = annotated(man)
    lrn = learned(man)
    fstarts = sorted(a for a, _n, _i in addrlib_functions())
    falib = {a: n for a, n, _i in addrlib_functions()}

    def gfunc(va):
        i = bisect.bisect_right(fstarts, va) - 1
        return fstarts[i] if i >= 0 else None

    res = {}
    for side, im in (("gog", g), ("pure", p)):
        lo, hi = secs[".xdata$x"][side]
        tr = trees(im, lo, hi)
        t0, tvs, _ = im.sec[".text"]
        fs = stubs(im, t0, t0 + tvs, tr)
        slo, shi = secs[".rdata$sxdata"][side]
        sx = sorted(im.d(a) + im.ib for a in range(slo, shi, 4))
        for k, v in fs.items():
            fs[k] = [sx[bisect.bisect_right(sx, x) - 1] for x in v]
        allst = {s for v in fs.values() for s in v}
        us = stub_users(im, t0, t0 + tvs, allst)
        covered = sorted({x for r in tr.values() for x in r})
        cov = 0
        last = lo
        for a, b in covered:
            a = max(a, last)
            if b > a:
                cov += b - a
                last = b
        res[side] = dict(trees=tr, fi_stub=fs, stub_use=us, covered=cov, size=hi - lo)
        print(
            "%s: %d FuncInfo trees, %d bytes in trees, section %d, other %d, stubs %d"
            % (side, len(tr), cov, hi - lo, hi - lo - cov, len(allst))
        )

    # owner function of each tree
    def owner_pure(fi):
        out = []
        for st in res["pure"]["fi_stub"].get(fi, []):
            for u in res["pure"]["stub_use"].get(st, []):
                s = mp.at_or_before(u)
                out.append(s[1] if s else "?")
        if not out:
            s = mp.at_or_before(fi)
        return out

    def owner_gog(fi):
        out = []
        for st in res["gog"]["fi_stub"].get(fi, []):
            for u in res["gog"]["stub_use"].get(st, []):
                out.append(gfunc(u))
        return out

    def tsize(tr):
        return sum(b - a for a, b in tr)

    g_by_func = {}
    for fi, tr in res["gog"]["trees"].items():
        for f in owner_gog(fi):
            g_by_func.setdefault(f, fi)
    paired_g = set()
    extra = []
    diff = []
    for fi, tr in res["pure"]["trees"].items():
        names = owner_pure(fi)
        gfi = None
        for n in names:
            ads = lrn.get(n)
            if ads:
                for ga in sorted(ads, key=lambda x: -len(ads[x])):
                    if ga in g_by_func:
                        gfi = g_by_func[ga]
                        break
            if gfi:
                break
        if gfi is None or gfi in paired_g:
            obj = None
            if names:
                s = mp.by_name.get(names[0])
                obj = s[0][2] if s else None
            extra.append(
                dict(
                    pfi="%08X" % fi,
                    size=tsize(tr),
                    funcs=names[:3],
                    obj=obj,
                    dup_of_gog=("%08X" % gfi) if gfi else None,
                )
            )
            continue
        paired_g.add(gfi)
        d = tsize(tr) - tsize(res["gog"]["trees"][gfi])
        if d:
            diff.append(
                dict(pfi="%08X" % fi, gfi="%08X" % gfi, delta=d, funcs=names[:2])
            )
    missing = []
    for fi, tr in res["gog"]["trees"].items():
        if fi in paired_g:
            continue
        fs = owner_gog(fi)
        missing.append(
            dict(
                gfi="%08X" % fi,
                size=tsize(tr),
                funcs=[
                    "%08X %s %s" % (f, falib.get(f, ""), ann.get(f, ""))
                    for f in fs[:3]
                    if f
                ],
            )
        )
    # second pass: pair leftover trees by shape in address order
    import difflib

    def shape(im, fi):
        m, ms, pu, nt, pt = struct.unpack_from("<IIIII", im.img, fi - im.ib)
        tos = (
            tuple(
                struct.unpack_from("<i", im.img, pu + 8 * k - im.ib)[0]
                for k in range(ms)
            )
            if ms
            else ()
        )
        cat = (
            tuple(
                struct.unpack_from("<I", im.img, pt + 20 * t + 12 - im.ib)[0]
                for t in range(nt)
            )
            if nt
            else ()
        )
        return (m, ms, nt, tos, cat)

    extra.sort(key=lambda x: x["pfi"])
    missing.sort(key=lambda x: x["gfi"])
    a = [shape(p, int(x["pfi"], 16)) for x in extra]
    b = [shape(g, int(x["gfi"], 16)) for x in missing]
    sm_ = difflib.SequenceMatcher(None, a, b, autojunk=False)
    pe, pm = set(), set()
    for blk in sm_.get_matching_blocks():
        for k in range(blk.size):
            pe.add(blk.a + k)
            pm.add(blk.b + k)
    # then any remaining equal shapes regardless of order
    rem_b = defaultdict(list)
    for j, sh in enumerate(b):
        if j not in pm:
            rem_b[sh].append(j)
    for i, sh in enumerate(a):
        if i in pe:
            continue
        if rem_b.get(sh):
            j = rem_b[sh].pop(0)
            pe.add(i)
            pm.add(j)
    shape_pairs = len(pe)
    extra = [x for i, x in enumerate(extra) if i not in pe]
    missing = [x for j, x in enumerate(missing) if j not in pm]
    print("shape-paired leftovers: %d" % shape_pairs)
    se = sum(x["size"] for x in extra)
    sm = sum(x["size"] for x in missing)
    sd = sum(x["delta"] for x in diff)
    other = (res["pure"]["size"] - res["pure"]["covered"]) - (
        res["gog"]["size"] - res["gog"]["covered"]
    )
    print(
        "extra trees %d (%d B), missing trees %d (%d B), paired size diffs %d (%+d B), non-tree bytes %+d -> total %+d (section delta %+d)"
        % (
            len(extra),
            se,
            len(missing),
            sm,
            len(diff),
            sd,
            other,
            se - sm + sd + other,
            res["pure"]["size"] - res["gog"]["size"],
        )
    )
    # sxdata: handler counts
    for side, im in (("gog", g), ("pure", p)):
        lo, hi = secs[".rdata$sxdata"][side]
        hs = [im.d(a) + im.ib for a in range(lo, hi, 4)]
        allst = {s for v in res[side]["fi_stub"].values() for s in v}
        res[side]["sx"] = hs
        print(
            "%s sxdata handlers %d, of which C++ EH stubs %d, other %d"
            % (
                side,
                len(hs),
                sum(1 for h in hs if h in allst),
                sum(1 for h in hs if h not in allst),
            )
        )
    json.dump(
        dict(
            extra=extra,
            missing=missing,
            diff=diff,
            other=[
                "%08X" % h
                for h in res["pure"]["sx"]
                if h not in {s for v in res["pure"]["fi_stub"].values() for s in v}
            ],
            gother=[
                "%08X" % h
                for h in res["gog"]["sx"]
                if h not in {s for v in res["gog"]["fi_stub"].values() for s in v}
            ],
        ),
        open(pure_dir / "rdl_eh.json", "w"),
        indent=0,
    )


if __name__ == "__main__":
    main()
