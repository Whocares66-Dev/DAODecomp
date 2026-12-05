"""Library members at their exe positions (tools/link/pure_link.py, --order tu_map*).

The exe's .text is the original link line's: engine objects with expat / zlib / EZ LCD code between them, then NXU,
libcpmt and libcmt, then the middleware and the late engine library. A library searched at the end of our link line
puts every member after all our objects. So each member of the prebuilt libraries (the C runtime, libcpmt, the
third_party/built libraries) whose code the exe has is written out as an object and put into the object order at the
exe address of its code.

Where a member's code is in the exe: its .text sections' bytes with the relocated fields masked, compared with the
exe's function starts (the first three bytes index them), plus the functions the address table names like the
member's symbols (C names without their underscores, C++ names undecorated). A match must lie in the library's own
range of the exe (RANGES). The lowest matched address is the member's key; each matched COMDAT's own address goes to the
/ORDER file (known). Members the exe does not have (or that we cannot place) stay in the library.

Output: <outdir>/libobjs/<library>/<n>-<member>.obj (not committed), placement.json next to them.
"""

import collections
import json
import os
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import linklib as L  # noqa: E402
from coff import Coff  # noqa: E402

# the exe's range for each library (dev/layout.md, section 1); library stem -> (low, high)
RANGES = {
    "libcmt": (0x008E0DCB, 0x00909000),
    "libcpmt": (0x008DFD0C, 0x008E0DCB),
    "nxustream2": (0x0089B990, 0x008DFD0C),
    "expat": (0x00852000, 0x00870000),
    "zlib": (0x0083A000, 0x00852000),
    "libjpeg": (0x009F4000, 0x00A1D000),
    "ezlcd": (0x008973E0, 0x0089B990),  # decompiled in src/ThirdParty_LogitechLCD; kept for code_coverage.py
    "tinyxml": (0x004B5000, 0x004C8000),
}
SCN_CODE = 0x20
SCN_COMDAT = 0x1000


def _norm(n):
    return re.sub(r"@\d+$", "", n).lstrip("_")


def _stem(lib):
    return Path(lib).stem.split("-")[0].lower()


def _exe_code():
    import pefile

    pe = pefile.PE(str(L.daodb.EXE), fast_load=True)
    base = pe.OPTIONAL_HEADER.ImageBase
    sec = next(s for s in pe.sections if s.Name.rstrip(b"\0") == b".text")
    return base + sec.VirtualAddress, sec.get_data(), base + pe.OPTIONAL_HEADER.AddressOfEntryPoint


def _section_masked(c, sec):
    """(bytes with relocated fields zeroed, offsets of relocations) of a .text section."""
    data = bytearray(sec["data"])
    for off, _sym, _typ in sec["relocs"]:
        if off + 4 <= len(data):
            data[off : off + 4] = b"\0\0\0\0"
    return bytes(data), [off for off, _s, _t in sec["relocs"]]


def _name_index():
    by = collections.defaultdict(list)
    for a, r in L.daodb.table().items():
        if r["kind"] == "function" and r["name"]:
            by[_norm(r["name"])].append(a)
    return by


def place(ex, outdir, libs):
    """Write the members of libs as objects; return [dict(path, key, lib, member, comdats={name: address})] for the
    members placed in the exe, in key order."""
    base, code, entry_va = _exe_code()
    starts = ex["fns"]
    index = collections.defaultdict(list)
    for a in starts:
        o = a - base
        if o + 3 <= len(code):
            index[code[o : o + 3]].append(a)
    names = _name_index()
    names.setdefault("WinMainCRTStartup", []).append(entry_va)
    rows = []
    for lib in libs:
        stem = _stem(lib)
        if stem not in RANGES or (
            os.environ.get("DAO_MEMBER_LIBS")
            and stem not in os.environ["DAO_MEMBER_LIBS"].split(",")
        ):
            continue
        lo, hi = RANGES[stem]
        d = Path(outdir) / "libobjs" / stem
        d.mkdir(parents=True, exist_ok=True)
        for n, (mname, body, syms) in enumerate(L.read_archive(lib)):
            path = d / (
                "%03d-%s.obj"
                % (
                    n,
                    re.sub(
                        r"[^\w.-]", "_", mname if not mname.startswith("/") else "m"
                    ),
                )
            )
            if not path.exists() or path.stat().st_size != len(body):
                path.write_bytes(body)
            try:
                c = Coff(path)
            except Exception:  # noqa: BLE001
                continue
            found, comdats = [], {}
            for sec in c.sections[1:]:
                if not sec["flags"] & SCN_CODE or len(sec["data"]) < 4:
                    continue
                masked, roffs = _section_masked(c, sec)
                if any(o < 3 for o in roffs):
                    continue
                got = None
                for a in index.get(masked[:3], ()):
                    if not lo <= a < hi:
                        continue
                    o = a - base
                    cand = bytearray(code[o : o + len(masked)])
                    for r in roffs:
                        cand[r : r + 4] = b"\0\0\0\0"
                    if bytes(cand) == masked:
                        got = a
                        break
                if got is not None:
                    found.append(got)
                    for s in c.section_symbols(sec["index"]):
                        if s["storage"] == 2 and sec["flags"] & SCN_COMDAT:
                            comdats[s["name"]] = got
                            break
            named = []
            for sy in syms:
                nm = _norm(L.undecorate(sy, 0x1000) if sy.startswith("?") else sy)
                hits = [a for a in names.get(nm, ()) if lo <= a < hi]
                named += hits
                if sy == "_WinMainCRTStartup" and hits:
                    comdats[sy] = hits[0]
            if found or named:
                rows.append(
                    dict(
                        path=str(path),
                        key=min(named or found),
                        lib=stem,
                        member=mname,
                        comdats=comdats,
                        by_name=bool(named),
                        bytes_at=min(found) if found else None,
                    )
                )
    # identical code in several members (the C runtime's entry variants, tiny stubs) matches one exe address; the exe
    # has one copy (ICF): keep the members whose symbol names the address table gives there, else the first member
    groups = collections.defaultdict(list)
    for r in rows:
        groups[(r["lib"], r["key"])].append(r)
    keep = []
    for g in groups.values():
        named = [r for r in g if r["by_name"]]
        keep += named or g[:1]
    rows = keep
    if os.environ.get("DAO_MEMBER_RANGE"):
        a, b = (int(x, 16) for x in os.environ["DAO_MEMBER_RANGE"].split("-"))
        rows = [r for r in rows if a <= r["key"] < b]
    rows.sort(key=lambda r: r["key"])
    (Path(outdir) / "libobjs" / "placement.json").write_text(
        json.dumps(rows, indent=1), encoding="utf-8"
    )
    return rows
