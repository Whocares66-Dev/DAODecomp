#!/usr/bin/env python3
"""Write the work packet for one function: everything needed to write C++ that compiles to its bytes.

usage: python tools/packet.py 0x00401030 [--out scratch/0x00401030]     writes packet.md and candidate.cpp there
       python tools/packet.py --class Eclipse::DAThreadManager            prints a class skeleton only

The packet holds: the function's name, size, subsystem and what readers wrote about it; its read signature; the
original instructions (symbolized); Ghidra's decompile; every callee and global it references, with a declaration
to copy; the skeleton of its class and every base (vtable slot order, known fields); and already-matched source of
other functions of the same class.
"""

import os
import argparse
import functools
import json
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import daodb  # noqa: E402

PRIMS = {
    "int",
    "unsigned int",
    "uint",
    "short",
    "unsigned short",
    "ushort",
    "char",
    "unsigned char",
    "uchar",
    "byte",
    "bool",
    "float",
    "double",
    "long",
    "unsigned long",
    "ulong",
    "wchar_t",
    "void*",
    "void *",
    "undefined4",
    "undefined2",
    "undefined1",
    "dword",
    "word",
    "int*",
    "float*",
    "char*",
    "wchar_t*",
    "unsigned __int64",
    "__int64",
    "longlong",
    "ulonglong",
}
FIXTYPE = {
    "uint": "unsigned int",
    "ushort": "unsigned short",
    "uchar": "unsigned char",
    "byte": "unsigned char",
    "ulong": "unsigned long",
    "undefined4": "int",
    "undefined2": "short",
    "undefined1": "char",
    "dword": "unsigned int",
    "word": "unsigned short",
    "longlong": "__int64",
    "ulonglong": "unsigned __int64",
    "undefined": "char",
    "undefined8": "__int64",
    "void *": "void*",
}


def signature(address):
    for what, value, why in daodb.fixes().get(address, []):
        if what == "signature":
            return value, why
    return None, None


def convention(address):
    for what, value, _why in daodb.fixes().get(address, []):
        if what == "convention":
            return value
    return None


def split_sig(sig):
    """'void* __thiscall f(void* this, unsigned int flags)' -> ('void*', '__thiscall', ['unsigned int flags'])"""
    m = re.match(
        r"\s*(.*?)\s*(__thiscall|__cdecl|__stdcall|__fastcall)\s+\w+\s*\((.*)\)\s*$",
        sig,
    )
    if not m:
        return None
    ret, conv, params = m.groups()
    ps = [
        p.strip()
        for p in re.split(r",(?![^<]*>)", params)
        if p.strip() and p.strip() != "void"
    ]
    if conv == "__thiscall" and ps and re.search(r"\bthis$", ps[0]):
        ps = ps[1:]

    def fix(t):
        for k, v in FIXTYPE.items():
            t = re.sub(r"\b%s\b" % re.escape(k), v, t)
        return t

    return fix(ret), conv, [fix(p) for p in ps]


def short(name):
    name = re.sub(
        r"[(][^()]*[)]$", "", name
    )  # drop a parameter list some library names carry
    return daodb.strip_templates(name).split("::")[-1]


def method_decl(address, name, virtual=False):
    sig, why = signature(address)
    base = short(name)
    if "deleting destructor" in name:
        return None
    sp = split_sig(sig) if sig else None
    if sp:
        ret, conv, ps = sp
        if base.startswith("~"):
            return "%s%s();" % ("virtual " if virtual else "", base)
        cv = "" if conv == "__thiscall" else conv + " "
        return "%s%s %s%s(%s);" % (
            "virtual " if virtual else "",
            ret,
            cv,
            base,
            ", ".join(ps),
        )
    if base.startswith("~"):
        return "%s%s();" % ("virtual " if virtual else "", base)
    return "%s/*?*/ void %s(/* signature not read: see the disassembly */);" % (
        "virtual " if virtual else "",
        base,
    )


PURECALL = 0x008E17D6


@functools.lru_cache(None)
def slot_names():
    """(declaring class, slot) -> (a real name some class gives that slot, its address): names pure and stub slots."""
    cache = daodb.REPO / "build" / "out" / "slot_names.json"
    newest = max(p.stat().st_mtime for p in daodb.VTABLES.glob("*.json"))
    if cache.exists() and cache.stat().st_mtime > newest:
        return {
            tuple(json.loads(k)): tuple(v)
            for k, v in json.loads(cache.read_text()).items()
        }
    idx = {}
    for p in daodb.VTABLES.glob("*.json"):
        for t in json.loads(p.read_text(encoding="utf-8"))["value"].get("vftables", []):
            for sl in t["slots"]:
                n = sl["name"] or ""
                if (
                    not n
                    or n.startswith(("FUN_", "Stub::", "_purecall"))
                    or "deleting destructor" in n
                ):
                    continue
                idx.setdefault(
                    (sl.get("declared"), sl["slot"]), (n, int(sl["function"], 16))
                )
    cache.parent.mkdir(parents=True, exist_ok=True)
    cache.write_text(json.dumps({json.dumps(list(k)): list(v) for k, v in idx.items()}))
    return idx


def is_vptr(row):
    """structs.csv lists the vftable pointer as a field; in C++ the compiler adds it, so never declare it."""
    return (
        row["field"].lower() in ("vptr", "vftable", "vtable", "vfptr", "__vftable")
        or "vftable" in row["type"].lower()
    )


def class_skeleton(cls, seen=None, out=None):
    """C++ declarations for cls and its bases, bases first."""
    seen = set() if seen is None else seen
    out = [] if out is None else out
    if cls in seen:
        return out
    seen.add(cls)
    rec = daodb.vtable_record(cls)
    v = rec["value"] if rec else {"bases": [], "vftables": []}
    direct = [b for b in v.get("bases", []) if b.get("direct")]
    for b in direct:
        class_skeleton(b["class"], seen, out)
    lines = []
    ns = cls.split("::")[:-1]
    name = cls.split("::")[-1]
    if "<" in cls:
        out.append(
            "// %s: a template instance; declare it by hand if you need it\n" % cls
        )
        return out
    lines += ["namespace %s {" % n for n in ns]
    bases = ", ".join("public " + b["class"] for b in direct)
    lines.append("class %s%s {" % (name, " : " + bases if bases else ""))
    lines.append("public:")
    # New virtuals (declared here) in slot order: their order is the vftable's layout. Then overrides, from every
    # table (an override of a secondary base's virtual is in that base's table, not the primary one).
    new_lines, over_lines, done = [], [], set()
    for t in v.get("vftables", []):
        for s in t["slots"]:
            here_decl, here_def = s.get("declared") == cls, s.get("defined") == cls
            if not (here_decl or here_def):
                continue
            fname, fn = s["name"] or "", int(s["function"], 16)
            pure = fn == PURECALL or fname in ("_purecall", "__purecall")
            note = ""
            if "deleting destructor" in fname:
                d, key = "virtual ~%s();" % name, "~"
            elif (
                fname
                and not fname.startswith(("FUN_", "Stub::"))
                and not pure
                and fname.split("::")[-2:-1] == [name]
            ):
                d, key = method_decl(fn, fname, virtual=True), short(fname)
            else:
                alt = slot_names().get((s.get("declared"), s["slot"]))
                if alt:
                    d, key = method_decl(alt[1], alt[0], virtual=True), short(alt[0])
                    note = " named after its override %s at 0x%08X;" % (alt[0], alt[1])
                else:
                    d, key = (
                        "virtual void vf%02X();" % int(s["offset"], 16),
                        "vf%d" % s["slot"],
                    )
                    note = " no name known (%s);" % (fname or "unnamed")
                if pure:
                    d = d.rstrip(";") + " = 0;"
                    note = " pure virtual;" + note
            key = (
                (
                    here_decl,
                    s["slot"]
                    if here_decl
                    else d.split("(")[0] + str(t.get("extends")) + str(s["slot"]),
                )
                if key != "~"
                else "~"
            )
            if key in done:
                continue
            done.add(key)
            where = "slot %d (+%s) of the table for %s" % (
                s["slot"],
                s["offset"],
                t.get("extends") or cls,
            )
            if here_decl:
                new_lines.append(
                    "    %s  // new: %s at 0x%08X;%s" % (d, where, fn, note)
                )
            else:
                over_lines.append("    %s  // override: %s;%s" % (d, where, note))
    lines += new_lines + over_lines
    rows = daodb.structs().get(cls, [])
    fields = sorted(
        [r for r in rows if r["field"] != "sizeof" and not is_vptr(r)],
        key=lambda r: int(r["offset"], 16),
    )
    size = next((r["size"] for r in rows if r["field"] == "sizeof"), None)
    if fields:
        lines.append(
            "    // fields read from the code (DAOAddressLibrary data/structs.csv); offsets from the object start"
        )
        for r in fields:
            lines.append(
                "    // +%s %s %s (%s bytes)"
                % (r["offset"], r["type"], r["field"], r["size"])
            )
    if size:
        lines.append("    // sizeof = %s" % size)
    lines.append("};")
    lines += ["}" for _ in ns]
    out.append("\n".join(lines) + "\n")
    return out


def stack_args(address):
    """What the callee's own returns say about its stack arguments."""
    f = daodb.facts(address) or {}
    rets = set(
        re.findall(
            r": RET(?: (0x[0-9a-f]+))?\s*$", f.get("disassembly", ""), re.M | re.I
        )
    )
    if not rets:
        return "its returns are not known (a tail jump?)"
    sizes = sorted({int(r, 16) if r else 0 for r in rets})
    if sizes == [0]:
        return "ends with plain ret: no stack arguments, or __cdecl (the caller adds esp after the call)"
    return (
        "ends with ret %s: it takes %s bytes of stack arguments (%s int/pointer-sized)"
        % ("/".join(hex(s) for s in sizes), sizes[-1], sizes[-1] // 4)
    )


def callee_decl(address, name):
    if not name or name.startswith(("FUN_", "thunk_FUN_")):
        sp = split_sig(signature(address)[0] or "") if signature(address)[0] else None
        conv = (sp[1] if sp else convention(address)) or "?"
        return (
            "// unnamed: name it FUN_%08X (a free function, or a method of the class `this` is) — convention %s"
            % (address, conv)
        )
    parts = daodb.strip_templates(name).split("::")
    d = method_decl(address, name)
    sig = signature(address)[0]
    sp = split_sig(sig) if sig else None
    owner = "::".join(parts[:-1])
    if sp and sp[1] != "__thiscall":
        return "%s  // free or static function in %s" % (d, owner or "global scope")
    return "%s  // member of %s" % (d, owner or "?")


def matched_neighbours(cls, method=""):
    """Source of matched functions of the same class, then of the same method name in other classes, from src/."""
    files = daodb.src_files()
    key = cls.replace("::", "_")
    same_class = [p for p in files if key and "_" + key + "_" in p.name]
    same_method = [
        p
        for p in files
        if method and p.stem.endswith("_" + method) and p not in same_class
    ]
    return (same_class[:2] + same_method[:2])[:3]


def literal_text(pe, a):
    """The string at a, if one is there: L"..." (UTF-16) or "..." (8-bit)."""
    try:
        raw = pe.read(a, 256)
    except ValueError:
        return ""
    w = raw.decode("utf-16-le", errors="replace").split(chr(0))[0]
    if len(w) >= 2 and all(32 <= ord(c) < 127 for c in w):
        return 'L"%s"' % w.replace(chr(92), chr(92) * 2)
    n = raw.split(bytes(1))[0]
    if len(n) >= 2 and all(32 <= c < 127 for c in n):
        return '"%s"' % n.decode().replace(chr(92), chr(92) * 2)
    if pe.section_of(a) == ".rdata":
        import struct

        (d,) = struct.unpack_from("<d", raw)
        (f,) = struct.unpack_from("<f", raw)
        return (
            "as double %r, as float %r, as int %d (read from the exe; write constants exactly)"
            % (d, f, struct.unpack_from("<i", raw)[0])
        )
    return ""


def body_section(pe, address, spans, names):
    from daocheck import disasm, symbolize
    from function_body import main_size, Span

    size = main_size(spans)
    md = ["\n## Original instructions\n"]
    if not spans:
        md.append("Extent unknown. Showing 64 bytes at entry.")
        spans = [Span(address, address + 64, "ordinary code", "preview")]
    else:
        md.append(
            "Checker main comparison: %d bytes at 0x%08X, including internal padding and tables. "
            "Out-of-line ranges are listed separately." % (size, address)
        )
    for s in spans:
        md.append(
            "\n### 0x%08X..0x%08X (%d bytes), %s - %s [%s]\n"
            % (
                s.start,
                s.end - 1,
                s.size,
                s.kind,
                s.evidence,
                "main" if s.main else "outside main",
            )
        )
        if s.kind == "separate entry":
            continue
        data = pe.read(s.start, s.size)
        md.append("```")
        if s.kind == "switch index table":
            md.extend(
                "0x%08X  %s"
                % (s.start + off, " ".join(str(n) for n in data[off : off + 16]))
                for off in range(0, s.size, 16)
            )
        elif s.kind == "jump table":
            md.extend(
                "0x%08X  -> 0x%08X"
                % (s.start + off, int.from_bytes(data[off : off + 4], "little"))
                for off in range(0, s.size, 4)
            )
        else:
            for off, n, t in disasm(data, s.start):
                md.append(
                    "0x%08X (%+#x)  %-24s %s"
                    % (
                        s.start + off,
                        s.start + off - address,
                        data[off : off + n][:8].hex(" "),
                        symbolize(t, names),
                    )
                )
        md.append("```")
    return md


def build(address):
    t = daodb.table().get(address, {})
    name = t.get("name") or "FUN_%08X" % address
    f = daodb.facts(address) or {}
    sub = daodb.subsystem(address)
    cls = (
        "::".join(daodb.strip_templates(name).split("::")[:-1]) if "::" in name else ""
    )
    sig, why = signature(address)
    from coff import Pe

    pe = Pe(daodb.EXE)
    import function_body

    spans = function_body.body(pe, address, f)
    size = function_body.main_size(spans)
    code = pe.read(address, size or 64)
    names = {a: x["name"] for a, x in daodb.table().items() if x["name"]}
    md = []
    md.append("# 0x%08X %s\n" % (address, name))
    md.append(
        "- size: %s bytes; subsystem: %s; address-library ID %s"
        % (size, sub, t.get("id"))
    )
    if t.get("comment"):
        md.append("- what readers found: %s" % t["comment"])
    md.append(
        "- read signature: `%s`%s" % (sig, " (evidence: %s)" % why if why else "")
        if sig
        else "- signature: not read; Ghidra guessed it (see decompile), trust the disassembly"
    )
    regs = next(
        (v for w, v, _ in daodb.fixes().get(address, []) if w == "registers"), None
    )
    if regs:
        rs, _, st = regs.partition("|")
        md.append(
            "- register arguments (read in the code and loaded by every caller; addr-lib-agent tools/regargs.py): "
            '`%s`%s (AGENTS.md: "A custom calling convention ... is NOT link-time code generation" says what to do)'
            % (
                rs,
                (
                    ", then %s bytes of stack (%s)"
                    % (
                        int(st.rstrip("c")),
                        "the callers pop it" if st.endswith("c") else "it pops them",
                    )
                )
                if st
                else "",
            )
            if rs != "ecx"
            else "- `ecx` is its first argument (addr-lib-agent tools/regargs.py): a member function (`this`) or `__fastcall`%s"
            % (", with %s bytes of stack" % int(st.rstrip("c")) if st else "")
        )
    callee_regs = []
    for c in f.get("callees", []) or []:
        try:
            ca = int(c["address"], 16)
        except (KeyError, TypeError, ValueError):
            continue
        cr = next(
            (v for w, v, _ in daodb.fixes().get(ca, []) if w == "registers"), None
        )
        if cr and cr.partition("|")[0] != "ecx":
            callee_regs.append("0x%08X %s takes `%s`" % (ca, names.get(ca, ""), cr))
    if callee_regs:
        md.append(
            "- NOTE: callees with a register convention: %s. If this function loads those registers for them "
            "before the call, AGENTS.md's rule on custom calling conventions applies."
            % "; ".join(callee_regs[:6])
        )
    md.extend(body_section(pe, address, spans, names))
    if f.get("decompile"):
        dec = f["decompile"]
        dec = (
            dec[dec.find("\n\n", dec.find("Decompiled")) + 2 :]
            if "Decompiled" in dec
            else dec
        )
        md.append(
            "\n## Ghidra decompile (a hint, not the truth: types and argument counts may be wrong)\n"
        )
        md.append("```c\n" + dec.strip() + "\n```")
    import packet_extras  # the 2026-11-20 experiment: half the functions (group B) get the extra context

    ab = packet_extras.ab3_group(
        address
    )  # A: plain; B: stack map, inline candidates; C: neighbours, near twins
    if ab == "B" and (size or 0) >= 100:
        try:
            md.append(packet_extras.stack_map(code, address))
        except Exception:
            pass
    if f.get("callees"):
        md.append(
            "\n## Functions it calls (declare these; the checker verifies every call target)\n"
        )
        md.append(
            "A callee named `Stub::...` is folded code (many identical functions share it): call the function the source most likely called there; any name is accepted.\n"
        )
        md.append(
            "The declarations below are only as good as their source: a signature marked `/*?*/` was not read, and even a read one can be wrong. "
            "Count the `push`es before each `call` in the original: that is the number of stack arguments (`ecx` set right before = `this`). Fix the declaration to match.\n"
        )
        md.append("```cpp")
        for c in f["callees"]:
            if c.get("external"):
                md.append(
                    "// import %s: #include <windows.h> (or the CRT header) and call it by name"
                    % c["name"]
                )
                continue
            a = int(c["address"], 16)
            nm = daodb.table().get(a, {}).get("name") or c.get("name") or ""
            md.append(
                "// 0x%08X %s%s; %s"
                % (a, nm, " (via thunk)" if c.get("via_thunk") else "", stack_args(a))
            )
            md.append(callee_decl(a, nm))
        md.append("```")
    # globals referenced: absolute addresses outside .text
    glob = sorted(
        {
            int(x, 16)
            for x in re.findall(r"0x[0-9a-f]{6,8}", "\n".join(md))
            if pe.section_of(int(x, 16)) not in (None, ".text")
        }
    )
    if glob:
        md.append("\n## Data it references\n")
        for g in glob:
            gt = daodb.table().get(g, {})
            md.append(
                "- 0x%08X %s %s%s"
                % (
                    g,
                    gt.get("name", ""),
                    literal_text(pe, g),
                    (" — " + gt["comment"][:600]) if gt.get("comment") else "",
                )
            )
    body = "\n".join(md)
    short_name = name.split("::")[-1]
    needs_vtable = (
        re.search(r"call dword ptr \[e[a-z]{2}( \+ 0x[0-9a-f]+)?\]", body)
        or "vftable" in body
        or cls.split("::")[-1] == short_name
        or short_name.startswith("~")
    )
    if cls and needs_vtable:
        md.append("\n## The class as the exe shows it (RTTI vftable and structs.csv)\n")
        md.append(
            "Reference for the class's header in include/, not for your file (AGENTS.md: \"Headers, never "
            "stand-ins\"); its virtual functions are in the exe's slot order.\n"
        )
        md.append("```cpp\n" + "\n".join(class_skeleton(cls)) + "```")
    elif cls:
        used = {int(x, 16) for x in re.findall(r"\+ (0x[0-9a-f]+)\]", body)}
        rows = [
            r
            for r in daodb.structs().get(cls, [])
            if int(r["offset"], 16) in used and not is_vptr(r)
        ]
        if rows:
            md.append("\n## Known fields of %s (data/structs.csv)\n" % cls)
            md.extend(
                "- +%s %s %s (%s bytes)"
                % (r["offset"], r["type"], r["field"], r["size"])
                for r in sorted(rows, key=lambda r: int(r["offset"], 16))
            )
        md.append(
            chr(10)
            + '%s comes from its header (AGENTS.md: "Headers, never stand-ins"). Its virtual layout: '
            "`python tools/packet.py --class %s`." % (cls, cls)
        )
    # the class as everything matched proves it, merged (tools/classview.py)
    try:
        import classview

        merged = classview.packet_section(
            cls,
            "\n".join(md),
            [
                int(c["address"], 16)
                for c in f.get("callees", [])
                if not c.get("external")
            ],
        )
    except Exception:
        merged = ""
    if merged:
        md.append(merged)
    # what matched code already proves: this class's declaration and methods, and the callees' exact definitions
    import classdb

    callee_addrs = [
        int(c["address"], 16) for c in f.get("callees", []) if not c.get("external")
    ]
    ctx = classdb.context_section(cls, callee_addrs)
    try:  # verified class headers first: what consolidation proved replaces any stand-in
        hs = packet_extras.header_section(
            cls,
            [daodb.table().get(ca, {}).get("name") or "" for ca in callee_addrs],
            daodb,
        )
        if (
            hs and packet_extras.header_group(address) == "show"
        ):  # the headers experiment: half see them
            md.append(hs)
    except Exception:
        pass
    if ctx:
        md.append(ctx)
    if ab == "B":
        try:
            ccls = []
            for ca in callee_addrs:
                cn = daodb.table().get(ca, {}).get("name") or ""
                if "::" in cn:
                    ccls.append("::".join(daodb.strip_templates(cn).split("::")[:-1]))
            inl = packet_extras.inline_candidates(cls, ccls, daodb, classdb)
            if inl:
                md.append(inl)
        except Exception:
            pass
    if ab == "C":
        try:
            nb_exe = packet_extras.neighbours(address, daodb, classdb)
            if nb_exe:
                md.append(nb_exe)
            import shapes as _shapes

            nt = packet_extras.near_twins(address, _shapes)
            if nt:
                md.append(nt)
        except Exception:
            pass
    log = daodb.REPO / "build" / "attempts.jsonl"
    if log.exists():
        prior = [
            json.loads(line)
            for line in log.read_text(encoding="utf-8").splitlines()
            if ("0x%08X" % address) in line
        ]
        if prior:
            md.append("\n## Earlier attempts (hypotheses, not facts)\n")
            md.extend(
                "- %s, %s, score %s after %s checks: %s"
                % (r["result"], r["model"], r["score"], r["checks"], r["notes"])
                for r in prior
            )
    best = daodb.REPO / "build" / "attempts" / ("0x%08X.cpp" % address)
    if best.exists():
        md.append(
            "\n## Closest earlier attempt\n\n```cpp\n%s\n```"
            % best.read_text(errors="replace")
        )
    import attempt_store

    ranked = best.with_suffix("")
    records = (
        json.loads((ranked / "ranked.json").read_bytes())
        if (ranked / "ranked.json").is_file()
        else {}
    )
    seen_bundles = set()
    for key in ("structural", "numeric"):
        rec = records.get(key)
        if not rec or rec["bundle"] in seen_bundles:
            continue
        seen_bundles.add(rec["bundle"])
        saved = attempt_store.load_bundle(ranked / (rec["bundle"] + ".json"))
        md.append("\n## Archived %s attempt (score %d)\n" % (key, rec["score"]))
        md.append(
            "Replay with `python tools/daocheck.py build/attempts/0x%08X/%s.json --json`."
            % (address, rec["bundle"])
        )
        source = (
            saved["source"].encode("utf8", "surrogateescape").decode("utf8", "replace")
        )
        md.append("```cpp\n" + source + "\n```")
    try:  # a matched function with exactly this instruction shape: most likely the same code with other names/types
        import shapes

        tw = shapes.twins(address, limit=1)
    except Exception:
        tw = []
    if tw:
        md.append(
            "\n## Same instruction shape, already matched (start from this file)\n"
        )
        md.append(
            "This function compiles to the same instructions as the one below, apart from constants and addresses: "
            "it is most likely the same source with other names, types or field offsets. Copy it, change the "
            "annotation address, the names (this function, its class, its callees and globals: the packet's "
            "names above) and any offsets or constants that differ, and check.\n"
        )
        try:
            md.append(
                "### %s\n```cpp\n%s\n```"
                % (tw[0].relative_to(daodb.REPO).as_posix(), tw[0].read_text())
            )
        except OSError:
            pass
    nb = matched_neighbours(cls, re.sub(r"[^A-Za-z0-9_]", "_", short(name)))
    if nb:
        md.append(
            "\n## Already matched: same class or same method name (reuse their declarations and shape)\n"
        )
        for p in nb:
            try:
                md.append(
                    "### %s\n```cpp\n%s\n```"
                    % (p.relative_to(daodb.REPO).as_posix(), p.read_text())
                )
            except OSError:
                pass  # removed meanwhile (sent back for a rename)
    return name, cls, "\n".join(md) + "\n"


def candidate(address, name, cls):
    text = _candidate(address, name, cls)
    sub = daodb.subsystem(address)
    if sub == "ThirdParty:CRT" or (
        sub == "ThirdParty:STL" and 0x008E0000 <= address < 0x00910000
    ):
        # the C runtime and its C++ library were built for size (tools/flagsearch.py, 2026-11-21)
        text = "// FLAGS: /O1 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR\n" + text
    return text


def _candidate(address, name, cls):
    if name.startswith(("std::", "stdext::")):
        return (
            "// Candidate for 0x%08X %s. Check: python tools/job_daocheck.py <this file>\n"
            '// A standard-library function: see AGENTS.md, "Standard-library functions". Include the real\n'
            "// header, declare the element type, instantiate, and keep the name after the address below.\n\n"
            "// FUNCTION: 0x%08X %s\n"
            % (address, name, address, name.replace("<?>", "<T>"))
        )
    return (
        "// Candidate for 0x%08X %s. Check: python tools/job_daocheck.py <this file>\n"
        "// #include the class headers (include/); never declare a class here (AGENTS.md: Headers, never stand-ins).\n"
        "// Callee and global declarations it needs go above, then the function.\n\n"
        "// FUNCTION: 0x%08X\n" % (address, name, address)
    )


def main():
    ap = argparse.ArgumentParser(
        description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter
    )
    ap.add_argument("address", nargs="?")
    ap.add_argument("--out")
    ap.add_argument("--class", dest="cls")
    a = ap.parse_args()
    if a.cls:
        print("\n".join(class_skeleton(a.cls)))
        return 0
    address = int(a.address, 16)
    name, cls, md = build(address)
    out = Path(a.out or daodb.REPO / "scratch" / ("0x%08X" % address))
    out.mkdir(parents=True, exist_ok=True)
    import class_edits
    from drive_jobs import read

    state = daodb.REPO / "build/work-packets" / ("0x%08X" % address)
    delivered = read(state / "delivered-bases.json")
    if os.environ.get("DAO_CLASS_BASES"):
        delivered = read(Path(os.environ["DAO_CLASS_BASES"]))
    local = out.resolve() == (daodb.REPO / "scratch" / ("0x%08X" % address)).resolve()
    pinned = read(state / "class-bases.json") if local else None
    retry = read(state / "retry-edits.json") if local else None
    import attempt_store
    from daocheck import source_flags

    cand = out / "candidate.cpp"
    starter = candidate(address, name, cls)
    fresh = (
        not cand.exists()
        or cand.read_text(encoding="utf8", errors="replace") == starter
    )
    seed = (
        attempt_store.selected(
            daodb.REPO / "build/attempts" / ("0x%08X" % address), "structural"
        )
        if local and fresh
        else None
    )
    if seed:
        review = attempt_store.review_status(daodb.REPO, address, seed)
        if review["status"] == "rejected":
            md += (
                "\nThe structural candidate has a rejected class proposal. "
                + review["diagnostic"]
                + "\n"
            )
            seed = None
    restored = read(out / ".restored-proposal.json")
    if pinned is not None and retry == restored:
        bases = pinned
    else:
        bases = (
            delivered
            if delivered is not None
            else class_edits.function_bases(daodb.REPO, "0x%08X" % address)
        )
    if seed:
        # A new seed owns its changes. Rebase those against the pinned checkout
        # using the same conflict handling as an ordinary class-edit retry.
        prior = seed["changes"]
        catalog = (
            {
                p
                for pair in class_edits.jobs.verified(daodb.REPO).values()
                for p in pair.values()
            }
            if prior
            else set()
        )
        for rel in prior.keys() & catalog:
            bases.setdefault(rel, (daodb.REPO / rel).read_bytes().decode("utf8"))
        if bases:
            class_edits.checkout(out, bases)
        md += class_edits.restore(out, bases, prior)
        if retry:
            class_edits.jobs.put(
                out / ".restored-proposal.json", class_edits.encode(retry)
            )
    elif retry and retry != restored:
        prior = class_edits.read_archive(daodb.REPO, retry)
        if delivered is None:
            verified = {
                p
                for files in class_edits.jobs.verified(daodb.REPO).values()
                for p in files.values()
            }
            bases.update(
                {
                    p: (daodb.REPO / p).read_bytes().decode("utf-8")
                    for p in prior["changes"]
                    if p in verified
                }
            )
        class_edits.checkout(out, bases)
        md += class_edits.restore(out, bases, prior["changes"])
        class_edits.jobs.put(out / ".restored-proposal.json", class_edits.encode(retry))
    if bases:
        class_edits.checkout(out, bases)
        md += (
            "\n## Editable verified class files\n\n"
            + "\n".join("- " + p for p in bases)
            + "\n"
        )
    if local and (bases or pinned):
        class_edits.jobs.put(state / "class-bases.json", class_edits.encode(bases))
    (out / "packet.md").write_text(md, encoding="utf-8")
    if seed:
        content = seed["source"].encode("utf8", "surrogateescape")
        cand.write_bytes(content)
        if source_flags(cand) != seed["flags"]:
            cand.write_bytes(b"// FLAGS: " + seed["flags"].encode() + b"\n" + content)
    elif not cand.exists():
        cand.write_text(starter, encoding="utf8")
    print("wrote %s and %s" % (out / "packet.md", cand))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
