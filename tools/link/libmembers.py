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
# kept as single (low, high) tuples for tools/link/code_coverage.py compatibility
RANGES = {
    "libcmt": (0x008E0DCB, 0x00909000),
    "libcpmt": (0x008DFD0C, 0x008E0DCB),
    "nxustream2": (0x0089B990, 0x008DFD0C),
    "expat": (0x00852000, 0x00870000),
    "zlib": (0x0083A000, 0x00852000),
    "libjpeg": (0x009F4000, 0x00A1D000),
    "ezlcd": (0x008973E0, 0x0089B990),  # decompiled in src/ThirdParty_LogitechLCD; kept for code_coverage.py
    "tinyxml": (0x004B5000, 0x004B8AE0),
}
# late post-middleware pass at the end of .text (0x00A6E230..0x00A6E990)
EXTRA_RANGES = {
    "zlib": [(0x00A6E230, 0x00A6E25C)],
    "libcmt": [(0x00A6E25C, 0x00A6E990)],
}
SCN_CODE = 0x20
SCN_COMDAT = 0x1000


def _norm(n):
    return re.sub(r"@\d+$", "", n).lstrip("_@")


def _stem(lib):
    return Path(lib).stem.split("-")[0].lower()


def _ranges(stem):
    return [RANGES[stem]] + EXTRA_RANGES.get(stem, [])


def _in_ranges(stem, a):
    return any(lo <= a < hi for lo, hi in _ranges(stem))


def _non_reloc_probes(mlen, masked, roffs):
    """Return up to two (offset, byte) probes outside all 4-byte relocation slots."""
    rel = set()
    for r in roffs:
        for j in range(r, min(r + 4, mlen)):
            rel.add(j)
    probes = [(i, masked[i]) for i in range(mlen) if i not in rel]
    if len(probes) >= 2:
        return probes[0], probes[-1]
    return (probes[0] if probes else None), None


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
    db_name_at = {}
    for a, r in L.daodb.table().items():
        if r["kind"] == "function" and r["name"]:
            nm = _norm(r["name"])
            by[nm].append(a)
            db_name_at[a] = nm
    return by, db_name_at


def _match_section(code, base, cands, masked, roffs, early_reloc):
    """Return all candidate exe addresses whose masked bytes equal `masked`."""
    mlen = len(masked)
    code_len = len(code)
    p0 = p1 = None
    if early_reloc:
        p0, p1 = _non_reloc_probes(mlen, masked, roffs)
        if p0 is None:
            return []
    hits = []
    for a in cands:
        o = a - base
        if o + mlen > code_len:
            continue
        if p0 is not None:
            if code[o + p0[0]] != p0[1]:
                continue
            if p1 is not None and code[o + p1[0]] != p1[1]:
                continue
        if not roffs:
            if code[o : o + mlen] == masked:
                hits.append(a)
        else:
            cand = bytearray(code[o : o + mlen])
            for r in roffs:
                if r + 4 <= mlen:
                    cand[r : r + 4] = b"\0\0\0\0"
            if bytes(cand) == masked:
                hits.append(a)
    return hits


def _match_raw_in_ranges(code, base, stem, masked, roffs):
    """Scan raw .text inside stem's ranges for a section whose start is absent from ex['fns']."""
    mlen = len(masked)
    if mlen < 32:
        return []
    rel = {r + j for r in roffs for j in range(4) if r + j < mlen}
    best_off = best_len = 0
    i = 0
    while i < mlen:
        if i not in rel:
            j = i + 1
            while j < mlen and j not in rel:
                j += 1
            if j - i > best_len:
                best_off, best_len = i, j - i
            i = j
        else:
            i += 1
    if best_len < 8:
        return []
    needle = masked[best_off : best_off + best_len]
    hits = []
    for lo, hi in _ranges(stem):
        o_lo = max(0, lo - base)
        o_hi = min(len(code), hi - base)
        pos = o_lo
        while True:
            idx = code.find(needle, pos, o_hi)
            if idx < 0:
                break
            start = idx - best_off
            if o_lo <= start and start + mlen <= o_hi:
                if not roffs:
                    ok = code[start : start + mlen] == masked
                else:
                    cand = bytearray(code[start : start + mlen])
                    for r in roffs:
                        if r + 4 <= mlen:
                            cand[r : r + 4] = b"\0\0\0\0"
                    ok = bytes(cand) == masked
                if ok:
                    hits.append(base + start)
            pos = idx + 1
    return hits


def place(ex, outdir, libs):
    """Write the members of libs as objects; return [dict(path, key, lib, member, comdats={name: address})] for the
    members placed in the exe, in key order."""
    base, code, entry_va = _exe_code()
    starts = ex["fns"]
    starts_set = set(starts)
    index = collections.defaultdict(list)
    for a in starts:
        o = a - base
        if o + 3 <= len(code):
            index[code[o : o + 3]].append(a)
    starts_by_stem = {
        stem: [a for a in starts if _in_ranges(stem, a)] for stem in RANGES
    }
    names, db_name_at = _name_index()
    names.setdefault("WinMainCRTStartup", []).append(entry_va)
    rows = []
    for lib in libs:
        stem = _stem(lib)
        if stem not in RANGES or (
            os.environ.get("DAO_MEMBER_LIBS")
            and stem not in os.environ["DAO_MEMBER_LIBS"].split(",")
        ):
            continue
        d = Path(outdir) / "libobjs" / stem
        d.mkdir(parents=True, exist_ok=True)
        lib_candidates = []
        icf_alias_candidates = []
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
            has_crt_init = any(
                sec["name"].startswith(".CRT$X") for sec in c.sections[1:]
            )
            real_secs = [
                sec
                for sec in c.sections[1:]
                if not sec["name"].startswith((".debug", ".drectve"))
            ]
            pure_comdat = None
            if (
                not has_crt_init
                and len(real_secs) == 1
                and (real_secs[0]["flags"] & SCN_CODE)
                and (real_secs[0]["flags"] & SCN_COMDAT)
                and not real_secs[0]["relocs"]
                and len(real_secs[0]["data"]) >= 3
            ):
                ext0 = ""
                for s in c.section_symbols(real_secs[0]["index"]):
                    if s["storage"] == 2:
                        ext0 = s["name"]
                        break
                if ext0:
                    pure_comdat = (ext0, bytes(real_secs[0]["data"]))
            # an assembler member (llmul, llshr, ...) is one plain .text section; its code may sit where the address
            # table has no function start, so it may be found by a raw scan like an unnamed COMDAT
            one_code_sec = (
                sum(1 for sec in c.sections[1:] if sec["flags"] & SCN_CODE and sec["data"])
                == 1
            )
            found, comdats = [], {}
            for sec in c.sections[1:]:
                if not sec["flags"] & SCN_CODE or len(sec["data"]) < 4:
                    continue
                masked, roffs = _section_masked(c, sec)
                early_reloc = any(o < 3 for o in roffs)
                if early_reloc:
                    cands = starts_by_stem[stem]
                else:
                    cands = [
                        a for a in index.get(masked[:3], ()) if _in_ranges(stem, a)
                    ]
                hits = (
                    _match_section(code, base, cands, masked, roffs, early_reloc)
                    if cands
                    else []
                )
                ext_sym = ""
                for s in c.section_symbols(sec["index"]):
                    if s["storage"] == 2:
                        ext_sym = s["name"]
                        break
                if (
                    not hits
                    and not has_crt_init
                    and ext_sym
                    and ((sec["flags"] & SCN_COMDAT) or one_code_sec)
                    and len(sec["data"]) >= 32
                ):
                    raw_hits = [
                        a
                        for a in _match_raw_in_ranges(code, base, stem, masked, roffs)
                        if a not in starts_set
                    ]
                    if len(raw_hits) == 1:
                        hits = raw_hits
                if not hits:
                    continue
                ext_nm = (
                    _norm(L.undecorate(ext_sym, 0x1000) if ext_sym.startswith("?") else ext_sym)
                    if ext_sym
                    else ""
                )
                name_hits = [a for a in hits if ext_nm and a in names.get(ext_nm, ())]
                got = None
                if len(name_hits) == 1:
                    got = name_hits[0]
                elif len(hits) == 1:
                    a = hits[0]
                    db_nm = db_name_at.get(a, "")
                    if not (early_reloc and ext_nm and db_nm and ext_nm != db_nm):
                        got = a
                elif not early_reloc:
                    non_conflict = [
                        a
                        for a in hits
                        if not (ext_nm and db_name_at.get(a) and db_name_at[a] != ext_nm)
                    ]
                    got = non_conflict[0] if non_conflict else hits[0]
                if got is not None:
                    found.append(got)
                    if ext_sym and sec["flags"] & SCN_COMDAT:
                        comdats[ext_sym] = got
            named = []
            for sy in syms:
                nm = _norm(L.undecorate(sy, 0x1000) if sy.startswith("?") else sy)
                hits = [a for a in names.get(nm, ()) if _in_ranges(stem, a)]
                named += hits
                if sy == "_WinMainCRTStartup" and hits:
                    comdats[sy] = hits[0]
            if found or named:
                lib_candidates.append(
                    dict(
                        path=str(path),
                        key=min(named or found),
                        lib=stem,
                        member=mname,
                        comdats=comdats,
                        by_name=bool(named),
                        bytes_at=min(found) if found else None,
                        _found=set(found),
                        _named=set(named),
                        _has_crt_init=has_crt_init,
                        _pure_comdat=pure_comdat,
                    )
                )
            elif pure_comdat is not None:
                icf_alias_candidates.append((str(path), mname, pure_comdat))
        # Drop by_name=False members whose matched addresses are all already claimed by by_name=True members
        # (prevents phantom pulls via shared COMDAT/masked helpers like cerr.obj, wexecve.obj, NXU_GraphicsMesh.obj),
        # and never force-link an unnamed member carrying .CRT$X* dynamic initializers.
        # Exception: pure single-COMDAT, zero-relocation ICF aliases (e.g. libcmt ldiv.obj -> div, initcoll.obj ->
        # _matherr) carry no data/CRT sections and must be ordered at their folded VA so link.exe does not drag the
        # folded function to the end of .text.
        claimed = set()
        for r in lib_candidates:
            if r["by_name"]:
                claimed |= r["_found"] | r["_named"]
        for r in lib_candidates:
            if r["by_name"]:
                rows.append(r)
            else:
                if r["_has_crt_init"]:
                    continue
                unclaimed = r["_found"] - claimed
                if unclaimed:
                    r["key"] = min(unclaimed)
                    r["bytes_at"] = r["key"]
                    rows.append(r)
                elif r["_pure_comdat"] is not None:
                    icf_alias_candidates.append((r["path"], r["member"], r["_pure_comdat"]))
        for apath, mname, (ext0, raw_bytes) in icf_alias_candidates:
            ahits = [
                a
                for a in sorted(claimed)
                if _in_ranges(stem, a)
                and 0 <= a - base
                and code[a - base : a - base + len(raw_bytes)] == raw_bytes
            ]
            if len(ahits) == 1:
                a0 = ahits[0]
                rows.append(
                    dict(
                        path=apath,
                        key=a0,
                        lib=stem,
                        member=mname,
                        comdats={ext0: a0},
                        by_name=False,
                        bytes_at=a0,
                        _keep_icf_alias=True,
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
        aliases = [r for r in g if r.get("_keep_icf_alias")]
        keep += (named or g[:1]) + [r for r in aliases if r not in (named or g[:1])]
    # A member's place is its own code. Code several members define (an inline COMDAT such as
    # _LocaleUpdate::_LocaleUpdate in 52 libcmt members, TinyXML inlines in two NXU members) sits with the member
    # the exe pulled first, so keying a later member by it (or by a named function after its unnamed code) moves the
    # whole member ahead of its neighbours. Key each member by the lowest address only it claims, if it has one.
    claims = collections.Counter()
    for r in keep:
        for a in r.get("_found", set()) | r.get("_named", set()):
            claims[a] += 1
    for r in keep:
        if r.get("_keep_icf_alias"):
            continue
        own = [
            a
            for a in r.get("_found", set()) | r.get("_named", set())
            if claims[a] == 1 and _in_ranges(r["lib"], a)
        ]
        if own:
            r["key"] = min(own)
    for r in keep:
        r.pop("_found", None)
        r.pop("_named", None)
        r.pop("_has_crt_init", None)
        r.pop("_pure_comdat", None)
        r.pop("_keep_icf_alias", None)
    rows = keep
    if os.environ.get("DAO_MEMBER_RANGE"):
        a, b = (int(x, 16) for x in os.environ["DAO_MEMBER_RANGE"].split("-"))
        rows = [r for r in rows if a <= r["key"] < b]
    rows.sort(key=lambda r: r["key"])
    (Path(outdir) / "libobjs" / "placement.json").write_text(
        json.dumps(rows, indent=1), encoding="utf-8"
    )
    return rows
