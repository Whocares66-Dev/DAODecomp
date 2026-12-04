"""The custom exe's audits (tools/custom_exe.py build): the linked image against the exe it replaces, before it is
written as build/custom-exe/DAOrigins.exe. Each audit returns {ok, summary, details}.

  link        link.exe reported no unresolved, duplicate or absolute-target symbol, and no reference of ours is
              bound to an exe address as an absolute symbol (final_link.gap_report on the constants object: 0 code,
              0 data);
  imports     the same DLLs in the same descriptor order, the same functions (by name, or by ordinal);
  exports     the same names and ordinals, each at the symbol the exe's address binds to;
  exe-filled  every exe-filled piece holds the exe's bytes, its pointers and rel32 operands hold the image addresses
              of the symbols they were bound to;
  relocations every base relocation of the image points into the image;
  tls         the TLS directory: the template is the exe's bytes at the start of .tls, the index, callbacks, sizes;
  resources   the resource tree (types, names, languages, sizes, code pages, data) is the exe's;
  loader      the file and optional header settings, the section names, order and flags, the entry point and the
              load configuration (every value field the exe's, the security cookie at the cookie's symbol).
"""

import json
import struct
import sys
from collections import Counter
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import exefill as X  # noqa: E402
import linklib as L  # noqa: E402
from coff import Coff, Pe  # noqa: E402


def _ok(ok, summary, details=None):
    return dict(ok=bool(ok), summary=summary, details=details or [])


class Image:
    def __init__(self, path, mapfile):
        import pefile

        self.path = Path(path)
        self.pe = pefile.PE(str(path))
        self.img = Pe(path)
        self.base = self.pe.OPTIONAL_HEADER.ImageBase
        entries, _ = L.read_map(mapfile)
        self.sym = {}
        for n, a in entries:
            self.sym.setdefault(n, a)

    def dword(self, a):
        return struct.unpack("<I", self.img.read(a, 4))[0]


def expected(plan, im, target):
    """The image address a reference to exe address target must hold, or None (unbound)."""
    r = plan.resolve(target)
    if r[0] == "label":
        name, d = "__dao_%08X" % target, 0
    elif r[0] == "bind":
        name, d = r[1], r[2]
    else:
        return None
    if name == "___ImageBase":
        return im.base + d
    if name in plan.absolutes:
        return plan.absolutes[name] + d
    a = im.sym.get(name)
    return None if a is None else (a + d) & 0xFFFFFFFF


def audit_link(log, gap_path, objects, flags, F):
    summary, unres, dups = L.link_summary(log)
    bad_codes = {
        c: n
        for c, n in summary["codes"].items()
        if c
        in ("LNK2001", "LNK2019", "LNK2005", "LNK2016", "LNK4006", "LNK1169", "LNK1120")
    }
    gaps = F.gap_report(
        gap_path, [p for p in objects if Path(p) != Path(gap_path)], {}, flags, 4
    )
    ok = (
        not bad_codes
        and not unres
        and not dups
        and not gaps["code"]
        and not gaps["data"]
    )
    return _ok(
        ok,
        "linker codes %s; %d unresolved, %d duplicates; absolute gaps: %d code, %d data; constants %s"
        % (
            summary["codes"],
            len(unres),
            len(dups),
            len(gaps["code"]),
            len(gaps["data"]),
            sorted(gaps["constants"]),
        ),
        sorted(unres)[:50]
        + sorted(dups)[:50]
        + [r["address"] for r in gaps["code"] + gaps["data"]][:50],
    )


def audit_imports(im, exe):
    im.pe.parse_data_directories(directories=[1])
    ours, order = set(), []
    for e in getattr(im.pe, "DIRECTORY_ENTRY_IMPORT", []):
        dll = e.dll.decode()
        order.append(dll.lower())
        for i in e.imports:
            ours.add(X.import_key(dll, i))
    theirs = set(exe.imports)
    exe_order = []
    for dll, _ in exe.imports:
        if dll not in exe_order:
            exe_order.append(dll)
    missing, extra = sorted(theirs - ours), sorted(ours - theirs)
    ok = not missing and not extra and order == exe_order
    return _ok(
        ok,
        "%d imports (exe %d): %d missing, %d extra; DLL order %s"
        % (
            len(ours),
            len(theirs),
            len(missing),
            len(extra),
            "same" if order == exe_order else "differs",
        ),
        ["missing %s!%s" % m for m in missing[:40]]
        + ["extra %s!%s" % x for x in extra[:40]]
        + (
            []
            if order == exe_order
            else ["order ours %s" % order, "order exe  %s" % exe_order]
        ),
    )


def audit_exports(im, exe, plan):
    im.pe.parse_data_directories(directories=[0])
    ours = {}
    d = getattr(im.pe, "DIRECTORY_ENTRY_EXPORT", None)
    for e in d.symbols if d else []:
        if e.name:
            ours[e.name.decode()] = (im.base + e.address, e.ordinal)
    bad = []
    for n, (a, o) in exe.exports.items():
        if n not in ours:
            bad.append("missing " + n)
            continue
        want = expected(plan, im, a)
        if ours[n][0] != want:
            bad.append(
                "%s at 0x%08X, its symbol at %s"
                % (n, ours[n][0], "nowhere" if want is None else "0x%08X" % want)
            )
        if ours[n][1] != o:
            bad.append("%s ordinal %d, exe %d" % (n, ours[n][1], o))
    bad += ["extra " + n for n in ours if n not in exe.exports]
    name = d.name.decode() if d and d.name else None
    exe.pe.parse_data_directories(directories=[0])
    exe_name = (
        exe.pe.DIRECTORY_ENTRY_EXPORT.name.decode()
        if hasattr(exe.pe, "DIRECTORY_ENTRY_EXPORT")
        else None
    )
    if name != exe_name:
        bad.append("module name %s, exe %s" % (name, exe_name))
    return _ok(
        not bad,
        "%d exports (exe %d), module name %s; %d problems"
        % (len(ours), len(exe.exports), name, len(bad)),
        bad[:60],
    )


def audit_exe_filled(im, exe, plan):
    bad, nbytes, nrel = [], 0, 0
    for p in plan.live:
        labels = sorted(p.get("labels", ()))
        if not labels:
            bad.append("0x%08X: no label" % p["lo"])
            continue
        where = [im.sym.get("__dao_%08X" % a) for a in labels]
        if None in where:
            bad.append("0x%08X: a label is not in the map" % p["lo"])
            continue
        offs = {w - a for w, a in zip(where, labels, strict=True)}
        if len(offs) != 1:
            bad.append("0x%08X: its labels moved apart" % p["lo"])
            continue
        delta = offs.pop()
        lo, hi = p["lo"], p["hi"]
        if p["sec"] == ".bss":
            nbytes += hi - lo
            continue
        ours = bytearray(im.img.read(lo + delta, hi - lo))
        want = bytearray(exe.read(lo, hi - lo))
        for site in exe.sites_in(lo, hi):
            e = expected(plan, im, exe.relocs[site])
            (got,) = struct.unpack_from("<I", ours, site - lo)
            if e is None or got != e:
                bad.append(
                    "pointer at exe 0x%08X: 0x%08X, want %s"
                    % (site, got, "unbound" if e is None else "0x%08X" % e)
                )
            ours[site - lo : site - lo + 4] = want[site - lo : site - lo + 4]
            nrel += 1
        for site, t in p["rel32"]:
            e = expected(plan, im, t)
            (got,) = struct.unpack_from("<I", ours, site - lo)
            tgt = (site + delta + 4 + got) & 0xFFFFFFFF
            if e is None or tgt != e:
                bad.append(
                    "rel32 at exe 0x%08X: to 0x%08X, want %s"
                    % (site, tgt, "unbound" if e is None else "0x%08X" % e)
                )
            ours[site - lo : site - lo + 4] = want[site - lo : site - lo + 4]
            nrel += 1
        if ours != want:
            k = next(i for i in range(len(want)) if ours[i] != want[i])
            bad.append("bytes differ at exe 0x%08X" % (lo + k))
        if p["tail"]:
            e = expected(plan, im, p["tail"])
            op = im.img.read(hi + delta, 5)
            got = (hi + delta + 5 + struct.unpack("<I", op[1:])[0]) & 0xFFFFFFFF
            if op[0] != 0xE9 or got != e:
                bad.append("fall-through jump after 0x%08X" % hi)
        nbytes += hi - lo
    return _ok(
        not bad,
        "%d pieces, %d bytes, %d pointers and rel32 operands checked; %d problems"
        % (len(plan.live), nbytes, nrel, len(bad)),
        bad[:80],
    )


# calls from exe-placed code into a copy of ours that code_coverage finds different from the exe function the call
# targets: the count may not exceed this baseline (it only goes down)
COPY_BASELINE = L.ROOT / "dev" / "custom-exe-differing-copies-baseline.json"


def audit_references(im, exe, plan):
    """Our source pieces with the exe's bytes: does each pointer and each call or jump leaving them reach what the
    exe's reaches? The per-function comparisons mask these targets. A difference that involves an import (an IAT slot
    or an import thunk of the exe) fails: our code would call another DLL function than the game does. The others
    are listed: our code reaching its own copy of what the exe keeps elsewhere (that copy not needed in the image),
    or another symbol."""
    import capstone

    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    md.detail = True
    subs = L.daodb.subsystems()
    tab = L.daodb.table()

    def thunk(a):
        return (
            a in exe.iat
            or subs.get((tab.get(a) or {}).get("id"), ("",))[0] == "Linker:ImportThunk"
        )

    counts, fatal, other = (
        {"agree": 0, "our own copy": 0, "differs": 0, "same import": 0},
        [],
        [],
    )
    # our functions code_coverage pairs with an exe function but finds different: (exe address) -> our names
    differing = {}
    for r in plan.pairs:
        if r["status"] == "differs":
            for n in r["names"]:
                differing[(n, int(r["exe"], 16))] = r.get("detail", "")
    at_addr = {}
    for n, a in im.sym.items():
        at_addr.setdefault(a, []).append(n)
    copies, copy_rows = [], []
    im.pe.parse_data_directories(directories=[1])
    our_iat = {}
    for e in getattr(im.pe, "DIRECTORY_ENTRY_IMPORT", []):
        for i in e.imports:
            our_iat[i.address] = X.import_key(e.dll.decode(), i)

    def import_of(read, iat, a):
        """The import an address means: an IAT slot, or a thunk `jmp [slot]`."""
        if a in iat:
            return iat[a]
        try:
            b = read(a, 6)
        except ValueError:
            return None
        return (
            iat.get(struct.unpack_from("<I", b, 2)[0]) if b[:2] == b"\xff\x25" else None
        )

    coff_cache = {}

    def dir32_addend(pay, lo, site):
        """Non-zero COFF DIR32 in-place addend at exe address site in source piece pay, or 0.
        Indexed accesses such as table[i - K] emit a DIR32 relocation against table with addend -K*sizeof(elem),
        so the relocated dword in the exe is (table - K*elem) even though the reference targets table."""
        anc = pay.get("anchor")
        if not anc:
            return 0
        if anc[0] == "alias":
            src, sec_idx, val = anc[1], anc[2], anc[3]
        elif plan.ext_def.get(anc[0]):
            src, sec_idx, v = plan.ext_def[anc[0]][0]
            val = v + anc[1]
        else:
            return 0
        c = coff_cache.get(src)
        if c is None:
            path = plan.ctx["objs2"] / (src + ".obj")
            c = coff_cache[src] = Coff(path) if path.exists() else False
        if not c or not (0 < sec_idx < len(c.sections)):
            return 0
        sec = c.sections[sec_idx]
        off = val + (site - lo)
        if off < 0 or off + 4 > len(sec["data"]):
            return 0
        for o, _j, t in sec["relocs"]:
            if o == off and t == X.DIR32:
                return struct.unpack_from("<I", sec["data"], o)[0]
        return 0

    def check(site, kind, ours, exe_target, pay=None, lo=0):
        want = expected(plan, im, exe_target)
        if want == ours:
            counts["agree"] += 1
            return
        if kind == "pointer" and pay is not None:
            addend = dir32_addend(pay, lo, site)
            if addend:
                base_want = expected(plan, im, (exe_target - addend) & 0xFFFFFFFF)
                if (
                    base_want is not None
                    and ((base_want + addend) & 0xFFFFFFFF) == ours
                ):
                    counts["agree"] += 1
                    return
        theirs = import_of(exe.read, exe.iat, exe_target)
        if theirs is not None and theirs == import_of(im.img.read, our_iat, ours):
            counts["same import"] += 1
            return
        what = "%s at exe 0x%08X: exe -> 0x%08X (%s), ours -> 0x%08X" % (
            kind,
            site,
            exe_target,
            (tab.get(exe_target) or {}).get("name") or "?",
            ours,
        )
        if thunk(exe_target):
            fatal.append(what)
        elif want is None:
            counts["our own copy"] += 1
            hit = [n for n in at_addr.get(ours, ()) if (n, exe_target) in differing]
            if hit:  # our copy is not the exe's function: what the exe's code does there, ours does otherwise
                copy_rows.append(
                    dict(
                        site="0x%08X" % site,
                        kind=kind,
                        ours=hit[0],
                        exe="0x%08X" % exe_target,
                        exe_name=(tab.get(exe_target) or {}).get("name") or "",
                        detail=differing[(hit[0], exe_target)][:200],
                    )
                )
                copies.append(
                    "%s -> our %s, which differs from the exe function 0x%08X (%s)"
                    % (
                        what.split(":")[0],
                        hit[0],
                        exe_target,
                        differing[(hit[0], exe_target)][:80],
                    )
                )
        else:
            counts["differs"] += 1
            if exe.section_of(exe_target) in (".data", ".tls"):
                # writable: our code and the exe's code keep two copies of one variable
                counts["writable"] = counts.get("writable", 0) + 1
                other.insert(0, "WRITABLE " + what)
            else:
                other.append(what)

    for lo, hi, pay in plan.source.items:
        if not pay["exact"]:
            continue
        base = expected(plan, im, lo)
        if (
            base is None
        ):  # the link dropped it (/OPT:REF): nothing in the image refers to it
            counts["source pieces not linked"] = (
                counts.get("source pieces not linked", 0) + 1
            )
            continue
        delta = base - lo
        for s in exe.sites_in(lo, hi):
            if s + 4 <= hi:
                check(s, "pointer", im.dword(s + delta), exe.relocs[s], pay, lo)
        if pay["kind"] != "code":
            continue
        code = exe.read(lo, hi - lo)
        todo, seen = [lo], set()
        sites = set(exe.sites_in(lo, hi))
        while todo:
            a = todo.pop()
            while lo <= a < hi and a not in seen:
                ins = next(md.disasm(code[a - lo : a - lo + 16], a, count=1), None)
                if ins is None or any(
                    s in sites
                    for s in range(a, a + ins.size)
                    if not (
                        (ins.disp_size == 4 and s == a + ins.disp_offset)
                        or (ins.imm_size == 4 and s == a + ins.imm_offset)
                    )
                ):
                    break
                seen.add(a)
                if 7 in ins.groups and ins.operands and ins.operands[0].type == 2:
                    t = ins.operands[0].imm & 0xFFFFFFFF
                    if lo <= t < hi:
                        todo.append(t)
                    elif ins.imm_size == 4:
                        site = a + ins.imm_offset
                        check(
                            site,
                            ins.mnemonic,
                            (site + delta + 4 + im.dword(site + delta)) & 0xFFFFFFFF,
                            t,
                        )
                    if ins.mnemonic == "jmp":
                        break
                elif 3 in ins.groups or ins.mnemonic in ("jmp", "int3", "hlt", "ud2"):
                    break
                a += ins.size
    base = (
        json.loads(COPY_BASELINE.read_text(encoding="utf-8"))["errors"]
        if COPY_BASELINE.exists()
        else None
    )
    out = _ok(
        not fatal and (base is None or len(copies) <= base),
        "%d targets agree (%d more: the same import through the import library's thunk), %d reach "
        "our own copy of what the exe keeps elsewhere, %d reach another symbol (%d of them writable "
        "data: two copies of one variable); %d reach another import or none (fatal); %d source pieces "
        "nothing refers to (not linked); %d calls reach a copy of ours that differs from the exe function (baseline %s)"
        % (
            counts["agree"],
            counts["same import"],
            counts["our own copy"],
            counts["differs"],
            counts.get("writable", 0),
            len(fatal),
            counts.get("source pieces not linked", 0),
            len(copies),
            base,
        ),
        fatal[:60] + ["DIFFERING COPY " + c for c in copies[:400]] + other[:200],
    )
    out["differing_copies"] = (
        copy_rows  # every call into a differing copy of ours (the type-confusion candidates)
    )
    return out


def audit_relocations(im):
    import exefill as X

    ours = X.Exe(im.path)
    size = im.pe.OPTIONAL_HEADER.SizeOfImage
    bad = [
        "0x%08X -> 0x%08X" % (s, t)
        for s, t in ours.relocs.items()
        if not im.base <= t < im.base + size
    ]
    return _ok(
        not bad,
        "%d base relocations, %d outside the image" % (len(ours.relocs), len(bad)),
        bad[:40],
    )


def audit_tls(im, exe, plan):
    im.pe.parse_data_directories(directories=[9])
    t = getattr(im.pe, "DIRECTORY_ENTRY_TLS", None)
    if exe.tls is None:
        return _ok(
            t is None,
            "no TLS directory in either" if t is None else "ours has one, the exe none",
        )
    if t is None:
        return _ok(False, "no TLS directory")
    t, x = t.struct, exe.tls
    bad = []
    sec = next(s for s in im.pe.sections if s.Name.rstrip(b"\0") == b".tls")
    if t.StartAddressOfRawData != im.base + sec.VirtualAddress:
        bad.append("template not at the start of .tls")
    if (
        t.EndAddressOfRawData - t.StartAddressOfRawData
        != x.EndAddressOfRawData - x.StartAddressOfRawData
    ):
        bad.append(
            "template size %d, exe %d"
            % (
                t.EndAddressOfRawData - t.StartAddressOfRawData,
                x.EndAddressOfRawData - x.StartAddressOfRawData,
            )
        )
    bad.extend(
        "%s 0x%08X, its symbol at %s"
        % (f, getattr(t, f), expected(plan, im, getattr(x, f)))
        for f in (
            "StartAddressOfRawData",
            "EndAddressOfRawData",
            "AddressOfIndex",
            "AddressOfCallBacks",
        )
        if getattr(t, f) != expected(plan, im, getattr(x, f))
    )
    bad.extend(
        "%s %d, exe %d" % (f, getattr(t, f), getattr(x, f))
        for f in ("SizeOfZeroFill", "Characteristics")
        if getattr(t, f) != getattr(x, f)
    )
    n = x.EndAddressOfRawData - x.StartAddressOfRawData
    if im.img.read(t.StartAddressOfRawData, n) != exe.read(x.StartAddressOfRawData, n):
        bad.append("template bytes differ")
    return _ok(not bad, "template %d bytes at .tls; %d problems" % (n, len(bad)), bad)


def audit_resources(im, exe):
    import pefile

    sys.path.insert(0, str(L.ROOT / "tools"))
    import rsrc_extract as R

    epe = pefile.PE(str(exe.path))

    def key(e):
        return (
            e["type"],
            e["name"],
            e["language"],
            e["size"],
            e["codepage"],
            e["sha1"],
        )

    ours, theirs = [key(e) for e in R.tree(im.pe)], [key(e) for e in R.tree(epe)]
    return _ok(
        ours == theirs,
        "%d resources (exe %d), %s"
        % (
            len(ours),
            len(theirs),
            "same tree and data" if ours == theirs else "differ",
        ),
        [str(e) for e in ours if e not in theirs][:10]
        + [str(e) for e in theirs if e not in ours][:10],
    )


def audit_loader(im, exe, plan):
    ef, of = exe.pe.FILE_HEADER, im.pe.FILE_HEADER
    bad = [
        "FILE_HEADER.%s 0x%X, exe 0x%X" % (f, getattr(of, f), getattr(ef, f))
        for f in ("Machine", "Characteristics", "NumberOfSections")
        if getattr(ef, f) != getattr(of, f)
    ]
    eo, oo = exe.pe.OPTIONAL_HEADER, im.pe.OPTIONAL_HEADER
    bad.extend(
        "OPTIONAL_HEADER.%s 0x%X, exe 0x%X" % (f, getattr(oo, f), getattr(eo, f))
        for f in (
            "Magic",
            "MajorLinkerVersion",
            "MinorLinkerVersion",
            "ImageBase",
            "SectionAlignment",
            "FileAlignment",
            "MajorOperatingSystemVersion",
            "MinorOperatingSystemVersion",
            "MajorImageVersion",
            "MinorImageVersion",
            "MajorSubsystemVersion",
            "MinorSubsystemVersion",
            "Subsystem",
            "DllCharacteristics",
            "SizeOfStackReserve",
            "SizeOfStackCommit",
            "SizeOfHeapReserve",
            "SizeOfHeapCommit",
            "LoaderFlags",
            "NumberOfRvaAndSizes",
        )
        if getattr(eo, f) != getattr(oo, f)
    )
    es = [(s.Name.rstrip(b"\0").decode(), s.Characteristics) for s in exe.pe.sections]
    os_ = [(s.Name.rstrip(b"\0").decode(), s.Characteristics) for s in im.pe.sections]
    if es != os_:
        bad.append("sections %s, exe %s" % (os_, es))
    for e, o in zip(eo.DATA_DIRECTORY, oo.DATA_DIRECTORY, strict=False):
        if (
            bool(e.VirtualAddress) != bool(o.VirtualAddress)
            and e.name != "IMAGE_DIRECTORY_ENTRY_SECURITY"
        ):
            bad.append(
                "%s present: ours %s, exe %s"
                % (e.name, bool(o.VirtualAddress), bool(e.VirtualAddress))
            )
    entry = im.base + oo.AddressOfEntryPoint
    if entry != expected(plan, im, exe.entry) or entry != im.sym.get(
        "_WinMainCRTStartup"
    ):
        bad.append(
            "entry point 0x%08X, the exe entry label at %s"
            % (entry, expected(plan, im, exe.entry))
        )
    im.pe.parse_data_directories(directories=[10])
    exe.pe.parse_data_directories(directories=[10])
    lc, xlc = (
        getattr(im.pe, "DIRECTORY_ENTRY_LOAD_CONFIG", None),
        getattr(exe.pe, "DIRECTORY_ENTRY_LOAD_CONFIG", None),
    )
    if (lc is None) != (xlc is None):
        bad.append(
            "load configuration: ours %s, exe %s" % (lc is not None, xlc is not None)
        )
    elif lc is not None:
        a, b = lc.struct, xlc.struct
        if oo.DATA_DIRECTORY[10].Size != eo.DATA_DIRECTORY[10].Size:
            bad.append(
                "load configuration directory size %d, exe %d"
                % (oo.DATA_DIRECTORY[10].Size, eo.DATA_DIRECTORY[10].Size)
            )
        for key_tuple in a.__keys__:
            f = key_tuple[0]
            if f in ("SecurityCookie", "SEHandlerTable", "LockPrefixTable", "EditList"):
                continue
            if getattr(a, f, None) != getattr(b, f, None):
                bad.append(
                    "load configuration %s 0x%X, exe 0x%X"
                    % (f, getattr(a, f), getattr(b, f))
                )
        for f in ("SecurityCookie", "SEHandlerTable", "LockPrefixTable", "EditList"):
            v, w = getattr(a, f, 0), getattr(b, f, 0)
            if w and v != expected(plan, im, w) or not w and v:
                bad.append(
                    "load configuration %s 0x%X, its symbol at %s"
                    % (f, v, w and expected(plan, im, w))
                )
    return _ok(
        not bad,
        "headers, sections, entry point, load configuration: %d differences (the exe's signature "
        "directory is not reproduced)" % len(bad),
        bad,
    )


INIT_BASELINE = L.ROOT / "dev" / "custom-exe-initializers-baseline.json"


def audit_initializers(plan, ctx):
    """The exe's C++ initializer table against ours (tools/link/layoutgate.initializer_objects, the one shared check):
    each object an initializer constructs must be ours at that place, unit-scope, as large and as aligned as its class,
    and built once. Rows other than 'no counterpart' are errors; their count may not exceed
    dev/custom-exe-initializers-baseline.json (which only goes down)."""
    import layoutgate

    rows = layoutgate.initializer_objects(plan, ctx)
    errors = [r for r in rows if r["kind"] != "no counterpart"]
    base = (
        json.loads(INIT_BASELINE.read_text(encoding="utf-8"))["errors"]
        if INIT_BASELINE.exists()
        else None
    )
    kinds = Counter(r["kind"] for r in rows)
    ok = base is None or len(errors) <= base
    return _ok(
        ok,
        "%d initializer objects checked: %s; %d errors (baseline %s)"
        % (len(rows), dict(kinds.most_common()), len(errors), base),
        [
            "0x%08X 0x%08X %s: %s"
            % (r["init"], r["object"], r.get("kind"), r.get("detail", ""))
            for r in errors
        ][:200],
    )


VFT_BASELINE = L.ROOT / "dev" / "custom-exe-vftables-baseline.json"


def _shape(read, a):
    """The instruction shape of the function at a: mnemonics (register-only operands kept) up to its first ret or jmp."""
    import capstone

    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    out = []
    for i in md.disasm(read(a, 160), a):
        keep = i.mnemonic == "ret" or (
            "ptr" not in i.op_str
            and "0x" not in i.op_str
            and i.mnemonic in ("xor", "mov")
        )
        out.append((i.mnemonic + " " + i.op_str).strip() if keep else i.mnemonic)
        if i.mnemonic in ("ret", "jmp") or len(out) >= 24:
            break
    return tuple(out)


def audit_vftables(im, exe, plan, amap):
    """Every exe vftable our image holds, slot by slot: the slot must reach the exe slot's function (through the address
    map) or code of the same shape. The code comparison masks call targets and a vftable's slots compare only as
    'some function', so a slot bound to another body (an empty void where the exe returns a bool, ret where the exe
    pops arguments, another class's destructor) passes everything else and fails at run time. Rows are errors; their
    count may not exceed dev/custom-exe-vftables-baseline.json (which only goes down)."""
    import bisect
    import daodb

    t = daodb.table()
    fwd = sorted(amap)
    flo = [r[0] for r in fwd]
    inv = sorted((r[2], r[2] + r[1] - r[0], r[0]) for r in amap)
    ilo = [r[0] for r in inv]

    def ours(a):
        k = bisect.bisect_right(flo, a) - 1
        return (
            fwd[k][2] + a - fwd[k][0] if k >= 0 and fwd[k][0] <= a < fwd[k][1] else None
        )

    def back(v):
        k = bisect.bisect_right(ilo, v) - 1
        return (
            inv[k][2] + v - inv[k][0] if k >= 0 and inv[k][0] <= v < inv[k][1] else None
        )

    text = exe.sections[".text"]
    vts = sorted(
        a
        for a, r in t.items()
        if r.get("kind") == "data" and (r.get("name") or "").endswith("vftable")
    )
    starts, rows, checked, kinds = set(vts), [], 0, Counter()
    for a in vts:
        o = ours(a)
        if o is None:
            continue
        for k in range(1000):
            x = a + 4 * k
            if (k and x in starts) or x not in exe.relocs:
                break
            g = struct.unpack("<I", exe.read(x, 4))[0]
            if not text["lo"] <= g < text["hi"]:
                break
            w = im.dword(o + 4 * k)
            checked += 1
            if back(w) == g:
                continue
            sg, so = _shape(exe.read, g), _shape(im.img.read, w)
            if sg == so:
                continue
            kind = (
                "destructor"
                if "destructor" in (t.get(g, {}).get("name") or "")
                else "stub"
                if len(sg) <= 3 or len(so) <= 3
                else "body"
            )
            kinds[kind] += 1
            b = back(w)
            rows.append(
                "%s 0x%08X[%d]: exe 0x%08X %s %s; ours %s %s (%s)"
                % (
                    kind,
                    a,
                    k,
                    g,
                    t.get(g, {}).get("name") or "",
                    "/".join(sg[:3]),
                    "0x%08X" % b if b else "image 0x%08X" % w,
                    "/".join(so[:3]),
                    t[a]["name"],
                )
            )
    base = (
        json.loads(VFT_BASELINE.read_text(encoding="utf-8"))["errors"]
        if VFT_BASELINE.exists()
        else None
    )
    ok = base is None or len(rows) <= base
    return _ok(
        ok,
        "%d vftable slots checked; %d bound to code of another shape %s (baseline %s)"
        % (checked, len(rows), dict(kinds.most_common()), base),
        rows[:400],
    )


def address_map(img, mapfile, exe, plan):
    """[(exe lo, exe hi, image lo, what)] for every exe range the image holds: source pieces (our symbol there) and the
    live exe-filled pieces, sorted (tools/link/snapshot_diff.py translates the exe's addresses to ours with it)."""
    im = Image(img, mapfile)
    out = []
    for lo, hi, pay in plan.source.items:
        at = expected(plan, im, lo)
        if at is not None:
            out.append((lo, hi, at, "source " + pay["what"][:100]))
    for p in plan.live:
        labels = sorted(p.get("labels", ()))
        where = [im.sym.get("__dao_%08X" % a) for a in labels]
        if labels and None not in where:
            out.append(
                (p["lo"], p["hi"], where[0] - (labels[0] - p["lo"]), "exe " + p["sec"])
            )
    return sorted(out)


def audit(img, mapfile, exe, plan, log, gap_path, objects, flags, F, ctx=None):
    im = Image(img, mapfile)
    extra = dict(initializers=audit_initializers(plan, ctx)) if ctx is not None else {}
    extra["vftables"] = audit_vftables(
        im, exe, plan, address_map(img, mapfile, exe, plan)
    )
    return dict(
        extra,
        link=audit_link(log, gap_path, objects, flags, F),
        imports=audit_imports(im, exe),
        exports=audit_exports(im, exe, plan),
        exe_filled=audit_exe_filled(im, exe, plan),
        references=audit_references(im, exe, plan),
        relocations=audit_relocations(im),
        tls=audit_tls(im, exe, plan),
        resources=audit_resources(im, exe),
        loader=audit_loader(im, exe, plan),
    )
