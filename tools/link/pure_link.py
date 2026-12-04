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
import os
import re
import shutil
import struct
import subprocess
import sys
import time
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import linklib as L  # noqa: E402

OUT = L.ROOT / "build" / "pure-exe"
OBJS_DIR = L.ROOT / "build" / "link" / "plain" / "objs"
PSDK = Path(os.environ.get("DAO_PSDK_LIB", "C:/toolchains/psdk-2003sp1/Lib"))
AFFINITY_MASK = 3
FUNC_RX = re.compile(r"^[ \t]*//[ \t]*FUNCTION:[ \t]*0x([0-9A-Fa-f]+)\b", re.M)


def exe_facts():
    """The exe's own PE header values the link flags mirror (subsystem, stack, heap)."""
    import pefile

    pe = pefile.PE(str(L.daodb.EXE))
    try:
        o = pe.OPTIONAL_HEADER
        return dict(
            subsystem={2: "WINDOWS", 3: "CONSOLE"}[o.Subsystem],
            subsystem_version="%d.%02d"
            % (o.MajorSubsystemVersion, o.MinorSubsystemVersion),
            stack=(o.SizeOfStackReserve, o.SizeOfStackCommit),
            heap=(o.SizeOfHeapReserve, o.SizeOfHeapCommit),
        )
    finally:
        pe.close()


def post_link(image):
    """Embed Windows resources via UpdateResource, then set ProcessAffinityMask in load config."""
    import pefile
    import rsrc_extract as R

    if not (R.OUT / "DAOrigins.res").exists():
        R.extract()
        R.build()
    R.write_resources(image)
    pe = pefile.PE(str(image))
    try:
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


def collect_objects():
    objs = sorted(OBJS_DIR.rglob("*.obj"))
    if not objs:
        raise SystemExit(
            f"pure_link: no objects found under {OBJS_DIR} "
            "(run `python tools/link/build_objs.py --set plain --jobs 18` first)"
        )
    objs.sort(key=_tu_sort_key)
    return objs


def collect_libraries():
    tp_dir = L.third_party_dir()
    tp_libs = [tp_dir / name for name in L.THIRD_PARTY_LIBS]
    missing = [p for p in tp_libs if not p.is_file()]
    if missing:
        raise SystemExit(f"pure_link: missing third-party libraries: {missing}")
    imp_libs = list(L.import_libs())
    return L.final_library_order(tp_libs + imp_libs, list(L.SYSLIBS))


def audit_image(exe_path, map_path):
    """Verify the pure-linked PE image has zero linker-hack artifacts."""
    import pefile

    pe = pefile.PE(str(exe_path))
    try:
        text_sec = next(
            (s for s in pe.sections if s.Name.rstrip(b"\0") == b".text"), None
        )
        if text_sec is None:
            raise SystemExit("pure_link audit FAIL: missing .text section")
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
        entry_va = pe.OPTIONAL_HEADER.ImageBase + pe.OPTIONAL_HEADER.AddressOfEntryPoint
    finally:
        pe.close()

    map_text = map_path.read_text(encoding="utf-8", errors="replace")
    dao_syms = re.findall(r"\b__dao_[0-9A-Fa-f]{8}\b", map_text)
    if dao_syms:
        raise SystemExit(
            f"pure_link audit FAIL: found {len(dao_syms)} __dao_ symbols in map!"
        )
    cycles = _find_recursion_cycles(exe_path, map_text)
    if cycles:
        lines = [
            f"pure_link audit FAIL: {len(cycles)} unconditional recursion cycle(s) in .text:"
        ]
        lines.extend("  " + " -> ".join(cyc) for cyc in cycles[:10])
        raise SystemExit("\n".join(lines))
    bad_dtors = _find_poisoned_dynarray_dtors(exe_path, map_text)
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


def _find_poisoned_dynarray_dtors(exe_path, map_text):
    """Fail if any non-owning ECDynArray<T>::~ECDynArray() calls DeleteAll/DestroyAll."""
    import capstone
    import pefile

    # ActivePartyList (0x00770FA0) is the only owning pointer-array specialization
    # intentionally annotated on ECDynArray<ActivePartyMember *>::~ECDynArray.
    allowed = ("ActivePartyMember",)
    pe = pefile.PE(str(exe_path))
    try:
        base = pe.OPTIONAL_HEADER.ImageBase
        text = next(s for s in pe.sections if s.Name.rstrip(b"\0") == b".text")
        data = text.get_data()
        text_va = base + text.VirtualAddress
    finally:
        pe.close()

    syms_by_va = {}
    for line in map_text.splitlines():
        m = re.match(r"^\s+0001:[0-9a-fA-F]{8}\s+(\S+)\s+([0-9a-fA-F]{8})\s+f\s+", line)
        if m:
            syms_by_va.setdefault(int(m.group(2), 16), []).append(m.group(1))

    vas = sorted(syms_by_va)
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


def _find_recursion_cycles(exe_path, map_text):
    """Detect any unconditional self-recursion or small mutual-recursion cycles in .text
    (e.g. a broken template wrapper calling operator= which calls back into the wrapper)."""
    import capstone
    import pefile

    pe = pefile.PE(str(exe_path))
    try:
        base = pe.OPTIONAL_HEADER.ImageBase
        text = next(s for s in pe.sections if s.Name.rstrip(b"\0") == b".text")
        data = text.get_data()
        text_va = base + text.VirtualAddress
    finally:
        pe.close()

    syms_by_va = {}
    for line in map_text.splitlines():
        m = re.match(r"^\s+0001:[0-9a-fA-F]{8}\s+(\S+)\s+([0-9a-fA-F]{8})\s+f\s+", line)
        if m:
            syms_by_va.setdefault(int(m.group(2), 16), []).append(m.group(1))

    vas = sorted(syms_by_va)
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
    pdb_path = out_dir / "DAOrigins.pdb"
    rsp_path = out_dir / "link.rsp"
    log_path = out_dir / "link.log"

    if PSDK.is_dir() and PSDK not in L.PRIORITY_LIB_DIRS:
        L.PRIORITY_LIB_DIRS.append(PSDK)

    facts = exe_facts()
    objs = collect_objects()
    libs = collect_libraries()

    flags = [
        "/NOLOGO",
        "/SUBSYSTEM:%s,%s" % (facts["subsystem"], facts["subsystem_version"]),
        "/MACHINE:X86",
        "/STACK:%d,%d" % facts["stack"],
        "/HEAP:%d,%d" % facts["heap"],
        "/ENTRY:WinMainCRTStartup",
        "/NODEFAULTLIB:libc",
        "/NODEFAULTLIB:msvcrt",
        "/NODEFAULTLIB:lgLcd.lib",
        "/OPT:REF",
        "/OPT:ICF",
        "/LARGEADDRESSAWARE",
        "/FIXED:NO",
        "/INCREMENTAL:NO",
        "/DEBUG",
        "/PDB:" + str(pdb_path),
        "/INCLUDE:__load_config_used",
        "/OUT:" + str(exe_path),
        "/MAP:" + str(map_path),
    ]
    flags.extend("/LIBPATH:" + str(d) for d in L.lib_dirs())

    rsp_lines = flags + [str(o) for o in objs] + [str(lib) for lib in libs]
    rsp_path.write_text(
        "\n".join(f'"{x}"' if " " in x else x for x in rsp_lines) + "\n",
        encoding="utf-8",
    )

    env = L.link_env(out_dir)
    link_exe = L.MSVC / "VC" / "Bin" / "link.exe"
    print(
        f"[pure-link] linking {len(objs)} plain objects + {len(libs)} libraries "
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

    post_info = None
    if not args.no_post:
        post_info = post_link(exe_path)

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
