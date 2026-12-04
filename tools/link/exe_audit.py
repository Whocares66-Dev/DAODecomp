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
from collections import Counter, defaultdict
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

    def relocs(self):
        if not hasattr(self, "_relocs"):
            self.pe.parse_data_directories(directories=[5])
            rel = {}
            for blk in getattr(self.pe, "DIRECTORY_ENTRY_BASERELOC", []):
                for e in blk.entries:
                    if e.type == 3:
                        va = self.base + e.rva
                        rel[va] = self.dword(va)
            self._relocs = rel
        return self._relocs


def _dir32_addend(plan, coff_cache, pay, lo, site):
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

    exe_text = exe.sections[".text"]
    our_text = next(
        {
            "lo": im.base + s.VirtualAddress,
            "hi": im.base + s.VirtualAddress + s.Misc_VirtualSize,
        }
        for s in im.pe.sections
        if s.Name.rstrip(b"\x00") == b".text"
    )
    exe_starts = sorted(
        {
            a
            for a, r in tab.items()
            if r.get("kind") == "function" and exe_text["lo"] <= a < exe_text["hi"]
        }
        | {
            lo
            for lo, _hi, pay in plan.source.items
            if pay["kind"] == "code" and exe_text["lo"] <= lo < exe_text["hi"]
        }
    )
    exe_fend = {
        exe_starts[i]: (
            exe_starts[i + 1] if i + 1 < len(exe_starts) else exe_text["hi"]
        )
        for i in range(len(exe_starts))
    }
    our_starts = sorted(
        {a for a in im.sym.values() if our_text["lo"] <= a < our_text["hi"]}
    )
    our_fend = {
        our_starts[i]: (
            our_starts[i + 1] if i + 1 < len(our_starts) else our_text["hi"]
        )
        for i in range(len(our_starts))
    }
    ret_cache_o, ret_cache_c = {}, {}

    def ret_bytes(read, sec, fend, cache, va, depth=0):
        """Set of `ret N` stack-cleanup byte counts for the function at va (following a single tail jmp)."""
        if va in cache:
            return cache[va]
        if depth > 4 or not (sec["lo"] <= va < sec["hi"]):
            return None
        end = min(fend.get(va, va + 0x400), va + 0x1000, sec["hi"])
        if end <= va:
            cache[va] = None
            return None
        try:
            code = read(va, end - va)
        except ValueError:
            cache[va] = None
            return None
        rets, tail = set(), []
        for ins in md.disasm(code, va):
            if ins.mnemonic == "ret":
                rets.add(int(ins.op_str, 0) if ins.op_str else 0)
            elif ins.mnemonic == "jmp" and ins.operands and ins.operands[0].type == 2:
                tgt = ins.operands[0].imm & 0xFFFFFFFF
                if tgt < va or tgt >= end:
                    tail.append(tgt)
            elif ins.mnemonic == "int3":
                break
        if not rets and len(tail) == 1:
            r = ret_bytes(read, sec, fend, cache, tail[0], depth + 1)
            if r:
                rets.update(r)
        res = frozenset(rets) if rets else None
        cache[va] = res
        return res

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

    def check(site, kind, ours, exe_target, pay=None, lo=0):
        want = expected(plan, im, exe_target)
        if want == ours:
            counts["agree"] += 1
            return
        if kind == "pointer" and pay is not None:
            addend = _dir32_addend(plan, coff_cache, pay, lo, site)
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
            return
        if (
            kind in ("call", "jmp")
            or (kind == "pointer" and exe_text["lo"] <= exe_target < exe_text["hi"])
        ) and (
            exe_text["lo"] <= exe_target < exe_text["hi"]
            and our_text["lo"] <= ours < our_text["hi"]
        ):
            or_ = ret_bytes(exe.read, exe_text, exe_fend, ret_cache_o, exe_target)
            cr_ = ret_bytes(im.img.read, our_text, our_fend, ret_cache_c, ours)
            if or_ and cr_ and or_.isdisjoint(cr_):
                fatal.append(
                    "ABI MISMATCH (exe ret %s vs ours ret %s) %s"
                    % (sorted(or_), sorted(cr_), what)
                )
                return
        if want is None:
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


def _read_rdata_string(read, sec_lo, sec_hi, va, reloc_set):
    """Read a printable UTF-16LE (len >= 2) or ASCII (len >= 1) string literal at va in .rdata, or None."""
    if not (sec_lo <= va < sec_hi) or va in reloc_set:
        return None
    try:
        raw = read(va, min(256, sec_hi - va))
    except ValueError:
        return None
    if len(raw) < 2:
        return None
    # UTF-16LE: at least 2 printable ASCII/whitespace code units, NUL-terminated (or filled cap)
    if len(raw) >= 4 and 0x20 <= raw[0] <= 0x7E and raw[1] == 0:
        wchars = []
        i = 0
        nul = False
        while i + 1 < len(raw):
            ch = raw[i] | (raw[i + 1] << 8)
            if ch == 0:
                nul = True
                break
            if 0x20 <= ch <= 0x7E or ch in (9, 10, 13):
                wchars.append(chr(ch))
            else:
                wchars = None
                break
            i += 2
        if wchars is not None and (nul or len(wchars) >= 120) and len(wchars) >= 2:
            return ("utf16", "".join(wchars))
    # ASCII: at least 1 printable char, NUL-terminated (or filled cap)
    chars = []
    nul = False
    for b in raw:
        if b == 0:
            nul = True
            break
        if 0x20 <= b <= 0x7E or b in (9, 10, 13):
            chars.append(chr(b))
        else:
            chars = None
            break
    if chars is not None and (nul or len(chars) >= 240) and len(chars) >= 1:
        return ("ascii", "".join(chars))
    return None


def _fmt_str_lit(val):
    if val is None:
        return "<non-string>"
    enc, text = val
    shown = text if len(text) <= 48 else text[:45] + "..."
    return ("L%r" if enc == "utf16" else "%r") % shown


def audit_string_literals(im, exe, plan=None, amap=None):
    """Compare .rdata string literals (ASCII and UTF-16LE) referenced at matching immediate reloc sites in
    __dao_-mapped exact source functions between the original exe and custom exe (skipping __imp__*, __real@*,
    __xmm@*, vtables/RTTI, and relocated pointer tables). Catches wrong-width or wrong-text literals whose reloc
    operand bytes are masked by per-function comparison (e.g. "R" vs L"RenderTask")."""
    import capstone

    tab = L.daodb.table()
    exe_text = (exe.sections[".text"]["lo"], exe.sections[".text"]["hi"])
    exe_rdata = (exe.sections[".rdata"]["lo"], exe.sections[".rdata"]["hi"])
    im_rdata = next(
        (
            im.base + s.VirtualAddress,
            im.base + s.VirtualAddress + s.Misc_VirtualSize,
        )
        for s in im.pe.sections
        if s.Name.rstrip(b"\x00") == b".rdata"
    )
    im_relocs = im.relocs()
    exe_reloc_set = set(exe.relocs)
    im_reloc_set = set(im_relocs)
    im_at = defaultdict(list)
    for n, a in im.sym.items():
        im_at[a].append(n)

    pieces = []
    if plan is not None:
        for lo, hi, pay in plan.source.items:
            if not pay["exact"] or pay["kind"] != "code":
                continue
            if not (exe_text[0] <= lo < exe_text[1]):
                continue
            base = expected(plan, im, lo)
            if base is not None:
                pieces.append((lo, hi, base, pay["what"]))
    elif amap is not None:
        for lo, hi, at, what in amap:
            if (
                what.startswith("source ")
                and "equivalent" not in what
                and exe_text[0] <= lo < exe_text[1]
            ):
                pieces.append((lo, hi, at, what))
    else:
        starts = sorted(
            a
            for a, r in tab.items()
            if r.get("kind") == "function" and exe_text[0] <= a < exe_text[1]
        )
        fend = {
            starts[i]: (starts[i + 1] if i + 1 < len(starts) else exe_text[1])
            for i in range(len(starts))
        }
        for lo in starts:
            at = im.sym.get("__dao_%08X" % lo)
            if at is not None:
                pieces.append(
                    (lo, fend[lo], at, (tab.get(lo) or {}).get("name") or "?")
                )

    md = None
    ins_cache = {}
    mismatches = []
    checked = 0
    for lo, hi, base, what in pieces:
        delta = base - lo
        for site in exe.sites_in(lo, hi):
            if site + 4 > hi:
                continue
            et = exe.relocs[site]
            if not (exe_rdata[0] <= et < exe_rdata[1]):
                continue
            csite = site + delta
            ct = im_relocs.get(csite)
            if ct is None or not (im_rdata[0] <= ct < im_rdata[1]):
                continue
            if any(
                n.startswith(("__imp_", "__real@", "__xmm@", "??_7", "??_R"))
                for n in im_at.get(ct, ())
            ):
                continue
            if et in exe_reloc_set or ct in im_reloc_set:
                continue
            es = _read_rdata_string(
                exe.read, exe_rdata[0], exe_rdata[1], et, exe_reloc_set
            )
            cs = _read_rdata_string(
                im.img.read, im_rdata[0], im_rdata[1], ct, im_reloc_set
            )
            if es is None and cs is None:
                continue
            if es == cs:
                checked += 1
                continue
            # Lazy disassemble only on mismatch candidates to skip memory dereferences, lookup tables,
            # float loads, and cmp array-end pointer comparisons.
            if lo not in ins_cache:
                if md is None:
                    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
                    md.detail = True
                imm_sites = {}
                for ins in md.disasm(exe.read(lo, hi - lo), lo):
                    if ins.imm_size == 4 and ins.mnemonic in ("push", "mov"):
                        imm_sites[ins.address + ins.imm_offset] = ins.mnemonic
                ins_cache[lo] = imm_sites
            mnem = ins_cache[lo].get(site)
            if mnem is None:
                continue
            if plan is None:
                # Without plan, guard against offset drift in NONMATCHING functions.
                try:
                    cins = next(
                        md.disasm(im.img.read(csite - 1, 10), csite - 1, count=1), None
                    )
                except ValueError:
                    cins = None
                if cins is not None and cins.mnemonic not in (mnem, "mov", "push"):
                    continue
            checked += 1
            fn_name = (tab.get(lo) or {}).get("name") or what
            mismatches.append(
                "0x%08X (%s) at 0x%08X: exe 0x%08X %s vs ours 0x%08X %s"
                % (lo, fn_name, site, et, _fmt_str_lit(es), ct, _fmt_str_lit(cs))
            )
    return _ok(
        not mismatches,
        "%d .rdata string literal references checked; %d mismatches"
        % (checked, len(mismatches)),
        mismatches[:40],
    )


def audit_writable_globals(im, exe, plan=None, amap=None):
    """Whole-exe check for writable (.data/.tls) global split-brain (one exe global referenced at 2+ distinct custom
    addresses) and aliasing (2+ distinct exe globals colliding on one custom address). Excludes one-past-end
    cmp/lea pointer comparisons (e.g. LookAt::Update, ScaleformRenderer::LoadShaders) and negative-indexed array
    relocations (e.g. g_netIdleProcs[-1])."""
    import capstone

    tab = L.daodb.table()
    exe_text = (exe.sections[".text"]["lo"], exe.sections[".text"]["hi"])
    w_secs_exe = [
        (exe.sections[s]["lo"], exe.sections[s]["hi"])
        for s in (".data", ".tls")
        if s in exe.sections
    ]
    w_secs_im = [
        (
            im.base + s.VirtualAddress,
            im.base + s.VirtualAddress + s.Misc_VirtualSize,
        )
        for s in im.pe.sections
        if s.Name.rstrip(b"\x00") in (b".data", b".tls")
    ]

    def is_w_exe(a):
        return any(lo <= a < hi for lo, hi in w_secs_exe)

    def is_w_im(a):
        return any(lo <= a < hi for lo, hi in w_secs_im)

    im_relocs = im.relocs()
    im_at = defaultdict(list)
    for n, a in im.sym.items():
        im_at[a].append(n)

    pieces = []
    if plan is not None:
        for lo, hi, pay in plan.source.items:
            if not pay["exact"]:
                continue
            base = expected(plan, im, lo)
            if base is not None:
                pieces.append((lo, hi, base, pay))
        for p in plan.live:
            labels = sorted(p.get("labels", ()))
            if not labels:
                continue
            w0 = im.sym.get("__dao_%08X" % labels[0])
            if w0 is not None:
                pieces.append((p["lo"], p["hi"], w0 - (labels[0] - p["lo"]), None))
    elif amap is not None:
        for lo, hi, at, what in amap:
            if "equivalent" not in what:
                pieces.append((lo, hi, at, None))

    exe_to_im = defaultdict(lambda: defaultdict(list))
    im_to_exe = defaultdict(lambda: defaultdict(list))
    for lo, hi, base, pay in pieces:
        delta = base - lo
        is_code = exe_text[0] <= lo < exe_text[1]
        for site in exe.sites_in(lo, hi):
            if site + 4 > hi:
                continue
            et = exe.relocs[site]
            if not is_w_exe(et):
                continue
            ct = im_relocs.get(site + delta)
            if ct is None or not is_w_im(ct):
                continue
            rec = (lo, hi, site, is_code, pay)
            exe_to_im[et][ct].append(rec)
            im_to_exe[ct][et].append(rec)

    md = None
    ins_cache = {}
    coff_cache = {}

    def classify_site(lo, hi, site, is_code):
        if not is_code:
            return ("data", "", False)
        if lo not in ins_cache:
            nonlocal md
            if md is None:
                md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
                md.detail = True
            m = {}
            for ins in md.disasm(exe.read(lo, hi - lo), lo):
                if ins.imm_size == 4:
                    m[ins.address + ins.imm_offset] = ("imm", ins.mnemonic, False)
                if ins.disp_size == 4:
                    indexed = any(
                        o.type == 3 and (o.mem.base != 0 or o.mem.index != 0)
                        for o in ins.operands
                    )
                    m[ins.address + ins.disp_offset] = ("disp", ins.mnemonic, indexed)
            ins_cache[lo] = m
        return ins_cache[lo].get(site, ("unknown", "", False))

    def is_excluded(et, ct, rec, is_alias):
        lo, hi, site, is_code, pay = rec
        kind, mnem, indexed = classify_site(lo, hi, site, is_code)
        # One-past-end loop bound comparisons (`cmp reg, imm`) and `lea` end-pointer arithmetic
        if (kind == "imm" and mnem == "cmp") or (kind == "disp" and mnem == "lea"):
            return True
        if plan is not None and pay is not None:
            addend = _dir32_addend(plan, coff_cache, pay, lo, site)
            if addend:
                # Negative-indexed arrays (`arr[-1]`) or adjacent-array end pointers whose base agrees
                if addend >= 0x80000000:
                    return True
                et_base = (et - addend) & 0xFFFFFFFF
                ct_base = (ct - addend) & 0xFFFFFFFF
                if ct_base in exe_to_im.get(et_base, ()):
                    return True
        elif (
            is_alias
            and kind == "disp"
            and indexed
            and ("__dao_%08X" % et) not in im_at.get(ct, ())
        ):
            # Standalone fallback without COFF objects: negative-indexed array offset landing on an adjacent global
            return True
        return False

    def sym_label(va):
        names = [n for n in im_at.get(va, ()) if not n.startswith("__dao_")]
        if names:
            return names[0]
        if im_at.get(va):
            return im_at[va][0]
        return "?"

    problems = []
    n_splits = 0
    for et, d in sorted(exe_to_im.items()):
        if len(d) <= 1:
            continue
        kept = {}
        for ct, sites in d.items():
            real = [r for r in sites if not is_excluded(et, ct, r, False)]
            if real:
                kept[ct] = real
        if len(kept) > 1:
            n_splits += 1
            enm = (tab.get(et) or {}).get("name") or "?"
            targets = ", ".join(
                "0x%08X (%s, %d sites, e.g. 0x%08X)"
                % (ct, sym_label(ct), len(rs), rs[0][2])
                for ct, rs in sorted(kept.items())
            )
            problems.append("SPLIT exe 0x%08X (%s) -> %s" % (et, enm, targets))

    n_aliases = 0
    for ct, d in sorted(im_to_exe.items()):
        if len(d) <= 1:
            continue
        kept = {}
        for et, sites in d.items():
            real = [r for r in sites if not is_excluded(et, ct, r, True)]
            if real:
                kept[et] = real
        if len(kept) > 1:
            n_aliases += 1
            sources = ", ".join(
                "0x%08X (%s, %d sites, e.g. 0x%08X)"
                % (et, (tab.get(et) or {}).get("name") or "?", len(rs), rs[0][2])
                for et, rs in sorted(kept.items())
            )
            problems.append(
                "ALIAS custom 0x%08X (%s) <- %s" % (ct, sym_label(ct), sources)
            )

    return _ok(
        not problems,
        "%d writable globals checked; %d split-brain, %d aliased"
        % (len(exe_to_im), n_splits, n_aliases),
        problems[:40],
    )


def audit_sse_alignment(im):
    """Check 16-byte alignment of data reached by aligned 128-bit SSE instructions in our linked image:
    1) direct [disp32] aligned SSE memory operands;
    2) static/global data addresses returned directly in EAX by functions whose callers read [eax] with aligned SSE."""
    import bisect
    import capstone

    aligned_sse = {
        "movaps",
        "movapd",
        "movdqa",
        "movntps",
        "movntpd",
        "movntdq",
        "addps",
        "subps",
        "mulps",
        "divps",
        "minps",
        "maxps",
        "sqrtps",
        "rsqrtps",
        "rcpps",
        "addpd",
        "subpd",
        "mulpd",
        "divpd",
        "minpd",
        "maxpd",
        "sqrtpd",
        "andps",
        "andnps",
        "orps",
        "xorps",
        "andpd",
        "andnpd",
        "orpd",
        "xorpd",
        "cmpps",
        "cmppd",
        "shufps",
        "shufpd",
        "unpcklps",
        "unpckhps",
        "unpcklpd",
        "unpckhpd",
    }
    text = next(
        (
            im.base + s.VirtualAddress,
            im.base + s.VirtualAddress + s.Misc_VirtualSize,
        )
        for s in im.pe.sections
        if s.Name.rstrip(b"\x00") == b".text"
    )
    tlo, thi = text
    relocs = {va: val for va, val in im.relocs().items() if tlo <= va < thi}
    syms = sorted((a, n) for n, a in im.sym.items())
    saddrs = [a for a, _ in syms]

    def sym_at(va):
        i = bisect.bisect_right(saddrs, va) - 1
        if i >= 0 and va - syms[i][0] < 0x10000:
            return "%s+0x%x" % (syms[i][1], va - syms[i][0])
        return "0x%08X" % va

    funcs = sorted({a for a, _ in syms if tlo <= a < thi})
    fend = {
        funcs[i]: (funcs[i + 1] if i + 1 < len(funcs) else thi)
        for i in range(len(funcs))
    }
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    md.detail = True
    errors = []
    ret_callees = set()
    for lo in funcs:
        hi = min(fend[lo], lo + 0x10000)
        try:
            code = im.img.read(lo, hi - lo)
        except ValueError:
            continue
        last_call = None
        eax_regs = set()
        age = 99
        for ins in md.disasm(code, lo):
            if ins.mnemonic == "int3":
                break
            if ins.mnemonic == "call" and ins.operands and ins.operands[0].type == 2:
                last_call = ins.operands[0].imm & 0xFFFFFFFF
                eax_regs = {capstone.x86.X86_REG_EAX}
                age = 0
                continue
            age += 1
            if ins.mnemonic in aligned_sse:
                for o in ins.operands:
                    if o.type != 3 or o.size != 16:
                        continue
                    if o.mem.base == 0 and o.mem.index == 0:
                        disp = o.mem.disp & 0xFFFFFFFF
                        if disp >= thi and (disp & 0xF) != 0:
                            errors.append(
                                "direct %s at 0x%08X (%s) reads unaligned 0x%08X (mod16=%d, %s)"
                                % (
                                    ins.mnemonic,
                                    ins.address,
                                    sym_at(lo),
                                    disp,
                                    disp & 0xF,
                                    sym_at(disp),
                                )
                            )
                    elif (
                        age <= 10
                        and last_call is not None
                        and o.mem.base in eax_regs
                        and (o.mem.disp & 0xF) == 0
                    ):
                        ret_callees.add(last_call)
            elif (
                age <= 10
                and ins.mnemonic == "mov"
                and len(ins.operands) == 2
                and ins.operands[0].type == 1
            ):
                dst = ins.operands[0].reg
                if ins.operands[1].type == 1 and ins.operands[1].reg in eax_regs:
                    eax_regs.add(dst)
                else:
                    eax_regs.discard(dst)
    for fn in sorted(ret_callees):
        if not (tlo <= fn < thi):
            continue
        hi = min(fend.get(fn, fn + 0x200), fn + 0x400)
        try:
            code = im.img.read(fn, hi - fn)
        except ValueError:
            continue
        insns = list(md.disasm(code, fn))
        for idx, ins in enumerate(insns):
            if ins.mnemonic == "int3":
                break
            if (
                ins.mnemonic == "mov"
                and len(ins.operands) == 2
                and ins.operands[0].type == 1
                and ins.operands[0].reg == capstone.x86.X86_REG_EAX
                and ins.operands[1].type == 2
            ):
                ra = ins.address + ins.imm_offset
                val = relocs.get(ra)
                if val is None or val < thi or (val & 0xF) == 0:
                    continue
                # Skip pointer-array s_default fallbacks where [eax] is dereferenced before returning.
                deref = any(
                    o.type == 3 and o.mem.base == capstone.x86.X86_REG_EAX
                    for nxt in insns[idx + 1 : idx + 4]
                    for o in nxt.operands
                )
                if not deref:
                    errors.append(
                        "callee 0x%08X (%s) returns unaligned 0x%08X (mod16=%d, %s) to aligned-SSE caller"
                        % (fn, sym_at(fn), val, val & 0xF, sym_at(val))
                    )
    return _ok(
        not errors,
        "%d aligned-SSE return callees checked; %d unaligned data targets"
        % (len(ret_callees), len(errors)),
        errors[:100],
    )


def audit_double_initializers(im):
    """Every entry in the linked image's .CRT$XCU table (___xc_a..___xc_z): check that no writable global in .data
    is constructed or atexit-destroyed by both an exe-table (__dao_) initializer and a kept custom initializer.
    Double-constructing leaks/corrupts state at startup; double-registering atexit double-frees on shutdown."""
    import capstone

    a0, a1 = im.sym.get("___xc_a"), im.sym.get("___xc_z")
    if a0 is None or a1 is None or a1 <= a0:
        return _ok(True, "no .CRT$XCU bounds in map", [])
    dsec = next(
        (
            (
                im.base + s.VirtualAddress,
                im.base + s.VirtualAddress + s.Misc_VirtualSize,
            )
            for s in im.pe.sections
            if s.Name.rstrip(b"\x00") == b".data"
        ),
        None,
    )
    if not dsec:
        return _ok(True, "no .data section", [])
    dlo, dhi = dsec
    rev = defaultdict(list)
    for n, a in im.sym.items():
        rev[a].append(n)
    atexit_va = im.sym.get("_atexit")
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    md.detail = True

    def scan_data_refs(fn_va, max_bytes=128):
        direct, dtor = set(), set()
        last_push = None
        try:
            code = im.img.read(fn_va, max_bytes)
        except ValueError:
            return direct, dtor
        for ins in md.disasm(code, fn_va):
            for op in ins.operands:
                if op.type == 2 and dlo <= op.imm < dhi:
                    direct.add(op.imm)
                elif op.type == 3 and op.mem.base == 0 and dlo <= op.mem.disp < dhi:
                    direct.add(op.mem.disp)
            if ins.mnemonic == "push" and ins.operands and ins.operands[0].type == 2:
                last_push = ins.operands[0].imm
            elif (
                atexit_va is not None
                and ins.mnemonic == "call"
                and ins.operands
                and ins.operands[0].type == 2
                and ins.operands[0].imm == atexit_va
                and last_push is not None
            ):
                try:
                    dcode = im.img.read(last_push, 64)
                except ValueError:
                    dcode = b""
                for ins2 in md.disasm(dcode, last_push):
                    for op2 in ins2.operands:
                        if op2.type == 2 and dlo <= op2.imm < dhi:
                            dtor.add(op2.imm)
                        elif (
                            op2.type == 3
                            and op2.mem.base == 0
                            and dlo <= op2.mem.disp < dhi
                        ):
                            dtor.add(op2.mem.disp)
                    if ins2.mnemonic in ("ret", "int3", "jmp"):
                        break
            if ins.mnemonic in ("ret", "int3"):
                break
        return direct, dtor

    dao_direct, dao_dtor = {}, {}
    ours_entries = []
    total = 0
    for slot in range(a0, a1, 4):
        fn = im.dword(slot)
        if not fn:
            continue
        total += 1
        ns = rev.get(fn, [])
        direct, dtor = scan_data_refs(fn)
        if any(n.startswith("__dao_") for n in ns):
            label = next(n for n in ns if n.startswith("__dao_"))
            for g in direct:
                dao_direct.setdefault(g, label)
            for g in dtor:
                dao_dtor.setdefault(g, label)
        else:
            ours_entries.append((fn, ns[0] if ns else "0x%08X" % fn, direct, dtor))

    errors = []
    for fn, label, direct, dtor in ours_entries:
        errors.extend(
            "double-init 0x%08X (%s): %s (0x%08X) and %s"
            % (g, ",".join(rev.get(g, [])[:2]), label, fn, dao_direct[g])
            for g in sorted(direct)
            if g in dao_direct
        )
        errors.extend(
            "double-atexit 0x%08X (%s): %s (0x%08X) and %s"
            % (g, ",".join(rev.get(g, [])[:2]), label, fn, dao_dtor[g])
            for g in sorted(dtor)
            if g in dao_dtor and g not in dao_direct
        )
    return _ok(
        not errors,
        "%d .CRT$XCU entries (%d kept custom) checked; %d double-init/atexit collisions"
        % (total, len(ours_entries), len(errors)),
        errors[:100],
    )


def audit_template_bindings(im, ctx=None):
    """Fail if any template symbol was bound via stripped alias_table name, or if any Multithreading::SynchSafePointer<T>
    method in the linked image uses a vbptr offset that disagrees with other methods of T or with T's known vbptr
    family (+0x30 for MaterialShader/MaterialVertexShader/MaterialPixelShader; +4 for all other targets)."""
    import re

    import capstone

    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    errors = []

    stripped_hits = 0
    if ctx is not None and "sources" in ctx:
        for src, refs in ctx["sources"].items():
            for sym, how in refs.items():
                if "?$" in sym and how in (
                    "alias: library name",
                    "alias: overload by parameters",
                ):
                    stripped_hits += 1
                    errors.append(
                        "stripped-template alias in %s: %s (%s)" % (src, sym, how)
                    )

    pat = re.compile(
        r"^(?:\?[^@]+@|\?\?[0148])\?\$SynchSafePointer@(.+?)@Multithreading@@"
    )
    by_t = defaultdict(dict)
    checked = 0
    for sym, va in im.sym.items():
        m = pat.match(sym)
        if not m or "?Get@" in sym or sym.startswith("??8"):
            continue
        tname = m.group(1)
        try:
            code = im.img.read(va, 0x90)
        except ValueError:
            continue
        offs = set()
        for ins in md.disasm(code, va):
            if ins.mnemonic == "lea" and ins.op_str.startswith("ecx, ["):
                om = re.search(r"\+\s*(0x[0-9a-fA-F]+|\d+)\]", ins.op_str)
                offs.add(int(om.group(1), 0) if om else 0)
            elif ins.mnemonic in ("ret", "int3"):
                break
        if offs:
            checked += 1
            by_t[tname][sym] = (va, sorted(offs))

    shader_ts = {
        "VMaterialShader@Graphics@@",
        "VMaterialVertexShader@Graphics@@",
        "VMaterialPixelShader@Graphics@@",
    }
    for tname, methods in sorted(by_t.items()):
        want = 0x30 if tname in shader_ts else 4
        all_offs = {o for _va, ol in methods.values() for o in ol}
        if len(all_offs) > 1 or any(o != want for o in all_offs):
            for sym, (va, ol) in sorted(methods.items()):
                if any(o != want for o in ol):
                    errors.append(
                        "SynchSafePointer<%s> vbptr mismatch: 0x%08X %s uses %s (expected 0x%X)"
                        % (tname, va, sym, [hex(o) for o in ol], want)
                    )
    return _ok(
        not errors,
        "%d SynchSafePointer<T> methods across %d types checked; %d stripped-template aliases, %d vbptr errors"
        % (checked, len(by_t), stripped_hits, len(errors) - stripped_hits),
        errors[:100],
    )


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
        string_literals=audit_string_literals(im, exe, plan),
        writable_globals=audit_writable_globals(im, exe, plan),
        sse_alignment=audit_sse_alignment(im),
        double_initializers=audit_double_initializers(im),
        template_bindings=audit_template_bindings(im, ctx),
        relocations=audit_relocations(im),
        tls=audit_tls(im, exe, plan),
        resources=audit_resources(im, exe),
        loader=audit_loader(im, exe, plan),
    )
