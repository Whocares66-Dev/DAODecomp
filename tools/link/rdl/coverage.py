"""Byte ledger of a data subsection: GOG vs pure.

Paired = our object items data_compare placed at a GOG address (both sides at the item's object size).
The rest is matched by content (relocated dwords masked) at the granularity of the pure map's symbols; what is left
is extra (pure) or missing (GOG), each with its owner. Zero runs are counted separately (padding / zero data).

usage: python coverage.py PURE_DIR ROOT
"""

import bisect
import json
import re
import sys
from collections import Counter, defaultdict
from pathlib import Path

from common import Image, MapFile, addrlib_functions, annotated, gog, load_manifest

MARK = b"\xee\xee\xee\xee"


def masked(im, lo, hi):
    b = bytearray(im.b(lo, hi - lo))
    for a in range(lo, hi):
        if a in im.relocs and a + 4 <= hi:
            b[a - lo : a - lo + 4] = MARK
    return bytes(b)


def union(iv):
    iv.sort()
    out = []
    for a, b in iv:
        if out and a <= out[-1][1]:
            out[-1][1] = max(out[-1][1], b)
        else:
            out.append([a, b])
    return out


def complement(lo, hi, cov):
    out, cur = [], lo
    for a, b in cov:
        a, b = max(a, lo), min(b, hi)
        if a >= b:
            continue
        if a > cur:
            out.append((cur, a))
        cur = max(cur, b)
    if cur < hi:
        out.append((cur, hi))
    return out


def short(o):
    return (o or "").replace("\\", "/")


def main():
    pure_dir = Path(sys.argv[1])
    root = Path(sys.argv[2])
    sections_wanted = sys.argv[3].split(",") if len(sys.argv) > 3 else None
    g = gog()
    p = Image(pure_dir / "DAOrigins.exe")
    mp = MapFile(pure_dir / "DAOrigins.map")
    secs = json.load(open(pure_dir / "rdl_sections.json"))
    items = json.load(open(root / "build" / "link" / "data" / "items.json"))
    man = load_manifest(root)
    ann, _ = annotated(man)
    ann_sorted = sorted(ann)
    fstarts = sorted(a for a, _n, _i in addrlib_functions())

    # GOG: every reloc site in code pointing into data -> referencing function start
    gref = defaultdict(set)
    t0, tvs, _ = g.sec[".text"]
    for a in g.relocs:
        if t0 <= a < t0 + tvs:
            t = g.d(a)
            if 0xADA000 <= t < 0xC4E000:
                i = bisect.bisect_right(fstarts, a) - 1
                gref[t].add(fstarts[i] if i >= 0 else a)

    def ref_srcs(lo, hi):
        out = Counter()
        for t in range(lo, hi):
            for f in gref.get(t, ()):
                j = bisect.bisect_right(ann_sorted, f) - 1
                if j >= 0 and ann_sorted[j] == f:
                    out[ann[f]] += 1
                else:
                    out["fn@%08X" % f] += 1
        return out

    # pure VA of each item: by name (+ object basename for statics)
    stat = defaultdict(list)
    for s in mp.syms:
        stat[s[1]].append(s)

    def pure_va(it):
        c = stat.get(it["name"])
        if not c:
            return None
        if len(c) == 1:
            return c[0][0]
        base = Path(it["obj"]).name + ".obj"
        c2 = [s for s in c if s[2] == base or s[2].endswith(":" + base)]
        return c2[0][0] if len(c2) == 1 else None

    rows = {r["name"]: r for r in secs["rows"]}
    ptargets = sorted({p.d(a) for a in p.relocs})
    allcuts = sorted(set(ptargets) | set(mp.vas))
    data0, dvs, draw = g.sec[".data"]
    pd0, pdvs, _ = p.sec[".data"]
    # data subsections: GOG init end from the first .bss item address
    regions = {k: (tuple(v["gog"]), tuple(v["pure"])) for k, v in rows.items()}
    pdata = secs["pure_data"]
    regions[".data (init)"] = ((data0, None), (pd0, pd0 + pdata["init_end"]))
    regions[".bss"] = ((None, data0 + dvs), (pd0 + pdata["bss_start"], pd0 + pdvs))

    pairs = []
    for it in items:
        if not it.get("address") or it["status"] == "unbound":
            continue
        pv = pure_va(it)
        if pv is None:
            continue
        sz = it["size"]
        i = bisect.bisect_right(mp.vas, pv)
        if i < len(mp.vas) and mp.vas[i] - pv < sz and it["category"] != "vbtable":
            sz = mp.vas[i] - pv
        pairs.append((int(it["address"], 16), pv, sz, it))
    # library / CRT symbols paired through relocations (pairing.py), verified by content
    have = {pv for ga, pv, sz, it in pairs}
    rp = pure_dir / "rdl_pairs.json"
    extra_pairs = 0
    if rp.exists():
        for k, v in json.load(open(rp)).items():
            pv, gv = int(k, 16), int(v, 16)
            if pv in have:
                continue
            sec_p = p.section_of(pv)
            if sec_p not in (".rdata", ".data") or g.section_of(gv) != sec_p:
                continue
            i = bisect.bisect_right(mp.vas, pv)
            n = (mp.vas[i] if i < len(mp.vas) else pv + 4) - pv
            if n <= 0 or n > 0x10000:
                continue
            pb = masked(p, pv, pv + n)
            t = len(pb.rstrip(bytes(1)))
            if t == 0:
                # zero data (.bss or zero-initialized): pair the whole extent
                t = n
            elif masked(g, gv, gv + t) != pb[:t]:
                continue
            sym = mp.at_or_before(pv)
            pairs.append(
                (
                    gv,
                    pv,
                    t,
                    dict(
                        name=sym[1],
                        obj=sym[2],
                        category="library/CRT (reloc-paired)",
                        section=".bss" if pv >= pd0 + pdata["bss_start"] else sec_p,
                    ),
                )
            )
            extra_pairs += 1
    print("reloc-paired library symbols added:", extra_pairs)
    # GOG .data init end: lowest GOG address of a bss item; pure likewise
    graw = g.b(data0, draw)
    last_nz = data0 + len(graw.rstrip(bytes(1)))
    gb = sorted(
        ga
        for ga, pv, sz, it in pairs
        if it["section"].startswith(".bss") and ga >= last_nz
    )
    gbss0 = gb[0]
    gd_above = sorted(
        (ga, it["name"])
        for ga, pv, sz, it in pairs
        if not it["section"].startswith(".bss")
        and it["section"].startswith(".data")
        and ga >= gbss0
    )
    print(
        "GOG last non-zero .data byte %08X; first bound .bss item at/after it %08X; init .data items bound above: %d %s"
        % (last_nz, gbss0, len(gd_above), gd_above[:3])
    )
    regions[".data (init)"] = ((data0, gbss0), regions[".data (init)"][1])
    regions[".bss"] = ((gbss0, data0 + dvs), regions[".bss"][1])

    out = {}
    pair_dump = {}
    for name, ((glo, ghi), (plo, phi)) in regions.items():
        if sections_wanted and name not in sections_wanted:
            continue
        if name in (
            ".xdata$x",
            ".rdata$sxdata",
            ".idata$5 (IAT)",
            ".idata$2..6",
            ".edata",
            ".rdata$T",
            ".CRT$XC* (XCA..XCZ)",
            ".CRT$XI*",
        ):
            continue
        gcov, pcov, prs = [], [], []
        for ga, pv, sz, it in pairs:
            if glo <= ga < ghi and plo <= pv < phi:
                gcov.append((ga, ga + sz))
                pcov.append((pv, pv + sz))
                prs.append((ga, pv, sz, it))
        gu, pu = union(gcov), union(pcov)
        pair_dump[name] = dict(
            gog=[glo, ghi],
            pure=[plo, phi],
            pairs=[
                (ga, pv, min(sz, ghi - ga, phi - pv), it["name"], it["obj"])
                for ga, pv, sz, it in prs
            ],
        )
        gcs = sum(max(0, min(b, ghi) - max(a, glo)) for a, b in gu)
        pcs = sum(max(0, min(b, phi) - max(a, plo)) for a, b in pu)
        gun, pun = complement(glo, ghi, gu), complement(plo, phi, pu)
        # pure uncovered pieces at map-symbol granularity
        pieces = [[a, b, mp.at_or_before(a)] for a, b in pun]
        gtext = bytearray()
        gpos = []  # (offset in gtext, gva)
        for a, b in gun:
            gpos.append((len(gtext), a))
            gtext += masked(g, a, b) + b"\x01\x02\x03\x04"  # separator
        gtext = bytes(gtext)
        goffs = [x[0] for x in gpos]
        used = bytearray(len(gtext))
        matched, extra = [], []
        import heapq

        heap = [(-(e - c), c, e, id(sym), sym) for c, e, sym in pieces]
        heapq.heapify(heap)
        while heap:
            _n, c, e, _i, sym = heapq.heappop(heap)
            raw = masked(p, c, e)
            lead = len(raw) - len(raw.lstrip(bytes(1)))
            body = raw.lstrip(bytes(1)).rstrip(bytes(1))
            c = c + lead
            if not body:
                continue
            pos = 0
            hit = -1
            informative = len(body.replace(MARK, b"").replace(bytes(1), b""))
            while informative >= 4:
                k = gtext.find(body, pos)
                if k < 0:
                    break
                jj = bisect.bisect_right(goffs, k) - 1
                rend = goffs[jj + 1] - 4 if jj + 1 < len(goffs) else len(gtext) - 4
                if k + len(body) <= rend and not any(used[k : k + len(body)]):
                    hit = k
                    break
                pos = k + 1
            if hit >= 0:
                for q in range(hit, hit + len(body)):
                    used[q] = 1
                j = bisect.bisect_right(goffs, hit) - 1
                matched.append((c, len(body), gpos[j][1] + hit - gpos[j][0], sym))
                continue
            e_ = c + len(body)
            i0 = bisect.bisect_right(allcuts, c)
            i1 = bisect.bisect_left(allcuts, e_)
            if i1 > i0:
                mid = (c + e_) // 2
                cands = allcuts[i0:i1]
                k = min(cands, key=lambda x: abs(x - mid))
                s1, s2 = mp.at_or_before(c), mp.at_or_before(k)
                heapq.heappush(heap, (-(k - c), c, k, id(s1), s1))
                heapq.heappush(heap, (-(e_ - k), k, e_, id(s2) + 1, s2))
                continue
            if len(body) > 48:
                # split at an inner zero run of >= 4 bytes, else in halves (4-aligned)
                m = re.search(b"\x00{4,}", body[4:-4])
                if m:
                    cut = 4 + m.start()
                    cut2 = 4 + m.end()
                else:
                    cut = cut2 = (len(body) // 2) & ~3
                heapq.heappush(heap, (-cut, c, c + cut, id(sym), sym))
                heapq.heappush(
                    heap,
                    (-(len(body) - cut2), c + cut2, c + len(body), id(sym) + 1, sym),
                )
                continue
            extra.append((c, len(body), sym))
        # remaining GOG uncovered bytes (not used, not separator), non-zero runs = missing
        missing = []
        zero_g = 0
        for j, (off, a) in enumerate(gpos):
            end = goffs[j + 1] - 4 if j + 1 < len(goffs) else len(gtext) - 4
            run = None
            for q in range(off, end):
                if used[q]:
                    if run:
                        missing.append(run)
                        run = None
                    continue
                if gtext[q] == 0 and (run is None):
                    zero_g += 1
                    continue
                va = a + q - off
                if run is None:
                    run = [va, va + 1]
                else:
                    run[1] = va + 1
            if run:
                missing.append(run)
        # trim trailing zeros of missing runs into zero_g
        mis = []
        for a, b in missing:
            body = g.b(a, b - a)
            t = len(body.rstrip(b"\0"))
            zero_g += (b - a) - t
            if t:
                mis.append((a, a + t))
        pun_total = sum(b - a for a, b in pun)
        zero_p = pun_total - sum(x[1] for x in matched) - sum(x[1] for x in extra)
        gsize, psize = ghi - glo, phi - plo
        res = dict(
            gog=gsize,
            pure=psize,
            delta=psize - gsize,
            paired_gog=gcs,
            paired_pure=pcs,
            matched_by_content=sum(x[1] for x in matched),
            extra=sum(x[1] for x in extra),
            missing=sum(b - a for a, b in mis),
            zero_gog=zero_g,
            zero_pure=zero_p,
        )
        chk = (
            (pcs - gcs)
            + res["extra"]
            - res["missing"]
            + (zero_p - zero_g)
            + (res["matched_by_content"] - sum(x[1] for x in matched))
        )
        res["check"] = chk
        gun_total = sum(b - a for a, b in gun)
        res["gsum"] = gcs + gun_total - gsize
        res["gsum2"] = gun_total - (
            sum(x[1] for x in matched) + zero_g + res["missing"]
        )
        res["psum"] = pcs + pun_total - psize
        print(
            "   self-checks gsum %d gsum2 %d psum %d used %d"
            % (res["gsum"], res["gsum2"], res["psum"], sum(used))
        )
        # owners
        ex_rows = []
        for c, n, sym in sorted(extra):
            ex_rows.append(
                dict(
                    pva="%08X" % c,
                    size=n,
                    sym=sym[1] if sym else None,
                    obj=sym[2] if sym else None,
                    off=c - sym[0] if sym else None,
                )
            )
        mi_rows = []
        for a, b in mis:
            # neighbours: nearest paired items before/after on GOG side
            before = max(
                (x for x in prs if x[0] + x[2] <= a), key=lambda x: x[0], default=None
            )
            after = min((x for x in prs if x[0] >= b), key=lambda x: x[0], default=None)
            mi_rows.append(
                dict(
                    gva="%08X" % a,
                    size=b - a,
                    head=g.b(a, min(32, b - a)).hex(),
                    refs=dict(ref_srcs(a, b).most_common(4)),
                    before=(before[3]["name"], before[3]["obj"]) if before else None,
                    after=(after[3]["name"], after[3]["obj"]) if after else None,
                )
            )

        # overlaps: several of our items on one address range of one side (merged there, separate on the other)
        def overlaps(side):
            k = 0 if side == "gog" else 1
            lo_, hi_ = (glo, ghi) if side == "gog" else (plo, phi)
            rows_, end, prev = [], None, None
            for x in sorted(prs, key=lambda x: (x[k], -x[2])):
                a = x[k]
                b = a + x[2]
                if end is not None and a < end:
                    ov = min(b, end, hi_) - max(a, lo_)
                    if ov > 0:
                        rows_.append(
                            dict(
                                size=ov,
                                item=x[3]["name"],
                                obj=x[3]["obj"],
                                cat=x[3]["category"],
                                over=prev[3]["name"],
                                over_obj=prev[3]["obj"],
                                at="%08X" % a,
                            )
                        )
                if end is None or b > end:
                    end, prev = b, x
            return rows_

        res["overlap_gog"] = overlaps("gog")
        res["overlap_pure"] = overlaps("pure")
        if name == ".bss":
            # GOG: split uncovered runs at every address the exe's code references
            refs_sorted = sorted(t for t in gref if glo <= t < ghi)
            mrows = []
            for a, b in gun:
                i0 = bisect.bisect_left(refs_sorted, a)
                cuts = (
                    [a]
                    + [
                        t
                        for t in refs_sorted[i0 : bisect.bisect_left(refs_sorted, b)]
                        if t > a
                    ]
                    + [b]
                )
                for i in range(len(cuts) - 1):
                    rs = ref_srcs(cuts[i], cuts[i] + 1)
                    mrows.append(
                        dict(
                            gva="%08X" % cuts[i],
                            size=cuts[i + 1] - cuts[i],
                            refs=dict(rs.most_common(3)),
                        )
                    )
            res["bss_gog_uncovered"] = mrows
            prow = []
            for a, b in pun:
                cuts = sorted({a} | {s[0] for s in mp.in_range(a, b)} | {b})
                for i in range(len(cuts) - 1):
                    sym = mp.at_or_before(cuts[i])
                    prow.append(
                        dict(
                            pva="%08X" % cuts[i],
                            size=cuts[i + 1] - cuts[i],
                            sym=sym[1] if sym else None,
                            obj=sym[2] if sym else None,
                        )
                    )
            res["bss_pure_uncovered"] = prow
        res["extra_rows"] = ex_rows
        res["missing_rows"] = mi_rows
        res["matched_rows"] = [
            dict(
                pva="%08X" % c,
                size=n,
                gva="%08X" % gv,
                sym=s[1] if s else None,
                obj=s[2] if s else None,
            )
            for c, n, gv, s in matched
        ]
        out[name] = res
        print(
            "%-22s GOG %8d pure %8d delta %+6d | paired %d/%d content %d extra %d missing %d zeroG %d zeroP %d check %+d"
            % (
                name,
                gsize,
                psize,
                psize - gsize,
                gcs,
                pcs,
                res["matched_by_content"],
                res["extra"],
                res["missing"],
                zero_g,
                zero_p,
                chk - (psize - gsize),
            )
        )
    json.dump(pair_dump, open(pure_dir / "rdl_cov_pairs.json", "w"))
    json.dump(
        out,
        open(
            pure_dir
            / (
                "rdl_cov%s.json"
                % (
                    ""
                    if not sections_wanted
                    else "_" + re.sub(r"\W", "", sections_wanted[0])
                )
            ),
            "w",
        ),
        indent=0,
    )


if __name__ == "__main__":
    main()
