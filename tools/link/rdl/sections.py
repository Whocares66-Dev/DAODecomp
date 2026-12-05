"""Subsection table of .rdata/.data for GOG (derived from the image) and our pure link (from the map)."""

import json
import struct
import sys
from pathlib import Path

from common import ROOT, Image, MapFile, addrlib_functions, gog


def cinit_tables(im, cinit_va):
    """(__xi_a, __xi_z, __xc_a, __xc_z) from _cinit's push/mov imm32 operands."""
    b = im.b(cinit_va, 0x90)
    ops = []
    for i in range(len(b) - 5):
        if b[i] in (0x68, 0xBE, 0xBF) and (cinit_va + i + 1) in im.relocs:
            ops.append((b[i], struct.unpack_from("<I", b, i + 1)[0]))
    # VC8 _cinit: push __xi_z; push __xi_a; call _initterm_e ... mov esi,__xc_a; mov edi,__xc_z
    pushes = [v for op, v in ops if op == 0x68]
    xc_a = [v for op, v in ops if op == 0xBE][0]
    xc_z = [v for op, v in ops if op == 0xBF][0]
    near = sorted(v for v in pushes if xc_z < v < xc_z + 0x100)
    xi_a, xi_z = near[0], near[-1]
    return xi_a, xi_z, xc_a, xc_z


def sxdata_run(im, lo, hi, text_lo, text_hi):
    best = (0, 0)
    va = lo
    run, n, prev = None, 0, None
    while va < hi:
        v = im.d(va)
        ok = text_lo <= v + im.ib < text_hi
        if ok and prev is not None and v > prev and run is not None:
            n += 1
        elif ok:
            run, n = va, 1
        else:
            run, n = None, 0
        if n > best[1]:
            best = (run, n)
        prev = v if ok else None
        va += 4
    return best


def gog_layout(im):
    funcs = {n: a for a, n, _ in addrlib_functions() if n in ("_cinit",)}
    xi_a, xi_z, xc_a, xc_z = cinit_tables(im, funcs["_cinit"])
    rd0, rdvs, _ = im.sec[".rdata"]
    t0, tvs, _ = im.sec[".text"]
    iat, iatn = im.dirs["IMAGE_DIRECTORY_ENTRY_IAT"]
    dbgdir, _ = im.dirs["IMAGE_DIRECTORY_ENTRY_DEBUG"]
    tls, tlsn = im.dirs["IMAGE_DIRECTORY_ENTRY_TLS"]
    imp, _ = im.dirs["IMAGE_DIRECTORY_ENTRY_IMPORT"]
    exp, expn = im.dirs["IMAGE_DIRECTORY_ENTRY_EXPORT"]
    # debug data follows .rdata$T
    raw_dbg = struct.unpack_from("<IIHHIIII", im.img, dbgdir - im.ib)
    dbg_va, dbg_n = raw_dbg[6] + im.ib, raw_dbg[5]
    tls_cb = struct.unpack_from("<IIIIII", im.img, tls - im.ib)[3]
    xl_a = tls_cb - 4
    sx, sxn = sxdata_run(im, dbg_va, imp, t0, t0 + tvs)
    sx_end = sx + 4 * sxn
    rtc_end = sx_end + 16
    rows = [
        (".idata$5 (IAT)", iat, iat + iatn),
        (".CRT$XC* (XCA..XCZ)", xc_a, xc_z + 4),
        (".CRT$XI*", xi_a, xi_z + 4),
        (".CRT$XL*/XP*/XT* + pad", xl_a, dbgdir),
        (".rdata (main)", dbgdir, tls),
        (".rdata$T", tls, tls + tlsn),
        (".rdata$debug (+pad)", tls + tlsn, None),
        (".rdata$r", None, sx),
        (".rdata$sxdata", sx, sx_end),
        (".rtc$*", sx_end, rtc_end),
        (".xdata$x", rtc_end, imp),
        (".idata$2..6", imp, exp),
        (".edata", exp, rd0 + rdvs),
    ]
    # .rdata$r begins at the first 16-aligned address after the debug data
    rr = (dbg_va + dbg_n + 7) & ~7
    rows[6] = (rows[6][0], tls + tlsn, rr)
    rows[7] = (rows[7][0], rr, sx)
    return dict(
        rows=rows,
        xc=(xc_a, xc_z),
        xi=(xi_a, xi_z),
        xl_a=xl_a,
        sxdata_count=sxn,
    )


def pure_layout(im, mp):
    starts = {i + 1: im.ib + s.VirtualAddress for i, s in enumerate(im.pe.sections)}
    g = {name: (starts[sec] + off, ln) for sec, off, ln, name in mp.groups}

    def span(names):
        lo = min(g[n][0] for n in names if n in g)
        hi = max(g[n][0] + g[n][1] for n in names if n in g)
        return lo, hi

    xc = span([".CRT$XCA", ".CRT$XCC", ".CRT$XCU", ".CRT$XCZ"])
    xi = span([".CRT$XIA", ".CRT$XIC", ".CRT$XID", ".CRT$XIY", ".CRT$XIZ"])
    xr = span([n for n in g if n.startswith((".CRT$XL", ".CRT$XP", ".CRT$XT"))])
    main = g[".rdata"]
    rows = [
        (".idata$5 (IAT)",) + span([".idata$5"]),
        (".CRT$XC* (XCA..XCZ)",) + xc,
        (".CRT$XI*",) + xi,
        (".CRT$XL*/XP*/XT* + pad", xr[0], main[0]),
        (".rdata (main)", main[0], g[".rdata$T"][0]),
        (".rdata$T",) + span([".rdata$T"]),
        (".rdata$debug (+pad)", g[".rdata$debug"][0], g[".rdata$r"][0]),
        (
            ".rdata$r",
            g[".rdata$r"][0],
            g[".rdata$sxdata"][0] if ".rdata$sxdata" in g else g[".rtc$IAA"][0],
        ),
    ]
    if ".rdata$sxdata" in g:
        rows.append((".rdata$sxdata", g[".rdata$sxdata"][0], g[".rtc$IAA"][0]))
    rtc = span([n for n in g if n.startswith(".rtc$")])
    rows.append((".rtc$*", rtc[0], g[".xdata$x"][0]))
    rows.append((".xdata$x", g[".xdata$x"][0], g[".idata$2"][0]))
    rows.append((".idata$2..6", g[".idata$2"][0], g[".edata"][0]))
    rd0, rdvs, _ = im.sec[".rdata"]
    rows.append((".edata", g[".edata"][0], rd0 + rdvs))
    return dict(rows=rows, groups=g)


def data_split(im, mp, groups):
    """.data initialized / .bss parts of the pure link from the map."""
    d0, dvs, draw = im.sec[".data"]
    init = groups[".data"]
    bss = [(n, v) for n, v in groups.items() if n.startswith(".bss")]
    return dict(
        data_vsize=dvs,
        data_raw=draw,
        init_end=init[0] + init[1] - d0,
        bss_start=min(v[0] for n, v in bss) - d0,
        bss_end=d0 + dvs,
    )


def main():
    pure_dir = Path(sys.argv[1]) if len(sys.argv) > 1 else ROOT / "build" / "pure-exe"
    g = gog()
    p = Image(pure_dir / "DAOrigins.exe")
    mp = MapFile(pure_dir / "DAOrigins.map")
    gl = gog_layout(g)
    pl = pure_layout(p, mp)
    print("%-28s %10s %10s %8s" % ("subsection", "GOG", "pure", "delta"))
    out = []
    tg = tp = 0
    for (n, a, b), (n2, c, d) in zip(gl["rows"], pl["rows"], strict=True):
        assert n == n2, (n, n2)
        out.append(
            dict(name=n, gog=[a, b], pure=[c, d], gog_size=b - a, pure_size=d - c)
        )
        tg += b - a
        tp += d - c
        print(
            "%-28s %10d %10d %+8d   gog %08X..%08X pure %08X..%08X"
            % (n, b - a, d - c, (d - c) - (b - a), a, b, c, d)
        )
    print("%-28s %10d %10d %+8d" % ("TOTAL", tg, tp, tp - tg))
    for name in (".text", ".rdata", ".data"):
        print(
            "%-8s vsize GOG %9d pure %9d delta %+7d  raw GOG %9d pure %9d"
            % (
                name,
                g.sec[name][1],
                p.sec[name][1],
                p.sec[name][1] - g.sec[name][1],
                g.sec[name][2],
                p.sec[name][2],
            )
        )
    ds = data_split(p, mp, pl["groups"])
    print(
        "pure .data init end +0x%X, .bss start +0x%X"
        % (ds["init_end"], ds["bss_start"])
    )
    print(
        "GOG sxdata handlers %d; pure %s"
        % (
            gl["sxdata_count"],
            p.pe.DIRECTORY_ENTRY_LOAD_CONFIG.struct.SEHandlerCount
            if hasattr(p.pe, "DIRECTORY_ENTRY_LOAD_CONFIG")
            else "?",
        )
    )
    json.dump(
        dict(rows=out, gog=dict(xc=gl["xc"], xi=gl["xi"]), pure_data=ds),
        open(pure_dir / "rdl_sections.json", "w"),
        indent=1,
    )


if __name__ == "__main__":
    main()
