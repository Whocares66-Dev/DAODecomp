"""The measuring link's pieces: libraries, object symbols, the alias table, per-object bindings, the address renaming of
plain objects, the gap object, link.exe, the map file and the instruction comparison with the exe.

Promoted from the 2026-11-23 scratch scripts (link_try2, coff_rename, object_bindings, alias_table, vftable_map,
import_libs); used by tools/link/measure_link.py.
"""

import ctypes
import hashlib
import json
import os
import re
import struct
import subprocess
import sys
import zlib
from collections import Counter, defaultdict, namedtuple
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools"))
import daocheck  # noqa: E402
import daodb  # noqa: E402
from coff import Coff  # noqa: E402

LINK = ROOT / "build" / "link"
MSVC = daocheck.MSVC
NO_WINDOW_LOW = 0x08000000 | 0x00004000
# the game's C runtime: VC8 SP1 plus the KB971090 security update (BUILD.md)
CRT_LIB = (
    Path(os.environ.get("DAO_CRT_ROOT", r"C:\toolchains\msvc8-kb971090")) / "VC" / "LIB"
)
DXSDK_LIB = (
    Path(os.environ.get("DAO_DXSDK_ROOT", r"C:\toolchains\dxsdk-nov2007\x"))
    / "Lib"
    / "x86"
)
PHYSX_LIB = daocheck.PHYSX / "SDKs" / "lib" / "Win32"
# the third-party libraries the game links, built by tools/third_party/ into the ignored third_party/built/
# Note: nxustream2-2.8.1-O2Ob1.lib already embeds TinyXML 2.4.3 inside namespace NXU (357 NXU::TiXml* symbols),
# while tinyxml-2.5.3-nostl-O2Ob1.lib provides the global-namespace TiXml* symbols.
THIRD_PARTY_LIBS = (
    "nxustream2-2.8.1-O2Ob1.lib",
    "expat-1.95.7-wchar-dtd-ns-O2Ob1.lib",
    "libjpeg-6b-jmemnobs-O2Ob1.lib",
    "ezlcd-g15ping-O2.lib",
    "zlib-1.2.3-O2Ob1.lib",
    "tinyxml-2.5.3-nostl-O2Ob1.lib",
)
SYSLIBS = (
    "kernel32.lib",
    "user32.lib",
    "gdi32.lib",
    "advapi32.lib",
    "shell32.lib",
    "ole32.lib",
    "oleaut32.lib",
    "winmm.lib",
    "ws2_32.lib",
    "wsock32.lib",
    "version.lib",
    "dbghelp.lib",
    "d3d9.lib",
    "dinput8.lib",
    "dxguid.lib",
    "shlwapi.lib",
    "winhttp.lib",
    "wininet.lib",
    "setupapi.lib",
    "imm32.lib",
    "comctl32.lib",
    "d3dx9.lib",
    "PhysXLoader.lib",
    "NxCooking.lib",
    "NxCharacter.lib",
    "netapi32.lib",
    "psapi.lib",
)
# DLLs with a stock import library in the toolchain or an SDK; the others get one from the exe's import table
STOCK_DLLS = {
    "kernel32",
    "user32",
    "gdi32",
    "advapi32",
    "shell32",
    "ole32",
    "oleaut32",
    "winmm",
    "ws2_32",
    "version",
    "d3d9",
    "dinput8",
    "d3dx9_36",
    "physxloader",
    "nxcooking",
    "nxcharacter",
    "netapi32",
    "psapi",
}


def third_party_dir():
    """third_party/built of this checkout, else of the main checkout (a git worktree shares it)."""
    return daodb.third_party("built")


# folders searched before all others (the final link: the SDK whose import libraries carry the exe's hints)
PRIORITY_LIB_DIRS = []


def lib_dirs():
    return [Path(p) for p in PRIORITY_LIB_DIRS] + [
        CRT_LIB,
        MSVC / "VC" / "LIB",
        MSVC / "SDK" / "Lib",
        DXSDK_LIB,
        PHYSX_LIB,
    ]


def link_env(tmp):
    return dict(
        os.environ,
        LIB=";".join(str(d) for d in lib_dirs()),
        PATH=str(MSVC / "VC" / "Bin")
        + ";"
        + str(MSVC / "Common7" / "IDE")
        + ";"
        + os.environ["PATH"],
        TMP=str(tmp),
        TEMP=str(tmp),
    )


def short_import_object(name, dll):
    """A COFF short import object (code, name type NAME: the symbol is imported exactly as spelled, so a decorated
    stdcall C name keeps its leading underscore, which lib /def never writes: it gives name type NOPREFIX)."""
    body = name.encode("ascii") + b"\0" + dll.encode("ascii") + b"\0"
    return struct.pack("<HHHHIIHH", 0, 0xFFFF, 0, 0x14C, 0, len(body), 0, 1 << 2) + body


def read_archive(path, long_names=False):
    """[(member name, bytes, [symbols])] of a static library's object members (the two linker members and the long
    names member left out); symbols from the second linker member. long_names: a /<offset> name is read from the long
    names member (a C runtime member's full path)."""
    data = Path(path).read_bytes()
    pos, headers = 8, []
    while pos + 60 <= len(data):
        name, size = (
            data[pos : pos + 16].decode("latin-1").strip(),
            int(data[pos + 48 : pos + 58]),
        )
        headers.append((pos, name, data[pos + 60 : pos + 60 + size]))
        pos += 60 + size + (size & 1)
    second = next(body for _, name, body in headers[1:] if name == "/")
    (nmembers,) = struct.unpack_from("<I", second, 0)
    offsets = struct.unpack_from("<%dI" % nmembers, second, 4)
    (nsyms,) = struct.unpack_from("<I", second, 4 + 4 * nmembers)
    base = 8 + 4 * nmembers
    indices = struct.unpack_from("<%dH" % nsyms, second, base)
    names = second[base + 2 * nsyms :].split(b"\0")[:nsyms]
    by_offset = {off: (name, body) for off, name, body in headers}
    if long_names:
        table = next((body for _, name, body in headers if name == "//"), b"")
        for off, (name, body) in list(by_offset.items()):
            if re.fullmatch(r"/\d+", name):
                by_offset[off] = (
                    table[int(name[1:]) :].split(b"\0", 1)[0].decode("latin-1") + "/",
                    body,
                )
    syms = [[] for _ in offsets]
    for idx, n in zip(indices, names, strict=False):
        syms[idx - 1].append(n.decode("latin-1"))
    return [
        (by_offset[o][0].rstrip("/"), by_offset[o][1], syms[k])
        for k, o in enumerate(offsets)
    ]


def write_archive(path, members):
    """A static library from [(member name, bytes, [symbols])]: both linker members, the second sorted, as lib.exe
    writes them (it cannot be given short import objects: it crashes)."""
    symbols = [
        (s, k) for k, (_, _, ss) in enumerate(members, 1) for s in ss
    ]  # (name, 1-based member)
    strings = b"".join(s.encode("ascii") + b"\0" for s, _ in symbols)

    def header(name, size):
        return ("%-16s%-12d%-6d%-6d%-8s%-10d`\n" % (name, 0, 0, 0, "0", size)).encode(
            "ascii"
        )

    def padded(b):
        return b + (b"\n" if len(b) & 1 else b"")

    ordered = sorted(symbols)
    first_size = 4 + 4 * len(symbols) + len(strings)
    second_size = 4 + 4 * len(members) + 4 + 2 * len(symbols) + len(strings)
    offset = (
        8 + 60 + first_size + (first_size & 1) + 60 + second_size + (second_size & 1)
    )
    offsets = []
    for _, body, _ in members:
        offsets.append(offset)
        offset += 60 + len(body) + (len(body) & 1)
    first = (
        struct.pack(">I", len(symbols))
        + b"".join(struct.pack(">I", offsets[m - 1]) for _, m in symbols)
        + strings
    )
    second = (
        struct.pack("<I", len(members))
        + b"".join(struct.pack("<I", o) for o in offsets)
        + struct.pack("<I", len(ordered))
        + b"".join(struct.pack("<H", m) for _, m in ordered)
        + b"".join(s.encode("ascii") + b"\0" for s, _ in ordered)
    )
    out = (
        b"!<arch>\n"
        + header("/", len(first))
        + padded(first)
        + header("/", len(second))
        + padded(second)
    )
    for name, body, _ in members:
        out += header(name + "/", len(body)) + padded(body)
    Path(path).write_bytes(out)


def import_dlls():
    """The exe's imported DLLs in its import-descriptor order: [(dll, [imports])] (pefile Import objects)."""
    import pefile

    pe = pefile.PE(str(daodb.EXE), fast_load=True)
    pe.parse_data_directories([pefile.DIRECTORY_ENTRY["IMAGE_DIRECTORY_ENTRY_IMPORT"]])
    return [(e.dll.decode(), e.imports) for e in pe.DIRECTORY_ENTRY_IMPORT]


def is_c_stdcall(n):
    return n.startswith("_") and "@" in n and not n.startswith("_?")


def import_libs():
    """Import libraries for the DLLs without a stock .lib, read from the exe's import table (build/link/implibs):
    by name through lib /def; a stdcall C import whose exe name starts with `_` (binkw32, FMOD) as a short import
    object with name type NAME, put into the same library next to the import descriptor members lib /def wrote."""
    out = LINK / "implibs"
    out.mkdir(parents=True, exist_ok=True)
    made = []
    for dll, imports in import_dlls():
        stem = dll.rsplit(".", 1)[0]
        if stem.lower() in STOCK_DLLS:
            continue
        lines = ['LIBRARY "%s"' % dll, "EXPORTS"]
        short = []
        for i in imports:
            if i.name is None:
                lines.append("  ord%d @%d NONAME" % (i.ordinal, i.ordinal))
                continue
            n = i.name.decode()
            if is_c_stdcall(n):
                short.append(n)
                continue
            lines.append("  " + n)
        dummy = "dao_unused_" + stem
        if (
            len(lines) == 2
        ):  # only short names: the def library still supplies the import descriptor members
            lines.append("  " + dummy)
        d = out / (stem + ".def")
        lib = out / (stem + ".lib")
        text = "\n".join(lines) + "\n"
        stamp = out / (stem + ".stamp")
        want = text + "\n".join(short)
        if (
            not lib.exists()
            or not stamp.exists()
            or stamp.read_text(encoding="ascii") != want
        ):
            d.write_text(text, encoding="ascii")
            deflib = out / (stem + ".def.lib")
            subprocess.run(
                [
                    str(MSVC / "VC" / "Bin" / "lib.exe"),
                    "/nologo",
                    "/def:" + str(d),
                    "/machine:x86",
                    "/out:" + str(deflib),
                ],
                capture_output=True,
                text=True,
                env=link_env(out),
                creationflags=NO_WINDOW_LOW,
                check=False,
            )
            if not deflib.exists():
                continue
            members = [
                m for m in read_archive(deflib) if not any(dummy in s for s in m[2])
            ]
            members += [
                (dll, short_import_object(n, dll), ["__imp_" + n, n]) for n in short
            ]
            write_archive(lib, members)
            stamp.write_text(want, encoding="ascii")
        made.append(lib)
    return made


def final_library_order(libs, syslibs):
    """The libraries in the order of the exe's import descriptors (the original link line's): each imported DLL's
    import library first, in the exe's order, then everything else (the C runtime, the third-party libraries, the
    system libraries the exe imports nothing from). A flat list of names and paths for the response file."""
    names = defaultdict(list)
    for lib in libs:
        names[Path(str(lib)).stem.lower().removesuffix("-c")].append(lib)
    sysnames = {lib.rsplit(".", 1)[0].lower(): lib for lib in syslibs}
    alias = {"d3dx9_36": "d3dx9"}
    first = []
    for dll, _ in import_dlls():
        stem = dll.rsplit(".", 1)[0].lower()
        picks = [] if stem in STOCK_DLLS else names.get(stem, [])
        picks = picks or (
            [sysnames[alias.get(stem, stem)]]
            if alias.get(stem, stem) in sysnames
            else []
        )
        first += [p for p in picks if p not in first]
    rest = [lib for lib in libs if lib not in first] + [
        lib for lib in syslibs if lib not in first
    ]
    return first + rest


def libraries():
    """(library paths, system library names found in the library folders, system names missing)."""
    tp = third_party_dir()
    missing = [str(tp / n) for n in THIRD_PARTY_LIBS if not (tp / n).exists()]
    if missing:
        raise SystemExit(
            "missing third-party libraries (rebuild them per BUILD.md section 4):\n  "
            + "\n  ".join(missing)
        )
    libs = [CRT_LIB / "libcmt.lib", CRT_LIB / "libcpmt.lib"] + [
        tp / n for n in THIRD_PARTY_LIBS
    ]
    libs += import_libs()
    found = [lib for lib in SYSLIBS if any((d / lib).exists() for d in lib_dirs())]
    return libs, found, [lib for lib in SYSLIBS if lib not in found]


def library_symbols(libs, syslibs):
    """Every external a linked library defines (dumpbin /linkermember:1), cached by the libraries' paths and sizes."""
    paths = (
        [Path(p) for p in libs]
        + [d / n for n in syslibs for d in lib_dirs() if (d / n).exists()]
        + [MSVC / "VC" / "LIB" / "oldnames.lib"]
    )
    key = hashlib.sha1(
        "|".join("%s:%d" % (p, p.stat().st_size) for p in paths if p.exists()).encode()
    ).hexdigest()
    cache = LINK / "library-symbols.json"
    if cache.exists():
        c = json.loads(cache.read_text())
        if isinstance(c, dict) and c.get("key") == key:
            return set(c["names"])
    names = set()
    for lib in paths:
        r = subprocess.run(
            [
                str(MSVC / "VC" / "Bin" / "dumpbin.exe"),
                "/nologo",
                "/linkermember:1",
                str(lib),
            ],
            capture_output=True,
            text=True,
            errors="replace",
            env=link_env(LINK),
            creationflags=NO_WINDOW_LOW,
            check=False,
        )
        for line in r.stdout.splitlines():
            p = line.split()
            if len(p) == 2 and all(c in "0123456789ABCDEFabcdef" for c in p[0]):
                names.add(p[1])
    cache.write_text(json.dumps(dict(key=key, names=sorted(names))))
    return names


ObjectSymbols = namedtuple("ObjectSymbols", "defined refs data exports")
# Bare compiler-generated exports, including data exports. Leave explicit aliases and other directives alone.
EXPORT = re.compile(
    r'(?<!\S)/EXPORT:("?)([^\s"=,\0]+)\1((?:,[^\s"\0]+)?)(?=[\s\0]|$)', re.I
)


def object_symbols(path):
    """Inventory one plain COFF object before deciding which definitions and export directives it owns."""
    c = Coff(path)
    external = [s for s in c.symbols.values() if s["storage"] == 2]
    defined = {
        s["name"] for s in external if s["section"] != 0 or s["value"]
    }  # includes absolute and common
    refs = {s["name"] for s in external if s["section"] == 0 and not s["value"]}
    data = {
        s["name"]
        for s in external
        if s["section"] > 0
        and not c.sections[s["section"]]["flags"] & 0x20
        and not s["name"].startswith(("??_", "$", "__real@", "__xmm@"))
        and not re.match(r"\?\$S\d+@", s["name"])
    }
    exports = {
        m[2]
        for sec in c.sections[1:]
        if sec["name"] == ".drectve"
        for m in EXPORT.finditer(sec["data"].decode("latin-1"))
    }
    return ObjectSymbols(defined, refs - defined, data, exports)


def code_definitions(path):
    """(strong, shared): the external functions a plain object defines. Strong: code in a non-COMDAT section, or in a
    COMDAT whose selection is NODUPLICATES (an out-of-line function under /Gy). Shared: the rest (inline functions,
    selection ANY). A strong definition beside any other definition of the name collides: LNK2005 per file."""
    data = Path(path).read_bytes()
    machine, nsec, _, symptr, nsym, opt, _ = struct.unpack_from("<HHIIIHH", data, 0)
    if machine != 0x14C or not symptr:
        return set(), set()
    flags = [
        struct.unpack_from("<I", data, 20 + opt + k * 40 + 36)[0] for k in range(nsec)
    ]
    strptr = symptr + nsym * 18
    selection, externals = {}, []
    i = 0
    while i < nsym:
        off = symptr + i * 18
        raw = data[off : off + 8]
        value, sec, typ, storage, aux = struct.unpack_from("<IhHBB", data, off + 8)
        if (
            storage == 3
            and aux
            and value == 0
            and 0 < sec <= nsec
            and flags[sec - 1] & 0x1000
        ):
            selection.setdefault(
                sec, data[off + 18 + 14]
            )  # the section definition's aux record: COMDAT selection
        elif storage == 2 and 0 < sec <= nsec and flags[sec - 1] & 0x20:
            if raw[:4] == b"\0\0\0\0":
                (o,) = struct.unpack_from("<I", raw, 4)
                name = data[strptr + o :].split(b"\0", 1)[0].decode("latin-1")
            else:
                name = raw.rstrip(b"\0").decode("latin-1")
            externals.append((name, sec))
        i += 1 + aux
    strong = {
        n for n, s in externals if not flags[s - 1] & 0x1000 or selection.get(s) == 1
    }
    return strong, {n for n, _ in externals} - strong


def member_strong_defs(body):
    """External symbols a COFF archive member defines strongly (absolute, non-COMDAT, or NODUPLICATES COMDAT)."""
    if len(body) < 20 or body[:4] == b"\0\0\xff\xff":
        return set()
    machine, nsec, _, symptr, nsym, opt, _ = struct.unpack_from("<HHIIIHH", body, 0)
    if machine != 0x14C or not symptr:
        return set()
    flags = [
        struct.unpack_from("<I", body, 20 + opt + k * 40 + 36)[0] for k in range(nsec)
    ]
    strptr = symptr + nsym * 18
    selection, externals = {}, []
    i = 0
    while i < nsym:
        off = symptr + i * 18
        raw = body[off : off + 8]
        value, sec, _typ, storage, aux = struct.unpack_from("<IhHBB", body, off + 8)
        if (
            storage == 3
            and aux
            and value == 0
            and 0 < sec <= nsec
            and flags[sec - 1] & 0x1000
        ):
            selection.setdefault(sec, body[off + 18 + 14])
        elif storage == 2 and (sec < 0 or 0 < sec <= nsec):
            if raw[:4] == b"\0\0\0\0":
                (o,) = struct.unpack_from("<I", raw, 4)
                name = body[strptr + o :].split(b"\0", 1)[0].decode("latin-1")
            else:
                name = raw.rstrip(b"\0").decode("latin-1")
            externals.append((name, sec))
        i += 1 + aux
    return {
        n
        for n, s in externals
        if s < 0 or not (flags[s - 1] & 0x1000) or selection.get(s) == 1
    }


def undecorate(sym, flags=0x1000):
    buf = ctypes.create_string_buffer(8192)
    f = ctypes.windll.dbghelp.UnDecorateSymbolName
    f.argtypes = [ctypes.c_char_p, ctypes.c_char_p, ctypes.c_uint, ctypes.c_uint]
    return (
        buf.value.decode("latin-1")
        if f(sym.encode("latin-1", "replace"), buf, len(buf), flags)
        else ""
    )


def _params(symbol):
    """A symbol's parameter list, normalized (spaces, const, class/struct/enum keys, conventions dropped)."""
    full = undecorate(symbol, 0)
    full = re.sub(r"(?:\s*(?:const|volatile|throw\([^()]*\)))+\s*$", "", full)
    if "(" not in full:
        return None
    depth, start = 0, None
    for i in range(len(full) - 1, -1, -1):
        if full[i] == ")":
            depth += 1
        elif full[i] == "(":
            depth -= 1
            if depth == 0:
                start = i
                break
    p = full[start:] if start is not None else full[full.rfind("(") :]
    return re.sub(r"\s+|\bconst\b|\bclass\b|\bstruct\b|\benum\b|__\w+", "", p)


def alias_table(unresolved, at_addr, allow_template_strip=False):
    """{symbol: address or None, how} for references no object defines: the address in a placeholder name
    (FUN_/DAT_/LAB_/PTR_<addr>), else the address library's function or global whose last two name components equal
    the symbol's when exactly one has them (overloads told apart by the parameters of the recipe's symbol).
    When allow_template_strip is False (the default for linking), template symbols (e.g. SynchSafePointer<A>::CopyFrom)
    are NEVER matched by stripped name onto another template instantiation (e.g. SynchSafePointer<B>::CopyFrom) —
    different template arguments can have different vbptr offsets, element sizes, or layouts. An ambiguous name also
    lists its candidates."""
    key = lambda n: tuple(daodb.strip_templates(daodb._norm(n)).split("::")[-2:])  # noqa: E731
    by_key = defaultdict(list)
    by_key_nontmpl = defaultdict(list)
    for addr, row in daodb.table().items():
        name = row.get("name")
        if name:
            k = key(name)
            by_key[k].append(addr)
            if "<" not in name:
                by_key_nontmpl[k].append(addr)
    out, how = {}, Counter()
    for s in sorted(unresolved):
        d = daodb.demangle(s) or ""
        m = re.search(r"(?:FUN|DAT|LAB|PTR)_([0-9A-Fa-f]{8})\b", d or s)
        addr, h = None, "unbound"
        if m:
            addr, h = int(m.group(1), 16), "placeholder"
        elif d:
            is_tmpl = "?$" in s or "<" in d
            if not allow_template_strip and is_tmpl:
                cands = []
            else:
                table = by_key if allow_template_strip else by_key_nontmpl
                cands = table.get(key(d), [])
            if len(cands) == 1:
                addr, h = cands[0], "library name"
            elif len(cands) > 1:
                want = _params(s)
                same = [
                    a
                    for a in cands
                    if a in at_addr and want and _params(at_addr[a]) == want
                ]
                if len(same) == 1:
                    addr, h = same[0], "overload by parameters"
                else:
                    h = "ambiguous"
        out[s] = dict(address=None if addr is None else "0x%08X" % addr, how=h)
        if h == "ambiguous":
            out[s]["candidates"] = [
                "0x%08X" % a for a in cands
            ]  # for tools that let the bytes decide
        how[h] += 1
    return out, how


def vftable_map(defined_vftables):
    """{??_7 symbol: exe address} where the address library names exactly one vftable for that (non-template) class."""
    by_class = defaultdict(list)
    for a, r in daodb.table().items():
        n = r["name"] or ""
        if r["kind"] == "data" and n.endswith("::vftable") and "<" not in n:
            by_class[n[: -len("::vftable")]].append(a)
    out, kinds = {}, Counter()
    for s in defined_vftables:
        u = undecorate(s)
        if "{for" in u:
            kinds["secondary table (skipped)"] += 1
            continue
        cls = u.replace("const ", "").replace("::`vftable'", "").strip()
        if "<" in cls:
            kinds["template class (skipped)"] += 1
            continue
        hits = by_class.get(cls, [])
        if len(hits) == 1:
            out[s] = "0x%08x" % hits[0]
            kinds["mapped"] += 1
        else:
            kinds["no unique library vftable"] += 1
    return out, kinds


def dao(addr):
    return "__dao_%08X" % int(addr, 16)


def rewrite(
    src_path,
    dst_path,
    binds,
    annotated,
    libsyms,
    stats,
    vft,
    skip_exports=(),
    keep_alias=(),
    drop_comdats=(),
):
    """Copy a plain object, renaming symbols only:
    - an external reference the object's bindings bind to an address becomes __dao_<ADDRESS>, unless a linked library
      defines that name or it is a DLL import;
    - an annotated function or uniquely identified global the object defines becomes __dao_<its address>; if its
      original name is in keep_alias (e.g. a CRT symbol like operator new/delete whose library member our definition
      fully replaces), a second external symbol with the original name is kept on the same section so library callers
      bind to our definition instead of pulling the library member;
    - an unannotated SELECT_ANY COMDAT definition whose name is in drop_comdats (strongly defined by a linked static
      library member, e.g. an inline destructor the exe inlined but the stand-in third-party library defines
      out-of-line) is renamed private so it does not cause LNK4006 against the library member;
    - its own copy of a vftable the exe has becomes an unreferenced section (relocations dropped), and references to
      it point at the exe's table.
    Returns (__dao_ names defined, __dao_ names referenced)."""
    data = bytearray(src_path.read_bytes())
    machine, nsec, _, symptr, nsym, opt, _ = struct.unpack_from("<HHIIIHH", data, 0)
    dst_path.parent.mkdir(parents=True, exist_ok=True)
    if machine != 0x14C or not symptr:
        dst_path.write_bytes(bytes(data))
        return set(), set()
    strptr = symptr + nsym * 18
    (size,) = struct.unpack_from("<I", data, strptr)
    strtab = bytearray(data[strptr : strptr + size])
    comdat_any = set()
    if drop_comdats:
        sec_flags = [
            struct.unpack_from("<I", data, 20 + opt + k * 40 + 36)[0]
            for k in range(nsec)
        ]
        j = 0
        while j < nsym:
            off = symptr + j * 18
            val, sc, _t, st, ax = struct.unpack_from("<IhHBB", data, off + 8)
            if (
                st == 3
                and ax
                and val == 0
                and 0 < sc <= nsec
                and (sec_flags[sc - 1] & 0x1000)
                and data[off + 18 + 14] == 2
            ):
                comdat_any.add(sc)
            j += 1 + ax
    defined_dao, referenced_dao, zeroed, renamed_defs, extra_syms = (
        set(),
        set(),
        set(),
        {},
        [],
    )
    i = 0
    while i < nsym:
        off = symptr + i * 18
        raw = bytes(data[off : off + 8])
        value, sec, typ, storage, aux = struct.unpack_from("<IhHBB", data, off + 8)
        if raw[:4] == b"\0\0\0\0":
            (o,) = struct.unpack_from("<I", raw, 4)
            name = strtab[o:].split(b"\0", 1)[0].decode("latin-1")
        else:
            name = raw.rstrip(b"\0").decode("latin-1")
        new = None
        if (
            storage == 2
            and name.startswith("??_7")
            and name not in vft
            and binds.get(name)
        ):
            vft = dict(
                vft, **{name: binds[name]}
            )  # this object's matched code proves where the exe's table is
        if storage == 2 and name in vft:
            if sec > 0:
                new = "__daovt_%08x_%d" % (zlib.crc32(str(dst_path).encode()), i)
                hdr = 20 + opt + (sec - 1) * 40
                struct.pack_into("<I", data, hdr + 24, 0)
                struct.pack_into("<H", data, hdr + 32, 0)
                zeroed.add(sec)
                stats["vftable copies replaced by the exe table"] += 1
            elif value == 0:
                new = dao(vft[name])
                referenced_dao.add(new)
                stats["vftable references renamed"] += 1
        elif storage == 2:
            if sec > 0 and name in annotated:
                new = dao(annotated[name])
                defined_dao.add(new)
                renamed_defs[name] = new
                stats["definitions renamed"] += 1
                if name in keep_alias:
                    extra_syms.append((name, value, sec, typ, storage))
                    stats["definitions kept as library-shadowing aliases"] += 1
            elif sec > 0 and sec in comdat_any and name in drop_comdats:
                new = "__daocmd_%08x_%d" % (zlib.crc32(str(dst_path).encode()), i)
                stats[
                    "unannotated COMDATs shadowed by strong library defs renamed private"
                ] += 1
            elif sec == 0 and value == 0:
                a = annotated.get(name) or binds.get(name)
                if name.startswith("__imp_") or name in libsyms:
                    stats["references left to a library or import"] += 1
                elif a:
                    new = dao(a)
                    referenced_dao.add(new)
                    stats["references renamed"] += 1
                else:
                    stats["references unbound (name kept)"] += 1
        elif storage == 3 and sec > 0 and typ == 0x20 and name in annotated:
            new = dao(annotated[name])
            defined_dao.add(new)
            data[off + 16] = (
                2  # external: unique per address, so /INCLUDE can keep it (internal symbols cannot be named)
            )
            stats["static definitions renamed"] += 1
        if new:
            pos = len(strtab)
            strtab += new.encode("latin-1") + b"\0"
            data[off : off + 8] = struct.pack("<II", 0, pos)
        i += 1 + aux
    i = 0
    while (
        zeroed and i < nsym
    ):  # the section symbols' aux records carry the relocation count too
        off = symptr + i * 18
        value, sec, typ, storage, aux = struct.unpack_from("<IhHBB", data, off + 8)
        if storage == 3 and sec in zeroed and aux:
            struct.pack_into("<H", data, off + 18 + 4, 0)
        i += 1 + aux
    if zeroed:
        # externals only the dropped copies referenced: point them at one placeholder the gap object defines
        used = set()
        for k in range(nsec):
            hdr = 20 + opt + k * 40
            (rptr,) = struct.unpack_from("<I", data, hdr + 24)
            (nrel,) = struct.unpack_from("<H", data, hdr + 32)
            for r in range(nrel):
                used.add(struct.unpack_from("<I", data, rptr + r * 10 + 4)[0])
        i = 0
        while i < nsym:
            off = symptr + i * 18
            value, sec, typ, storage, aux = struct.unpack_from("<IhHBB", data, off + 8)
            if storage == 2 and sec == 0 and value == 0 and i not in used:
                pos = len(strtab)
                strtab += b"__dao_unreferenced\0"
                data[off : off + 8] = struct.pack("<II", 0, pos)
                stats["externals left unreferenced by dropped copies"] += 1
            i += 1 + aux
    extra_bytes = bytearray()
    if extra_syms:
        for aname, aval, asec, atyp, ast in extra_syms:
            b = aname.encode("latin-1")
            if len(b) <= 8:
                raw_name = b.ljust(8, b"\0")
            else:
                pos = len(strtab)
                strtab += b + b"\0"
                raw_name = struct.pack("<II", 0, pos)
            extra_bytes += raw_name + struct.pack("<IhHBB", aval, asec, atyp, ast, 0)
        struct.pack_into("<I", data, 12, nsym + len(extra_syms))
    struct.pack_into("<I", strtab, 0, len(strtab))
    tail = bytearray()
    if renamed_defs or skip_exports:
        # Rewrite /EXPORT:<name> directives in .drectve to /EXPORT:<name>=<__dao_addr> so exported definitions
        # keep their original export name while resolving to the renamed symbol.
        base_end = strptr + len(extra_bytes) + len(strtab)
        for k in range(nsec):
            hdr = 20 + opt + k * 40
            if data[hdr : hdr + 8].rstrip(b"\0") == b".drectve":
                sz, ptr = struct.unpack_from("<II", data, hdr + 16)
                if sz and ptr:
                    text = data[ptr : ptr + sz].decode("latin-1")

                    def _sub_export(m):
                        q, sym, flags = m.groups()
                        if sym in skip_exports:
                            stats["duplicate export directives removed"] += 1
                            return ""
                        target = renamed_defs.get(sym)
                        if not target:
                            return m.group(0)
                        stats["export directives rewritten"] += 1
                        if sym.startswith("?"):
                            # With a C internal name VC8 truncates the public C++ name at its first '@'.
                            # A decorated internal alias keeps the full public name and the annotated body.
                            alias = "?%s@@" % target
                            return "/EXPORT:%s%s=%s%s%s /ALTERNATENAME:%s=%s" % (
                                q,
                                sym,
                                alias,
                                q,
                                flags,
                                alias,
                                target,
                            )
                        # On x86, link.exe prepends '_' to non-C++ /EXPORT internal names, so
                        # `_dao_<ADDR>` resolves to our COFF symbol `__dao_<ADDR>`.
                        internal = target[1:] if target.startswith("_") else target
                        return "/EXPORT:%s%s=%s%s%s" % (q, sym, internal, q, flags)

                    new_text = EXPORT.sub(_sub_export, text)
                    if new_text != text:
                        encoded = new_text.encode("latin-1")
                        struct.pack_into(
                            "<II", data, hdr + 16, len(encoded), base_end + len(tail)
                        )
                        tail += encoded
    dst_path.write_bytes(
        bytes(data[:strptr]) + bytes(extra_bytes) + bytes(strtab) + bytes(tail)
    )
    return defined_dao, referenced_dao


def gap_object(addrs, kinds, path):
    """Define gap names (address labels or library externals) as absolute symbols at their exe addresses."""
    syms, strtab = bytearray(), bytearray(4)
    for name, a in sorted(addrs.items()):
        pos = len(strtab)
        strtab += name.encode("latin-1") + b"\0"
        typ = 0x20 if kinds.get(a) == "code" else 0
        syms += struct.pack("<IIIhHBB", 0, pos, a, -1, typ, 2, 0)
    struct.pack_into("<I", strtab, 0, len(strtab))
    hdr = struct.pack("<HHIIIHH", 0x14C, 0, 0, 20, len(addrs), 0, 0)
    path.write_bytes(hdr + bytes(syms) + bytes(strtab))


def run_link(out_dir, objects, libs, syslibs, extra, name="measure"):
    """link.exe on a response file; writes <name>.exe and <name>.map; returns (exit code, log text)."""
    out_dir.mkdir(parents=True, exist_ok=True)
    rsp = out_dir / "link.rsp"
    rsp.write_text(
        "\n".join('"%s"' % p for p in list(objects) + list(libs))
        + "\n"
        + "\n".join(syslibs)
        + "\n"
        + "\n".join(extra)
        + "\n",
        encoding="utf-8",
    )
    cmd = [
        str(MSVC / "VC" / "Bin" / "link.exe"),
        "/nologo",
        "/OUT:" + str(out_dir / (name + ".exe")),
        "/MAP:" + str(out_dir / (name + ".map")),
        "@" + str(rsp),
    ]
    r = subprocess.run(
        cmd,
        env=link_env(out_dir),
        capture_output=True,
        text=True,
        errors="replace",
        creationflags=NO_WINDOW_LOW,
        check=False,
    )
    log = r.stdout + r.stderr
    (out_dir / "link.log").write_text(log, encoding="utf-8")
    return r.returncode, log


def link_summary(log):
    codes = Counter(re.findall(r"\b(LNK\d{4})\b", log))
    m = re.search(r"(\d+) unresolved externals", log)
    # `unresolved external symbol "void __cdecl f(int)" (?f@@YAXH@Z)` or `unresolved external symbol _f`
    unresolved = {
        m.group(1) or m.group(2)
        for m in re.finditer(
            r'unresolved external symbol (?:"[^"]*" \((\S+)\)|(\S+))', log
        )
    }
    dups = {
        m.group(1) or m.group(2)
        for m in re.finditer(r'(?:"[^"]*" \((\S+)\)|(\S+)) already defined in', log)
    }
    return (
        dict(
            codes=dict(codes.most_common()),
            unresolved_reported=int(m.group(1)) if m else None,
            unresolved_symbols=len(unresolved),
            duplicate_symbols=len(dups),
        ),
        unresolved,
        dups,
    )


def read_map(path):
    """[(name, address)] from the map's public and static symbols in the image's sections (absolute symbols, such as
    the gap object's, are left out), and the image's preferred base."""
    out, base = [], 0x400000
    for line in Path(path).read_text(errors="replace").splitlines():
        m = re.match(r"\s*Preferred load address is ([0-9a-fA-F]+)", line)
        if m:
            base = int(m.group(1), 16)
        p = line.split()
        if (
            len(p) >= 3
            and re.fullmatch(r"[0-9a-fA-F]{4}:[0-9a-fA-F]{8}", p[0])
            and not p[0].startswith("0000:")
            and re.fullmatch(r"[0-9a-fA-F]{8}", p[2])
        ):
            out.append((p[1], int(p[2], 16)))
    return out, base


def _norm(insns, start, size):
    out = []
    for i in insns:
        ops = i.op_str
        if i.mnemonic.startswith(("call", "j")) and re.fullmatch(r"0x[0-9a-f]+", ops):
            t = int(ops, 16)
            # Only jumps (or direct self-recursion call to start) are intra-function offsets; an unrelated
            # call whose target happens to land inside [start, start+size) (e.g. an unresolved /FORCE stub)
            # is an external call.
            is_internal = (start <= t < start + size) and (
                i.mnemonic.startswith("j") or t == start
            )
            ops = ("+0x%x" % (t - start)) if is_internal else "EXT"
        ops = re.sub(r"0x[0-9a-f]{5,}", "ABS", ops)
        out.append("%s %s" % (i.mnemonic, ops))
    return out


def _tables_pair(exe_code, exe_start, our_code, our_start, size):
    """Switch tables inside a function hold absolute addresses of its own code: normalize a 4-aligned dword
    only when BOTH the exe's dword and ours point into their respective function ranges, so an immediate
    operand whose bytes happen to fall in one image's range is never corrupted."""
    eb, ob = bytearray(exe_code), bytearray(our_code)
    n = min(len(eb), len(ob))
    for k in range((-exe_start) % 4, n - 3, 4):
        (ev,) = struct.unpack_from("<I", eb, k)
        (ov,) = struct.unpack_from("<I", ob, k)
        if exe_start <= ev < exe_start + size and our_start <= ov < our_start + size:
            struct.pack_into("<I", eb, k, ev - exe_start)
            struct.pack_into("<I", ob, k, ov - our_start)
    return bytes(eb), bytes(ob)


class Comparer:
    """Compares a linked function with the exe's, instruction by instruction, with absolute addresses and call/jump
    targets outside the function masked: registers, stack offsets, displacements and
    branch structure must agree, and our function must end where the exe's does (only padding up to the next symbol)."""

    def __init__(self, image, mapfile):
        import capstone
        import pefile

        self.md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
        self.ours = pefile.PE(str(image), fast_load=True)
        self.exe = pefile.PE(str(daodb.EXE), fast_load=True)
        entries, _ = read_map(mapfile)
        self.where = defaultdict(list)
        for n, a in entries:
            self.where[n].append(a)
        self.addrs = sorted({a for _, a in entries})

    def _read(self, pe, address, size):
        try:
            return pe.get_data(address - pe.OPTIONAL_HEADER.ImageBase, size)
        except Exception:  # noqa: BLE001
            return b""

    def _extent(self, a, size):
        nxt = self._next(a)
        return size if nxt is None else nxt - a

    def _next(self, a):
        import bisect

        k = bisect.bisect_right(self.addrs, a)
        return self.addrs[k] if k < len(self.addrs) else None

    def compare(self, names, address, size):
        """('identical' | 'differs' | 'absent' | 'duplicate', detail); names: the symbols to look for, in order (a
        file-local function keeps its own name: only externals are renamed)."""
        hits = next(
            (
                self.where[n]
                for n in ([names] if isinstance(names, str) else names)
                if self.where.get(n)
            ),
            [],
        )
        if not hits:
            return "absent", "not in the map"
        if len(set(hits)) > 1:
            return "duplicate", "%d definitions" % len(set(hits))
        return self.compare_at(hits[0], address, size)

    def compare_at(self, a, address, size):
        """compare() for our function at image address a, against the exe's at address (tools/link/code_coverage.py
        pairs functions by address: file-local names such as EH funclets repeat across objects)."""
        exe_raw = self._read(self.exe, address, size)
        our_raw = self._read(self.ours, a, size)
        if len(exe_raw) != size or len(our_raw) != size:
            return "differs", "unreadable bytes (exe %d, ours %d, want %d)" % (
                len(exe_raw),
                len(our_raw),
                size,
            )
        exe_norm, our_norm = _tables_pair(exe_raw, address, our_raw, a, size)
        orig = list(self.md.disasm(exe_norm, address))
        mine = list(self.md.disasm(our_norm, a))
        no, nm = _norm(orig, address, size), _norm(mine, a, size)
        if no != nm:
            k = next(
                (j for j, (x, y) in enumerate(zip(no, nm, strict=False)) if x != y),
                min(len(no), len(nm)),
            )
            return "differs", "instruction %d of %d: exe %r, ours %r" % (
                k,
                len(no),
                no[k] if k < len(no) else None,
                nm[k] if k < len(nm) else None,
            )
        if size > self._extent(a, size):
            return "differs", "ours is shorter than the exe's %d bytes" % size
        nxt = self._next(a)
        if nxt is not None and nxt > a + size:
            tail = self._read(self.ours, a + size, min(nxt - a - size, 64))
            if any(b not in (0xCC, 0x90, 0x00) for b in tail):
                return "differs", "ours continues past the exe's end"
        return "identical", "%d instructions" % len(no)
