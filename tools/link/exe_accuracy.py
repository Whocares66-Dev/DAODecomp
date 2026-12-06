"""Whole-EXE accuracy: bytes of our linked image identical to GOG DAOrigins.exe at the same address.

usage: python tools/link/exe_accuracy.py [OUR.exe] [--gog PATH] [--json OUT]
  OUR.exe defaults to build/pure-exe/DAOrigins.exe of this checkout.

Per section (matched by name): GOG's virtual size, ours, and how many of GOG's bytes our image has identical at the
same RVA (raw data compared; bytes past a section's raw size compare as zero, as the loader maps them). The total
over .text/.rdata/.data is THE number: it only goes up when code and data are both right and at the right address.
Excluded: .rsrc (copied resources), .reloc (derived from the rest), and PE metadata (timestamp, checksum) — out of
scope by the project goal.
"""

import argparse
import json
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
GOG = Path(r"C:\project\DAOAddressLibrary\game\gog\DAOrigins.exe")
SECTIONS = (".text", ".rdata", ".data")


def sections(p):
    d = Path(p).read_bytes()
    pe = struct.unpack_from("<I", d, 0x3C)[0]
    n = struct.unpack_from("<H", d, pe + 6)[0]
    opt = struct.unpack_from("<H", d, pe + 20)[0]
    out = {}
    for i in range(n):
        o = pe + 24 + opt + 40 * i
        name = d[o:o + 8].rstrip(b"\0").decode()
        vs, va, rs, ra = struct.unpack_from("<IIII", d, o + 8)
        raw = d[ra:ra + min(rs, vs)]
        out[name] = dict(va=va, vsize=vs, data=raw + b"\0" * (vs - len(raw)))
    return out


def compare(ours_path, gog_path=GOG):
    g, o = sections(gog_path), sections(ours_path)
    res = {}
    for name in SECTIONS:
        if name not in g or name not in o:
            continue
        gs, os_ = g[name], o[name]
        # compare at the same RVA: offset of our section's data relative to GOG's section start
        shift = os_["va"] - gs["va"]
        gd, od = gs["data"], os_["data"]
        g_nz = len(gd) - gd.count(0)
        same = 0
        nz_same = 0
        start = max(0, shift)
        end = min(len(gd), len(od) + shift)
        if end > start:
            for a, b in zip(gd[start:end], od[start - shift : end - shift]):
                if a == b:
                    same += 1
                    if a != 0:
                        nz_same += 1
        npg = (len(gd) + 4095) // 4096
        eq_pg = 0
        for pg in range(npg):
            s = pg * 4096
            e = min(s + 4096, len(gd))
            j0 = s - shift
            j1 = e - shift
            if j0 >= 0 and j1 <= len(od) and gd[s:e] == od[j0:j1]:
                eq_pg += 1
        res[name] = dict(
            gog=gs["vsize"],
            ours=os_["vsize"],
            delta=os_["vsize"] - gs["vsize"],
            identical=same,
            pct=100.0 * same / max(1, gs["vsize"]),
            non_zero=nz_same,
            non_zero_gog=g_nz,
            non_zero_pct=100.0 * nz_same / max(1, g_nz),
            pages=eq_pg,
            total_pages=npg,
            va_same=gs["va"] == os_["va"],
        )
    tot_g = sum(r["gog"] for r in res.values())
    tot_s = sum(r["identical"] for r in res.values())
    tot_gnz = sum(r["non_zero_gog"] for r in res.values())
    tot_snz = sum(r["non_zero"] for r in res.values())
    tot_pg = sum(r["pages"] for r in res.values())
    tot_gpg = sum(r["total_pages"] for r in res.values())
    res["TOTAL"] = dict(
        gog=tot_g,
        identical=tot_s,
        pct=100.0 * tot_s / max(1, tot_g),
        non_zero=tot_snz,
        non_zero_gog=tot_gnz,
        non_zero_pct=100.0 * tot_snz / max(1, tot_gnz),
        pages=tot_pg,
        total_pages=tot_gpg,
    )
    return res


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("exe", nargs="?", default=str(ROOT / "build" / "pure-exe" / "DAOrigins.exe"))
    ap.add_argument("--gog", default=str(GOG))
    ap.add_argument("--json", default=None)
    a = ap.parse_args()
    res = compare(a.exe, a.gog)
    for k, r in res.items():
        if k == "TOTAL":
            print(
                "%-7s identical %10d / %10d bytes (%6.3f%%)  nz %8d / %8d (%6.3f%%)  pages %4d/%4d"
                % (
                    k,
                    r["identical"],
                    r["gog"],
                    r["pct"],
                    r["non_zero"],
                    r["non_zero_gog"],
                    r["non_zero_pct"],
                    r["pages"],
                    r["total_pages"],
                )
            )
        else:
            print(
                "%-7s identical %10d / %10d bytes (%6.3f%%)  nz %8d / %8d (%6.3f%%)  pages %4d/%4d  size %+d  VA %s"
                % (
                    k,
                    r["identical"],
                    r["gog"],
                    r["pct"],
                    r["non_zero"],
                    r["non_zero_gog"],
                    r["non_zero_pct"],
                    r["pages"],
                    r["total_pages"],
                    r["delta"],
                    "same" if r["va_same"] else "DIFFERENT",
                )
            )
    if a.json:
        Path(a.json).write_text(json.dumps(res, indent=1))


if __name__ == "__main__":
    sys.exit(main())
