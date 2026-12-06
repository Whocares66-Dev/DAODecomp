"""Pure link: builds build/pure-exe/DAOrigins.exe directly from unmodified plain compiler
objects (build/link/plain/objs/) using real VC8 link.exe — no /FORCE, no /ALTERNATENAME,
no COFF rewriting, no gap/exefill objects, and no ABI-mismatched ezlcd static library.

Objects are ordered by each translation unit's lowest annotated exe address (matching the
original exe's object order so cross-TU .CRT$XCU static initializers run in exe order).
Libraries are linked in the exe's import-descriptor order (linklib.final_library_order).
Post-link writes the Windows resources (tools/rsrc_extract.py) and sets
ProcessAffinityMask = 3 in the load configuration, then audits the resulting PE image.

usage: python tools/link/pure_link.py [--out DIR] [--no-post] [--stage DIR]
"""

import argparse
import collections
import os
import re
import shutil
import struct
import subprocess
import sys
import time
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import linklib as L  # noqa: E402
import pch_build  # noqa: E402

OUT = L.ROOT / "build" / "pure-exe"
# Minimal /INCLUDE root list for opt-in --include-roots (annotated functions nothing of ours references yet)
INCLUDE_ROOTS = L.ROOT / "dev" / "link-include-roots.tsv"
OBJS_DIR = L.ROOT / "build" / "link" / "plain" / "objs"
PSDK = Path(os.environ.get("DAO_PSDK_LIB", "C:/toolchains/psdk-2003sp1/Lib"))
AFFINITY_MASK = 3
FUNC_RX = re.compile(r"^[ \t]*//[ \t]*FUNCTION:[ \t]*0x([0-9A-Fa-f]+)\b", re.M)


def exe_facts():
    """The exe's own PE header values the link flags mirror (subsystem, stack, heap, export name)."""
    import pefile

    pe = pefile.PE(str(L.daodb.EXE), fast_load=True)
    try:
        pe.parse_data_directories(
            directories=[pefile.DIRECTORY_ENTRY["IMAGE_DIRECTORY_ENTRY_EXPORT"]]
        )
        o = pe.OPTIONAL_HEADER
        exp = getattr(pe, "DIRECTORY_ENTRY_EXPORT", None)
        export_name = (
            pe.get_string_at_rva(exp.struct.Name).decode("ascii") if exp else None
        )
        return dict(
            subsystem={2: "WINDOWS", 3: "CONSOLE"}[o.Subsystem],
            subsystem_version="%d.%02d"
            % (o.MajorSubsystemVersion, o.MinorSubsystemVersion),
            stack=(o.SizeOfStackReserve, o.SizeOfStackCommit),
            heap=(o.SizeOfHeapReserve, o.SizeOfHeapCommit),
            export_name=export_name,
        )
    finally:
        pe.close()


def resource_file():
    """build/rsrc/DAOrigins.res (rc.exe + the icon resources, tools/rsrc_extract.py), built on first use."""
    import rsrc_extract as R

    if not (R.OUT / "DAOrigins.res").exists():
        R.extract()
        R.build()
    return R.OUT / "DAOrigins.res"


def post_link(image, resources=True, affinity=True):
    """Embed Windows resources via UpdateResource, then set ProcessAffinityMask in load config."""
    import pefile
    import rsrc_extract as R

    if resources:
        resource_file()
        R.write_resources(image)
    if not affinity:
        return dict(resources="UpdateResource from %s" % (R.OUT / "DAOrigins.res"))
    pe = pefile.PE(str(image), fast_load=True)
    try:
        pe.parse_data_directories(
            directories=[pefile.DIRECTORY_ENTRY["IMAGE_DIRECTORY_ENTRY_LOAD_CONFIG"]]
        )
        lc = pe.DIRECTORY_ENTRY_LOAD_CONFIG.struct
        off = lc.get_field_absolute_offset("ProcessAffinityMask")
    finally:
        pe.close()
    data = bytearray(Path(image).read_bytes())
    struct.pack_into("<I", data, off, AFFINITY_MASK)
    Path(image).write_bytes(bytes(data))
    return dict(
        resources="UpdateResource from %s" % (R.OUT / "DAOrigins.res"),
        process_affinity_mask=AFFINITY_MASK,
    )


def missing_annotated(map_path, cover, annotated_by_sym, out):
    """Annotated main-.text addresses none of whose names is in the linked map; written to out (TSV)."""
    names = set()
    rx = re.compile(r"^[0-9a-f]{4}:[0-9a-f]{8}$")
    for line in Path(map_path).read_text(encoding="latin-1").splitlines():
        p = line.split()
        if len(p) >= 3 and rx.match(p[0]):
            names.add(p[1])
    missing = sorted(a for a, syms in cover.items() if not (syms & names))
    by_addr = collections.defaultdict(list)
    for sym, a in annotated_by_sym.items():
        by_addr[a].append(sym)
    with open(out, "w", encoding="utf-8") as fh:
        fh.write("address\tsymbol\n")
        for a in missing:
            for sym in sorted(by_addr.get(a, ["?"])):
                fh.write("0x%08X\t%s\n" % (a, sym))
    return missing


def read_include_list(path):
    """Symbols of an /INCLUDE root list: a TSV with a 'symbol' column (dev/link-include-roots.tsv) or one per line."""
    lines = [ln for ln in Path(path).read_text(encoding="utf-8").splitlines() if ln.strip()]
    if lines and "\t" in lines[0] and "symbol" in lines[0].split("\t"):
        col = lines[0].split("\t").index("symbol")
        return {ln.split("\t")[col] for ln in lines[1:] if not ln.startswith("#")}
    return {ln.strip() for ln in lines if not ln.startswith("#")}


def _tu_sort_key(obj_path):
    """Order objects by the lowest // FUNCTION: 0xADDR in their source .cpp (exe order),
    so cross-TU .CRT$XCU dynamic initializers match the original exe's link order."""
    rel = obj_path.relative_to(OBJS_DIR)
    src_rel = rel.with_suffix("")  # strip .obj -> *.cpp
    src_path = L.ROOT / src_rel
    lowest = 0xFFFFFFFF
    if src_path.is_file():
        text = src_path.read_bytes().decode("utf-8", "replace")
        for m in FUNC_RX.finditer(text):
            addr = int(m.group(1), 16)
            if addr < lowest:
                lowest = addr
    return (lowest, rel.as_posix().lower())


def collect_objects(sort_by_source=False):
    objs = [
        o
        for o in sorted(OBJS_DIR.rglob("*.obj"))
        if not pch_build.is_pch_obj_rel(o.relative_to(OBJS_DIR).as_posix(), root=L.ROOT)
    ]
    if not objs:
        raise SystemExit(
            f"pure_link: no objects found under {OBJS_DIR} "
            "(run `python tools/link/build_objs.py --set plain --jobs 18` first)"
        )
    if sort_by_source:
        objs.sort(key=_tu_sort_key)
    return objs


def collect_pch_objects():
    """Return active `<Name>PCH.obj` objects built by `tools/pch_build.py` (from `build/link/plain/pch_manifest.json`)."""
    try:
        return pch_build.collect_pch_objects(
            L.LINK / "plain" / "pch_manifest.json", root=L.ROOT, require_exists=True
        )
    except (FileNotFoundError, RuntimeError) as exc:
        raise SystemExit(f"pure_link: {exc}") from exc


def collect_libraries(tp_libs=None):
    if tp_libs is None:
        tp_dir = L.third_party_dir()
        tp_libs = [tp_dir / name for name in L.THIRD_PARTY_LIBS]
    missing = [p for p in tp_libs if not p.is_file()]
    if missing:
        raise SystemExit(f"pure_link: missing third-party libraries: {missing}")
    imp_libs = list(L.import_libs())
    return L.final_library_order(list(tp_libs) + imp_libs, list(L.SYSLIBS))


def audit_image(exe_path, map_path):
    """Verify the pure-linked PE image has zero linker-hack artifacts."""
    import pefile

    pe = pefile.PE(str(exe_path), fast_load=True)
    try:
        pe.parse_data_directories(
            directories=[
                pefile.DIRECTORY_ENTRY["IMAGE_DIRECTORY_ENTRY_IMPORT"],
                pefile.DIRECTORY_ENTRY["IMAGE_DIRECTORY_ENTRY_EXPORT"],
                pefile.DIRECTORY_ENTRY["IMAGE_DIRECTORY_ENTRY_RESOURCE"],
                pefile.DIRECTORY_ENTRY["IMAGE_DIRECTORY_ENTRY_TLS"],
                pefile.DIRECTORY_ENTRY["IMAGE_DIRECTORY_ENTRY_LOAD_CONFIG"],
            ]
        )
        base = pe.OPTIONAL_HEADER.ImageBase
        text_sec = next(
            (s for s in pe.sections if s.Name.rstrip(b"\0") == b".text"), None
        )
        if text_sec is None:
            raise SystemExit("pure_link audit FAIL: missing .text section")
        text_va = base + text_sec.VirtualAddress
        text_bytes = text_sec.get_data()
        call_plus5 = text_bytes.count(b"\xe8\x00\x00\x00\x00")
        has_rsrc = hasattr(pe, "DIRECTORY_ENTRY_RESOURCE")
        has_lc = hasattr(pe, "DIRECTORY_ENTRY_LOAD_CONFIG")
        affinity = (
            pe.DIRECTORY_ENTRY_LOAD_CONFIG.struct.ProcessAffinityMask
            if has_lc
            else None
        )
        n_imports = (
            len(pe.DIRECTORY_ENTRY_IMPORT)
            if hasattr(pe, "DIRECTORY_ENTRY_IMPORT")
            else 0
        )
        n_exports = (
            len(pe.DIRECTORY_ENTRY_EXPORT.symbols)
            if hasattr(pe, "DIRECTORY_ENTRY_EXPORT")
            else 0
        )
        has_tls = hasattr(pe, "DIRECTORY_ENTRY_TLS")
        entry_va = base + pe.OPTIONAL_HEADER.AddressOfEntryPoint
    finally:
        pe.close()

    map_text = map_path.read_text(encoding="utf-8", errors="replace")
    dao_syms = re.findall(r"\b__dao_[0-9A-Fa-f]{8}\b", map_text)
    if dao_syms:
        raise SystemExit(
            f"pure_link audit FAIL: found {len(dao_syms)} __dao_ symbols in map!"
        )
    syms_by_va = {}
    for line in map_text.splitlines():
        m = re.match(
            r"^\s+0001:[0-9a-fA-F]{8}\s+(\S+)\s+([0-9a-fA-F]{8})\s+f\s+", line
        )
        if m:
            syms_by_va.setdefault(int(m.group(2), 16), []).append(m.group(1))
    vas = sorted(syms_by_va)

    cycles = _find_recursion_cycles(text_va, text_bytes, syms_by_va, vas)
    if cycles:
        lines = [
            f"pure_link audit FAIL: {len(cycles)} unconditional recursion cycle(s) in .text:"
        ]
        lines.extend("  " + " -> ".join(cyc) for cyc in cycles[:10])
        raise SystemExit("\n".join(lines))
    bad_dtors = _find_poisoned_dynarray_dtors(text_va, text_bytes, syms_by_va, vas)
    if bad_dtors:
        lines = [
            f"pure_link audit FAIL: {len(bad_dtors)} non-owning ECDynArray destructor(s) call DeleteAll/DestroyAll:"
        ]
        lines.extend("  " + b for b in bad_dtors[:10])
        raise SystemExit("\n".join(lines))
    return dict(
        size=exe_path.stat().st_size,
        entry=f"0x{entry_va:08X}",
        imports=n_imports,
        exports=n_exports,
        has_resources=has_rsrc,
        has_tls=has_tls,
        affinity_mask=affinity,
        dao_syms=len(dao_syms),
        call_plus5_bytes=call_plus5,
        recursion_cycles=len(cycles),
    )


def _find_poisoned_dynarray_dtors(text_va, data, syms_by_va, vas):
    """Fail if any non-owning ECDynArray<T>::~ECDynArray() calls DeleteAll/DestroyAll."""
    import capstone

    # ActivePartyList (0x00770FA0) is the only owning pointer-array specialization
    # intentionally annotated on ECDynArray<ActivePartyMember *>::~ECDynArray.
    allowed = ("ActivePartyMember",)
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    bad = []
    for idx, va in enumerate(vas):
        names = [
            n
            for n in syms_by_va[va]
            if n.startswith("??1?$ECDynArray@") and not any(a in n for a in allowed)
        ]
        if not names:
            continue
        end = vas[idx + 1] if idx + 1 < len(vas) else text_va + len(data)
        size = min(end - va, 160)
        off = va - text_va
        if off < 0 or off + size > len(data):
            continue
        for ins in md.disasm(data[off : off + size], va):
            if ins.mnemonic in ("call", "jmp") and ins.op_str.startswith("0x"):
                tgt = int(ins.op_str, 16)
                t_names = syms_by_va.get(tgt, [])
                if any("DeleteAll" in tn or "DestroyAll" in tn for tn in t_names):
                    bad.append(f"0x{va:08X} {names[0]} -> {t_names[0]}")
                    break
            if ins.mnemonic == "ret":
                break
    return bad


def _find_recursion_cycles(text_va, data, syms_by_va, vas):
    """Detect any unconditional self-recursion or small mutual-recursion cycles in .text
    (e.g. a broken template wrapper calling operator= which calls back into the wrapper)."""
    import capstone

    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    direct_edge = {}
    for idx, va in enumerate(vas):
        end = vas[idx + 1] if idx + 1 < len(vas) else text_va + len(data)
        size = min(end - va, 64)
        off = va - text_va
        if off < 0 or off + size > len(data):
            continue
        for ins in md.disasm(data[off : off + size], va):
            mn = ins.mnemonic
            if (mn.startswith("j") and mn != "jmp") or mn == "ret":
                break
            if mn in ("call", "jmp") and ins.op_str.startswith("0x"):
                direct_edge[va] = int(ins.op_str, 16)
                break

    cycles = []
    visited = set()
    for va in vas:
        if va in visited or va not in direct_edge:
            continue
        path = []
        seen = {}
        cur = va
        while cur in direct_edge and len(path) < 10:
            if cur in seen:
                cyc = path[seen[cur] :]
                if not any(c in visited for c in cyc):
                    visited.update(cyc)
                    cycles.append(
                        [f"0x{c:08X}({syms_by_va.get(c, ['?'])[0]})" for c in cyc]
                    )
                break
            seen[cur] = len(path)
            path.append(cur)
            cur = direct_edge[cur]
    return cycles


def _member_libs(tp_libs):
    """Prebuilt libraries whose members can be placed at their exe positions (first hit in lib_dirs)."""
    out = list(tp_libs)
    for name in ("libcpmt.lib", "libcmt.lib"):
        for d in L.lib_dirs():
            p = d / name
            if p.is_file():
                out.append(p)
                break
    return out


def _plan_pure_layout(
    objs,
    tp_libs,
    out_dir,
    order_mode,
    use_members,
    jobs,
    order_file=True,
    include=True,
    path_order=False,
    include_list=None,
):
    """Order plain objects (and optionally unmodified library members + MSVC /ORDER file)
    using manifest/coverage/data_compare facts, with zero COFF rewriting.
    order_file / include turn the /ORDER file and the /INCLUDE roots off independently."""
    import layout
    import libmembers as LM
    import measure_link as M

    manifest_path = L.LINK / "plain" / "manifest.json"
    if order_mode == "none" or not manifest_path.is_file():
        return objs, [], {"mode": "source_min" if order_mode != "none" else "none"}
    if order_mode == "tu_map+comdat" and not order_file and not include:
        order_mode = "tu_map"

    plain = M.load_manifest("plain")
    srcs = sorted(s for s, r in plain.items() if r.get("ok"))
    funcs = M.annotated_functions(plain)
    learned = {
        s: {
            k: v
            for r in plain[s].get("results") or []
            for k, v in (r.get("learned") or {}).items()
        }
        for s in srcs
    }
    del plain

    # Verify every plain object we have is represented in srcs
    obj_by_src = {
        o.relative_to(OBJS_DIR).with_suffix("").as_posix(): o for o in objs
    }
    srcs = [s for s in srcs if s in obj_by_src]
    extra_objs = [o for s, o in obj_by_src.items() if s not in set(srcs)]

    ex = layout.exe_text()
    order, keys = layout.smart_object_order(srcs, funcs, ex)
    if path_order:
        # objects in path order (a project file's order), library members after all of them
        order = sorted(srcs)

    lib_rows, known_lib, mkeys = [], {}, {}
    our_strong, our_any = set(), set()
    precomputed = {}
    need_order = order_mode == "tu_map+comdat" and order_file
    need_syms = order_mode == "tu_map+comdat"
    if need_order:
        with ProcessPoolExecutor(jobs) as pool:
            for p, (comdats, graph, st, pa) in zip(
                objs, pool.map(layout._comdats_ext_job, objs, chunksize=32), strict=True
            ):
                precomputed[p] = (comdats, graph)
                our_strong |= st
                our_any |= pa
    elif use_members or need_syms:
        with ProcessPoolExecutor(jobs) as pool:
            for st, pa in pool.map(layout.coff_ext_defs, objs, chunksize=32):
                our_strong |= st
                our_any |= pa
    our_all = our_strong | our_any
    if use_members:
        # Filter candidate library members so we never force-pull a member that LNK2005-collides
        # with our code or with pick-any COMDATs in other CRT/library members.
        raw_rows = LM.place(ex, out_dir, _member_libs(tp_libs))
        raw_paths = [Path(r["path"]) for r in raw_rows]
        member_defs = []
        all_member_any = set()
        if need_order:
            with ProcessPoolExecutor(jobs) as pool:
                m_res = list(
                    pool.map(layout._comdats_ext_job, raw_paths, chunksize=16)
                )
            for r, p, (comdats, graph, st, pa) in zip(
                raw_rows, raw_paths, m_res, strict=True
            ):
                precomputed[p] = (comdats, graph)
                member_defs.append((r, st, pa))
                all_member_any |= pa
        else:
            with ProcessPoolExecutor(jobs) as pool:
                m_ext = list(pool.map(layout.coff_ext_defs, raw_paths, chunksize=16))
            for r, (st, pa) in zip(raw_rows, m_ext, strict=True):
                member_defs.append((r, st, pa))
                all_member_any |= pa

        seen_strong = set(our_strong)
        seen_all = set(our_all)
        for r, st, pa in member_defs:
            # A strong def cannot collide with any existing def or any pick-any def elsewhere
            # (e.g., libcmt freea.obj defines __freea strong while strftime.obj defines it SELECT_ANY).
            if (st & seen_all) or (st & all_member_any) or (pa & seen_strong):
                continue
            seen_strong |= st
            seen_all |= st | pa
            lib_rows.append(r)

        mkeys = {r["path"]: r["key"] for r in lib_rows}
        for r in lib_rows:
            known_lib.update(r["comdats"])
        main_objs = (
            []
            if path_order
            else [s for s in order if keys[s] is not None and keys[s] < ex["text_x"]]
        )
        rest_objs = order[len(main_objs) :]
        merged, rows_sorted = [], sorted(lib_rows, key=lambda r: r["key"])
        for s in main_objs:
            while rows_sorted and rows_sorted[0]["key"] <= keys[s]:
                merged.append(rows_sorted.pop(0)["path"])
            merged.append(s)
        if path_order:
            order = rest_objs + [r["path"] for r in rows_sorted]
        else:
            order = merged + [r["path"] for r in rows_sorted] + rest_objs

    ordered_paths = [
        Path(s) if s in mkeys else obj_by_src[s] for s in order
    ] + extra_objs

    extra_flags = []
    info = dict(
        mode=order_mode,
        objects=len(order),
        library_members=len(lib_rows),
        extra_objects=len(extra_objs),
    )

    annotated_by_sym = {}
    for _src, addr, sym, _r in funcs:
        if sym and addr < ex["text_x"]:
            if sym not in annotated_by_sym or addr < annotated_by_sym[sym]:
                annotated_by_sym[sym] = addr
    if need_order:
        order_path = out_dir / "order.txt"
        known0 = {**known_lib, **layout.known_addresses(learned, ex)}
        ident = {}
        if (L.ROOT / "build" / "exe" / "code_pairs.jsonl").is_file():
            ident = layout.identical_addresses(ex)
        info["order_file"] = layout.pure_order_file(
            order,
            OBJS_DIR,
            annotated_by_sym,
            jobs,
            order_path,
            known=known0,
            members=mkeys,
            trusted=set(known_lib),
            identical=ident,
            ex=ex,
            precomputed=precomputed,
        )
        del precomputed
        extra_flags.append("/ORDER:@" + str(order_path))
        extra_flags.append("/IGNORE:4037")
    if need_syms:
        # every annotated main-.text address with the names that can carry its code into the image: its annotated
        # symbols and the names our matched code binds to it (an identical instance folded with it, /OPT:ICF)
        cover = collections.defaultdict(set)
        for src, addr, sym, _r in funcs:
            if sym and addr < ex["text_x"] and src in obj_by_src:
                cover[addr].add(sym)
        for lr in learned.values():
            for sym, a in lr.items():
                try:
                    a = int(str(a), 16)
                except ValueError:
                    continue
                if a in cover:
                    cover[a].add(sym)
        info["_cover"] = cover
        info["_annotated_by_sym"] = annotated_by_sym
    if need_syms and include:
        # Keep external annotated functions that our plain objects define so /OPT:REF
        # does not drop decompiled engine functions whose callers are not yet emitting calls.
        inc_count = 0
        roots = annotated_by_sym if include_list is None else include_list
        for sym in sorted(roots):
            if sym in our_all and len(sym) <= layout.ORDER_NAME_MAX:
                extra_flags.append("/INCLUDE:" + sym)
                inc_count += 1
        info["included_annotated"] = inc_count

    (out_dir / "link-order.txt").write_text("\n".join(order) + "\n", encoding="utf-8")
    return ordered_paths, extra_flags, info


def main():
    ap = argparse.ArgumentParser(
        description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter
    )
    ap.add_argument("--out", type=Path, default=OUT, help="output directory")
    ap.add_argument(
        "--no-post",
        action="store_true",
        help="skip resources and ProcessAffinityMask post-link step",
    )
    ap.add_argument(
        "--post",
        action="store_true",
        help="explicitly enable UpdateResource + ProcessAffinityMask post-link step (default unless --link-res/--no-post)",
    )
    ap.add_argument(
        "--link-res",
        action="store_true",
        help="link build/rsrc/DAOrigins.res directly via link.exe instead of UpdateResource post-link",
    )
    ap.add_argument(
        "--order",
        choices=("auto", "tu_map+comdat", "tu_map", "none"),
        default="auto",
        help="layout order mode (default: auto -> tu_map+comdat if manifest exists, else tu_map)",
    )
    ap.add_argument(
        "--no-members",
        action="store_true",
        help="do not extract/place unmodified library .obj members at exe ranges",
    )
    ap.add_argument(
        "--no-order-file",
        action="store_true",
        help="keep the object order, library members and /INCLUDE roots but pass no /ORDER file",
    )
    ap.add_argument(
        "--no-include",
        action="store_true",
        help="pass no /INCLUDE:<sym> roots for annotated functions",
    )
    ap.add_argument(
        "--include-all",
        action="store_true",
        help="/INCLUDE every annotated function (default for gate_all.py compatibility)",
    )
    ap.add_argument(
        "--include-roots",
        action="store_true",
        help="/INCLUDE only the minimal root list in dev/link-include-roots.tsv",
    )
    ap.add_argument(
        "--include-list",
        type=Path,
        default=None,
        help="/INCLUDE only the symbols of this file (TSV with a 'symbol' column, or one symbol per line)",
    )
    ap.add_argument(
        "--no-loadcfg-include",
        action="store_true",
        help="pass no /INCLUDE:__load_config_used",
    )
    ap.add_argument(
        "--safeseh-no",
        action="store_true",
        help="pass /SAFESEH:NO (diagnostic toggle; GOG includes a SafeSEH handler table)",
    )
    ap.add_argument(
        "--no-nodefaultlib",
        action="store_true",
        help="pass no /NODEFAULTLIB:libc /NODEFAULTLIB:msvcrt",
    )
    ap.add_argument(
        "--no-entry",
        action="store_true",
        help="pass no /ENTRY (link.exe picks the CRT entry for the subsystem)",
    )
    ap.add_argument(
        "--path-order",
        action="store_true",
        help="link objects in path order instead of the exe-address object order",
    )
    ap.add_argument(
        "--no-def",
        action="store_true",
        help="no module.def: link /OUT:<export name> (DragonAge.exe) and rename the image to DAOrigins.exe",
    )
    ap.add_argument(
        "--pdb",
        type=Path,
        default=None,
        help="PDB path (default <out>/DAOrigins.pdb); the image's CodeView record holds it, and its length moves "
        "everything after .rdata$debug",
    )
    ap.add_argument(
        "--check-missing",
        action="store_true",
        help="fail if /OPT:REF drops any annotated main-.text function (missing-annotated.tsv)",
    )
    ap.add_argument(
        "--jobs", type=int, default=12, help="worker processes for /ORDER generation"
    )
    ap.add_argument(
        "--stage",
        type=Path,
        default=None,
        help="optional bin_ship directory to copy DAOrigins.exe and DAOrigins.map into",
    )
    args = ap.parse_args()

    t0 = time.time()
    out_dir = args.out.resolve()
    out_dir.mkdir(parents=True, exist_ok=True)
    exe_path = out_dir / "DAOrigins.exe"
    map_path = out_dir / "DAOrigins.map"
    pdb_path = args.pdb.resolve() if args.pdb else out_dir / "DAOrigins.pdb"
    rsp_path = out_dir / "link.rsp"
    log_path = out_dir / "link.log"

    if PSDK.is_dir() and PSDK not in L.PRIORITY_LIB_DIRS:
        L.PRIORITY_LIB_DIRS.append(PSDK)

    facts = exe_facts()
    has_manifest = (L.LINK / "plain" / "manifest.json").is_file()
    order_mode = args.order
    if order_mode == "auto":
        order_mode = "tu_map+comdat" if has_manifest else "tu_map"

    objs = collect_objects(sort_by_source=(order_mode != "none" and not has_manifest))
    tp_dir = L.third_party_dir()
    tp_libs = [tp_dir / name for name in L.THIRD_PARTY_LIBS]
    libs = collect_libraries(tp_libs)

    include_list = None
    if not args.include_all:
        if args.include_list is not None:
            include_list = read_include_list(args.include_list)
        elif args.include_roots:
            include_list = read_include_list(INCLUDE_ROOTS)

    objs, layout_flags, layout_info = _plan_pure_layout(
        objs,
        tp_libs,
        out_dir,
        order_mode,
        not args.no_members,
        args.jobs,
        order_file=not args.no_order_file,
        include=not args.no_include,
        path_order=args.path_order,
        include_list=include_list,
    )
    pch_objs = collect_pch_objects()
    all_objs = list(objs) + pch_objs

    def_flags = []
    export_name = facts.get("export_name")
    # the export directory names the file link.exe wrote: with --no-def, link to the exe's export name
    # (as the original build did) and rename, otherwise keep DAOrigins.exe and name the module via module.def
    link_path = exe_path
    if export_name and args.no_def:
        link_path = out_dir / export_name
    if export_name and export_name.lower() != exe_path.name.lower() and not args.no_def:
        def_path = out_dir / "module.def"
        def_path.write_text(f'NAME "{export_name}"\n', encoding="ascii")
        def_flags = ["/DEF:" + str(def_path), "/IGNORE:4070"]

    flags = (
        [
            "/NOLOGO",
            "/SUBSYSTEM:%s,%s" % (facts["subsystem"], facts["subsystem_version"]),
            "/MACHINE:X86",
            "/STACK:%d,%d" % facts["stack"],
            "/HEAP:%d,%d" % facts["heap"],
        ]
        + ([] if args.no_entry else ["/ENTRY:WinMainCRTStartup"])
        + (
            []
            if args.no_nodefaultlib
            else ["/NODEFAULTLIB:libc", "/NODEFAULTLIB:msvcrt"]
        )
        + [
            "/OPT:REF",
            # Plain /OPT:ICF: link.exe 8.0 folds to a fixed point (chains, cycles, EH); /OPT:ICF=1/2/3/10
            # give a byte-identical .text (dev/order-icf-audit.md, "ICF iterations").
            "/OPT:ICF",
            "/LARGEADDRESSAWARE",
            "/FIXED:NO",
            "/INCREMENTAL:NO",
            "/DEBUG",
            "/PDB:" + str(pdb_path),
            "/OUT:" + str(link_path),
            "/MAP:" + str(map_path),
        ]
        + ([] if args.no_loadcfg_include else ["/INCLUDE:__load_config_used"])
        + (["/SAFESEH:NO"] if args.safeseh_no else [])
        + def_flags
        + layout_flags
    )
    flags.extend("/LIBPATH:" + str(d) for d in L.lib_dirs())

    res_inputs = [str(resource_file())] if (args.link_res and not args.no_post) else []
    rsp_lines = (
        flags + [str(o) for o in all_objs] + res_inputs + [str(lib) for lib in libs]
    )
    rsp_path.write_text(
        "\n".join(f'"{x}"' if " " in x else x for x in rsp_lines) + "\n",
        encoding="utf-8",
    )

    env = L.link_env(out_dir)
    link_exe = L.MSVC / "VC" / "Bin" / "link.exe"
    pch_note = f", pch_objs={len(pch_objs)}" if pch_objs else ""
    print(
        f"[pure-link] linking {len(all_objs)} objects (mode={layout_info.get('mode')}, "
        f"lib_members={layout_info.get('library_members', 0)}{pch_note}) + {len(libs)} libraries "
        f"(zero /FORCE, zero /ALTERNATENAME, zero COFF rewrites)...",
        flush=True,
    )
    proc = subprocess.run(
        [str(link_exe), f"@{rsp_path}"],
        env=env,
        capture_output=True,
        text=True,
        check=False,
    )
    log_text = proc.stdout + ("\n" + proc.stderr if proc.stderr else "")
    log_path.write_text(log_text, encoding="utf-8")

    if proc.returncode != 0:
        print(f"[pure-link] FAILED (exit {proc.returncode}); see {log_path}")
        for line in log_text.splitlines()[:40]:
            print(" ", line)
        sys.exit(proc.returncode)

    if link_path != exe_path:
        os.replace(link_path, exe_path)
    post_info = None
    if not args.no_post:
        if args.link_res and not args.post:
            post_info = dict(resources="linked " + res_inputs[0])
        else:
            post_info = post_link(exe_path)

    cover = layout_info.pop("_cover", None)
    by_sym = layout_info.pop("_annotated_by_sym", None)
    missing = (
        missing_annotated(map_path, cover, by_sym, out_dir / "missing-annotated.tsv")
        if cover
        else []
    )
    audit = audit_image(exe_path, map_path)
    dt = time.time() - t0
    print(
        f"[pure-link] SUCCESS in {dt:.1f}s -> {exe_path} ({audit['size']:,} bytes)\n"
        f"  entry={audit['entry']} imports={audit['imports']} exports={audit['exports']} "
        f"resources={audit['has_resources']} tls={audit['has_tls']} "
        f"affinity={audit['affinity_mask']} __dao_syms={audit['dao_syms']}",
        flush=True,
    )
    if post_info:
        print(f"  post-link: {post_info}", flush=True)

    if missing:
        print(
            f"  {len(missing)} annotated functions are not in the image (/OPT:REF dropped them: nothing of ours "
            f"references them); list in {out_dir / 'missing-annotated.tsv'}",
            flush=True,
        )
        if args.check_missing:
            raise SystemExit(
                "pure_link FAIL: give each its real caller, or add it to %s with the source-side reason"
                % INCLUDE_ROOTS.relative_to(L.ROOT).as_posix()
            )

    if args.stage:
        stage_dir = args.stage.resolve()
        stage_dir.mkdir(parents=True, exist_ok=True)
        shutil.copy2(exe_path, stage_dir / "DAOrigins.exe")
        shutil.copy2(map_path, stage_dir / "DAOrigins.map")
        if pdb_path.is_file():
            shutil.copy2(pdb_path, stage_dir / "DAOrigins.pdb")
        print(f"  staged -> {stage_dir}", flush=True)


if __name__ == "__main__":
    os.chdir(L.ROOT)
    main()
