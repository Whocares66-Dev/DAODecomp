"""Anchor-gap ledger of a data subsection: the paired items (data_compare items + relocation pairs) that keep the same
order in both images form a chain; every byte of either side is then an anchor (same size both sides), a moved anchor
(out of order: same size both sides, elsewhere), or a gap between two consecutive chain anchors. The section delta is
exactly the sum of the gap deltas. Each gap lists what our side holds (map symbols, objects) and which exe code
references the exe side.

usage: python gaps.py PURE_DIR ROOT
"""

import bisect
import json
import sys
from collections import Counter
from pathlib import Path

from common import Image, MapFile, addrlib_functions, annotated, gog, load_manifest


def lis(seq):
    """indices of a longest strictly increasing subsequence of seq"""
    tails, prev, idx = [], [-1] * len(seq), []
    for i, x in enumerate(seq):
        j = bisect.bisect_left(tails, x)
        if j == len(tails):
            tails.append(x)
            idx.append(i)
        else:
            tails[j] = x
            idx[j] = i
        prev[i] = idx[j - 1] if j > 0 else -1
    out, k = [], idx[-1] if idx else -1
    while k >= 0:
        out.append(k)
        k = prev[k]
    return out[::-1]


def main():
    pure_dir, root = Path(sys.argv[1]), Path(sys.argv[2])
    g = gog()
    p = Image(pure_dir / "DAOrigins.exe")
    mp = MapFile(pure_dir / "DAOrigins.map")
    cov = json.load(open(pure_dir / "rdl_cov_pairs.json"))
    covd = json.load(open(pure_dir / "rdl_cov.json"))
    man = load_manifest(root)
    ann, _ = annotated(man)
    ann_sorted = sorted(ann)
    fstarts = sorted(a for a, _n, _i in addrlib_functions())
    gref = {}
    t0, tvs, _ = g.sec[".text"]
    for a in g.relocs:
        if t0 <= a < t0 + tvs:
            t = g.d(a)
            if 0xADA000 <= t < 0xC4E000:
                i = bisect.bisect_right(fstarts, a) - 1
                gref.setdefault(t, set()).add(fstarts[i] if i >= 0 else a)

    def src_of(f):
        j = bisect.bisect_right(ann_sorted, f) - 1
        if j >= 0 and ann_sorted[j] == f:
            return ann[f]
        if (
            j >= 0
            and j + 1 < len(ann_sorted)
            and ann[ann_sorted[j]] == ann[ann_sorted[j + 1]]
        ):
            return ann[ann_sorted[j]]
        return "fn@%08X" % f

    out = {}
    for sec, d in cov.items():
        (glo, ghi), (plo, phi) = d["gog"], d["pure"]
        # drop overlaps on either side (keep the first)
        items = sorted(d["pairs"])
        chosen = []
        last_g = glo
        for a, b, n, nm, o in items:
            if a < last_g:
                continue
            chosen.append((a, b, n, nm, o))
            last_g = a + n
        # pure-side overlap removal
        chosen.sort(key=lambda x: x[1])
        c2, last_p = [], plo
        for x in chosen:
            if x[1] < last_p:
                continue
            c2.append(x)
            last_p = x[1] + x[2]
        c2.sort()
        chain_idx = set(lis([x[1] for x in c2]))
        chain = [c2[i] for i in sorted(chain_idx)]
        moved = [c2[i] for i in range(len(c2)) if i not in chain_idx]
        cm = covd.get(sec, {}).get("matched_rows", [])
        moved_g = sorted(
            [(x[0], x[0] + x[2]) for x in moved]
            + [(int(r["gva"], 16), int(r["gva"], 16) + r["size"]) for r in cm]
        )
        moved_p = sorted(
            [(x[1], x[1] + x[2]) for x in moved]
            + [(int(r["pva"], 16), int(r["pva"], 16) + r["size"]) for r in cm]
        )

        def inside(iv, lo, hi):
            s = 0
            i = bisect.bisect_left(iv, (lo, lo))
            while i < len(iv) and iv[i][0] < hi:
                s += max(0, min(iv[i][1], hi) - max(iv[i][0], lo))
                i += 1
            return s

        gaps = []
        bounds = (
            [(glo, plo, None)] + [(x[0], x[1], x) for x in chain] + [(ghi, phi, None)]
        )
        for i in range(len(bounds) - 1):
            ga, pa, xa = bounds[i]
            if xa is not None:
                ga, pa = ga + xa[2], pa + xa[2]
            gb, pb, xb = bounds[i + 1]
            gn = max(0, gb - ga) - inside(moved_g, ga, gb)
            pn = max(0, pb - pa) - inside(moved_p, pa, pb)
            if gn != pn:
                syms = [(s[1], s[2], s[0]) for s in mp.in_range(pa, pb)]
                head = mp.at_or_before(pa)
                refs = Counter()
                for t in range(ga, gb):
                    for f in gref.get(t, ()):
                        refs[src_of(f)] += 1
                gaps.append(
                    dict(
                        delta=pn - gn,
                        gog=["%08X" % ga, gb - ga, gn],
                        pure=["%08X" % pa, pb - pa, pn],
                        after=xa[3] if xa else None,
                        after_obj=xa[4] if xa else None,
                        before=xb[3] if xb else None,
                        pure_syms=[(n[:120], o) for n, o, _v in syms[:12]],
                        pure_head=(head[1][:120], head[2]) if head else None,
                        gog_refs=dict(refs.most_common(6)),
                        gog_head=g.b(ga, min(24, max(0, gb - ga))).hex(),
                        pure_head_bytes=p.b(pa, min(24, max(0, pb - pa))).hex(),
                    )
                )
        tot = sum(x["delta"] for x in gaps)
        print(
            "%-16s delta %+6d = sum of %d gap deltas %+d; chain %d anchors, moved %d (%d B)"
            % (
                sec,
                (phi - plo) - (ghi - glo),
                len(gaps),
                tot,
                len(chain),
                len(moved),
                sum(x[2] for x in moved),
            )
        )
        gaps.sort(key=lambda x: -abs(x["delta"]))
        out[sec] = dict(delta=(phi - plo) - (ghi - glo), gaps=gaps)
    json.dump(out, open(pure_dir / "rdl_gaps.json", "w"), indent=0)


if __name__ == "__main__":
    main()
