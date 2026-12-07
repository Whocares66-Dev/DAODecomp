"""Stage 2 No-/ORDER address-parity diagnostic tool.

Reuses precompiled plain `.obj` files (default `build/link/plain/objs` or `--objs DIR`)
and pre-extracted library member `.obj` files (`build/pure-exe/libobjs`, read-only) to run
fast VC8 `link.exe` links WITHOUT `/ORDER` across multiple `.obj` link-order strategies
(`lowest_va`, `median_va`, `primary_cluster_start`, `layout_smart`, `smart_non_stray`).

Outputs a JSON report (`build/no-order-audit/summary.json`) and a concise console summary:
  - Strategy comparison (exact VAs, contiguous exact-VA prefix from 0x00401000, in_order,
    runs, in_runs_of_16_or_more, first divergence)
  - Breakdown across the 8 major `.text` regions (+ `.text$x/.text$yc/.text$yd`) for both
    annotated C++ functions and placed library COMDATs
  - What-if exact-VA unlock counts (lockstep runs ready to snap to 0 drift once upstream
    shift hits 0, per region and globally)
  - Top 30 misplaced `.obj` files (`our_obj_va_order != gog_obj_va_order`) with root cause
    classification (stray annotation, multi-TU span, missing `#pragma hdrstop` + leading
    COMDATs, internal function order breaks)
  - Top 30 No-/ORDER shift-step jumps at `.obj` boundaries, sorted by `abs(delta)` and by VA

TU scores and their GOG witnesses are written to tu-evidence.tsv and
tu-evidence-anchors.tsv. --tu-classifier stage1 selects the legacy map classifier.

usage:
  python tools/link/no_order_audit.py [--objs DIR] [--libobjs DIR] [--out DIR]
      [--strategies lowest_va,median_va,layout_smart,smart_non_stray] [--top 30]
"""

import argparse
import bisect
import collections
import hashlib
import json
import os
import re
import struct
import subprocess
import sys
import time
from concurrent.futures import ProcessPoolExecutor, ThreadPoolExecutor
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from coff import Coff  # noqa: E402
import exe_accuracy  # noqa: E402
import layout  # noqa: E402
import libmembers as LM  # noqa: E402
import linklib as L  # noqa: E402
import measure_link as M  # noqa: E402
import pure_link as PL  # noqa: E402

DEFAULT_OUT = L.ROOT / "build" / "no-order-audit"
ALL_STRATEGIES = (
    "lowest_va",
    "median_va",
    "primary_cluster_start",
    "layout_smart",
    "smart_non_stray",
    "smart_non_stray_4k",
    "smart_non_stray_16k",
    "non_tmpl_smart",
    "static_libs",
    "real_libs",
    "simplified_5libs",
)
MAIN_5_OBJS = (
    "src/Core/DAThreadManager.cpp",
    "src/App/EclipseGame_Main.cpp",
    "src/App/IPlatform.cpp",
    "src/App/PlatformWin32.cpp",
    "src/App/WinMain.cpp",
)
# Authentic BioWare VS2005 .vcproj VA boundaries (dev/pch-project-map.md §2,
# dev/real-static-lib-linking.md). Used by `real_libs` (all 25 projects) and
# `simplified_5libs` (5 late projects 21..25 replacing 300 single-file micro-.libs).
VCPROJ_LIB_RANGES = (
    ("01_Scaleform_Core", 0x00416D60, 0x0041CAD0),
    ("02_Fesl", 0x0041CAD0, 0x00443FC0),
    ("03_DirtySDK_Core", 0x00443FC0, 0x00451780),
    ("04_Renderer_Umbra_Video", 0x00451780, 0x00474000),
    ("05_Online_Messages", 0x00474000, 0x004B50F0),
    ("06_Resources_ECBase", 0x004B50F0, 0x004F2510),
    ("07_Graphics_Material", 0x004F2510, 0x00510800),
    ("08_GUI_Engine", 0x00510800, 0x0052BB00),
    ("09_GraphicsStructures", 0x0052BB00, 0x005B5E70),
    ("10_Audio_SmartData", 0x005B5E70, 0x005C81D0),
    ("11_World_Options", 0x005C81D0, 0x00600000),
    ("12_Game_GUI_Msg1", 0x00600000, 0x00630000),
    ("13_Game_Gameplay", 0x00630000, 0x00710000),
    ("14_Game_GUI_Msg2", 0x00710000, 0x00785000),
    ("15_Game_Conv_Cutscene", 0x00785000, 0x0080E280),
    ("16_Animation_Physics", 0x0080E280, 0x00845000),
    ("17_TexMgr_FacialAnim", 0x00845000, 0x00860000),
    ("18_D3DDriver", 0x00860000, 0x0087E000),
    ("19_ECInput", 0x0087E000, 0x00897440),
    ("20_LogitechLCD_ATL", 0x00897440, 0x0090A570),
    ("21_Scaleform_GFx", 0x0090A570, 0x009F4800),
    ("22_FaceFX_DirtyLate_GPU", 0x009F4800, 0x00A1C780),
    ("23_LateEngine_Net_GFF", 0x00A1C780, 0x00A454D0),
    ("24_Pathfinding", 0x00A454D0, 0x00A55C80),
    ("25_LateEngine_Anim_FX", 0x00A55C80, 0x00A6E9A0),
)
LATE_5_VCPROJ_LIBS = (
    "21_Scaleform_GFx",
    "22_FaceFX_DirtyLate_GPU",
    "23_LateEngine_Net_GFF",
    "24_Pathfinding",
    "25_LateEngine_Anim_FX",
)
IMPORT_STAGE1_WIN32 = (
    "winmm.lib",
    "netapi32.lib",
    "version.lib",
    "kernel32.lib",
    "user32.lib",
    "gdi32.lib",
    "advapi32.lib",
    "shell32.lib",
    "psapi.lib",
)
IMPORT_STAGE2_MIDDLEWARE = (
    "fmod_event.lib",
    "fmodex.lib",
    "dinput8.lib",
    "dxguid.lib",
    "d3dx9.lib",
    "d3d9.lib",
    "ws2_32.lib",
    "nxcharacter.lib",
    "nxcooking.lib",
    "physxloader.lib",
    "speedtreert.lib",
    "binkw32.lib",
)
IMPORT_STAGE4_TAIL = ("ole32.lib", "oleaut32.lib")
MAIN_EXE_OBJS = frozenset(
    {
        "DAThreadManager.cpp.obj",
        "EclipseGame_Main.cpp.obj",
        "IPlatform.cpp.obj",
        "PlatformWin32.cpp.obj",
        "WinMain.cpp.obj",
        "ECFileAccess.cpp.obj",
        "SmartDataIAttributeDtor.cpp.obj",
        "AttributeLinkDefs.cpp.obj",
    }
)
DEFAULT_STRATEGIES = (
    "lowest_va",
    "median_va",
    "primary_cluster_start",
    "layout_smart",
    "smart_non_stray",
    "non_tmpl_smart",
)
HDRSTOP_RX = re.compile(r"^[ \t]*#[ \t]*pragma[ \t]+hdrstop\b", re.M)
FUNC_RX = re.compile(r"^[ \t]*//[ \t]*FUNCTION:[ \t]*0x([0-9A-Fa-f]+)\b", re.M)
TEMPLATE_FILE_RX = re.compile(
    r"(?:^|/)(?:ThirdParty_STL/|.*TemplateInstantiations\.cpp$|ContainerLinkDefs[^/]*\.cpp$|"
    r"ECDynArrayInstantiations\.cpp$|AchievementListTemplates\.cpp$|"
    r"PoolStringFind\.cpp$|ClothVectors\.cpp$|WStringVector\.cpp$|"
    r"EffectMatcherVectorStl\.cpp$|MapNoteList\.cpp$)",
    re.I,
)
CLUSTER_GAP = 0x8000
TIGHT_GAP = 0x2000
MAIN_TEXT_LO = 0x00401000
MAIN_TEXT_HI = 0x00A6E9A0
SCN_CODE = 0x20
SCN_COMDAT = 0x1000
DAT_VA_RX = re.compile(r"DAT_([0-9A-Fa-f]{8})\b")
EXTRA_DATA_LIBS = ("dxguid.lib", "dinput8.lib")

# GOG DAOrigins.exe import-library link stages (forensically mapped from GOG .text
# FF 25 [IAT] thunk clusters, dinput8/dxguid .text/.rdata tables, and .idata$2):
#   - Pass A+B (0x009090A6..0x0090A566, right before Scaleform GJPEGUtil @ 0x0090A570):
#     winmm..psapi (GOG .idata$2 indices 0..8) + fmod_event, fmodex, dinput8
#     (c_dfDIMouse2 176B + c_dfDIKeyboard 4096B + DirectInput8Create 6B), dxguid
#     (128B .rdata), d3dx9, d3d9, ws2_32, NxCharacter, NxCooking, PhysXLoader,
#     SpeedTreeRT, binkw32 (GOG .idata$2 indices 9..19).
#   - Pass C (0x00A1C66C..0x00A1C774, right before Late Engine LockerApi @ 0x00A1C780):
#     umbra.lib (44 thunks = 264B, GOG .idata$2 index 20).
#   - Pass D (trailing): ole32, oleaut32 (indices 21..22) + remaining static/system libs
#     (excluding wsock32.lib, which GOG never imports and which otherwise hijacks late
#     __WSAFDIsSet from ws2_32.lib).
PASS_B_CUTOFF_VA = 0x0090A570
PASS_C_CUTOFF_VA = 0x00A1C780
IMPORT_PASS_AB = (
    "winmm.lib",
    "netapi32.lib",
    "version.lib",
    "kernel32.lib",
    "user32.lib",
    "gdi32.lib",
    "advapi32.lib",
    "shell32.lib",
    "psapi.lib",
    "fmod_event.lib",
    "fmodex.lib",
    "dinput8.lib",
    "dxguid.lib",
    "d3dx9.lib",
    "d3d9.lib",
    "ws2_32.lib",
    "nxcharacter.lib",
    "nxcooking.lib",
    "physxloader.lib",
    "speedtreert.lib",
    "binkw32.lib",
)
IMPORT_PASS_C = ("umbra.lib",)
IMPORT_SKIP_LIBS = frozenset({"wsock32.lib"})

REGIONS = [
    (0x00401000, 0x00416D60, "Main/Core/App"),
    (0x00416D60, 0x00451780, "Early Scaleform + Fesl + DirtySDK"),
    (0x00451780, 0x005B5E70, "Renderer/Online/Resources/GUI-Engine"),
    (0x005B5E70, 0x0080E280, "Game/World/GUI/Scripting"),
    (0x0080E280, 0x00897440, "Anim/Physics/D3D/Input + zlib/expat"),
    (0x00897440, 0x00909000, "LogitechLCD + NxuStream2 + libcpmt + libcmt"),
    (0x00909000, 0x00A1D000, "Scaleform + libjpeg"),
    (0x00A1D000, 0x00A6E9A0, "Late engine / Pathfinding / NVAPI"),
    (0x00A6E9A0, 0x00B00000, ".text$x / .text$yc / .text$yd"),
]


def region_name_for(va):
    for lo, hi, name in REGIONS:
        if lo <= va < hi:
            return name
    return "Other"


def region_index_for(va):
    for idx, (lo, hi, _name) in enumerate(REGIONS):
        if lo <= va < hi:
            return idx
    return len(REGIONS)


# ---------------------------------------------------------------------------- clustering & order keys
def split_clusters(sorted_addrs, gap=CLUSTER_GAP):
    """Split sorted addresses into contiguous clusters separated by > gap bytes."""
    if not sorted_addrs:
        return []
    clusters = [[sorted_addrs[0]]]
    for a in sorted_addrs[1:]:
        if a - clusters[-1][-1] > gap:
            clusters.append([a])
        else:
            clusters[-1].append(a)
    return clusters


def primary_cluster(sorted_addrs, gap=CLUSTER_GAP):
    """Largest contiguous VA cluster (ties broken by lowest start VA)."""
    clusters = split_clusters(sorted_addrs, gap=gap)
    if not clusters:
        return []
    return max(clusters, key=lambda c: (len(c), -c[0]))


def smart_non_stray_key(sorted_addrs, gap=TIGHT_GAP):
    """Anchor at the median VA (immune to <50% strays on either side) and walk backwards
    across contiguous <= gap steps to recover the TU's true non-stray start VA."""
    if not sorted_addrs:
        return None
    idx = len(sorted_addrs) // 2
    while idx > 0 and (sorted_addrs[idx] - sorted_addrs[idx - 1]) <= gap:
        idx -= 1
    return sorted_addrs[idx]


def compute_strategy_keys(strategy, srcs, funcs, ex):
    """Compute {src: key_va_or_None} for a given .obj link-order strategy."""
    if strategy == "layout_smart":
        return layout.smart_object_keys(srcs, funcs, ex)

    by_main = collections.defaultdict(list)
    by_main_nontmpl = collections.defaultdict(list)
    by_other = {}
    for src, addr, sym, _r in funcs:
        if addr < ex["text_x"]:
            by_main[src].append(addr)
            is_tmpl = (
                "?$" in (sym or "")
                or "<" in (ex["names"].get(addr) or "")
                or ex["bucket"].get(addr, "").startswith(("ThirdParty:STL", "ThirdParty:ATL"))
            )
            if not is_tmpl:
                by_main_nontmpl[src].append(addr)
        else:
            if src not in by_other or addr < by_other[src]:
                by_other[src] = addr

    keys = {}
    for s in srcs:
        addrs = sorted(set(by_main.get(s, ())))
        if not addrs:
            keys[s] = by_other.get(s)
            continue
        if strategy == "lowest_va":
            keys[s] = addrs[0]
        elif strategy == "median_va":
            keys[s] = addrs[len(addrs) // 2]
        elif strategy == "primary_cluster_start":
            keys[s] = primary_cluster(addrs)[0]
        elif strategy == "smart_non_stray":
            keys[s] = smart_non_stray_key(addrs)
        elif strategy == "smart_non_stray_4k":
            keys[s] = smart_non_stray_key(addrs, gap=0x4000)
        elif strategy in ("smart_non_stray_16k", "static_libs", "real_libs", "simplified_5libs"):
            keys[s] = smart_non_stray_key(addrs, gap=0x10000)
        elif strategy == "non_tmpl_smart":
            nt = sorted(set(by_main_nontmpl.get(s, ())))
            keys[s] = smart_non_stray_key(nt if len(nt) >= 2 else addrs)
        else:
            raise ValueError(f"unknown strategy: {strategy}")
    return keys


def _load_gog_data_sections():
    """Load GOG DAOrigins.exe .rdata and .data sections as {name: (va, bytes)}."""
    import pefile

    pe = pefile.PE(str(L.daodb.EXE), fast_load=True)
    base = pe.OPTIONAL_HEADER.ImageBase
    out = {}
    for sec in pe.sections:
        nm = sec.Name.rstrip(b"\0").decode("ascii", "replace")
        if nm in (".rdata", ".data"):
            out[nm] = (base + sec.VirtualAddress, sec.get_data())
    return out


def _load_addrlib_data_names(gog_secs):
    """Map unique address-library data names -> GOG VA in .rdata or .data."""
    r_va, r_data = gog_secs[".rdata"]
    r_end = r_va + len(r_data)
    d_va, d_data = gog_secs[".data"]
    d_end = d_va + len(d_data)
    hits = collections.defaultdict(list)
    for addr, row in L.daodb.table().items():
        if row.get("kind") != "data":
            continue
        nm = (row.get("name") or "").strip()
        if not nm:
            continue
        if (r_va <= addr < r_end) or (d_va <= addr < d_end):
            hits[nm].append(addr)
    return {nm: vas[0] for nm, vas in hits.items() if len(vas) == 1}


def _find_unique_bytes(sec_va, sec_data, raw, relocs=()):
    """Search sec_data for raw (masking 4-byte reloc slots). Return VA iff unique match."""
    n = len(raw)
    if n < 8 or not any(b != 0 for b in raw):
        return None
    if not relocs:
        i = sec_data.find(raw)
        if i < 0 or sec_data.find(raw, i + 1) >= 0:
            return None
        return sec_va + i
    rel_set = {off + j for off, _s, _t in relocs for j in range(4) if off + j < n}
    best_off = best_len = 0
    i = 0
    while i < n:
        if i not in rel_set:
            j = i + 1
            while j < n and j not in rel_set:
                j += 1
            if j - i > best_len:
                best_off, best_len = i, j - i
            i = j
        else:
            i += 1
    if best_len < 8:
        return None
    needle = raw[best_off : best_off + best_len]
    if not any(b != 0 for b in needle):
        return None
    masked = bytearray(raw)
    for off, _s, _t in relocs:
        if off + 4 <= n:
            masked[off : off + 4] = b"\0\0\0\0"
    masked = bytes(masked)
    hits = []
    pos = 0
    while True:
        idx = sec_data.find(needle, pos)
        if idx < 0:
            break
        start = idx - best_off
        if 0 <= start and start + n <= len(sec_data):
            cand = bytearray(sec_data[start : start + n])
            for off, _s, _t in relocs:
                if off + 4 <= n:
                    cand[off : off + 4] = b"\0\0\0\0"
            if bytes(cand) == masked:
                hits.append(sec_va + start)
                if len(hits) > 1:
                    return None
        pos = idx + 1
    return hits[0] if len(hits) == 1 else None


def _scan_coff_data_info(obj_path):
    """Worker: extract .rdata/.data chunks, string literals, DAT_00XXXXXX VAs, and ext defs/undefs."""
    try:
        c = Coff(obj_path)
    except Exception:  # noqa: BLE001
        return None

    defs = set()
    undefs = set()
    dat_syms = []
    named_data_defs = []
    sym_to_sec = {}
    for sym in c.symbols.values():
        st = sym["storage"]
        sc = sym["section"]
        nm = sym["name"]
        if st == 2:
            if sc > 0:
                defs.add(nm)
                sym_to_sec[nm] = sc
                m = DAT_VA_RX.search(nm)
                if m:
                    dat_syms.append(int(m.group(1), 16))
                elif nm.startswith(("??_7", "?s_")) and not (
                    c.sections[sc]["flags"] & SCN_COMDAT
                ):
                    named_data_defs.append(nm)
            elif sc == 0:
                undefs.add(nm)

    code_count = 0
    code_nc_count = 0
    for sec in c.sections[1:]:
        if (sec["flags"] & SCN_CODE) and sec["data"]:
            code_count += 1
            if not (sec["flags"] & SCN_COMDAT):
                code_nc_count += 1

    # Map symbol index -> raw string bytes for ??_C@ string sections (for pointer-table matching)
    str_sym_bytes = {}
    for sec in c.sections[1:]:
        nm = sec["name"]
        raw = sec["data"]
        if (nm == ".rdata" or nm.startswith(".rdata$")) and raw and not sec["relocs"]:
            for s in c.section_symbols(sec["index"]):
                if s["name"].startswith("??_C@"):
                    str_sym_bytes[s["index"]] = bytes(raw)

    r_nc = []
    r_str = []
    r_comdat = []
    d_nc = []
    d_str_tables = []

    for sec in c.sections[1:]:
        nm = sec["name"]
        raw = sec["data"]
        if not raw:
            continue
        is_comdat = bool(sec["flags"] & SCN_COMDAT)
        if nm == ".rdata" or nm.startswith(".rdata$"):
            if nm in (".rdata$sxdata", ".rdata$r", ".rdata$T"):
                continue
            if is_comdat:
                if len(raw) >= 16 and not sec["relocs"]:
                    secsyms = c.section_symbols(sec["index"])
                    if any(s["name"].startswith("??_C@") for s in secsyms):
                        r_str.append(bytes(raw))
                        continue
                # For data-only objects (e.g. dxguid.obj), keep COMDAT .rdata with external symbol
                if code_count == 0 and len(raw) >= 12:
                    ext_nm = next(
                        (s["name"] for s in c.section_symbols(sec["index"]) if s["storage"] == 2),
                        "",
                    )
                    if ext_nm and not ext_nm.startswith("??_C@"):
                        r_comdat.append((ext_nm, bytes(raw), sec["relocs"]))
            else:
                if len(raw) >= 8:
                    r_nc.append((bytes(raw), sec["relocs"]))
                if len(raw) >= 16:
                    sec_syms = sorted(
                        (s["value"], s["name"])
                        for s in c.section_symbols(sec["index"])
                        if s["storage"] in (2, 3) and not s["name"].startswith(".")
                    )
                    for idx, (off, _snm) in enumerate(sec_syms):
                        nxt = sec_syms[idx + 1][0] if idx + 1 < len(sec_syms) else len(raw)
                        if nxt - off >= 8:
                            sub_r = [
                                (ro - off, rs, rt)
                                for ro, rs, rt in sec["relocs"]
                                if off <= ro < nxt
                            ]
                            r_nc.append((bytes(raw[off:nxt]), sub_r))
        elif nm == ".data" or nm.startswith(".data$"):
            if is_comdat:
                continue
            if len(raw) >= 8:
                d_nc.append((bytes(raw), sec["relocs"]))
            if len(raw) >= 16:
                sec_syms = sorted(
                    (s["value"], s["name"])
                    for s in c.section_symbols(sec["index"])
                    if s["storage"] in (2, 3) and not s["name"].startswith(".")
                )
                for idx, (off, _snm) in enumerate(sec_syms):
                    nxt = sec_syms[idx + 1][0] if idx + 1 < len(sec_syms) else len(raw)
                    if nxt - off >= 8:
                        sub_r = [
                            (ro - off, rs, rt)
                            for ro, rs, rt in sec["relocs"]
                            if off <= ro < nxt
                        ]
                        d_nc.append((bytes(raw[off:nxt]), sub_r))
            # Check if this non-COMDAT .data section is a pointer table to ??_C@ strings
            if len(sec["relocs"]) >= 4:
                ptrs = [
                    (ro, str_sym_bytes[rs])
                    for ro, rs, _rt in sec["relocs"]
                    if rs in str_sym_bytes and len(str_sym_bytes[rs]) >= 12
                ]
                if len(ptrs) >= 4:
                    d_str_tables.append(ptrs)

    return dict(
        r_nc=r_nc,
        r_str=r_str,
        r_comdat=r_comdat,
        d_nc=d_nc,
        d_str_tables=d_str_tables,
        dat_syms=dat_syms,
        named_data_defs=named_data_defs,
        defs=defs,
        undefs=undefs,
        code_count=code_count,
        code_nc_count=code_nc_count,
    )


def _match_named_data_defs(named_defs, addr_data_names, gog_secs):
    """Match vftable/static-member external symbols against addresses.csv data entries."""
    r_va, r_data = gog_secs[".rdata"]
    r_end = r_va + len(r_data)
    d_va, d_data = gog_secs[".data"]
    d_end = d_va + len(d_data)
    r_hits, d_hits = [], []
    for sym in named_defs:
        cands = []
        if sym.startswith("??_7"):
            und = L.undecorate(sym, 0x1000)
            m = re.search(r"([A-Za-z0-9_:<>]+)::`vftable'", und)
            if m:
                cands.append(f"{m.group(1)}::vftable")
        elif sym.startswith("?"):
            und = L.undecorate(sym, 0x1000)
            # Extract qualified Class::member name (strip leading type qualifiers)
            toks = und.split()
            if toks:
                cands.append(toks[-1])
        for nm in cands:
            va = addr_data_names.get(nm)
            if va is not None:
                if r_va <= va < r_end:
                    r_hits.append(va)
                elif d_va <= va < d_end:
                    d_hits.append(va)
    return sorted(set(r_hits)), sorted(set(d_hits))


def _match_str_ptr_table_in_gog(d_str_tables, gog_secs):
    """Find all GOG .data VAs holding a string-pointer array matching d_str_tables."""
    r_va, r_data = gog_secs[".rdata"]
    d_va, d_data = gog_secs[".data"]
    all_hits = []
    for ptrs in d_str_tables:
        # Resolve each string's unique GOG .rdata VA
        resolved = []
        for ro, sbytes in ptrs:
            sva = _find_unique_bytes(r_va, r_data, sbytes)
            if sva is not None:
                resolved.append((ro, sva))
        if len(resolved) < 4:
            continue
        ro0, sva0 = resolved[0]
        pat0 = struct.pack("<I", sva0)
        pos = 0
        while True:
            idx = d_data.find(pat0, pos)
            if idx < 0:
                break
            base_off = idx - ro0
            if base_off >= 0:
                matched = 0
                for ro, sva in resolved:
                    o = base_off + ro
                    if o + 4 <= len(d_data) and struct.unpack_from("<I", d_data, o)[0] == sva:
                        matched += 1
                if matched >= max(4, len(resolved) // 2):
                    all_hits.append(d_va + base_off)
            pos = idx + 1
    return sorted(set(all_hits))


def _compute_obj_data_anchors(
    info,
    gog_secs,
    str_counts,
    addr_data_names=None,
    allow_dat_syms=False,
    allow_named_defs=False,
    referenced_syms=None,
):
    """Return (rdata_va_or_None, data_va_or_None) for one scanned COFF object."""
    if info is None:
        return None, None
    r_va, r_data = gog_secs[".rdata"]
    r_end = r_va + len(r_data)
    d_va, d_data = gog_secs[".data"]
    d_end = d_va + len(d_data)

    r_hits = []
    for raw, rels in info["r_nc"]:
        h = _find_unique_bytes(r_va, r_data, raw, rels)
        if h is not None:
            r_hits.append(h)

    if not r_hits and allow_dat_syms:
        r_hits = [va for va in info["dat_syms"] if r_va <= va < r_end]

    if not r_hits and allow_named_defs and addr_data_names and info["named_data_defs"]:
        nr, _nd = _match_named_data_defs(info["named_data_defs"], addr_data_names, gog_secs)
        r_hits = nr

    if not r_hits and referenced_syms is not None and info["r_comdat"]:
        for ext_nm, raw, rels in info["r_comdat"]:
            if ext_nm in referenced_syms:
                h = _find_unique_bytes(r_va, r_data, raw, rels)
                if h is not None:
                    r_hits.append(h)
                    if len(r_hits) >= 5:
                        break

    if not r_hits:
        for raw in info["r_str"]:
            if str_counts.get(raw, 0) == 1:
                h = _find_unique_bytes(r_va, r_data, raw)
                if h is not None:
                    r_hits.append(h)
                    if len(r_hits) >= 3:
                        break

    d_hits = []
    for raw, rels in info["d_nc"]:
        h = _find_unique_bytes(d_va, d_data, raw, rels)
        if h is not None:
            d_hits.append(h)

    if not d_hits and allow_dat_syms:
        d_hits = [va for va in info["dat_syms"] if d_va <= va < d_end]

    if not d_hits and allow_named_defs and addr_data_names and info["named_data_defs"]:
        _nr, nd = _match_named_data_defs(info["named_data_defs"], addr_data_names, gog_secs)
        d_hits = nd

    r_anchor = sorted(set(r_hits))[len(set(r_hits)) // 2] if r_hits else None
    d_anchor = sorted(set(d_hits))[len(set(d_hits)) // 2] if d_hits else None
    return r_anchor, d_anchor


def build_data_placement_context(
    plain_objs, lib_rows, tp_libs, out_dir, jobs, use_members=True, use_import_order=True
):
    """Scan plain_objs + lib_rows once to build GOG .rdata/.data anchors and extract
    referenced data-only library members (pure .obj order, zero /ORDER or /INCLUDE)."""
    t0 = time.time()
    gog_secs = _load_gog_data_sections()
    addr_data_names = _load_addrlib_data_names(gog_secs)

    lib_paths = [Path(r["path"]) for r in lib_rows]
    scan_paths = list(plain_objs) + lib_paths
    with ProcessPoolExecutor(jobs) as pool:
        scanned = list(pool.map(_scan_coff_data_info, scan_paths, chunksize=32))

    info_by_path = dict(zip(scan_paths, scanned, strict=True))
    str_counts = collections.Counter()
    all_defs = set()
    all_undefs = set()
    for info in scanned:
        if info is None:
            continue
        for s in set(info["r_str"]):
            str_counts[s] += 1
        all_defs |= info["defs"]
        all_undefs |= info["undefs"]

    # Discover & extract referenced data-only library members (no LNK2005 collisions).
    # When staged import-library ordering is active, dinput8.lib and dxguid.lib sit at
    # their exact GOG Pass B position and emit c_dfDIMouse2 / c_dfDIKeyboard / GUIDs
    # naturally, so do not extract them as separate loose objects.
    data_lib_items = []
    if use_members:
        search_libs = list(PL._member_libs(tp_libs))
        if not use_import_order:
            for extra_name in EXTRA_DATA_LIBS:
                for d in L.lib_dirs():
                    cand = d / extra_name
                    if cand.is_file():
                        search_libs.append(cand)
                        break

        sym_to_member = {}
        member_meta = {}
        for lib in search_libs:
            if not lib.is_file():
                continue
            stem = lib.stem.split("-")[0].lower()
            for idx, (mname, body, msyms) in enumerate(L.read_archive(lib)):
                mk = (stem, idx)
                member_meta[mk] = (lib.name, mname, body)
                for s in msyms:
                    sym_to_member.setdefault(s, mk)

        data_lib_dir = out_dir / "data_libobjs"
        data_lib_dir.mkdir(parents=True, exist_ok=True)

        # Transitive demand-resolution of unplaced archive members
        pulled = []
        pulled_set = set()
        cur_defs = set(all_defs)
        cur_undefs = set(all_undefs) - cur_defs
        all_ref_syms = set(all_undefs)
        while True:
            added = False
            for sym in sorted(cur_undefs):
                mk = sym_to_member.get(sym)
                if mk is None or mk in pulled_set:
                    continue
                lname, mname, body = member_meta[mk]
                mp = data_lib_dir / f"{mk[0]}_{mk[1]:03d}.obj"
                if not mp.is_file() or mp.stat().st_size != len(body):
                    mp.write_bytes(body)
                info = _scan_coff_data_info(mp)
                if info is None:
                    pulled_set.add(mk)
                    continue
                # Skip LNK2005 strong-symbol collisions
                st, _pa = layout.coff_ext_defs(mp)
                if st & cur_defs:
                    pulled_set.add(mk)
                    continue
                pulled_set.add(mk)
                pulled.append((mk, mp, lname, mname, info))
                cur_defs |= info["defs"]
                cur_undefs |= info["undefs"]
                all_ref_syms |= info["undefs"]
                added = True
            cur_undefs -= cur_defs
            if not added:
                break

        # Include candidate data-only members in string frequency count so strings shared
        # across libraries (e.g. tinyxmlerror vs NXU_tinyxmlerror) are recognized as shared
        for _mk, _mp, _ln, _mn, info in pulled:
            for s in set(info["r_str"]):
                str_counts[s] += 1

        # Keep only safe data-only (or dinput8 data-format table) members that have
        # a unique GOG .rdata or .data anchor.
        for mk, mp, lname, mname, info in pulled:
            stem = mk[0]
            is_dinput_df = stem == "dinput8" and any(
                s.startswith("_c_dfDI") for s in info["defs"]
            )
            is_data_only = info["code_count"] == 0
            if not (is_data_only or is_dinput_df):
                continue

            r_anchor, d_anchor = _compute_obj_data_anchors(
                info,
                gog_secs,
                str_counts,
                referenced_syms=all_ref_syms,
            )
            # For string-pointer-array objects (e.g. NXU_tinyxmlerror.obj / tinyxmlerror.obj)
            # whose strings are shared COMDATs, also collect GOG .data pointer-table candidates.
            ptr_table_hits = (
                _match_str_ptr_table_in_gog(info["d_str_tables"], gog_secs)
                if (r_anchor is None and d_anchor is None and info["d_str_tables"])
                else []
            )
            if r_anchor is None and d_anchor is None and not ptr_table_hits:
                continue

            data_lib_items.append(
                dict(
                    path=str(mp),
                    lib=stem,
                    member=mname,
                    rdata_va=r_anchor,
                    data_va=d_anchor,
                    data_va_cands=ptr_table_hits,
                    info=info,
                )
            )

    # Precompute .rdata and .data anchors for all plain_objs and lib_paths
    code_anchors = {}
    for p in scan_paths:
        info = info_by_path[p]
        code_anchors[p] = _compute_obj_data_anchors(
            info,
            gog_secs,
            str_counts,
            addr_data_names=addr_data_names,
            allow_dat_syms=False,
            allow_named_defs=False,
        )

    # A library member whose only rdata chunks occur several times in GOG (a table that
    # two libraries both carry) gets no unique anchor above. Place it at the occurrence
    # nearest to the anchors of the other members of the same library: the members of one
    # library sit together in the image.
    lib_of = {Path(r["path"]): r.get("lib", "").lower() for r in lib_rows}
    sib_vas = collections.defaultdict(list)
    for p, (rv, _dv) in code_anchors.items():
        if rv is not None and p in lib_of:
            sib_vas[lib_of[p]].append(rv)
    _r_va, _r_data = gog_secs[".rdata"]
    for p in lib_paths:
        if code_anchors[p][0] is not None or info_by_path[p] is None:
            continue
        sibs = sorted(sib_vas.get(lib_of[p], ()))
        if not sibs:
            continue
        ref = sibs[len(sibs) // 2]
        best = None
        for raw, rels in info_by_path[p]["r_nc"]:
            if rels or len(raw) < 64 or not any(raw):
                continue
            pos = _r_data.find(raw)
            while pos >= 0:
                va = _r_va + pos
                if best is None or abs(va - ref) < abs(best - ref):
                    best = va
                pos = _r_data.find(raw, pos + 1)
        if best is not None:
            code_anchors[p] = (best, code_anchors[p][1])

    data_only_anchors = {}
    for p in plain_objs:
        info = info_by_path[p]
        data_only_anchors[p] = _compute_obj_data_anchors(
            info,
            gog_secs,
            str_counts,
            addr_data_names=addr_data_names,
            allow_dat_syms=True,
            allow_named_defs=True,
        )

    sym_info = {
        p.resolve(): (info["defs"], info["undefs"])
        for p, info in info_by_path.items()
        if info is not None
    }
    for item in data_lib_items:
        info = item.get("info")
        if info is not None:
            sym_info[Path(item["path"]).resolve()] = (info["defs"], info["undefs"])

    dt = time.time() - t0
    print(
        f"[no-order-audit] data placement index built in {dt:.1f}s "
        f"({len(data_lib_items)} anchored data-only lib members)",
        flush=True,
    )
    return dict(
        gog_secs=gog_secs,
        code_anchors=code_anchors,
        data_only_anchors=data_only_anchors,
        data_lib_items=data_lib_items,
        sym_info=sym_info,
    )


def _insert_pos_on_backbone(target_va, backbone_vas, backbone):
    """Map a GOG .rdata/.data VA to its interpolated insertion index in code_order."""
    if not backbone:
        return None
    pos = bisect.bisect_left(backbone_vas, target_va)
    if pos == 0:
        return backbone[0][1]
    if pos == len(backbone):
        return backbone[-1][1] + 1
    lo_va, lo_idx = backbone[pos - 1][0], backbone[pos - 1][1]
    hi_va, hi_idx = backbone[pos][0], backbone[pos][1]
    if hi_va <= lo_va or hi_idx <= lo_idx + 1:
        return lo_idx + 1
    frac = (target_va - lo_va) / (hi_va - lo_va)
    return lo_idx + 1 + int(frac * (hi_idx - lo_idx - 1))


def build_object_order(
    strategy, srcs, funcs, ex, lib_rows, obj_by_src, extra_objs, data_ctx=None
):
    """Return (ordered_tokens, ordered_paths, keys_dict) for the given strategy.

    Pure .obj link-line ordering (zero /ORDER, zero /INCLUDE, zero /FORCE):
    code-bearing objects are ordered by their strategy .text VA key; data-only
    plain objects (`none_objs` + `rest_objs`) and referenced data-only library
    members are placed at their exact GOG .rdata/.data neighbor position on the
    monotonic .rdata/.data backbone of the code-bearing objects.
    """
    keys = compute_strategy_keys(strategy, srcs, funcs, ex)
    main_objs = [
        s
        for _, s in sorted(
            (k, s) for s, k in keys.items() if k is not None and k < ex["text_x"]
        )
    ]
    rest_objs = [
        s
        for _, s in sorted(
            (k, s) for s, k in keys.items() if k is not None and k >= ex["text_x"]
        )
    ]
    none_objs = sorted(s for s, k in keys.items() if k is None)

    mkeys = {r["path"]: r["key"] for r in lib_rows}
    if lib_rows:
        code_order = []
        rows_sorted = sorted(lib_rows, key=lambda r: (r["key"], r["path"]))
        for s in main_objs:
            while rows_sorted and rows_sorted[0]["key"] <= keys[s]:
                code_order.append(rows_sorted.pop(0)["path"])
            code_order.append(s)
        code_order.extend(r["path"] for r in rows_sorted)
    else:
        code_order = list(main_objs)

    if data_ctx is None:
        order = code_order + rest_objs + none_objs
        ordered_paths = [
            Path(s) if s in mkeys else obj_by_src[s] for s in order
        ] + list(extra_objs)
        return order, ordered_paths, keys

    code_anchors = data_ctx["code_anchors"]
    data_only_anchors = data_ctx["data_only_anchors"]
    data_lib_items = data_ctx["data_lib_items"]

    # Build strictly monotonic GOG .CRT$XCU dynamic-initializer backbone along code_order
    # (GOG dynamic initializers in .text$yc [ex["text_x"]..0x00AD5400) are strictly monotonic
    # in .obj link order, giving exact placement for data-only TUs with static initializers).
    xcu_by_src = {}
    for src, addr, _sym, _r in funcs:
        if ex["text_x"] <= addr < 0x00AD5400:
            if src not in xcu_by_src or addr < xcu_by_src[src]:
                xcu_by_src[src] = addr
    x_pts = []
    for idx, tok in enumerate(code_order):
        x_va = xcu_by_src.get(tok)
        if x_va is not None:
            x_pts.append((idx, x_va, tok))
    x_lis = lis_indices([x[1] for x in x_pts])
    x_backbone = [(x_pts[j][1], x_pts[j][0], x_pts[j][2]) for j in x_lis]
    x_b_vas = [x[0] for x in x_backbone]

    # Build strictly monotonic GOG .rdata and .data backbones along code_order
    r_pts = []
    d_pts = []
    lib_d_vas = collections.defaultdict(list)
    lib_r_vas = collections.defaultdict(list)
    lib_stem_by_path = {r["path"]: r.get("lib", "").lower() for r in lib_rows}
    for idx, tok in enumerate(code_order):
        p = Path(tok) if tok in mkeys else obj_by_src[tok]
        r_va, d_va = code_anchors.get(p, (None, None))
        if r_va is not None:
            r_pts.append((idx, r_va, tok))
            if tok in lib_stem_by_path:
                lib_r_vas[lib_stem_by_path[tok]].append(r_va)
        if d_va is not None:
            d_pts.append((idx, d_va, tok))
            if tok in lib_stem_by_path:
                lib_d_vas[lib_stem_by_path[tok]].append(d_va)

    r_lis = lis_indices([x[1] for x in r_pts])
    d_lis = lis_indices([x[1] for x in d_pts])
    r_backbone = [(r_pts[j][1], r_pts[j][0], r_pts[j][2]) for j in r_lis]
    d_backbone = [(d_pts[j][1], d_pts[j][0], d_pts[j][2]) for j in d_lis]
    r_b_vas = [x[0] for x in r_backbone]
    d_b_vas = [x[0] for x in d_backbone]

    # Place anchored plain data-only objs (rest_objs + none_objs) and data-only lib members
    inserts = collections.defaultdict(list)  # slot_idx -> [(sort_va, tok)]
    unplaced_tail = []
    data_lib_paths = set()

    for tok in rest_objs + none_objs:
        p = obj_by_src[tok]
        r_va, d_va = data_only_anchors.get(p, (None, None))
        x_va = xcu_by_src.get(tok)
        slot = None
        sort_va = None
        if x_va is not None and x_backbone:
            slot = _insert_pos_on_backbone(x_va, x_b_vas, x_backbone)
            sort_va = x_va
        elif r_va is not None and r_backbone:
            slot = _insert_pos_on_backbone(r_va, r_b_vas, r_backbone)
            sort_va = r_va
        elif d_va is not None and d_backbone:
            slot = _insert_pos_on_backbone(d_va, d_b_vas, d_backbone)
            sort_va = d_va
        if slot is not None:
            inserts[slot].append((sort_va, tok))
        else:
            unplaced_tail.append(tok)

    for item in data_lib_items:
        tok = item["path"]
        stem = item["lib"]
        r_va = item["rdata_va"]
        d_va = item["data_va"]
        if r_va is None and d_va is None and item["data_va_cands"]:
            cands = item["data_va_cands"]
            if len(cands) == 1:
                d_va = cands[0]
            else:
                # Disambiguate multi-hit .data pointer tables (e.g. tinyxmlerror vs
                # NXU_tinyxmlerror) by proximity to this library's placed .data VAs.
                ref_vas = sorted(lib_d_vas.get(stem, ()))
                if ref_vas:
                    ref_med = ref_vas[len(ref_vas) // 2]
                    d_va = min(cands, key=lambda v: abs(v - ref_med))
                else:
                    # Fallback: use library's .text key range mapped onto d_backbone
                    lib_idxs = [
                        i for i, t in enumerate(code_order) if lib_stem_by_path.get(t) == stem
                    ]
                    if lib_idxs and d_backbone:
                        mid_i = lib_idxs[len(lib_idxs) // 2]
                        d_va = min(
                            cands,
                            key=lambda v: abs(
                                (_insert_pos_on_backbone(v, d_b_vas, d_backbone) or 0) - mid_i
                            ),
                        )
        slot = None
        sort_va = None
        if r_va is not None and r_backbone:
            slot = _insert_pos_on_backbone(r_va, r_b_vas, r_backbone)
            sort_va = r_va
        elif d_va is not None and d_backbone:
            slot = _insert_pos_on_backbone(d_va, d_b_vas, d_backbone)
            sort_va = d_va
        if slot is not None:
            inserts[slot].append((sort_va, tok))
            data_lib_paths.add(tok)

    order = []
    for idx, tok in enumerate(code_order):
        if idx in inserts:
            for _va, itok in sorted(inserts[idx]):
                order.append(itok)
        order.append(tok)
    if len(code_order) in inserts:
        for _va, itok in sorted(inserts[len(code_order)]):
            order.append(itok)
    order.extend(unplaced_tail)

    lib_token_set = set(mkeys) | data_lib_paths
    ordered_paths = [
        Path(s) if s in lib_token_set else obj_by_src[s] for s in order
    ] + list(extra_objs)
    return order, ordered_paths, keys


def _scan_coff_defs_undefs(obj_path):
    """Return (ext_defs, ext_undefs) for one COFF object (fallback when not in data_ctx)."""
    try:
        c = Coff(obj_path)
    except Exception:  # noqa: BLE001
        return set(), set()
    defs, undefs = set(), set()
    for sym in c.symbols.values():
        if sym["storage"] == 2:
            if sym["section"] > 0:
                defs.add(sym["name"])
            elif sym["section"] == 0:
                undefs.add(sym["name"])
    return defs, undefs


def build_staged_import_link_inputs(
    out_dir,
    order_tokens,
    ordered_paths,
    extra_objs,
    libs,
    keys,
    lib_rows,
    ex,
    data_ctx,
    jobs,
):
    """Interleave GOG import libraries at their exact .text/.idata command-line stages.

    VC8 link.exe always loads all loose .obj inputs before searching any .lib archive, so
    import thunks from .lib files placed after loose .obj files would otherwise all spill
    to the tail of .text (0x00A6E900) instead of GOG's Pass B (0x009090A6..0x0090A566)
    and Pass C (0x00A1C66C..0x00A1C774) gaps. Packing the post-Pass-B (Scaleform+libjpeg
    +FaceFX) and post-Pass-C (Late Engine) objects into cached 1-member VC8 .lib archives
    via lib.exe (zero /ORDER, zero /INCLUDE, zero /FORCE, zero COFF rewrites) lets link.exe
    emit Pass A+B imports + dinput8/dxguid naturally before Scaleform, umbra.lib naturally
    before Late Engine, and trailing ws2_32 (__WSAFDIsSet) + ole32/oleaut32 at the tail.
    """
    n_ord = len(order_tokens)
    ord_paths = list(ordered_paths[:n_ord])
    mkeys = {r["path"]: r["key"] for r in lib_rows}
    text_x = ex["text_x"]

    def _tok_va(tok):
        if tok in mkeys:
            return mkeys[tok]
        return keys.get(tok)

    idx_b = next(
        (
            i
            for i, tok in enumerate(order_tokens)
            if (va := _tok_va(tok)) is not None and PASS_B_CUTOFF_VA <= va < text_x
        ),
        None,
    )
    if idx_b is None:
        return ordered_paths, libs
    idx_c = next(
        (
            i
            for i in range(idx_b, n_ord)
            if (va := _tok_va(order_tokens[i])) is not None and PASS_C_CUTOFF_VA <= va < text_x
        ),
        n_ord,
    )

    pre_objs = ord_paths[:idx_b]
    sf_objs = ord_paths[idx_b:idx_c]
    late_objs = ord_paths[idx_c:]
    extra_list = list(extra_objs)

    # Reuse COFF defs/undefs already scanned by build_data_placement_context; scan only missing paths.
    sym_map = dict(data_ctx.get("sym_info", {})) if data_ctx is not None else {}
    all_objs = pre_objs + extra_list + sf_objs + late_objs
    missing = sorted({Path(p).resolve() for p in all_objs if Path(p).resolve() not in sym_map})
    if missing:
        with ProcessPoolExecutor(jobs) as pool:
            for p, du in zip(missing, pool.map(_scan_coff_defs_undefs, missing, chunksize=16)):
                sym_map[p] = du

    # Pack post-boundary objects into cached 1-member VC8 .lib archives via lib.exe.
    ulib_dir = out_dir / "stage_ulibs"
    ulib_dir.mkdir(parents=True, exist_ok=True)
    lib_exe = L.MSVC / "VC" / "Bin" / "lib.exe"
    env_pack = L.link_env(ulib_dir)

    def _pack_one(obj_path):
        p = Path(obj_path).resolve()
        st = p.stat()
        key = f"{p}|{st.st_size}|{st.st_mtime_ns}".encode("utf-8")
        digest = hashlib.md5(key).hexdigest()[:10]
        lp = ulib_dir / f"{digest}_{p.stem}.lib"
        if not lp.is_file():
            tmp_lp = ulib_dir / f"{digest}_{p.stem}.{os.getpid()}.tmp.lib"
            proc = subprocess.run(
                [str(lib_exe), "/NOLOGO", f"/OUT:{tmp_lp}", str(p)],
                env=env_pack,
                capture_output=True,
                text=True,
                check=False,
            )
            if proc.returncode != 0:
                raise SystemExit(
                    f"no_order_audit: lib.exe failed for {p}:\n{proc.stdout}\n{proc.stderr}"
                )
            os.replace(tmp_lp, lp)
        return lp

    pack_targets = sf_objs + late_objs
    with ThreadPoolExecutor(min(jobs, 16)) as pool:
        packed = list(pool.map(_pack_one, pack_targets))
    sf_libs = packed[: len(sf_objs)]
    late_libs = packed[len(sf_objs) :]

    # Order each stage's 1-member .libs using pass-1 demand closure so a backward-referenced
    # unit (e.g. AStarSearch called by Pathfinder) is emitted once right after its first
    # caller instead of being skipped on Pass 1 and dumped at the very end of .text.
    cur_defs = set()
    cur_undefs = set()
    for p in pre_objs + extra_list:
        d, u = sym_map.get(Path(p).resolve(), (set(), set()))
        cur_defs |= d
        cur_undefs |= u
    cur_undefs -= cur_defs

    def _emit_stage(stage_objs, stage_libs):
        nonlocal cur_defs, cur_undefs
        out = []
        deferred = []
        for o, lp in zip(stage_objs, stage_libs, strict=True):
            d, u = sym_map.get(Path(o).resolve(), (set(), set()))
            if d & cur_undefs:
                out.append(lp)
                cur_defs |= d
                cur_undefs = (cur_undefs | u) - cur_defs
                while True:
                    pulled_any = False
                    still = []
                    for slp, sd, su in deferred:
                        if sd & cur_undefs:
                            out.append(slp)
                            cur_defs |= sd
                            cur_undefs = (cur_undefs | su) - cur_defs
                            pulled_any = True
                        else:
                            still.append((slp, sd, su))
                    deferred = still
                    if not pulled_any:
                        break
            else:
                deferred.append((lp, d, u))
        for slp, _sd, _su in deferred:
            out.append(slp)
        return out

    sf_emitted = _emit_stage(sf_objs, sf_libs)
    late_emitted = _emit_stage(late_objs, late_libs)

    # Partition libs into GOG Pass A+B, Pass C, and trailing Pass D (omitting wsock32.lib).
    lib_by_name = {}
    for lib in libs:
        lib_by_name.setdefault(Path(str(lib)).name.lower(), lib)
    pass_ab = [lib_by_name[n] for n in IMPORT_PASS_AB if n in lib_by_name]
    pass_c = [lib_by_name[n] for n in IMPORT_PASS_C if n in lib_by_name]
    placed = set(IMPORT_PASS_AB) | set(IMPORT_PASS_C) | IMPORT_SKIP_LIBS
    pass_d = [lib for lib in libs if Path(str(lib)).name.lower() not in placed]

    staged_inputs = (
        pre_objs + extra_list + pass_ab + sf_emitted + pass_c + late_emitted
    )
    return staged_inputs, pass_d


def pack_static_libs(strat_dir, order_tokens, keys, lib_rows, obj_by_src, extra_objs):
    """Pack non-Main plain subsystem .obj files into real VC8 static .lib archives via lib.exe
    (ordered by GOG median subsystem VA; members ordered by smart_non_stray_16k), returning the
    link input list [main loose .objs, subsystem .libs, lib_rows, extra_objs]."""
    lib_exe = L.MSVC / "VC" / "Bin" / "lib.exe"
    lib_dir = strat_dir / "subsys_libs"
    lib_dir.mkdir(parents=True, exist_ok=True)
    mkeys = {r["path"] for r in lib_rows}

    main_loose = []
    by_sub = collections.defaultdict(list)
    sub_keys = collections.defaultdict(list)
    lib_member_paths = []
    for tok in order_tokens:
        if tok in mkeys or tok not in obj_by_src:
            lib_member_paths.append(Path(tok))
            continue
        p = obj_by_src[tok]
        if p.name in MAIN_EXE_OBJS:
            main_loose.append(p)
            continue
        parts = tok.split("/")
        sub = parts[1] if len(parts) >= 2 and parts[0] == "src" else parts[0]
        by_sub[sub].append(p)
        k = keys.get(tok)
        if k is not None:
            sub_keys[sub].append(k)

    def sub_sort_key(sub):
        ks = sorted(sub_keys.get(sub, ()))
        return (ks[len(ks) // 2] if ks else 0xFFFFFFFF, sub.lower())

    env = L.link_env(lib_dir)
    built_libs = []
    for sub in sorted(by_sub, key=sub_sort_key):
        lib_path = lib_dir / f"{sub}.lib"
        rsp_path = lib_dir / f"{sub}.rsp"
        rsp_lines = ["/NOLOGO", f"/OUT:{lib_path}"] + [str(o) for o in by_sub[sub]]
        rsp_path.write_text(
            "\n".join(f'"{x}"' if " " in x else x for x in rsp_lines) + "\n",
            encoding="utf-8",
        )
        proc = subprocess.run(
            [str(lib_exe), f"@{rsp_path}"],
            env=env,
            capture_output=True,
            text=True,
            check=False,
        )
        if proc.returncode != 0:
            raise SystemExit(
                f"no_order_audit: lib.exe failed for {sub}.lib:\n{proc.stdout}\n{proc.stderr}"
            )
        built_libs.append(lib_path)

    return main_loose + built_libs + lib_member_paths + list(extra_objs)


def _vcproj_bucket_for_src(src, key_va, text_x):
    """Map a non-Main plain source path to its authentic BioWare VS2005 .vcproj library."""
    if src.startswith("src/ThirdParty_Scaleform/"):
        return "01_Scaleform_Core" if (key_va is not None and key_va < 0x0041CAD0) else "21_Scaleform_GFx"
    if src.startswith("src/ThirdParty_Fesl/"):
        return "02_Fesl"
    if src.startswith("src/ThirdParty_DirtySDK/"):
        return "03_DirtySDK_Core" if (key_va is not None and key_va < 0x00451780) else "22_FaceFX_DirtyLate_GPU"
    if src.startswith("src/ThirdParty_FaceFX/"):
        return "17_TexMgr_FacialAnim" if (key_va is not None and key_va < 0x00860000) else "22_FaceFX_DirtyLate_GPU"
    if src.startswith(("src/ThirdParty_AMDMultiGPU/", "src/ThirdParty_NVAPI/")):
        return "22_FaceFX_DirtyLate_GPU"
    if src.startswith(("src/ThirdParty_LogitechLCD/", "src/ThirdParty_ATL/")):
        return "20_LogitechLCD_ATL"
    if src.startswith(("src/ThirdParty_zlib/", "src/ThirdParty_PhysX/")):
        return "16_Animation_Physics"
    if src.startswith("src/ThirdParty_SpeedTree/"):
        return "09_GraphicsStructures"
    if src == "build/generated/keys.cpp":
        return "05_Online_Messages"
    if key_va is not None and key_va < text_x:
        for nm, lo, hi in VCPROJ_LIB_RANGES:
            if lo <= key_va < hi:
                if nm in (
                    "01_Scaleform_Core",
                    "02_Fesl",
                    "03_DirtySDK_Core",
                    "21_Scaleform_GFx",
                    "22_FaceFX_DirtyLate_GPU",
                ):
                    break
                return nm
    sub = src.split("/")[1] if src.startswith("src/") else src
    return {
        "App": "11_World_Options",
        "Core": "06_Resources_ECBase",
        "Rendering": "09_GraphicsStructures",
        "Online": "05_Online_Messages",
        "Resources": "06_Resources_ECBase",
        "GUI": "12_Game_GUI_Msg1",
        "Messaging": "14_Game_GUI_Msg2",
        "Audio": "10_Audio_SmartData",
        "Data": "10_Audio_SmartData",
        "World": "11_World_Options",
        "Game": "13_Game_Gameplay",
        "GameModes": "13_Game_Gameplay",
        "Camera": "13_Game_Gameplay",
        "Conversation": "15_Game_Conv_Cutscene",
        "Save": "13_Game_Gameplay",
        "Scripting": "13_Game_Gameplay",
        "Tools": "13_Game_Gameplay",
        "Animation": "16_Animation_Physics",
        "Physics": "16_Animation_Physics",
        "Input": "19_ECInput",
        "Network": "23_LateEngine_Net_GFF",
        "AI": "24_Pathfinding",
        "Video": "04_Renderer_Umbra_Video",
    }.get(sub, "06_Resources_ECBase")


def _pack_vcproj_libs(lib_dir, groups, jobs):
    """Pack [(name, [Path, ...])] into VC8 static .libs via lib.exe in parallel."""
    lib_dir.mkdir(parents=True, exist_ok=True)
    lib_exe = L.MSVC / "VC" / "Bin" / "lib.exe"
    env = L.link_env(lib_dir)

    def _one(item):
        nm, paths = item
        lib_path = lib_dir / f"{nm}.lib"
        rsp_path = lib_dir / f"{nm}.rsp"
        rsp_lines = ["/NOLOGO", f"/OUT:{lib_path}"] + [str(p) for p in paths]
        rsp_path.write_text(
            "\n".join(f'"{x}"' if " " in x else x for x in rsp_lines) + "\n",
            encoding="utf-8",
        )
        proc = subprocess.run(
            [str(lib_exe), f"@{rsp_path}"],
            env=env,
            capture_output=True,
            text=True,
            check=False,
        )
        if proc.returncode != 0:
            raise SystemExit(
                f"no_order_audit: lib.exe failed for {nm}.lib:\n{proc.stdout}\n{proc.stderr}"
            )
        return nm, lib_path

    non_empty = [(nm, paths) for nm, paths in groups if paths]
    out = {}
    with ThreadPoolExecutor(min(jobs, 12, max(1, len(non_empty)))) as pool:
        for nm, lp in pool.map(_one, non_empty):
            out[nm] = lp
    return out


def build_real_libs_link_inputs(
    strategy,
    strat_dir,
    order_tokens,
    keys,
    obj_by_src,
    extra_objs,
    tp_libs,
    libs,
    ex,
    jobs,
):
    """Build simplified real-static-.lib link inputs (ZERO extracted CRT/3p libobjs, ZERO 300 micro-.libs):

    - `real_libs`: Authentic BioWare VS2005 25-.vcproj static .libs + GOG 4-stage import-lib order
      (Stage 1 winmm/netapi32/version right after DirtySDK, Stage 2 middleware after explicit
      libcpmt.lib/libcmt.lib, Stage 3 umbra.lib before Late Engine, Stage 4 ole32/oleaut32).
    - `simplified_5libs`: Loose pre-Pass-B plain .objs in smart_non_stray_16k + data order +
      native 3p/CRT .libs + Pass A+B imports + ONLY 5 real late static .libs (Scaleform_GFx,
      FaceFX_DirtyLate_GPU, LateEngine_Net_GFF, Pathfinding, LateEngine_Anim_FX) + umbra.lib.
    """
    tp_by_key = {p.stem.split("-")[0].lower(): p for p in tp_libs}
    lib_by_name = {}
    for lib in libs:
        lib_by_name.setdefault(Path(str(lib)).name.lower(), lib)

    stage1 = [lib_by_name[n] for n in IMPORT_STAGE1_WIN32 if n in lib_by_name]
    stage2 = [lib_by_name[n] for n in IMPORT_STAGE2_MIDDLEWARE if n in lib_by_name]
    stage3 = [lib_by_name[n] for n in IMPORT_PASS_C if n in lib_by_name]
    stage4 = [lib_by_name[n] for n in IMPORT_STAGE4_TAIL if n in lib_by_name]
    explicit_tp_names = {p.name.lower() for p in tp_libs}
    placed = (
        set(IMPORT_STAGE1_WIN32)
        | set(IMPORT_STAGE2_MIDDLEWARE)
        | set(IMPORT_PASS_C)
        | set(IMPORT_STAGE4_TAIL)
        | IMPORT_SKIP_LIBS
        | explicit_tp_names
    )
    other_sys = [lib for lib in libs if Path(str(lib)).name.lower() not in placed]

    plain_tokens = [tok for tok in order_tokens if tok in obj_by_src]
    main5_set = set(MAIN_5_OBJS)
    text_x = ex["text_x"]

    by_proj = collections.defaultdict(list)
    for tok in plain_tokens:
        if tok in main5_set:
            continue
        by_proj[_vcproj_bucket_for_src(tok, keys.get(tok), text_x)].append(obj_by_src[tok])

    if strategy == "simplified_5libs":
        late_libs = _pack_vcproj_libs(
            strat_dir / "late5_libs",
            [(nm, by_proj[nm]) for nm in LATE_5_VCPROJ_LIBS],
            jobs,
        )
        late_paths = {p for nm in LATE_5_VCPROJ_LIBS for p in by_proj[nm]}
        pre_paths = [obj_by_src[tok] for tok in plain_tokens if obj_by_src[tok] not in late_paths]
        inputs = (
            pre_paths
            + list(extra_objs)
            + [
                tp_by_key["tinyxml"],
                tp_by_key["zlib"],
                tp_by_key["expat"],
                tp_by_key["nxustream2"],
                "libcpmt.lib",
                "libcmt.lib",
            ]
            + stage1
            + stage2
            + [late_libs["21_Scaleform_GFx"], tp_by_key["libjpeg"], late_libs["22_FaceFX_DirtyLate_GPU"]]
            + stage3
            + [
                late_libs["23_LateEngine_Net_GFF"],
                late_libs["24_Pathfinding"],
                late_libs["25_LateEngine_Anim_FX"],
            ]
        )
        return inputs, stage4 + other_sys

    # `real_libs`: full 25-.vcproj authentic VS2005 static library layout
    proj_libs = _pack_vcproj_libs(
        strat_dir / "vcproj_libs",
        [(nm, by_proj[nm]) for nm, _, _ in VCPROJ_LIB_RANGES],
        jobs,
    )
    main5_paths = [obj_by_src[s] for s in MAIN_5_OBJS if s in obj_by_src]
    inputs = (
        main5_paths
        + list(extra_objs)
        + [proj_libs[nm] for nm in ("01_Scaleform_Core", "02_Fesl", "03_DirtySDK_Core") if nm in proj_libs]
        + stage1
        + [proj_libs[nm] for nm in ("04_Renderer_Umbra_Video", "05_Online_Messages") if nm in proj_libs]
        + [tp_by_key["tinyxml"]]
        + [
            proj_libs[nm]
            for nm in (
                "06_Resources_ECBase",
                "07_Graphics_Material",
                "08_GUI_Engine",
                "09_GraphicsStructures",
                "10_Audio_SmartData",
                "11_World_Options",
                "12_Game_GUI_Msg1",
                "13_Game_Gameplay",
                "14_Game_GUI_Msg2",
                "15_Game_Conv_Cutscene",
                "16_Animation_Physics",
            )
            if nm in proj_libs
        ]
        + [tp_by_key["zlib"]]
        + ([proj_libs["17_TexMgr_FacialAnim"]] if "17_TexMgr_FacialAnim" in proj_libs else [])
        + [tp_by_key["expat"]]
        + [proj_libs[nm] for nm in ("18_D3DDriver", "19_ECInput", "20_LogitechLCD_ATL") if nm in proj_libs]
        + [tp_by_key["nxustream2"], "libcpmt.lib", "libcmt.lib"]
        + stage2
        + ([proj_libs["21_Scaleform_GFx"]] if "21_Scaleform_GFx" in proj_libs else [])
        + [tp_by_key["libjpeg"]]
        + ([proj_libs["22_FaceFX_DirtyLate_GPU"]] if "22_FaceFX_DirtyLate_GPU" in proj_libs else [])
        + stage3
        + [
            proj_libs[nm]
            for nm in ("23_LateEngine_Net_GFF", "24_Pathfinding", "25_LateEngine_Anim_FX")
            if nm in proj_libs
        ]
    )
    return inputs, stage4 + other_sys


# ---------------------------------------------------------------------------- read-only libobjs loader
def detect_paths(objs_arg, libobjs_arg, manifest_arg, tu_map_arg=None):
    objs_dir = Path(objs_arg).resolve()
    if not objs_dir.is_dir():
        raise SystemExit(f"no_order_audit: --objs directory does not exist: {objs_dir}")
    # Accept either build/link/plain or build/link/plain/objs
    if (objs_dir / "objs").is_dir() and (objs_dir / "manifest.json").is_file():
        objs_dir = objs_dir / "objs"

    if manifest_arg:
        manifest_path = Path(manifest_arg).resolve()
    else:
        cand = objs_dir.parent / "manifest.json"
        manifest_path = cand if cand.is_file() else (L.LINK / "plain" / "manifest.json")
    if not manifest_path.is_file():
        raise SystemExit(f"no_order_audit: manifest.json not found at {manifest_path}")

    libobjs_dir = None
    if libobjs_arg:
        libobjs_dir = Path(libobjs_arg).resolve()
    else:
        cands = []
        if len(objs_dir.parents) >= 3:
            cands.append(objs_dir.parents[2] / "pure-exe" / "libobjs")
        cands.append(L.ROOT / "build" / "pure-exe" / "libobjs")
        for c in cands:
            if (c / "placement.json").is_file():
                libobjs_dir = c
                break

    tu_map_path = None
    if tu_map_arg:
        tu_map_path = Path(tu_map_arg).resolve()
    else:
        tcands = []
        if len(objs_dir.parents) >= 3:
            tcands.append(objs_dir.parents[2] / "tu" / "map.json")
        tcands.append(L.ROOT / "build" / "tu" / "map.json")
        for c in tcands:
            if c.is_file():
                tu_map_path = c
                break

    src_roots = []
    if len(objs_dir.parents) >= 4:
        alt_root = objs_dir.parents[3]
        if alt_root.is_dir() and alt_root != L.ROOT:
            src_roots.append(alt_root)
    src_roots.append(L.ROOT)

    return objs_dir, libobjs_dir, manifest_path, tu_map_path, src_roots


def load_tu_map_index(tu_map_path):
    """Map main-.text GOG function VA -> tu_map object index (for engine objects)."""
    if tu_map_path is None or not tu_map_path.is_file():
        return {}, 0
    data = json.loads(tu_map_path.read_text(encoding="utf-8"))
    va_to_tu = {}
    engine_count = 0
    for idx, obj in enumerate(data.get("objects", ())):
        if not obj.get("engine"):
            continue
        engine_count += 1
        for fn in obj.get("functions", ()):
            addr_s = fn.get("address")
            if addr_s:
                va_to_tu[int(addr_s, 16)] = (idx, fn.get("kind", "key"))
    return va_to_tu, engine_count


def load_lib_members(ex, libobjs_dir, tp_libs, out_dir, objs, jobs):
    """Load pre-extracted library member objects read-only from placement.json (or extract to out_dir),
    and filter LNK2005 collisions identically to pure_link.py."""
    raw_rows = None
    pj = libobjs_dir / "placement.json" if libobjs_dir is not None else None
    if pj is not None and pj.is_file():
        # a placement made before the placement rules (libmembers.py) or the libraries last changed is stale
        inputs = [Path(LM.__file__)] + [p for p in PL._member_libs(tp_libs) if p.is_file()]
        if pj.stat().st_mtime < max(p.stat().st_mtime for p in inputs):
            print(f"[no-order-audit] {pj} is older than libmembers.py or a member library: placing again", flush=True)
            pj = None
    if pj is not None and pj.is_file():
        data = json.loads(pj.read_text(encoding="utf-8"))
        resolved = []
        missing = 0
        for r in data:
            p = Path(r["path"])
            if not p.is_file():
                alt = libobjs_dir / r.get("lib", "") / p.name
                if alt.is_file():
                    p = alt
                else:
                    missing += 1
                    continue
            row = dict(r)
            row["path"] = str(p)
            resolved.append(row)
        if resolved and missing == 0:
            raw_rows = resolved

    if raw_rows is None:
        raw_rows = LM.place(ex, out_dir, PL._member_libs(tp_libs))

    our_strong, our_any = set(), set()
    with ProcessPoolExecutor(jobs) as pool:
        for st, pa in pool.map(layout.coff_ext_defs, objs, chunksize=32):
            our_strong |= st
            our_any |= pa
        raw_paths = [Path(r["path"]) for r in raw_rows]
        m_ext = list(pool.map(layout.coff_ext_defs, raw_paths, chunksize=16))

    our_all = our_strong | our_any
    all_member_any = set()
    member_defs = []
    for r, (st, pa) in zip(raw_rows, m_ext, strict=True):
        member_defs.append((r, st, pa))
        all_member_any |= pa

    seen_strong = set(our_strong)
    seen_all = set(our_all)
    lib_rows = []
    for r, st, pa in member_defs:
        if (st & seen_all) or (st & all_member_any) or (pa & seen_strong):
            continue
        seen_strong |= st
        seen_all |= st | pa
        lib_rows.append(r)

    return lib_rows, our_all


# ---------------------------------------------------------------------------- fast No-/ORDER link
def run_no_order_link(
    strat_dir,
    ordered_paths,
    libs,
    facts,
    include_syms,
    use_debug=False,
    legacy_flags=False,
    pdb95=False,
):
    """Run VC8 link.exe WITHOUT /ORDER into strat_dir; returns (exe_path, map_path, elapsed_s).
    By default uses clean linker flags: zero /ORDER, zero /FORCE, zero /INCLUDE (including no
    /INCLUDE:__load_config_used), zero /DEF (links /OUT:<export_name> and renames), zero /ENTRY,
    zero /NODEFAULTLIB."""
    strat_dir.mkdir(parents=True, exist_ok=True)
    exe_path = strat_dir / "DAOrigins.exe"
    map_path = strat_dir / "DAOrigins.map"
    if pdb95:
        stem = str(strat_dir) + "\\"
        pdb_path = Path(stem + "P" * max(1, 95 - len(stem) - 4) + ".pdb")
    else:
        pdb_path = strat_dir / "DAOrigins.pdb"
    rsp_path = strat_dir / "link.rsp"
    log_path = strat_dir / "link.log"

    def_flags = []
    export_name = facts.get("export_name")
    link_path = exe_path
    if export_name and not legacy_flags:
        link_path = strat_dir / export_name
    elif export_name and export_name.lower() != exe_path.name.lower():
        def_path = strat_dir / "module.def"
        def_path.write_text(f'NAME "{export_name}"\n', encoding="ascii")
        def_flags = ["/DEF:" + str(def_path), "/IGNORE:4070"]

    flags = [
        "/NOLOGO",
        "/SUBSYSTEM:%s,%s" % (facts["subsystem"], facts["subsystem_version"]),
        "/MACHINE:X86",
        "/STACK:%d,%d" % facts["stack"],
        "/HEAP:%d,%d" % facts["heap"],
    ]
    if legacy_flags:
        flags.extend(
            [
                "/ENTRY:WinMainCRTStartup",
                "/NODEFAULTLIB:libc",
                "/NODEFAULTLIB:msvcrt",
            ]
        )
    flags.extend(
        [
            "/OPT:REF",
            "/OPT:ICF",
            "/LARGEADDRESSAWARE",
            "/FIXED:NO",
            "/INCREMENTAL:NO",
            "/OUT:" + str(link_path),
            "/MAP:" + str(map_path),
        ]
    )
    if use_debug:
        flags.extend(["/DEBUG", "/PDB:" + str(pdb_path)])
    if legacy_flags:
        flags.append("/INCLUDE:__load_config_used")
    flags.extend(def_flags)
    for sym in include_syms:
        flags.append("/INCLUDE:" + sym)
    flags.extend("/LIBPATH:" + str(d) for d in L.lib_dirs())

    rsp_lines = flags + [str(o) for o in ordered_paths] + [str(lib) for lib in libs]
    rsp_path.write_text(
        "\n".join(f'"{x}"' if " " in x else x for x in rsp_lines) + "\n",
        encoding="utf-8",
    )

    t0 = time.time()
    env = L.link_env(strat_dir)
    link_exe = L.MSVC / "VC" / "Bin" / "link.exe"
    proc = subprocess.run(
        [str(link_exe), f"@{rsp_path}"],
        env=env,
        capture_output=True,
        text=True,
        check=False,
    )
    dt = time.time() - t0
    log_text = proc.stdout + ("\n" + proc.stderr if proc.stderr else "")
    log_path.write_text(log_text, encoding="utf-8")
    if proc.returncode != 0:
        tail = "\n".join(log_text.splitlines()[:40])
        raise SystemExit(
            f"no_order_audit: link.exe FAILED (exit {proc.returncode}) in {strat_dir}:\n{tail}"
        )
    if link_path != exe_path:
        os.replace(link_path, exe_path)
    return exe_path, map_path, dt


# ---------------------------------------------------------------------------- LIS & analysis helpers
def lis_indices(seq):
    """Return indices of one Longest Increasing Subsequence of seq."""
    if not seq:
        return []
    tails_val = []
    tails_idx = []
    prev = [-1] * len(seq)
    for i, x in enumerate(seq):
        pos = bisect.bisect_left(tails_val, x)
        if pos > 0:
            prev[i] = tails_idx[pos - 1]
        if pos == len(tails_val):
            tails_val.append(x)
            tails_idx.append(i)
        else:
            tails_val[pos] = x
            tails_idx[pos] = i
    res = []
    cur = tails_idx[-1]
    while cur != -1:
        res.append(cur)
        cur = prev[cur]
    res.reverse()
    return res


def summarize_pairs(pairs):
    """Given [(gog_va, our_va)] sorted by gog_va, compute exact, in_order, runs, lockstep unlocks."""
    if not pairs:
        return dict(
            linked=0,
            exact=0,
            in_order=0,
            runs=0,
            in_runs_ge16=0,
            in_runs_ge4=0,
            in_runs_ge2=0,
            modal_shift=None,
            modal_shift_count=0,
            longest_run=None,
            top_runs=[],
        )
    exact = sum(1 for e, o in pairs if e == o)
    runs = layout.runs_of(pairs)
    in_runs_ge16 = sum(n for _, n, _ in runs if n >= 16)
    in_runs_ge4 = sum(n for _, n, _ in runs if n >= 4)
    in_runs_ge2 = sum(n for _, n, _ in runs if n >= 2)
    by_ours = [e for e, _o in sorted(pairs, key=lambda x: (x[1], x[0]))]
    in_order = layout.lis_length(by_ours)
    shift_counts = collections.Counter(o - e for e, o in pairs)
    modal_shift, modal_count = shift_counts.most_common(1)[0]
    top_runs = sorted(runs, key=lambda r: (-r[1], r[0]))[:5]
    return dict(
        linked=len(pairs),
        exact=exact,
        in_order=in_order,
        runs=len(runs),
        in_runs_ge16=in_runs_ge16,
        in_runs_ge4=in_runs_ge4,
        in_runs_ge2=in_runs_ge2,
        modal_shift=modal_shift,
        modal_shift_count=modal_count,
        longest_run=(
            dict(first="0x%08X" % top_runs[0][0], count=top_runs[0][1], shift=top_runs[0][2])
            if top_runs
            else None
        ),
        top_runs=[
            dict(first="0x%08X" % e, count=n, shift=d) for e, n, d in top_runs
        ],
    )


def inspect_source(src_rel, src_roots, cache):
    """Return (has_hdrstop, src_oob) for a .cpp source file (main .text annotations only)."""
    if src_rel in cache:
        return cache[src_rel]
    for root in src_roots:
        p = root / src_rel
        if p.is_file():
            txt = p.read_bytes().decode("utf-8", "replace")
            has = bool(HDRSTOP_RX.search(txt))
            addrs = [
                a
                for m in FUNC_RX.finditer(txt)
                if MAIN_TEXT_LO <= (a := int(m.group(1), 16)) < MAIN_TEXT_HI
            ]
            src_oob = len(addrs) - layout.lis_length(addrs) if addrs else 0
            cache[src_rel] = (has, src_oob)
            return has, src_oob
    cache[src_rel] = (None, 0)
    return None, 0


def analyze_leading_comdats(text_syms, src_to_ann_vas, obj_order_srcs):
    """From sorted .map .text symbols [(va, name, group, obj_base)], find leading non-annotated
    COMDATs (count and bytes) emitted before each plain .obj's first annotated function."""
    # Group consecutive .map entries belonging to the same obj_base in main .text
    main_syms = [s for s in text_syms if s[2] == ".text"]
    our_addrs = sorted({s[0] for s in main_syms})
    addr_size = {}
    for i, a in enumerate(our_addrs):
        addr_size[a] = (our_addrs[i + 1] - a) if i + 1 < len(our_addrs) else 0

    # Build map from (obj_base_lower) -> list of contiguous VA blocks in main .text
    blocks_by_base = collections.defaultdict(list)
    cur_base = None
    cur_block = []
    for va, name, grp, obj in main_syms:
        b = obj.rsplit(":", 1)[-1].lower()
        if b != cur_base:
            if cur_block:
                blocks_by_base[cur_base].append(cur_block)
            cur_base = b
            cur_block = [(va, name)]
        else:
            cur_block.append((va, name))
    if cur_block:
        blocks_by_base[cur_base].append(cur_block)

    result = {}
    for src in obj_order_srcs:
        ann_vas = src_to_ann_vas.get(src)
        if not ann_vas:
            result[src] = (0, 0)
            continue
        first_ann_va = min(ann_vas)
        base = (Path(src).name + ".obj").lower()
        leading_n = 0
        leading_b = 0
        for blk in blocks_by_base.get(base, ()):
            vas_in_blk = {va for va, _ in blk}
            if first_ann_va in vas_in_blk:
                seen_va = set()
                for va, _name in blk:
                    if va >= first_ann_va:
                        break
                    if va not in seen_va:
                        seen_va.add(va)
                        leading_n += 1
                        leading_b += addr_size.get(va, 0)
                break
        result[src] = (leading_n, leading_b)
    return result


def analyze_map(
    strategy,
    map_path,
    funcs,
    ex,
    lib_rows,
    order_tokens,
    src_roots,
    hdrstop_cache,
    all_srcs,
    tu_map_index,
    top_n=30,
    evidence_scores=None,
):
    """Full No-/ORDER audit of a single linked DAOrigins.map."""
    groups, syms = layout.read_map(map_path)
    text_syms = []
    sym_to_va = {}
    sym_to_obj = {}
    va_to_obj = {}
    va_to_objs = collections.defaultdict(set)
    for name, addr, sec, off, obj in syms:
        g = layout.group_of(groups, sec, off)
        if g == ".text" or (g or "").startswith(".text"):
            text_syms.append((addr, name, g, obj))
            sym_to_va.setdefault(name, addr)
            sym_to_obj.setdefault(name, obj)
            if g == ".text":
                va_to_obj.setdefault(addr, obj)
                va_to_objs[addr].add(obj.lower())
    text_syms.sort()

    # Map annotated functions
    src_of = {}
    sym_of = {}
    for src, addr, sym, _r in funcs:
        src_of.setdefault(addr, src)
        sym_of.setdefault(addr, sym)

    ours_ann = {}
    for src, addr, sym, _r in funcs:
        if sym in sym_to_va:
            ours_ann.setdefault(addr, sym_to_va[sym])

    annotated_addrs = sorted(src_of)
    linked_ann = [(a, ours_ann[a]) for a in annotated_addrs if a in ours_ann]
    main_ann = [(a, o) for a, o in linked_ann if a < ex["text_x"]]

    # Map placed library COMDATs (non-overlapping with annotated_addrs)
    ann_set = set(src_of)
    lib_gog_to_info = {}
    for r in lib_rows:
        tag = f"lib:{r.get('lib', '?')}/{Path(r['path']).name}"
        for sym, gog_va in (r.get("comdats") or {}).items():
            if gog_va in ann_set or gog_va >= ex["text_x"]:
                continue
            if sym in sym_to_va and gog_va not in lib_gog_to_info:
                lib_gog_to_info[gog_va] = (sym_to_va[sym], tag, sym)
    linked_lib = sorted((a, info[0]) for a, info in lib_gog_to_info.items())

    # Combined main-.text pairs (annotated + placed lib COMDATs)
    combined_main = sorted(main_ann + linked_lib)
    owner_of = dict(src_of)
    for a, (_o, tag, _sym) in lib_gog_to_info.items():
        owner_of[a] = tag

    # Global summaries
    global_ann = summarize_pairs(linked_ann)
    global_ann["annotated"] = len(annotated_addrs)
    global_main_ann = summarize_pairs(main_ann)
    global_main_ann["annotated_main"] = sum(1 for a in annotated_addrs if a < ex["text_x"])
    global_lib = summarize_pairs(linked_lib)
    global_combined_main = summarize_pairs(combined_main)

    # First divergence & contiguous exact-VA prefix from 0x00401000
    exact_addrs = [a for a, o in linked_ann if a == o]
    first_div = next(((a, o) for a, o in linked_ann if a != o), None)
    prev_ok = max((a for a in exact_addrs if not first_div or a < first_div[0]), default=None)
    ann_prefix_count = sum(1 for a in exact_addrs if not first_div or a < first_div[0])

    # All-function contiguous exact-VA prefix from 0x00401000 (including unannotated COMDATs)
    our_main_vas = sorted({va for va, _n, g, _o in text_syms if g == ".text"})
    ann_by_our_va = collections.defaultdict(set)
    for a, o in linked_ann:
        ann_by_our_va[o].add(a)
    all_prefix_count = 0
    all_prefix_end = None
    all_prefix_div = None
    gog_main_fns = [a for a in ex["fns"] if a < ex["text_x"]]
    for i, gva in enumerate(gog_main_fns):
        if i >= len(our_main_vas) or our_main_vas[i] != gva:
            all_prefix_div = gva
            break
        # Verify annotated identity matches (no misplaced annotated function at this VA)
        if gva in ours_ann and ours_ann[gva] != gva:
            all_prefix_div = gva
            break
        if any(a != gva for a in ann_by_our_va.get(gva, ())):
            all_prefix_div = gva
            break
        all_prefix_count += 1
        all_prefix_end = gva
    if all_prefix_count > 0:
        all_prefix_bytes = (
            (all_prefix_div - gog_main_fns[0])
            if all_prefix_div is not None
            else (ex["text_x"] - gog_main_fns[0])
        )
    else:
        all_prefix_bytes = 0
    exact_prefix_info = dict(
        annotated_count=ann_prefix_count,
        annotated_end="0x%08X" % prev_ok if prev_ok else None,
        all_fns_count=all_prefix_count,
        all_fns_end="0x%08X" % all_prefix_end if all_prefix_end else None,
        bytes=all_prefix_bytes,
        first_all_divergence="0x%08X" % all_prefix_div if all_prefix_div else None,
        exact_total=len(exact_addrs),
        exact_accidental=len(exact_addrs) - ann_prefix_count,
        combined_exact_total=global_combined_main["exact"],
    )

    first_div_info = None
    if first_div:
        fa, fo = first_div
        first_div_info = dict(
            gog_va="0x%08X" % fa,
            our_va="0x%08X" % fo,
            shift=fo - fa,
            file=src_of[fa],
            name=ex["names"].get(fa, ""),
            previous_exact="0x%08X" % prev_ok if prev_ok else None,
            previous_file=src_of.get(prev_ok) if prev_ok else None,
        )

    # 8-region breakdown (+ .text$x/.text$yc/.text$yd)
    region_rows = []
    for lo, hi, rname in REGIONS:
        gog_total = sum(1 for a in ex["fns"] if lo <= a < hi)
        ann_total = sum(1 for a in annotated_addrs if lo <= a < hi)
        r_ann = [(a, o) for a, o in linked_ann if lo <= a < hi]
        r_lib = [(a, o) for a, o in linked_lib if lo <= a < hi]
        r_comb = sorted(r_ann + r_lib)
        s_ann = summarize_pairs(r_ann)
        s_lib = summarize_pairs(r_lib)
        s_comb = summarize_pairs(r_comb)

        # Monotonic backbone entry/exit shift in this region (median of up to 5 boundary
        # backbone functions so a single ICF-folded endpoint does not skew regional shift)
        bb_idx = lis_indices([o for _a, o in r_comb]) if r_comb else []
        if bb_idx:
            k = min(5, len(bb_idx))
            head_shifts = sorted(r_comb[i][1] - r_comb[i][0] for i in bb_idx[:k])
            tail_shifts = sorted(r_comb[i][1] - r_comb[i][0] for i in bb_idx[-k:])
            entry_shift = head_shifts[len(head_shifts) // 2]
            exit_shift = tail_shifts[len(tail_shifts) // 2]
            net_delta = exit_shift - entry_shift
        else:
            entry_shift = exit_shift = net_delta = None

        # Annotate top runs with owner
        top_comb_runs = []
        for tr in s_comb["top_runs"][:3]:
            fva = int(tr["first"], 16)
            top_comb_runs.append(
                dict(
                    first=tr["first"],
                    count=tr["count"],
                    shift=tr["shift"],
                    owner=owner_of.get(fva, "?"),
                )
            )

        region_rows.append(
            dict(
                range=f"0x{lo:08X}..0x{hi:08X}",
                name=rname,
                gog_total_fns=gog_total,
                annotated=ann_total,
                linked=s_ann["linked"],
                exact=s_ann["exact"],
                in_order=s_ann["in_order"],
                runs=s_ann["runs"],
                in_runs_ge16=s_ann["in_runs_ge16"],
                in_runs_ge4=s_ann["in_runs_ge4"],
                modal_shift=s_ann["modal_shift"],
                modal_shift_unlock=s_ann["modal_shift_count"],
                lib_linked=s_lib["linked"],
                lib_exact=s_lib["exact"],
                lib_in_runs_ge16=s_lib["in_runs_ge16"],
                combined_linked=s_comb["linked"],
                combined_exact=s_comb["exact"],
                combined_in_order=s_comb["in_order"],
                combined_runs=s_comb["runs"],
                combined_in_runs_ge16=s_comb["in_runs_ge16"],
                combined_in_runs_ge4=s_comb["in_runs_ge4"],
                combined_modal_shift=s_comb["modal_shift"],
                combined_modal_shift_unlock=s_comb["modal_shift_count"],
                entry_shift=entry_shift,
                exit_shift=exit_shift,
                net_shift_delta=net_delta,
                top_runs=top_comb_runs,
            )
        )

    # Top global lockstep runs (combined main .text)
    all_comb_runs = layout.runs_of(combined_main)
    top_global_runs = []
    for e, n, d in sorted(all_comb_runs, key=lambda r: (-r[1], r[0]))[:25]:
        top_global_runs.append(
            dict(
                first="0x%08X" % e,
                count=n,
                shift=d,
                region=region_name_for(e),
                owner=owner_of.get(e, "?"),
            )
        )

    # Per-object misplacement analysis (main .text plain .objs)
    per_src_pairs = collections.defaultdict(list)
    for a, o in main_ann:
        per_src_pairs[src_of[a]].append((a, o))

    src_to_our_vas = {s: {o for _a, o in ps} for s, ps in per_src_pairs.items()}
    plain_srcs_in_order = [s for s in order_tokens if s in per_src_pairs]
    leading_map = analyze_leading_comdats(text_syms, src_to_our_vas, plain_srcs_in_order)

    obj_records = []
    for src, ps in per_src_pairs.items():
        ps.sort()
        gog_vas = [a for a, _o in ps]
        our_vas = [o for _a, o in ps]
        clusters = split_clusters(gog_vas)
        pclust = max(clusters, key=lambda c: (len(c), -c[0]))
        gog_primary = smart_non_stray_key(gog_vas)
        gog_min = gog_vas[0]
        gog_max = gog_vas[-1]
        gog_med = gog_vas[len(gog_vas) // 2]

        # ICF-safe actual placement VA of this .obj's body in our linked .map:
        # primary cluster of our_vas (gap 0x4000) ignores single ICF-folded aliases
        # or COMDATs won by an earlier .obj.
        our_sorted = sorted(our_vas)
        our_body_clust = primary_cluster(our_sorted, gap=0x4000)
        our_body_va = our_body_clust[0]
        our_body_lo = our_body_clust[0] - 0x40000
        our_body_hi = our_body_clust[-1] + 0x40000
        our_min = our_sorted[0]
        our_max = our_sorted[-1]

        # Split internal order breaks into:
        #   - icf_or_comdat_displaced: functions landing far outside this .obj's body
        #   - coff_wave_oob: functions inside this .obj's body emitted out of GOG order
        #     (VC8 c2.dll bottom-up call-graph waves or source-order inversions)
        in_body_ps = [(a, o) for a, o in ps if our_body_lo <= o <= our_body_hi]
        icf_or_comdat_displaced = len(ps) - len(in_body_ps)
        in_body_lis = layout.lis_length(
            [a for a, _o in sorted(in_body_ps, key=lambda x: (x[1], x[0]))]
        )
        coff_wave_oob = len(in_body_ps) - in_body_lis
        in_file_lis = layout.lis_length([a for a, _o in sorted(ps, key=lambda x: (x[1], x[0]))])
        in_file_oob = len(ps) - in_file_lis
        non_primary_fns = len(ps) - len(pclust)

        # Leading COMDATs, #pragma hdrstop, and source-file annotation order check
        has_hdrstop, src_oob = inspect_source(src, src_roots, hdrstop_cache)
        lead_n, lead_b = leading_map.get(src, (0, 0))

        # Template/STL fraction for centralized-template classification
        tmpl_fns = sum(
            1
            for a in gog_vas
            if (
                "?$" in (sym_of.get(a) or "")
                or "<" in (ex["names"].get(a) or "")
                or ex["bucket"].get(a, "").startswith(("ThirdParty:STL", "ThirdParty:ATL"))
            )
        )
        tmpl_frac = tmpl_fns / len(gog_vas) if gog_vas else 0.0

        # Distinct tu_map engine objects spanned by keyed functions in this file
        tu_ids_keyed = collections.Counter()
        tu_ids_all = collections.Counter()
        for a in gog_vas:
            entry = tu_map_index.get(a)
            if entry is not None:
                tu_id, kind = entry
                tu_ids_all[tu_id] += 1
                if kind == "key":
                    tu_ids_keyed[tu_id] += 1
        primary_tu_id = tu_ids_keyed.most_common(1)[0][0] if tu_ids_keyed else (
            tu_ids_all.most_common(1)[0][0] if tu_ids_all else None
        )
        sig_tu_ids = [tid for tid, cnt in tu_ids_keyed.items() if cnt >= 2]

        # Detect when the entire body cluster of this .obj was displaced by /OPT:ICF
        # folding or by a COMDAT won by another .obj (common for 1-2 function TUs like
        # GFxFontDataCompactedSwfGlyphCount.cpp or ECHashMap.cpp; not a link-order bug).
        my_obj_base = (Path(src).name + ".obj").lower()
        body_vas_set = set(our_body_clust)
        body_comdat_won_objs = set()
        body_icf_other_objs = set()
        body_owned_unique = 0
        for a, o in in_body_ps:
            if o not in body_vas_set:
                continue
            s_nm = sym_of.get(a)
            m_obj = (sym_to_obj.get(s_nm) or "").lower() if s_nm else ""
            others_at_va = va_to_objs.get(o, set()) - {my_obj_base}
            if m_obj and m_obj != my_obj_base:
                body_comdat_won_objs.add(m_obj)
            elif others_at_va:
                body_icf_other_objs |= others_at_va
            else:
                body_owned_unique += 1
        body_displaced_by_comdat = body_owned_unique == 0 and bool(body_comdat_won_objs)
        body_displaced_by_icf = (
            body_owned_unique == 0
            and not body_displaced_by_comdat
            and bool(body_icf_other_objs)
        )
        body_icf_or_comdat_displaced = body_displaced_by_comdat or body_displaced_by_icf

        # Root cause classification
        reasons = []
        is_centralized_template = bool(TEMPLATE_FILE_RX.search(src)) or (
            tmpl_frac >= 0.70 and (len(clusters) >= 2 or (gog_max - gog_min) > 0x10000)
        )
        is_stray = (
            not is_centralized_template
            and len(clusters) >= 2
            and len(clusters[0]) <= 2
            and (gog_primary - gog_min > CLUSTER_GAP)
        )
        sig_clusters = [c for c in clusters if len(c) >= 3]
        is_multi_tu = not is_centralized_template and (
            len(sig_clusters) >= 2
            or (len(clusters) >= 2 and not is_stray and (gog_max - gog_min > 0x10000))
            or len(sig_tu_ids) >= 2
        )
        if evidence_scores is not None:
            score = evidence_scores[src]
            is_multi_tu = score.kind == "merged"
            is_stray = score.kind == "stray"
            is_centralized_template = False
            if score.kind in ("fragment", "merged", "stray"):
                reasons.extend(score.evidence)
        if body_displaced_by_comdat:
            reasons.append(
                f"comdat_won_body({','.join(sorted(body_comdat_won_objs)[:2])})"
            )
        elif body_displaced_by_icf:
            reasons.append(
                f"icf_folded_body({','.join(sorted(body_icf_other_objs)[:2])})"
            )
        if is_centralized_template:
            reasons.append(
                f"centralized_template({tmpl_fns}/{len(ps)} tmpl, span=0x{gog_max - gog_min:X})"
            )
        if is_stray and evidence_scores is None:
            reasons.append(f"stray_annotation({len(clusters[0])} early fn @ 0x{gog_min:08X})")
        if is_multi_tu and evidence_scores is None:
            reasons.append(
                f"multi_tu_span({len(clusters)} clusters, {max(len(sig_tu_ids), len(sig_clusters))} TUs, span=0x{gog_max - gog_min:X})"
            )
        if has_hdrstop is False and lead_n > 0:
            reasons.append(f"missing_hdrstop({lead_n} leading COMDATs, {lead_b}B)")
        elif has_hdrstop is False:
            reasons.append("missing_hdrstop")
        elif lead_n > 0:
            reasons.append(f"leading_comdats({lead_n}, {lead_b}B)")
        if src_oob > 0:
            reasons.append(f"src_order_oob({src_oob})")
        if coff_wave_oob > 0:
            reasons.append(f"vc8_callgraph_wave({coff_wave_oob}/{len(in_body_ps)} OOB)")
        if icf_or_comdat_displaced > 0:
            reasons.append(f"icf_or_comdat_won({icf_or_comdat_displaced}/{len(ps)})")
        if not reasons:
            reasons.append("upstream_or_neighbor_shift")

        obj_records.append(
            dict(
                src=src,
                region=region_name_for(gog_primary),
                linked_fns=len(ps),
                tmpl_fns=tmpl_fns,
                clusters=len(clusters),
                non_primary_fns=non_primary_fns,
                in_file_oob=in_file_oob,
                coff_wave_oob=coff_wave_oob,
                icf_or_comdat_displaced=icf_or_comdat_displaced,
                body_icf_or_comdat_displaced=body_icf_or_comdat_displaced,
                src_oob=src_oob,
                gog_min=gog_min,
                gog_primary=gog_primary,
                gog_median=gog_med,
                gog_max=gog_max,
                our_min=our_min,
                our_primary=our_body_va,
                our_max=our_max,
                has_hdrstop=has_hdrstop,
                leading_comdats=lead_n,
                leading_bytes=lead_b,
                is_centralized_template=is_centralized_template,
                is_stray=is_stray,
                is_multi_tu=is_multi_tu,
                primary_tu_id=primary_tu_id,
                sig_tu_count=len(sig_tu_ids),
                reasons=reasons,
            )
        )

    # Mutually exclusive TU classification across ALL compiled plain .cpp units
    tu_owners = collections.defaultdict(list)
    for r in obj_records:
        if r["primary_tu_id"] is not None and not r["is_centralized_template"]:
            tu_owners[r["primary_tu_id"]].append(r["src"])
    shared_tu_ids = {tid for tid, owners in tu_owners.items() if len(owners) >= 2}

    tu_buckets = collections.defaultdict(list)
    evidence_kinds = {
        "clean": "clean_1to1", "fragment": "split_fragment", "stray": "stray_contaminated",
        "merged": "merged_multi_tu", "unresolved": "unresolved",
    }
    for r in obj_records:
        if evidence_scores is not None:
            kind = evidence_kinds[evidence_scores[r["src"]].kind]
        elif r["is_centralized_template"]:
            kind = "centralized_template"
        elif r["is_multi_tu"]:
            kind = "merged_multi_tu"
        elif r["is_stray"]:
            kind = "stray_contaminated"
        elif r["primary_tu_id"] is not None and r["primary_tu_id"] in shared_tu_ids:
            kind = "split_fragment"
        else:
            kind = "clean_1to1"
        r["tu_kind"] = kind
        tu_buckets[kind].append(r)

    non_main_srcs = sorted(s for s in all_srcs if s not in per_src_pairs)
    clean_1to1_in_order = sum(
        1 for r in tu_buckets["clean_1to1"] if r["coff_wave_oob"] == 0 and r["src_oob"] == 0
    )
    clean_1to1_with_hdrstop = sum(
        1 for r in tu_buckets["clean_1to1"] if r["has_hdrstop"] is True
    )
    tu_classification = dict(
        source="exe_evidence" if evidence_scores is not None else "stage1",
        total_compiled_tus=len(all_srcs),
        tu_map_available=bool(tu_map_index),
        counts={
            "clean_1to1": len(tu_buckets["clean_1to1"]),
            "clean_1to1_in_order": clean_1to1_in_order,
            "clean_1to1_with_hdrstop": clean_1to1_with_hdrstop,
            "split_fragment": len(tu_buckets["split_fragment"]),
            "stray_contaminated": len(tu_buckets["stray_contaminated"]),
            "merged_multi_tu": len(tu_buckets["merged_multi_tu"]),
            "centralized_template": len(tu_buckets["centralized_template"]),
            "non_main_text_only": len(non_main_srcs),
        },
        linked_main_fns={
            k: sum(r["linked_fns"] for r in tu_buckets[k])
            for k in (
                "clean_1to1",
                "split_fragment",
                "stray_contaminated",
                "merged_multi_tu",
                "centralized_template",
            )
        },
        top_centralized_templates=[
            dict(
                src=r["src"],
                linked_fns=r["linked_fns"],
                tmpl_fns=r["tmpl_fns"],
                clusters=r["clusters"],
                span="0x%X" % (r["gog_max"] - r["gog_min"]),
                gog_span=f"0x{r['gog_min']:08X}..0x{r['gog_max']:08X}",
            )
            for r in sorted(
                tu_buckets["centralized_template"],
                key=lambda x: (-x["linked_fns"], -(x["gog_max"] - x["gog_min"])),
            )[:25]
        ],
        top_merged_multi_tu=[
            dict(
                src=r["src"],
                linked_fns=r["linked_fns"],
                clusters=r["clusters"],
                sig_tu_count=r["sig_tu_count"],
                non_primary_fns=r["non_primary_fns"],
                span="0x%X" % (r["gog_max"] - r["gog_min"]),
                gog_span=f"0x{r['gog_min']:08X}..0x{r['gog_max']:08X}",
            )
            for r in sorted(
                tu_buckets["merged_multi_tu"],
                key=lambda x: (-x["non_primary_fns"], -x["linked_fns"]),
            )[:25]
        ],
    )

    if evidence_scores is not None:
        # Placement metrics only exist for retained main-.text functions.
        # The evidence census also includes data-only and unretained units.
        for k in evidence_kinds.values():
            tu_classification["counts"][k] = sum(evidence_kinds[evidence_scores[s].kind] == k for s in all_srcs)
        tu_classification["linked_main_fns"]["unresolved"] = sum(r["linked_fns"] for r in tu_buckets["unresolved"])
        tu_classification["top_merged_multi_tu"] = [
            dict(src=s, evidence=evidence_scores[s].evidence)
            for s in sorted(all_srcs, key=lambda s: (-evidence_scores[s].counts[".text"], s))
            if evidence_scores[s].kind == "merged"
        ][:25]

    rec_by_src = {r["src"]: r for r in obj_records}
    rec_by_objbase = collections.defaultdict(list)
    for r in obj_records:
        rec_by_objbase[(Path(r["src"]).name + ".obj").lower()].append(r)

    # Assign gog_obj_va_order (by gog_primary) vs our_obj_va_order (by ICF-safe our_primary body VA)
    for rank, rec in enumerate(sorted(obj_records, key=lambda r: (r["gog_primary"], r["src"]))):
        rec["gog_rank"] = rank
    for rank, rec in enumerate(sorted(obj_records, key=lambda r: (r["our_primary"], r["src"]))):
        rec["our_rank"] = rank
    for rec in obj_records:
        rec["rank_diff"] = rec["our_rank"] - rec["gog_rank"]
        rec["abs_rank_diff"] = abs(rec["rank_diff"])
        rec["va_diff"] = rec["our_primary"] - rec["gog_primary"]
        rec["abs_va_diff"] = abs(rec["va_diff"])

    def _fmt_obj(r):
        return dict(
            src=r["src"],
            region=r["region"],
            linked_fns=r["linked_fns"],
            gog_rank=r["gog_rank"],
            our_rank=r["our_rank"],
            rank_diff=r["rank_diff"],
            gog_primary="0x%08X" % r["gog_primary"],
            our_body_va="0x%08X" % r["our_primary"],
            gog_span=f"0x{r['gog_min']:08X}..0x{r['gog_max']:08X}",
            clusters=r["clusters"],
            non_primary_fns=r["non_primary_fns"],
            in_file_oob=r["in_file_oob"],
            coff_wave_oob=r["coff_wave_oob"],
            icf_or_comdat_displaced=r["icf_or_comdat_displaced"],
            src_oob=r["src_oob"],
            has_hdrstop=r["has_hdrstop"],
            leading_comdats=r["leading_comdats"],
            leading_bytes=r["leading_bytes"],
            tu_kind=r["tu_kind"],
            reasons=r["reasons"],
        )

    misplaced_objs = [r for r in obj_records if r["our_rank"] != r["gog_rank"]]
    misplaced_real_objs = [
        r for r in misplaced_objs if not r["body_icf_or_comdat_displaced"]
    ]
    icf_displaced_objs = [
        r for r in misplaced_objs if r["body_icf_or_comdat_displaced"]
    ]
    top_misplaced_by_rank = [
        _fmt_obj(r)
        for r in sorted(
            misplaced_real_objs,
            key=lambda r: (-r["abs_rank_diff"], -r["linked_fns"], r["gog_primary"]),
        )[:top_n]
    ]
    top_icf_displaced_by_rank = [
        _fmt_obj(r)
        for r in sorted(
            icf_displaced_objs,
            key=lambda r: (-r["abs_rank_diff"], -r["linked_fns"], r["gog_primary"]),
        )[:top_n]
    ]
    top_misplaced_by_impact = [
        _fmt_obj(r)
        for r in sorted(
            obj_records,
            key=lambda r: (
                -(r["non_primary_fns"] + r["in_file_oob"]),
                -r["abs_rank_diff"],
                -r["leading_bytes"],
                r["gog_primary"],
            ),
        )[:top_n]
    ]
    hdrstop_missing_objs = [
        r for r in obj_records if r["has_hdrstop"] is False and r["leading_bytes"] > 0
    ]
    top_missing_hdrstop = [
        _fmt_obj(r)
        for r in sorted(
            hdrstop_missing_objs, key=lambda r: (-r["leading_bytes"], -r["leading_comdats"])
        )[:top_n]
    ]

    # Top 30 No-/ORDER shift-step jumps on the monotonic LIS backbone (combined main .text)
    bb_indices = lis_indices([o for _a, o in combined_main])
    backbone = [combined_main[i] for i in bb_indices]
    # Also build quick index of main .text symbols for identifying intervening .objs
    main_text_vas = [va for va, _n, g, _o in text_syms if g == ".text"]
    main_text_objs = [obj for _va, _n, g, obj in text_syms if g == ".text"]

    shift_jumps = []
    for (fa, fo), (ga, go) in zip(backbone, backbone[1:], strict=False):
        prev_shift = fo - fa
        cur_shift = go - ga
        delta = cur_shift - prev_shift
        if delta == 0:
            continue
        # Intervening .objs in our .map between fo and go
        lo_i = bisect.bisect_right(main_text_vas, fo)
        hi_i = bisect.bisect_left(main_text_vas, go)
        inter_objs = collections.Counter(main_text_objs[lo_i:hi_i])
        top_inter = [f"{k}({v})" for k, v in inter_objs.most_common(4)]
        # Count GOG functions in (fa, ga)
        g_lo = bisect.bisect_right(ex["fns"], fa)
        g_hi = bisect.bisect_left(ex["fns"], ga)
        gog_between = g_hi - g_lo
        gog_between_buckets = collections.Counter(
            ex["bucket"].get(x, "unknown") for x in ex["fns"][g_lo:g_hi]
        )
        prev_own = owner_of.get(fa, va_to_obj.get(fo, "?"))
        cur_own = owner_of.get(ga, va_to_obj.get(go, "?"))
        prev_rec = rec_by_src.get(prev_own)
        cur_rec = rec_by_src.get(cur_own)
        inter_recs = [
            r
            for k, _v in inter_objs.most_common(4)
            for r in rec_by_objbase.get(k.lower(), ())
        ]
        # Classify primary shift-step cause
        top_bkt = gog_between_buckets.most_common(1)[0][0] if gog_between_buckets else ""
        if (
            (prev_rec and prev_rec["tu_kind"] == "centralized_template")
            or (cur_rec and cur_rec["tu_kind"] == "centralized_template")
            or any(r["tu_kind"] == "centralized_template" for r in inter_recs)
        ):
            cause = "centralized_template_file"
        elif (
            prev_own.startswith("lib:")
            or cur_own.startswith("lib:")
            or any(":" in k for k, _ in inter_objs.most_common(3))
            or top_bkt.startswith("ThirdParty:")
        ):
            cause = "library_boundary_or_thirdparty"
        elif (
            (prev_rec and prev_rec["tu_kind"] == "merged_multi_tu")
            or (cur_rec and cur_rec["tu_kind"] == "merged_multi_tu")
            or any(r["tu_kind"] == "merged_multi_tu" for r in inter_recs)
        ):
            cause = "merged_multi_tu_obj"
        elif (
            (cur_rec and cur_rec["leading_bytes"] > 0 and cur_rec["has_hdrstop"] is False)
            or (prev_rec and prev_rec["leading_bytes"] > 0 and prev_rec["has_hdrstop"] is False)
        ):
            cause = "missing_hdrstop_leading_comdats"
        elif prev_own == cur_own and cur_rec and (cur_rec["coff_wave_oob"] > 0 or cur_rec["src_oob"] > 0):
            cause = "internal_order_or_vc8_wave"
        elif any(r["abs_rank_diff"] > 0 for r in inter_recs):
            cause = "misplaced_intervening_obj"
        elif cur_rec and cur_rec["leading_bytes"] > 0:
            cause = "leading_comdats"
        else:
            cause = "comdat_or_size_delta"

        shift_jumps.append(
            dict(
                prev_gog="0x%08X" % fa,
                cur_gog="0x%08X" % ga,
                prev_our="0x%08X" % fo,
                cur_our="0x%08X" % go,
                prev_shift=prev_shift,
                cur_shift=cur_shift,
                delta=delta,
                abs_delta=abs(delta),
                prev_owner=prev_own,
                cur_owner=cur_own,
                region=region_name_for(ga),
                cause=cause,
                gog_fns_between=gog_between,
                gog_top_buckets=dict(gog_between_buckets.most_common(3)),
                our_intervening_objs=top_inter,
                same_owner=(prev_own == cur_own),
            )
        )

    top_jumps_by_abs = sorted(shift_jumps, key=lambda j: (-j["abs_delta"], j["cur_gog"]))[
        :top_n
    ]
    top_jumps_by_va = sorted(top_jumps_by_abs, key=lambda j: int(j["cur_gog"], 16))
    first_jumps_by_va = [
        j for j in sorted(shift_jumps, key=lambda j: int(j["cur_gog"], 16)) if j["abs_delta"] >= 16
    ][:top_n]

    # Summary stats of root causes across all plain .objs
    cause_summary = dict(
        total_plain_objs=len(obj_records),
        misplaced_rank_objs=len(misplaced_objs),
        misplaced_real_rank_objs=len(misplaced_real_objs),
        icf_or_comdat_displaced_body_objs=len(icf_displaced_objs),
        stray_annotation_objs=sum(1 for r in obj_records if r["is_stray"]),
        multi_tu_span_objs=sum(1 for r in obj_records if r["is_multi_tu"]),
        multi_tu_non_primary_fns=sum(r["non_primary_fns"] for r in obj_records),
        in_file_oob_fns=sum(r["in_file_oob"] for r in obj_records),
        coff_wave_oob_fns=sum(r["coff_wave_oob"] for r in obj_records),
        icf_or_comdat_displaced_fns=sum(r["icf_or_comdat_displaced"] for r in obj_records),
        src_order_oob_fns=sum(r["src_oob"] for r in obj_records),
        missing_hdrstop_objs=sum(1 for r in obj_records if r["has_hdrstop"] is False),
        missing_hdrstop_with_leading_comdats=len(hdrstop_missing_objs),
        missing_hdrstop_leading_comdats_total=sum(
            r["leading_comdats"] for r in hdrstop_missing_objs
        ),
        missing_hdrstop_leading_bytes_total=sum(
            r["leading_bytes"] for r in hdrstop_missing_objs
        ),
        total_leading_comdats=sum(r["leading_comdats"] for r in obj_records),
        total_leading_bytes=sum(r["leading_bytes"] for r in obj_records),
    )

    return dict(
        strategy=strategy,
        map=str(map_path),
        global_annotated=global_ann,
        global_main_annotated=global_main_ann,
        global_lib_comdats=global_lib,
        global_combined_main=global_combined_main,
        exact_prefix_end="0x%08X" % prev_ok if prev_ok else None,
        exact_prefix=exact_prefix_info,
        first_divergence=first_div_info,
        tu_classification=tu_classification,
        regions=region_rows,
        what_if_unlock=dict(
            annotated_exact_now=global_ann["exact"],
            annotated_in_runs_ge16=global_ann["in_runs_ge16"],
            annotated_in_runs_ge4=global_ann["in_runs_ge4"],
            annotated_sum_region_modal=sum(r["modal_shift_unlock"] for r in region_rows),
            combined_exact_now=global_combined_main["exact"],
            combined_in_runs_ge16=global_combined_main["in_runs_ge16"],
            combined_in_runs_ge4=global_combined_main["in_runs_ge4"],
            combined_sum_region_modal=sum(
                r["combined_modal_shift_unlock"] for r in region_rows[:8]
            ),
            top_25_lockstep_runs=top_global_runs,
        ),
        cause_summary=cause_summary,
        top_misplaced_by_rank=top_misplaced_by_rank,
        top_icf_displaced_by_rank=top_icf_displaced_by_rank,
        top_misplaced_by_impact=top_misplaced_by_impact,
        top_missing_hdrstop=top_missing_hdrstop,
        shift_jumps_total=len(shift_jumps),
        top_shift_jumps_by_abs=top_jumps_by_abs,
        top_shift_jumps_by_va=top_jumps_by_va,
        first_shift_jumps_by_va=first_jumps_by_va,
        # every plain object's in-file order counts (tools/emit_order.py picks its units from these)
        per_object=[
            dict(
                src=r["src"],
                linked_fns=r["linked_fns"],
                in_file_oob=r["in_file_oob"],
                coff_wave_oob=r["coff_wave_oob"],
                src_oob=r["src_oob"],
                is_centralized_template=r["is_centralized_template"],
                is_multi_tu=r["is_multi_tu"],
                is_stray=r["is_stray"],
                tu_kind=r["tu_kind"],
            )
            for r in sorted(obj_records, key=lambda r: r["src"])
        ],
    )


# ---------------------------------------------------------------------------- console formatting
def print_report(results, primary_strat, top_n):
    print("\n" + "=" * 110)
    print("STAGE 2 NO-/ORDER ADDRESS PARITY AUDIT — STRATEGY COMPARISON (ZERO /ORDER)")
    print("=" * 110)
    hdr = (
        f"{'Strategy':<21} {'LinkS':>6} {'ExeAcc':>7} {'NZAcc':>7} {'Pgs':>4} {'TxtDelta':>8} | "
        f"{'AnnLink':>7} {'Exact':>6} {'InOrder':>8} "
        f"{'Runs':>5} {'Runs>=16':>8} | {'CombEx':>6} {'Comb>=16':>8} | {'PrefAnn':>7} {'PrefAll':>7} {'PrefBytes':>9}"
    )
    print(hdr)
    print("-" * len(hdr))
    for s, res in results.items():
        ga = res["global_annotated"]
        gc = res["global_combined_main"]
        ep = res["exact_prefix"]
        acc = res.get("exe_accuracy") or {}
        tot_pct = acc.get("TOTAL", {}).get("pct")
        nz_pct = acc.get("TOTAL", {}).get("non_zero_pct")
        pgs = acc.get("TOTAL", {}).get("pages")
        txt_delta = acc.get(".text", {}).get("delta")
        acc_s = f"{tot_pct:6.3f}%" if tot_pct is not None else "   -   "
        nz_s = f"{nz_pct:6.3f}%" if nz_pct is not None else "   -   "
        pg_s = f"{pgs:4d}" if pgs is not None else "  - "
        td_s = f"{txt_delta:+7d}B" if txt_delta is not None else "    -   "
        mark = "*" if s == primary_strat else " "
        print(
            f"{mark}{s:<20} {res['link_seconds']:>5.1f}s {acc_s:>7} {nz_s:>7} {pg_s:>4} {td_s:>8} | "
            f"{ga['linked']:>7d} {ga['exact']:>6d} {ga['in_order']:>8d} "
            f"{ga['runs']:>5d} {ga['in_runs_ge16']:>8d} | "
            f"{gc['exact']:>6d} {gc['in_runs_ge16']:>8d} | "
            f"{ep['annotated_count']:>7d} {ep['all_fns_count']:>7d} {ep['bytes']:>8d}B"
        )

    rep = results[primary_strat]
    ep = rep["exact_prefix"]
    fd = rep["first_divergence"]
    print(
        f"\nPrimary strategy [{primary_strat}] exact-VA prefix from 0x00401000: "
        f"all_fns={ep['all_fns_count']} (through {ep['all_fns_end'] or '-'}, {ep['bytes']} B, "
        f"first_div={ep['first_all_divergence'] or '-'}) | "
        f"annotated={ep['annotated_count']} (through {ep['annotated_end'] or '-'}, "
        f"total_exact={ep['exact_total']}, accidental={ep['exact_accidental']}, "
        f"combined_exact={ep['combined_exact_total']})"
    )
    if fd:
        print(
            f"First annotated divergence: "
            f"{fd['gog_va']} -> {fd['our_va']} (shift {fd['shift']:+d}B) "
            f"in {fd['file']} ({fd['name'][:60]})"
        )

    tc = rep["tu_classification"]
    tcc = tc["counts"]
    tcf = tc["linked_main_fns"]
    print(
        f"\nTU classification ({tc['total_compiled_tus']} compiled plain TUs, "
        f"source={tc.get('source', 'stage1')}, tu_map={'yes' if tc['tu_map_available'] else 'no'}):\n"
        f"  clean_1to1={tcc['clean_1to1']} ({tcf['clean_1to1']} fns; "
        f"in_order={tcc['clean_1to1_in_order']}, hdrstop={tcc['clean_1to1_with_hdrstop']}), "
        f"split_fragment={tcc['split_fragment']} ({tcf['split_fragment']} fns), "
        f"stray_contaminated={tcc['stray_contaminated']} ({tcf['stray_contaminated']} fns),\n"
        f"  merged_multi_tu={tcc['merged_multi_tu']} ({tcf['merged_multi_tu']} fns), "
        f"centralized_template={tcc['centralized_template']} ({tcf['centralized_template']} fns), "
        f"unresolved={tcc.get('unresolved', 0)}, non_main_text_only={tcc['non_main_text_only']}"
    )

    print("\n" + "=" * 110)
    print(f"REGIONAL BREAKDOWN & WHAT-IF EXACT-VA UNLOCK ({primary_strat}, NO /ORDER)")
    print("=" * 110)
    rhdr = (
        f"{'Region':<42} {'GOG':>5} {'Ann':>5} {'Ex':>4} {'InOrd':>5} {'Runs':>4} "
        f"{'R>=16':>5} {'Lib':>4} {'CR>=16':>6} {'ModUnl':>6} {'NetShift':>10}"
    )
    print(rhdr)
    print("-" * len(rhdr))
    for r in rep["regions"]:
        ns = f"{r['net_shift_delta']:+d}B" if r["net_shift_delta"] is not None else "-"
        print(
            f"{r['name'][:42]:<42} {r['gog_total_fns']:>5d} {r['linked']:>5d} "
            f"{r['exact']:>4d} {r['in_order']:>5d} {r['runs']:>4d} "
            f"{r['in_runs_ge16']:>5d} {r['lib_linked']:>4d} {r['combined_in_runs_ge16']:>6d} "
            f"{r['combined_modal_shift_unlock']:>6d} {ns:>10}"
        )

    wi = rep["what_if_unlock"]
    cs = rep["cause_summary"]
    print(
        f"\nWhat-if lockstep unlock ({primary_strat}): "
        f"Annotated exact={wi['annotated_exact_now']}, runs>=16={wi['annotated_in_runs_ge16']}, "
        f"runs>=4={wi['annotated_in_runs_ge4']}, sum(region modal)={wi['annotated_sum_region_modal']} | "
        f"Combined(+lib) exact={wi['combined_exact_now']}, runs>=16={wi['combined_in_runs_ge16']}, "
        f"runs>=4={wi['combined_in_runs_ge4']}, sum(region modal)={wi['combined_sum_region_modal']}"
    )
    print(
        f"Root-cause totals ({cs['total_plain_objs']} plain objs): "
        f"misplaced_rank={cs['misplaced_rank_objs']} "
        f"(real={cs.get('misplaced_real_rank_objs', cs['misplaced_rank_objs'])}, "
        f"icf/comdat_body={cs.get('icf_or_comdat_displaced_body_objs', 0)}), "
        f"stray={cs['stray_annotation_objs']}, "
        f"multi_tu={cs['multi_tu_span_objs']} ({cs['multi_tu_non_primary_fns']} non-primary fns), "
        f"in_file_oob={cs['in_file_oob_fns']} [vc8_wave={cs['coff_wave_oob_fns']}, "
        f"icf/comdat={cs['icf_or_comdat_displaced_fns']}, src_oob={cs['src_order_oob_fns']}], "
        f"missing_hdrstop={cs['missing_hdrstop_objs']} "
        f"({cs['missing_hdrstop_with_leading_comdats']} emit {cs['missing_hdrstop_leading_comdats_total']} "
        f"leading COMDATs = {cs['missing_hdrstop_leading_bytes_total']:,} B)"
    )

    print("\n" + "=" * 110)
    print(f"TOP {top_n} REAL MISPLACED .OBJ FILES BY RANK DISPLACEMENT ({primary_strat}, EXCLUDING ICF/COMDAT-ONLY BODIES)")
    print("=" * 110)
    for i, m in enumerate(rep["top_misplaced_by_rank"], 1):
        print(
            f"{i:2d}. {m['src']:<46} rank {m['gog_rank']:4d}->{m['our_rank']:4d} ({m['rank_diff']:+5d}) "
            f"fns={m['linked_fns']:3d} cl={m['clusters']} | {', '.join(m['reasons'])}"
        )

    print("\n" + "=" * 110)
    print(f"TOP {top_n} MULTI-TU / OUT-OF-ORDER IMPACT .OBJ FILES ({primary_strat})")
    print("=" * 110)
    for i, m in enumerate(rep["top_misplaced_by_impact"], 1):
        print(
            f"{i:2d}. {m['src']:<46} nonPrim={m['non_primary_fns']:3d} oob={m['in_file_oob']:3d} "
            f"fns={m['linked_fns']:3d} cl={m['clusters']} lead={m['leading_comdats']:2d}({m['leading_bytes']:5d}B) | "
            f"{', '.join(m['reasons'])}"
        )

    print("\n" + "=" * 110)
    print(f"TOP {top_n} NO-/ORDER SHIFT-STEP JUMPS BY |DELTA| ({primary_strat})")
    print("=" * 110)
    for i, j in enumerate(rep["top_shift_jumps_by_abs"], 1):
        print(
            f"{i:2d}. {j['prev_gog']}->{j['cur_gog']} delta={j['delta']:+9d}B "
            f"({j['prev_shift']:+9d}->{j['cur_shift']:+9d}) [{j['cause']}] | "
            f"{j['prev_owner']} -> {j['cur_owner']} | inter={','.join(j['our_intervening_objs'][:2])}"
        )

    print("\n" + "=" * 110)
    print(f"SAME TOP {top_n} SHIFT-STEP JUMPS SORTED BY GOG VA ({primary_strat})")
    print("=" * 110)
    for i, j in enumerate(rep["top_shift_jumps_by_va"], 1):
        print(
            f"{i:2d}. {j['prev_gog']}->{j['cur_gog']} delta={j['delta']:+9d}B "
            f"({j['prev_shift']:+9d}->{j['cur_shift']:+9d}) | [{j['region'][:24]}] "
            f"{j['prev_owner']} -> {j['cur_owner']}"
        )


def main():
    ap = argparse.ArgumentParser(
        description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter
    )
    ap.add_argument(
        "--objs",
        type=Path,
        default=L.ROOT / "build" / "link" / "plain" / "objs",
        help="directory of precompiled plain .obj files (read-only)",
    )
    ap.add_argument(
        "--libobjs",
        type=Path,
        default=None,
        help="directory of pre-extracted library member .obj files with placement.json (read-only)",
    )
    ap.add_argument(
        "--manifest",
        type=Path,
        default=None,
        help="path to plain manifest.json (default: auto-detected next to --objs)",
    )
    ap.add_argument(
        "--tu-map",
        type=Path,
        default=None,
        help="path to tu_map.py build/tu/map.json (default: auto-detected)",
    )
    ap.add_argument(
        "--tu-classifier", choices=("evidence", "stage1"), default="evidence",
        help="classify files from the GOG image and object records (default) or use the legacy TU map heuristic",
    )
    ap.add_argument(
        "--out",
        type=Path,
        default=DEFAULT_OUT,
        help="output directory for temporary links and JSON report (default: build/no-order-audit)",
    )
    ap.add_argument(
        "--strategies",
        default=",".join(DEFAULT_STRATEGIES),
        help="comma-separated .obj link-order strategies to compare",
    )
    ap.add_argument(
        "--primary",
        default=None,
        help="strategy for detailed console tables (default: best exact/in_order)",
    )
    ap.add_argument(
        "--no-members",
        action="store_true",
        help="do not interleave pre-extracted library member .objs",
    )
    ap.add_argument(
        "--no-data-order",
        action="store_true",
        help="disable .rdata/.data timeline placement for data-only plain objs and lib members",
    )
    ap.add_argument(
        "--no-import-order",
        action="store_true",
        help="disable GOG import-library stage placement (dump all import .libs at tail)",
    )
    ap.add_argument(
        "--no-include",
        action="store_true",
        help="omit all /INCLUDE:<sym> flags (now the default clean zero-/INCLUDE mode)",
    )
    ap.add_argument(
        "--include-all",
        action="store_true",
        help="debugging mode: pass /INCLUDE:<sym> for every annotated function (~24,700 roots)",
    )
    ap.add_argument(
        "--include-roots",
        action="store_true",
        help="debugging mode: pass /INCLUDE:<sym> only for dev/link-include-roots.tsv",
    )
    ap.add_argument(
        "--include-list",
        type=Path,
        default=None,
        help="debugging mode: pass /INCLUDE:<sym> for symbols in this TSV/text file",
    )
    ap.add_argument(
        "--legacy-flags",
        action="store_true",
        help="keep legacy /DEF, /ENTRY, /NODEFAULTLIB, and /INCLUDE:__load_config_used flags",
    )
    ap.add_argument(
        "--pdb95",
        action="store_true",
        help="pad PDB path to GOG's 95-char length so CodeView record size matches",
    )
    ap.add_argument(
        "--no-debug",
        action="store_true",
        help="omit /DEBUG (faster, but VC8 over-folds ~500 functions vs GOG's /DEBUG link)",
    )
    ap.add_argument(
        "--jobs",
        type=int,
        default=12,
        help="parallel workers for COFF symbol scan",
    )
    ap.add_argument(
        "--top",
        type=int,
        default=30,
        help="number of top misplaced .objs and shift-step jumps to report",
    )
    args = ap.parse_args()

    strategies = [s.strip() for s in args.strategies.split(",") if s.strip()]
    for s in strategies:
        if s not in ALL_STRATEGIES:
            raise SystemExit(
                f"no_order_audit: unknown strategy '{s}' (choices: {', '.join(ALL_STRATEGIES)})"
            )

    t_start = time.time()
    out_dir = args.out.resolve()
    out_dir.mkdir(parents=True, exist_ok=True)

    if PL.PSDK.is_dir() and PL.PSDK not in L.PRIORITY_LIB_DIRS:
        L.PRIORITY_LIB_DIRS.append(PL.PSDK)

    objs_dir, libobjs_dir, manifest_path, tu_map_path, src_roots = detect_paths(
        args.objs, args.libobjs, args.manifest, args.tu_map
    )
    tu_map_index, tu_engine_count = load_tu_map_index(tu_map_path)
    print(
        f"[no-order-audit] objs={objs_dir}\n"
        f"                 manifest={manifest_path}\n"
        f"                 libobjs={libobjs_dir or '(extracting to out_dir)'}\n"
        f"                 tu_map={tu_map_path or '(none)'} ({tu_engine_count} engine TUs)\n"
        f"                 out={out_dir}",
        flush=True,
    )

    plain_objs = sorted(objs_dir.rglob("*.obj"))
    if not plain_objs:
        raise SystemExit(f"no_order_audit: no .obj files found under {objs_dir}")
    obj_by_src = {
        o.relative_to(objs_dir).with_suffix("").as_posix(): o for o in plain_objs
    }

    plain = json.loads(manifest_path.read_text(encoding="utf-8"))
    srcs = sorted(s for s, r in plain.items() if r.get("ok") and s in obj_by_src)
    src_set = set(srcs)
    extra_objs = [o for s, o in sorted(obj_by_src.items()) if s not in src_set]
    # The project PCH objects (tools/pch_build.py) hold what the /Yu units no longer emit themselves; pure_link
    # links them too (pure_link.collect_pch_objects), else their COMDATs stay unresolved.
    import pch_build  # noqa: E402

    pch_objects = pch_build.collect_pch_objects(
        manifest_path.parent / "pch_manifest.json", root=L.ROOT, require_exists=True
    )
    extra_objs += pch_objects
    funcs =[f for f in M.annotated_functions(plain) if f[0] in src_set]
    evidence_scores = None
    if args.tu_classifier == "evidence":
        import tu_evidence

        evidence_scores, anchors = tu_evidence.evaluate(
            {s: plain[s] for s in srcs}, {s: obj_by_src[s] for s in srcs}, pch_objects=pch_objects
        )
        tu_evidence.write(out_dir / "tu-evidence.tsv", evidence_scores, anchors)
        del anchors
    del plain

    ex = layout.exe_text()
    facts = PL.exe_facts()
    tp_dir = L.third_party_dir()
    tp_libs = [tp_dir / name for name in L.THIRD_PARTY_LIBS]
    libs = PL.collect_libraries(tp_libs)

    if args.no_members:
        lib_rows = []
        our_strong, our_any = set(), set()
        with ProcessPoolExecutor(args.jobs) as pool:
            for st, pa in pool.map(layout.coff_ext_defs, plain_objs, chunksize=32):
                our_strong |= st
                our_any |= pa
        our_all = our_strong | our_any
    else:
        lib_rows, our_all = load_lib_members(
            ex, libobjs_dir, tp_libs, out_dir, plain_objs, args.jobs
        )

    include_syms = []
    include_mode = "none"
    if not args.no_include:
        if args.include_all:
            include_mode = "all"
            ann_syms = {
                sym
                for _src, addr, sym, _r in funcs
                if sym
                and addr < ex["text_x"]
                and sym in our_all
                and len(sym) <= layout.ORDER_NAME_MAX
            }
            include_syms = sorted(ann_syms)
        elif args.include_list is not None or args.include_roots:
            root_path = args.include_list or PL.INCLUDE_ROOTS
            include_mode = str(root_path)
            roots = PL.read_include_list(root_path)
            ann_syms = {
                sym
                for _src, addr, sym, _r in funcs
                if sym
                and addr < ex["text_x"]
                and sym in our_all
                and len(sym) <= layout.ORDER_NAME_MAX
                and sym in roots
            }
            include_syms = sorted(ann_syms)

    print(
        f"[no-order-audit] {len(srcs)} plain objs (+{len(extra_objs)} extra), "
        f"{len(lib_rows)} lib members, {len(funcs)} annotated funcs, "
        f"{len(include_syms)} /INCLUDE roots (mode={include_mode}), "
        f"legacy_flags={args.legacy_flags}, {len(libs)} libs",
        flush=True,
    )

    use_import_order = not args.no_import_order
    data_ctx = (
        None
        if args.no_data_order
        else build_data_placement_context(
            plain_objs,
            lib_rows,
            tp_libs,
            out_dir,
            args.jobs,
            use_members=not args.no_members,
            use_import_order=use_import_order,
        )
    )

    hdrstop_cache = {}
    results = {}
    for strat in strategies:
        order_tokens, ordered_paths, strat_keys = build_object_order(
            strat, srcs, funcs, ex, lib_rows, obj_by_src, extra_objs, data_ctx=data_ctx
        )
        strat_dir = out_dir / strat
        link_inputs = ordered_paths
        link_libs = libs
        if strat == "static_libs":
            print(f"[no-order-audit] packing subsystem .libs for '{strat}'...", flush=True)
            link_inputs = pack_static_libs(
                strat_dir, order_tokens, strat_keys, lib_rows, obj_by_src, extra_objs
            )
        elif strat in ("real_libs", "simplified_5libs"):
            print(f"[no-order-audit] packing VC8 static .libs for '{strat}'...", flush=True)
            link_inputs, link_libs = build_real_libs_link_inputs(
                strat,
                strat_dir,
                order_tokens,
                strat_keys,
                obj_by_src,
                extra_objs,
                tp_libs,
                libs,
                ex,
                args.jobs,
            )
        elif use_import_order:
            link_inputs, link_libs = build_staged_import_link_inputs(
                out_dir,
                order_tokens,
                ordered_paths,
                extra_objs,
                libs,
                strat_keys,
                lib_rows,
                ex,
                data_ctx,
                args.jobs,
            )
        print(f"[no-order-audit] linking strategy '{strat}' (NO /ORDER)...", flush=True)
        exe_path, map_path, dt = run_no_order_link(
            strat_dir,
            link_inputs,
            link_libs,
            facts,
            include_syms,
            use_debug=not args.no_debug,
            legacy_flags=args.legacy_flags,
            pdb95=args.pdb95,
        )
        (strat_dir / "link-order.txt").write_text(
            "\n".join(order_tokens) + "\n", encoding="utf-8"
        )
        rep = analyze_map(
            strat,
            map_path,
            funcs,
            ex,
            lib_rows,
            order_tokens,
            src_roots,
            hdrstop_cache,
            srcs,
            tu_map_index,
            top_n=args.top,
            evidence_scores=evidence_scores,
        )
        rep["link_seconds"] = round(dt, 2)
        acc = exe_accuracy.compare(exe_path)
        rep["exe_accuracy"] = {
            k: dict(
                identical=v["identical"],
                gog=v["gog"],
                pct=round(v["pct"], 4),
                non_zero=v["non_zero"],
                non_zero_gog=v["non_zero_gog"],
                non_zero_pct=round(v["non_zero_pct"], 4),
                pages=v["pages"],
                total_pages=v["total_pages"],
                **({"delta": v["delta"], "va_same": v["va_same"]} if "delta" in v else {}),
            )
            for k, v in acc.items()
        }
        (strat_dir / "report.json").write_text(
            json.dumps(rep, indent=1), encoding="utf-8"
        )
        results[strat] = rep
        ga = rep["global_annotated"]
        gc = rep["global_combined_main"]
        tot_acc = rep["exe_accuracy"]["TOTAL"]
        txt_acc = rep["exe_accuracy"][".text"]
        print(
            f"  -> {strat}: {dt:.1f}s | exe_acc={tot_acc['pct']:.3f}% ({tot_acc['identical']:,}B, "
            f"nz={tot_acc['non_zero_pct']:.3f}%/{tot_acc['non_zero']:,}B, pages={tot_acc['pages']}, "
            f".text {txt_acc['delta']:+d}B) | ann exact={ga['exact']}/{ga['linked']}, "
            f"in_order={ga['in_order']}, runs={ga['runs']}, runs>=16={ga['in_runs_ge16']} | "
            f"comb runs>=16={gc['in_runs_ge16']}",
            flush=True,
        )

    if args.primary:
        if args.primary not in results:
            raise SystemExit(
                f"no_order_audit: --primary '{args.primary}' not in strategies {strategies}"
            )
        primary_strat = args.primary
    else:
        primary_strat = max(
            strategies,
            key=lambda s: (
                results[s]["global_annotated"]["exact"],
                results[s]["global_annotated"]["in_order"],
                results[s]["global_annotated"]["in_runs_ge16"],
            ),
        )

    summary = dict(
        objs_dir=str(objs_dir),
        libobjs_dir=str(libobjs_dir) if libobjs_dir else None,
        manifest=str(manifest_path),
        use_members=not args.no_members,
        use_import_order=use_import_order,
        use_include=bool(include_syms),
        include_mode=include_mode,
        legacy_flags=args.legacy_flags,
        use_debug=not args.no_debug,
        primary_strategy=primary_strat,
        elapsed_seconds=round(time.time() - t_start, 2),
        strategy_comparison={
            s: dict(
                link_seconds=r["link_seconds"],
                exe_accuracy=r.get("exe_accuracy"),
                annotated=r["global_annotated"],
                main_annotated=r["global_main_annotated"],
                lib_comdats=r["global_lib_comdats"],
                combined_main=r["global_combined_main"],
                exact_prefix_end=r["exact_prefix_end"],
                exact_prefix=r["exact_prefix"],
                first_divergence=r["first_divergence"],
                cause_summary=r["cause_summary"],
            )
            for s, r in results.items()
        },
        tu_classification=results[primary_strat]["tu_classification"],
        primary_report=results[primary_strat],
    )
    summary_path = out_dir / "summary.json"
    summary_path.write_text(json.dumps(summary, indent=1), encoding="utf-8")

    print_report(results, primary_strat, args.top)
    print(
        f"\n[no-order-audit] DONE in {time.time() - t_start:.1f}s -> {summary_path}",
        flush=True,
    )


if __name__ == "__main__":
    os.chdir(L.ROOT)
    main()
