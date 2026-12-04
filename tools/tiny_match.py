#!/usr/bin/env python3
"""Match the tiny open functions (under 8 bytes) without a model: read the instructions, generate the C++, check, file.

usage: python tools/tiny_match.py [--limit N] [--only 0xADDR ...] [--dry] [--jobs 4] [--retry] [--max-size 8]
                                  [--pattern SUBSTRING]

Each function's bytes are classified (getter at [ecx+N], float getter, lea, constant, global, tail call, vftable setter,
...). The name decides the form: Class::Method is a member (a stand-in class with padding so the field lands at +N),
Class::Class / Class::~Class a constructor / destructor, anything else a free function. A few candidate forms are tried in
order, the first MATCH is filed through tools/accept.py (claim build/claims/<addr> first, as twin_adapt does).
Every address gets one line in scratch/tiny/results.jsonl (address, name, pattern, status, form, reason); addresses
already there are skipped unless --retry. --dry checks but files nothing. --pattern keeps only functions whose
classified pattern contains the substring (get-dword, get-float, get-byte, lea-field, const-addr, get-global, tail-call,
deref-tail, vftable-set, store-imm, ...).
"""

import argparse
import concurrent.futures as cf
import json
import re
import subprocess
import sys
import threading
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import daodb  # noqa: E402
import next as nx  # noqa: E402
from coff import Pe  # noqa: E402
import capstone  # noqa: E402

REPO = daodb.REPO
RESULTS = REPO / "scratch" / "tiny" / "results.jsonl"
LOCK = threading.Lock()
MD = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
_PE_CACHE = {}
HEX = r"(?:0x[0-9a-f]+|\d+)"


def pe():
    obj = _PE_CACHE.get("pe")
    if obj is None:
        obj = Pe(str(daodb.EXE))
        _PE_CACHE["pe"] = obj
    return obj


def disasm(addr, size):
    return [
        (i.mnemonic, [x.strip() for x in i.op_str.split(",")] if i.op_str else [])
        for i in MD.disasm(pe().read(addr, size), addr)
    ]


def in_image(v):
    try:
        return pe().section_of(v) is not None
    except Exception:  # noqa: BLE001
        return False


def tname(addr):
    return (daodb.table().get(addr) or {}).get("name") or ""


def fun_name(addr):
    return tname(addr) or "FUN_%08x" % addr


def callee_ret(addr):
    """Bytes the callee pops (from its first ret), or None when unknown."""
    try:
        data = pe().read(addr, 0x200)
    except Exception:  # noqa: BLE001
        return None
    for i in MD.disasm(data, addr):
        if i.mnemonic == "ret":
            return int(i.op_str, 0) if i.op_str else 0
    return None


def callee_uses_ecx(addr):
    """True when the callee reads ecx before writing it (a this-in-ecx function)."""
    try:
        data = pe().read(addr, 0x40)
    except Exception:  # noqa: BLE001
        return False
    for i in MD.disasm(data, addr):
        if i.mnemonic in ("ret", "jmp", "call"):
            return False
        ops = [x.strip() for x in i.op_str.split(",")]
        if i.mnemonic in ("mov", "lea", "movzx", "pop") and ops[0] in ("ecx", "cl"):
            if len(ops) > 1 and re.search(r"\becx\b", ops[1]):
                return True
            return False
        if i.mnemonic == "xor" and ops[0] == ops[1] == "ecx":
            return False
        if any(re.search(r"\b(ecx|cl|cx)\b", o) for o in ops):
            return True
    return False


# ---------------------------------------------------------------- C++ generation


class Gen:
    """Builds a candidate around a method/function of a (possibly namespaced) class."""

    def __init__(self, addr, name):
        self.addr = addr
        self.name = name
        self.parts = name.split("::")
        self.is_member = len(self.parts) >= 2

    def wrap(self, members, ret, params, body, static=False, pre="", conv="", post=""):
        """members: class text before the method decl (fields). Returns the whole candidate."""
        p = self.parts
        plist = ", ".join(params)
        c = conv + " " if conv else ""
        out = [pre]
        if self.is_member:
            ns, cls = p[:-2], p[-2]
            out += ["namespace %s {" % n for n in ns]
            out.append(
                "class %s {\npublic:\n%s    %s%s %s(%s);\n};"
                % (cls, members, "static " if static else "", ret, p[-1], plist)
            )
            out += ["}"] * len(ns)
            out.append(post)
            out.append("// FUNCTION: 0x%08X" % self.addr)
            out.append("%s %s(%s)\n{\n%s}" % (ret, self.name, plist, body))
        else:
            ns = p[:-1]
            out += ["namespace %s {" % n for n in ns]
            out.append("%s %s%s(%s);" % (ret, c, p[-1], plist))
            out += ["}"] * len(ns)
            out.append(post)
            out.append("// FUNCTION: 0x%08X" % self.addr)
            out.append("%s %s%s(%s)\n{\n%s}" % (ret, c, self.name, plist, body))
        return "\n".join(x for x in out if x) + "\n"


def pad(n):
    return "    char pad0[0x%x];\n" % n if n > 0 else ""


def field(n, typ, nm="f"):
    return pad(n) + "    %s %s;\n" % (typ, nm)


def params_for(k):
    return ["int a%d" % i for i in range(k)]


def getter(g, label, typ, n, ret, args, body="    return f;\n"):
    if g.is_member:
        return [(label, g.wrap(field(n, typ), ret, args, body))]
    # a free function reading through ecx: __fastcall with the object pointer
    pre = "struct Obj {\n%s    %s f;\n};" % (pad(n), typ)
    return [
        (
            label + "/fastcall",
            g.wrap(
                "",
                ret,
                ["Obj* o"] + args,
                body.replace("f;", "o->f;", 1),
                pre=pre,
                conv="__fastcall",
            ),
        )
    ]


def gvariants(g, v, typ):
    """Ways to declare the data at v (library name or DAT_<addr>) as type typ:
    [(label, members, pre, post, local, expr)] for g.wrap and the body."""
    nm = tname(v)
    if not nm:
        nm = "DAT_%08x" % v
    if re.match(r"^[A-Za-z_]\w*$", nm):
        return [("extern", "", "", "extern %s %s;" % (typ, nm), "", nm)]
    if not re.match(r"^[A-Za-z_]\w*(::[A-Za-z_]\w*)+$", nm):
        return []
    q = nm.split("::")
    out = []
    if (
        nm.startswith(g.name + "::") and len(q) == len(g.parts) + 1
    ):  # a function-local static of this function
        out.append(
            ("local-static", "", "", "", "    static %s %s;\n" % (typ, q[-1]), q[-1])
        )
    if (
        g.is_member and q[:-1] == g.parts[:-1]
    ):  # a static member of this function's class
        out.append(
            ("static-member", "    static %s %s;\n" % (typ, q[-1]), "", "", "", q[-1])
        )
    elif (
        len(q) >= 2
        and not (g.is_member and q[:-1] == g.parts[:-1])
        and not (g.is_member and q[-2] == g.parts[-2])
    ):  # a static member of another class
        pre = (
            "".join("namespace %s {\n" % n for n in q[:-2])
            + "class %s {\npublic:\n    static %s %s;\n};\n" % (q[-2], typ, q[-1])
            + "}\n" * len(q[:-2])
        )
        out.append(("static-other", "", pre, "", "", nm))
    return out


def global_forms(g, v, typ, args, addr=False):
    out = []
    for t in dict.fromkeys([typ] + (["void*", "unsigned int"] if typ == "int" else [])):
        for lab, members, pre, post, local, expr in gvariants(g, v, t):
            if addr:
                out.append(
                    (
                        "addr-%s-%s" % (lab, t),
                        g.wrap(
                            members,
                            t + "*",
                            args,
                            local + "    return &%s;\n" % expr,
                            pre=pre,
                            post=post,
                        ),
                    )
                )
            else:
                out.append(
                    (
                        "global-%s-%s" % (lab, t),
                        g.wrap(
                            members,
                            t,
                            args,
                            local + "    return %s;\n" % expr,
                            pre=pre,
                            post=post,
                        ),
                    )
                )
    return out


def const_or_addr(g, v, args):
    out = []
    if v >= 0x400000 and in_image(v):
        try:
            raw = pe().read(v, 0x100)
        except Exception:  # noqa: BLE001
            raw = b""
        m = re.match(rb"([\x20-\x7e\t\r\n]+)\x00", raw)
        w = re.match(rb"((?:[\x20-\x7e]\x00)+)\x00\x00", raw)

        def esc(s):
            return (
                s.replace("\\", "\\\\")
                .replace('"', '\\"')
                .replace("\n", "\\n")
                .replace("\r", "\\r")
                .replace("\t", "\\t")
            )

        if m:
            out.append(
                (
                    "cstr",
                    g.wrap(
                        "",
                        "const char*",
                        args,
                        '    return "%s";\n' % esc(m.group(1).decode("latin-1")),
                    ),
                )
            )
        if w:
            out.append(
                (
                    "wstr",
                    g.wrap(
                        "",
                        "const wchar_t*",
                        args,
                        '    return L"%s";\n' % esc(w.group(1).decode("utf-16le")),
                    ),
                )
            )
        out += global_forms(g, v, "int", args, addr=True)
        out += global_forms(g, v, "char", args, addr=True)
        return "const-addr", out
    out.append(("const-int", g.wrap("", "int", args, "    return %d;\n" % v)))
    out.append(
        ("const-uint", g.wrap("", "unsigned int", args, "    return %du;\n" % v))
    )
    return "const-small", out


def vftable_forms(g, addr):
    p = g.parts
    ns, cls, meth = p[:-2], p[-2], p[-1]
    out = []

    def one(label, decl, definition):
        txt = (
            "".join("namespace %s {\n" % n for n in ns)
            + "class %s {\npublic:\n%s};\n" % (cls, decl)
            + "}\n" * len(ns)
        )
        out.append((label, txt + "// FUNCTION: 0x%08X\n%s\n" % (addr, definition)))

    q = "::".join(p[:-1])
    if meth.startswith("~"):
        one("dtor-virtual", "    virtual ~%s();\n" % cls, "%s::~%s() {}" % (q, cls))
        one(
            "dtor-virtual+vf",
            "    virtual ~%s();\n    virtual void vf();\n" % cls,
            "%s::~%s() {}" % (q, cls),
        )
        one(
            "dtor-nonvirtual+vf",
            "    ~%s();\n    virtual void vf();\n" % cls,
            "%s::~%s() {}" % (q, cls),
        )
    elif meth == cls:
        one(
            "ctor+vf",
            "    %s();\n    virtual void vf();\n" % cls,
            "%s::%s() {}" % (q, cls),
        )
        one(
            "ctor+vdtor",
            "    %s();\n    virtual ~%s();\n" % (cls, cls),
            "%s::%s() {}" % (q, cls),
        )
        one("as-dtor", "    virtual ~%s();\n" % cls, "%s::~%s() {}" % (q, cls))
    return out


def class_decl(cp, plist, ret="int"):
    return (
        "".join("namespace %s {\n" % n for n in cp[:-2])
        + "class %s {\npublic:\n    %s %s(%s);\n};\n" % (cp[-2], ret, cp[-1], plist)
        + "}\n" * len(cp[:-2])
    )


def free_decl(cp, plist, conv):
    c = conv + " " if conv else ""
    return (
        "".join("namespace %s {\n" % n for n in cp[:-1])
        + "int %s%s(%s);\n" % (c, cp[-1], plist)
        + "}\n" * len(cp[:-1])
    )


def tail_forms(g, tgt):
    out = []
    cname = fun_name(tgt)
    cp = cname.split("::")
    cr = callee_ret(tgt)
    ecx = callee_uses_ecx(tgt)
    ks = [cr // 4] if cr else ([0, 1, 2, 3] if cr is None else [0, 1, 2])
    cmem = len(cp) >= 2 and not cname.startswith("FUN_")
    for k in ks:
        args = params_for(k)
        ca = ", ".join("a%d" % i for i in range(k))
        pl = ", ".join(["int"] * k)
        if g.is_member:
            if g.parts[-1].startswith("~") or g.parts[-1] == g.parts[-2]:
                return []  # constructor / destructor: no return type to forward
            if cmem and cname == g.name:
                return []  # a call to itself by name: the library names two addresses alike
            if (
                cname.startswith("FUN_") and ecx
            ):  # an unnamed callee taking this: try it as a member of this class
                cp = g.parts[:-1] + [cname]
                cmem = True
            if cmem:
                if cp[:-1] == g.parts[:-1]:
                    out.append(
                        (
                            "member-same-class",
                            g.wrap(
                                "    int %s(%s);\n" % (cp[-1], pl),
                                "int",
                                args,
                                "    return %s(%s);\n" % (cp[-1], ca),
                            ),
                        )
                    )
                    out.append(
                        (
                            "static-same-class",
                            g.wrap(
                                "    static int %s(%s);\n" % (cp[-1], pl),
                                "int",
                                args,
                                "    return %s(%s);\n" % (cp[-1], ca),
                                static=True,
                            ),
                        )
                    )
                    continue
                elif ecx or cr:
                    out.append(
                        (
                            "member-other-class",
                            g.wrap(
                                "",
                                "int",
                                args,
                                "    return ((%s*)this)->%s(%s);\n"
                                % ("::".join(cp[:-1]), cp[-1], ca),
                                pre=class_decl(cp, pl),
                            ),
                        )
                    )
            conv = "__stdcall" if cr else ""
            out.append(
                (
                    "static-member-free-callee",
                    g.wrap(
                        "",
                        "int",
                        args,
                        "    return %s(%s);\n" % (cname, ca),
                        static=True,
                        pre=free_decl(cp, pl, conv),
                    ),
                )
            )
        else:
            if cmem and ecx:
                out.append(
                    (
                        "fastcall-to-member",
                        g.wrap(
                            "",
                            "int",
                            ["%s* o" % "::".join(cp[:-1])] + args,
                            "    return o->%s(%s);\n" % (cp[-1], ca),
                            pre=class_decl(cp, pl),
                            conv="__fastcall",
                        ),
                    )
                )
            conv = "__stdcall" if cr else ""
            out.append(
                (
                    "free-callee",
                    g.wrap(
                        "",
                        "int",
                        args,
                        "    return %s(%s);\n" % (cname, ca),
                        pre=free_decl(cp, pl, conv),
                    ),
                )
            )
    return out


def deref_tail_forms(g, tgt):
    cname = fun_name(tgt)
    cp = cname.split("::")
    if not g.is_member or len(cp) < 2 or cname.startswith("FUN_"):
        return []
    k = (callee_ret(tgt) or 0) // 4
    args = params_for(k)
    ca = ", ".join("a%d" % i for i in range(k))
    pl = ", ".join(["int"] * k)
    q = "::".join(cp[:-1])
    return [
        (
            "deref-tail",
            g.wrap(
                "    %s* p;\n" % q,
                "int",
                args,
                "    return p->%s(%s);\n" % (cp[-1], ca),
                pre=class_decl(cp, pl),
            ),
        )
    ]


def forms(addr, name, size):
    """-> (pattern, [(label, cpp)]) ; pattern 'skip:<why>' when nothing can be generated."""
    ins = disasm(addr, size)
    if "<" in name or "`" in name:
        return "skip:template", []
    g = Gen(addr, name)
    mem = g.is_member
    m0, o0 = ins[0]
    last = ins[-1]
    retn = int(last[1][0], 0) if last[0] == "ret" and last[1] else 0
    args = params_for(retn // 4)
    two = len(ins) == 2 and last[0] == "ret"
    out = []
    norm = ";".join("%s %s" % (m, ",".join(o)) for m, o in ins)

    if m0 == "ret":
        if mem:
            out.append(("void-args", g.wrap("", "void", args, "")))
        else:
            out.append(
                (
                    "void-args-stdcall",
                    g.wrap("", "void", args, "", conv="__stdcall" if args else ""),
                )
            )
        return "ret-N", out

    mo = None
    for x in o0:
        mo = mo or re.match(r"(\w+) ptr \[ecx(?: ([+-]) (%s))?\]$" % HEX, x)
    off = None
    if mo:
        off = int(mo.group(3), 0) if mo.group(3) else 0
        if mo.group(2) == "-":
            return "skip:negative-offset(this-adjust)", []
    # getters
    if (
        two
        and mo
        and len(o0) == 2
        and m0 in ("mov", "fld", "movzx")
        or (two and m0 == "fld" and mo)
    ):
        sz = mo.group(1)
        if m0 == "mov" and o0[0] == "eax" and sz == "dword":
            out += getter(g, "int", "int", off, "int", args)
            for t in ("void*", "unsigned int"):
                out += getter(g, t, t, off, t, args)
            return "get-dword", out
        if m0 == "fld":
            t = "float" if sz == "dword" else "double"
            return "get-" + t, getter(g, t, t, off, t, args)
        if m0 == "mov" and o0[0] == "al" and sz == "byte":
            for t in ("bool", "unsigned char"):
                out += getter(g, t, t, off, t, args)
            return "get-byte", out
        if (m0 == "mov" and o0[0] == "ax" and sz == "word") or (
            m0 == "movzx" and sz == "word"
        ):
            for t in ("unsigned short", "short"):
                out += getter(g, t, t, off, t, args)
            if m0 == "movzx":
                out += getter(g, "ushort-as-int", "unsigned short", off, "int", args)
                out += getter(
                    g, "ushort-as-uint", "unsigned short", off, "unsigned int", args
                )
            return "get-word", out
    if two and m0 == "lea" and o0[0] == "eax":
        mo2 = re.match(r"\[ecx(?: ([+-]) (%s))?\]$" % HEX, o0[1])
        if mo2:
            if mo2.group(1) == "-":
                return "skip:negative-offset(this-adjust)", []
            n = int(mo2.group(2), 0) if mo2.group(2) else 0
            if mem and n:
                out.append(
                    (
                        "addr-int",
                        g.wrap(field(n, "int"), "int*", args, "    return &f;\n"),
                    )
                )
                out.append(
                    (
                        "addr-ref",
                        g.wrap(field(n, "int"), "int&", args, "    return f;\n"),
                    )
                )
                out.append(
                    (
                        "addr-char-arr",
                        g.wrap(
                            pad(n) + "    char f[1];\n",
                            "char*",
                            args,
                            "    return f;\n",
                        ),
                    )
                )
                out.append(
                    (
                        "addr-ptr-arr",
                        g.wrap(
                            pad(n) + "    void* f[1];\n",
                            "void**",
                            args,
                            "    return f;\n",
                        ),
                    )
                )
            return "lea-field", out
    # constants and globals
    if two and m0 == "mov" and o0[0] == "eax" and re.match(HEX + "$", o0[1]):
        return const_or_addr(g, int(o0[1], 0), args)
    if (
        two
        and m0 == "mov"
        and o0[0] in ("eax", "al")
        and re.match(r"(dword|byte) ptr \[%s\]$" % HEX, o0[1])
    ):
        v = int(re.search(HEX, o0[1]).group(0), 0)
        if o0[0] == "eax":
            return "get-global", global_forms(g, v, "int", args)
        return "get-global-byte", global_forms(g, v, "bool", args) + global_forms(
            g, v, "unsigned char", args
        )
    if two and m0 == "fld" and re.match(r"dword ptr \[%s\]$" % HEX, o0[0]):
        return "get-global-float", global_forms(
            g, int(re.search(HEX, o0[0]).group(0), 0), "float", args
        )
    # stores
    if (
        two
        and m0 == "mov"
        and mo
        and len(o0) == 2
        and re.match(r"(0x)?[0-9a-f]+$", o0[1])
    ):
        imm = int(o0[1], 0)
        sz = mo.group(1)
        if sz == "dword" and mem and off == 0 and imm >= 0x400000 and in_image(imm):
            return "vftable-set", vftable_forms(g, addr)
        if mem:
            t = {
                "byte": "bool" if imm in (0, 1) else "unsigned char",
                "dword": "int",
                "word": "short",
            }[sz]
            val = ("true" if imm else "false") if t == "bool" else str(imm)
            out.append(
                (
                    "store-" + t,
                    g.wrap(field(off, t), "void", args, "    f = %s;\n" % val),
                )
            )
            if t == "bool":
                out.append(
                    (
                        "store-uchar",
                        g.wrap(
                            field(off, "unsigned char"),
                            "void",
                            args,
                            "    f = %d;\n" % imm,
                        ),
                    )
                )
            if sz == "dword":
                out.append(
                    (
                        "store-ptr",
                        g.wrap(
                            field(off, "void*"),
                            "void",
                            args,
                            "    f = (void*)%d;\n" % imm,
                        ),
                    )
                )
        return "store-imm", out
    if two and m0 == "add" and mo and mem and sz_ok(mo) and len(o0) == 2:
        k = int(o0[1], 0)
        t = "int" if mo.group(1) == "dword" else "unsigned short"
        out.append(
            (
                "addimm",
                g.wrap(
                    field(off, t),
                    "void",
                    args,
                    "    f %s= %d;\n" % ("+" if k > 0 else "-", abs(k)),
                ),
            )
        )
        out.append(
            (
                "incdec",
                g.wrap(
                    field(off, t),
                    "void",
                    args,
                    "    %sf;\n" % ("++" if k > 0 else "--"),
                ),
            )
        )
        return "incdec", out
    # constant returns
    if two and m0 == "xor" and o0 in (["al", "al"], ["eax", "eax"]):
        for rt in ["bool", "unsigned char"] if o0[0] == "al" else ["int"]:
            out.append(
                (
                    "ret0-" + rt,
                    g.wrap(
                        "",
                        rt,
                        args,
                        "    return %s;\n" % ("false" if rt == "bool" else "0"),
                    ),
                )
            )
        return "ret-zero", out
    if two and m0 == "xor" and o0 == ["ax", "ax"]:
        return "ret-zero16", [
            ("ret0-ushort", g.wrap("", "unsigned short", args, "    return 0;\n"))
        ]
    if two and m0 == "mov" and o0[0] == "al" and re.match(r"(0x)?[0-9a-f]+$", o0[1]):
        v = int(o0[1], 0)
        out.append(
            (
                "retc-bool",
                g.wrap(
                    "", "bool", args, "    return %s;\n" % ("true" if v else "false")
                ),
            )
        )
        out.append(
            ("retc-uchar", g.wrap("", "unsigned char", args, "    return %d;\n" % v))
        )
        return "ret-const-al", out
    if two and m0 == "fldz":
        return "ret-fldz", [("retfz", g.wrap("", "float", args, "    return 0.0f;\n"))]
    # the rest: small shapes written out as regular expressions over the normalised listing
    r = more_forms(g, norm, args, retn)
    if r:
        return r
    # tail calls
    if len(ins) == 1 and m0 == "jmp" and re.match(HEX + "$", o0[0]):
        return "tail-call", tail_forms(g, int(o0[0], 0))
    if len(ins) == 1 and m0 == "jmp":
        slot = int(re.search(HEX, o0[0]).group(0), 0)
        api = tname(slot).split("!")[-1]
        if "!" not in tname(slot) or (
            api == g.parts[-1] and not mem
        ):  # a wrapper named like its API cannot call itself
            return "skip:tail-import(%s)" % (tname(slot) or o0[0]), []
        g.is_member = False  # an API wrapper is a (namespaced) free function
        fl = [
            (
                "api-%d" % k,
                "#include <windows.h>\n"
                + g.wrap(
                    "",
                    "int",
                    [],
                    "    return ::%s(%s);\n" % (api, ", ".join(["0"] * k)),
                ),
            )
            for k in range(4)
        ]
        fl += [
            (
                "dllimport-%d" % k,
                'extern "C" __declspec(dllimport) int __stdcall %s(%s);\n'
                % (api, ", ".join(["int"] * k))
                + g.wrap(
                    "",
                    "int",
                    [],
                    "    return ::%s(%s);\n" % (api, ", ".join(["0"] * k)),
                ),
            )
            for k in range(4)
        ]
        return "tail-import", fl
    if (
        len(ins) == 2
        and m0 == "mov"
        and o0 == ["ecx", "dword ptr [ecx]"]
        and ins[1][0] == "jmp"
        and re.match(HEX + "$", ins[1][1][0])
    ):
        return "deref-tail", deref_tail_forms(g, int(ins[1][1][0], 0))
    return "skip:other(%s)" % norm, []


def more_forms(g, norm, args, retn):
    """Shapes of two or three instructions; -> (pattern, forms) or None."""
    ecx_off = r"\[ecx(?: \+ (%s))?\]" % HEX

    def o(m, i=1):
        return int(m.group(i), 0) if m.group(i) else 0

    mem = g.is_member
    W = g.wrap
    m = re.match(r"or eax,0xffffffff;ret( .*)?$", norm)
    if m:
        return "ret-minus1", [("ret-1", W("", "int", args, "    return -1;\n"))]
    if not mem and not norm.startswith("mov eax,dword ptr [esp"):
        return None
    m = re.match(
        r"mov eax,dword ptr %s;mov eax,dword ptr \[eax(?: \+ (%s))?\];ret ?$"
        % (ecx_off, HEX),
        norm,
    )
    if m:
        a, b = o(m, 1), o(m, 2)
        return "get-deref", [
            (
                "ptr-index",
                W(
                    pad(a) + "    int* f;\n",
                    "int",
                    args,
                    "    return f[%d];\n" % (b // 4),
                ),
            ),
            (
                "ptr-field",
                W(
                    pad(a) + "    struct N { char p[%d]; int v; }* f;\n" % b,
                    "int",
                    args,
                    "    return f->v;\n",
                ),
            ),
        ]
    m = re.match(
        r"mov eax,dword ptr \[esp \+ 4\];mov eax,dword ptr \[eax\];ret ?$", norm
    )
    if m:
        return "get-deref-arg", [
            ("free-deref", W("", "int", ["int* p"], "    return *p;\n", static=True))
        ]
    m = re.match(r"mov eax,dword ptr %s;add eax,eax;ret ?$" % ecx_off, norm)
    if m:
        return "double-field", [
            ("f+f", W(pad(o(m)) + "    int f;\n", "int", args, "    return f + f;\n")),
            ("f*2", W(pad(o(m)) + "    int f;\n", "int", args, "    return f * 2;\n")),
            (
                "f<<1",
                W(
                    pad(o(m)) + "    unsigned int f;\n",
                    "unsigned int",
                    args,
                    "    return f << 1;\n",
                ),
            ),
        ]
    m = re.match(
        r"mov eax,dword ptr %s;mov edx,dword ptr \[ecx \+ (%s)\];ret ?$"
        % (ecx_off, HEX),
        norm,
    )
    if m:
        a = o(m, 1)
        return "get-int64", [
            (
                "int64",
                W(pad(a) + "    __int64 f;\n", "__int64", args, "    return f;\n"),
            ),
            (
                "uint64",
                W(
                    pad(a) + "    unsigned __int64 f;\n",
                    "unsigned __int64",
                    args,
                    "    return f;\n",
                ),
            ),
        ]
    m = re.match(
        r"mov eax,dword ptr \[ecx \+ (%s)\];sub eax,dword ptr \[ecx \+ (%s)\];ret ?$"
        % (HEX, HEX),
        norm,
    )
    if m:
        a, b = int(m.group(1), 0), int(m.group(2), 0)
        lo, hi = (a, b) if a < b else (b, a)
        if hi - lo == 4:
            members = pad(lo) + "    int x;\n    int y;\n"
            return "diff-fields", [
                (
                    "diff",
                    W(
                        members,
                        "int",
                        args,
                        "    return %s - %s;\n"
                        % ("x" if a < b else "y", "y" if a < b else "x"),
                    ),
                )
            ]
    m = re.match(r"mov al,byte ptr %s;and al,1;ret ?$" % ecx_off, norm)
    if m:
        n = o(m)
        return "get-bit", [
            (
                "bitfield-bool",
                W(
                    pad(n) + "    unsigned char f : 1;\n",
                    "bool",
                    args,
                    "    return f;\n",
                ),
            ),
            (
                "bitfield-uchar",
                W(
                    pad(n) + "    unsigned char f : 1;\n",
                    "unsigned char",
                    args,
                    "    return f;\n",
                ),
            ),
            (
                "bit-bool",
                W(
                    field(n, "unsigned char"),
                    "bool",
                    args,
                    "    return (f & 1) != 0;\n",
                ),
            ),
            (
                "bit-uchar",
                W(
                    field(n, "unsigned char"),
                    "unsigned char",
                    args,
                    "    return f & 1;\n",
                ),
            ),
            ("bit-bool2", W(field(n, "bool"), "bool", args, "    return f & 1;\n")),
        ]
    m = re.match(r"mov eax,dword ptr %s;and eax,1;ret ?$" % ecx_off, norm)
    if m:
        n = o(m)
        return "get-bit", [
            ("bit-int", W(field(n, "int"), "int", args, "    return f & 1;\n")),
            (
                "bit-uint",
                W(
                    field(n, "unsigned int"),
                    "unsigned int",
                    args,
                    "    return f & 1;\n",
                ),
            ),
            (
                "bit-bool",
                W(field(n, "unsigned int"), "bool", args, "    return (f & 1) != 0;\n"),
            ),
        ]
    m = re.match(r"cmp dword ptr \[ecx\],(%s);sete al;ret ?$" % HEX, norm)
    if m:
        k = int(m.group(1), 0)
        return "cmp-eq", [
            ("eq", W("    int f;\n", "bool", args, "    return f == %d;\n" % k)),
            (
                "equc",
                W("    int f;\n", "unsigned char", args, "    return f == %d;\n" % k),
            ),
        ]
    m = re.match(r"fldz ?;fstp dword ptr %s;ret ?$" % ecx_off, norm)
    if m:
        return "store-zero-float", [
            ("zero", W(field(o(m), "float"), "void", args, "    f = 0.0f;\n"))
        ]
    m = re.match(
        r"mov eax,dword ptr \[ecx \+ (%s)\];mov dword ptr \[ecx \+ (%s)\],eax;ret ?$"
        % (HEX, HEX),
        norm,
    )
    if m:
        a, b = int(m.group(1), 0), int(m.group(2), 0)
        lo = min(a, b)
        if abs(a - b) == 4:
            fa, fb = (
                ("x", "y") if a < b else ("y", "x")
            )  # source x at lower offset when a < b
            return "copy-field", [
                (
                    "copy",
                    W(
                        pad(lo) + "    int x;\n    int y;\n",
                        "void",
                        args,
                        "    %s = %s;\n" % (("y", "x") if a < b else ("x", "y")),
                    ),
                )
            ]
    # virtual tail call through the vftable
    m = re.match(
        r"mov eax,dword ptr \[ecx\];mov (?:edx|eax),dword ptr \[eax(?: \+ (%s))?\];jmp (?:edx|eax)$"
        % HEX,
        norm,
    )
    if m and mem:
        slot = o(m) // 4
        out = []
        for k in [retn // 4] if retn else [0, 1, 2]:
            vs = "".join("    virtual void v%d();\n" % i for i in range(slot))
            pl = ", ".join(["int"] * k)
            ca = ", ".join("a%d" % i for i in range(k))
            out.append(
                (
                    "virtual-%d" % k,
                    W(
                        vs + "    virtual int vf(%s);\n" % pl,
                        "int",
                        params_for(k),
                        "    return vf(%s);\n" % ca,
                    ),
                )
            )
        return "virtual-tail", out
    return None


def sz_ok(mo):
    return mo.group(1) in ("dword", "word")


# ---------------------------------------------------------------- checking and filing


def check(path):
    p = subprocess.run(
        [sys.executable, str(REPO / "tools" / "daocheck.py"), str(path), "--json"],
        capture_output=True,
        text=True,
        check=False,
    )
    try:
        return json.loads(p.stdout[p.stdout.index("[") :])[0]
    except (ValueError, IndexError):
        return dict(
            match=False, score=None, errors=[(p.stdout + p.stderr).strip()[-400:]]
        )


def unk_names(text):
    """Stand-in member `f` after `char pad0[0x..]` becomes unk<offset> (AGENTS.md naming of stand-in members)."""
    if not re.search(r"\bf\b", text) or re.search(
        r"\bint f\[|\bvoid\* f\[|\bchar f\[", text
    ):
        return text
    m = re.search(r"char pad0\[0x([0-9a-f]+)\];", text)
    off = int(m.group(1), 16) if m else 0
    return re.sub(r"\bf\b", "unk%X" % off, text)


def process(addr, name, size, dry):
    rec = dict(
        address="0x%08X" % addr,
        name=name,
        pattern=None,
        status="skip",
        form=None,
        reason="",
    )
    try:
        pattern, fl = forms(addr, name, size)
    except Exception as e:  # noqa: BLE001
        rec.update(status="error", reason="gen: %r" % e)
        return rec
    rec["pattern"] = pattern
    if not fl:
        rec["reason"] = pattern if pattern.startswith("skip") else "no form"
        return rec
    d = REPO / "scratch" / ("0x%08X" % addr)
    d.mkdir(parents=True, exist_ok=True)
    cand = d / "candidate.cpp"
    errs = []
    nchecks = 0
    for label, raw_text in fl:
        text = unk_names(raw_text)
        cand.write_text(text)
        nchecks += 1
        res = check(cand)
        if res.get("match"):
            rec.update(status="match", form=label, reason="")
            if dry:
                return rec
            claim = REPO / "build" / "claims" / ("0x%08X" % addr)
            claim.parent.mkdir(parents=True, exist_ok=True)
            try:
                with open(claim, "x") as f:
                    f.write("tiny_match")
            except FileExistsError:
                rec.update(status="claimed", reason="already claimed")
                return rec
            p = subprocess.run(
                [
                    sys.executable,
                    str(REPO / "tools" / "accept.py"),
                    str(cand),
                    "--model",
                    "tiny_match",
                    "--checks",
                    str(nchecks),
                    "--notes",
                    "tiny_match: %s / %s" % (pattern, label),
                ],
                capture_output=True,
                text=True,
                check=False,
            )
            if "MATCH" not in p.stdout:
                claim.unlink(missing_ok=True)
                rec.update(status="accept-failed", reason=(p.stdout + p.stderr)[-300:])
            else:
                rec["filed"] = True
            return rec
        e = (res.get("errors") or ["bytes differ (score %s)" % res.get("score")])[0]
        errs.append("%s: %s" % (label, e.replace("\n", " ")[:220]))
    rec.update(status="fail", form=fl[0][0], reason=" | ".join(errs)[:1200])
    return rec


def done_addresses():
    s = set()
    p = REPO / "build" / "attempts.jsonl"
    if p.exists():
        for line in p.read_text(errors="replace").splitlines():
            m = re.match(r'\{"address": "(0x[0-9A-Fa-f]+)"', line)
            if m:
                s.add(int(m.group(1), 16))
    return s


def main():
    ap = argparse.ArgumentParser(
        description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter
    )
    ap.add_argument("--limit", type=int)
    ap.add_argument("--only", action="append")
    ap.add_argument("--dry", action="store_true")
    ap.add_argument("--jobs", type=int, default=4)
    ap.add_argument("--retry", action="store_true")
    ap.add_argument("--max-size", type=int, default=8)
    ap.add_argument(
        "--pattern", help="only functions whose classified pattern contains this"
    )
    a = ap.parse_args()
    seen = set()
    if RESULTS.exists() and not a.retry:
        for line in RESULTS.read_text().splitlines():
            try:
                seen.add(int(json.loads(line)["address"], 16))
            except (ValueError, KeyError):
                pass
    attempted = done_addresses()
    claims = REPO / "build" / "claims"
    only = [int(x, 16) for x in a.only] if a.only else None
    todo = []
    for _, addr, size, _, nm in sorted(nx.candidates(1, 100000)):
        if size >= a.max_size or (only and addr not in only):
            continue
        if (
            addr in seen
            or (addr in attempted and not only)
            or (claims / ("0x%08X" % addr)).exists()
        ):
            continue
        if a.pattern:
            try:
                if a.pattern not in forms(addr, nm, size)[0]:
                    continue
            except Exception:  # noqa: BLE001
                continue
        todo.append((addr, nm, size))
    if a.limit:
        todo = todo[: a.limit]
    print("%d functions to try" % len(todo), flush=True)
    RESULTS.parent.mkdir(parents=True, exist_ok=True)
    n = m = 0
    with cf.ThreadPoolExecutor(a.jobs) as ex:
        for rec in ex.map(lambda t: process(t[0], t[1], t[2], a.dry), todo):
            n += 1
            m += rec["status"] == "match"
            with LOCK, open(RESULTS, "a") as f:
                f.write(json.dumps(rec) + "\n")
            print(
                "%s %-8s %-14s %s %s"
                % (
                    rec["address"],
                    rec["status"],
                    rec["pattern"],
                    rec["name"],
                    (rec["reason"] if rec["status"] != "match" else rec["form"])[:170],
                ),
                flush=True,
            )
    print("%d matched of %d tried" % (m, n))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
