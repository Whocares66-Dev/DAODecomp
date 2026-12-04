#!/usr/bin/env python3
"""Match standard-library template instantiations (ThirdParty:STL functions named std::vector<X>::erase,
std::_Uninit_copy<X*,X*>, ...) without a model: try element types until tools/daocheck.py says MATCH.

usage: python tools/stl_bruteforce.py [--only 0xADDR ...] [--limit N] [--sample N] [--jobs 4] [--depth 3] [--retry]
                                      [--dry] [--list]

Per function:
  1. parse the name: template, arguments, member. Unknown types (real game classes, `?`) become "units".
  2. stage 1 (fast): one file with many variants of the unit under synthetic names (size x kind, kinds being struct
     trivial / user operator= / user destructor / out-of-line versions / copy constructor, and scalars), every
     variant annotated; daocheck reports which variant's bytes are identical to the exe's.
  3. stage 2: the same variant under the real class name (declared in its namespace), checked as a whole file;
     on MATCH it is filed with tools/accept.py (claim written as build/claims/<addr>, model "stl_bruteforce").
  Sizes come first from the disassembly (imul/shl/lea/add constants, division magic numbers, in the function and
  its callees, and digits in names like Elem24), then every size 1..128.
Output: scratch/stl/<addr>/candidate.cpp, scratch/stl/results.jsonl (every attempt), dev/proven-stl-element-types.tsv
(address, template, element, size, kind). A function already tried is skipped unless --retry.
"""

import argparse
import concurrent.futures as cf
import itertools
import json
import random
import re
import subprocess
import sys
import threading
import time
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import daodb  # noqa: E402
import next as nx  # noqa: E402

REPO = daodb.REPO
SCR = REPO / "scratch" / "stl"
RESULTS = SCR / "results.jsonl"
PROVEN = REPO / "dev" / "proven-stl-element-types.tsv"
CLAIMS = REPO / "build" / "claims"
LOCK = threading.Lock()
MODEL = "stl_bruteforce"

BUILTIN = {
    "unsigned",
    "int",
    "char",
    "short",
    "long",
    "float",
    "double",
    "bool",
    "wchar_t",
    "void",
    "const",
    "signed",
    "__int64",
    "volatile",
    "size_t",
}
STD_OK = {
    "wstring",
    "string",
    "allocator",
    "less",
    "pair",
    "vector",
    "list",
    "map",
    "set",
    "deque",
    "basic_string",
    "_Tmap_traits",
    "_Tset_traits",
    "char_traits",
    "hash_map",
    "hash_set",
    "hash_compare",
    "greater",
    "multimap",
    "multiset",
    "_Nonscalar_ptr_iterator_tag",
    "_Scalar_ptr_iterator_tag",
    "random_access_iterator_tag",
    "forward_iterator_tag",
    "_Range_checked_iterator_tag",
}
SCALAR_REPL = [
    ("i", "int", 4),
    ("s", "short", 2),
    ("c", "char", 1),
    ("q", "__int64", 8),
]
IDENT = re.compile(r"(?:[A-Za-z_]\w*::)*[A-Za-z_]\w*|\?")


class Unsupported(Exception):
    pass


# ---------------------------------------------------------------- name parsing


def norm(s):
    s = s.strip()
    s = re.sub(r"(?<=\w)\.(?=[A-Za-z_])", "::", s)
    s = re.sub(r"\s+", " ", s)
    s = re.sub(r" ?([*&,<>()]) ?", r"\1", s)
    s = (
        re.sub(r"\bconst ([A-Za-z_][\w:]*(?:<[^<>]*>)?)", r"\1 const", s)
        if False
        else s
    )
    return s


def match_close(s, i):
    """s[i] == '<': index of the matching '>'."""
    d = 0
    for j in range(i, len(s)):
        if s[j] == "<":
            d += 1
        elif s[j] == ">":
            d -= 1
            if d == 0:
                return j
    raise Unsupported("unbalanced <>")


def split_args(s):
    out, d, cur = [], 0, ""
    for ch in s:
        if ch in "<(":
            d += 1
        elif ch in ">)":
            d -= 1
        if ch == "," and d == 0:
            out.append(cur)
            cur = ""
        else:
            cur += ch
    if cur or out:
        out.append(cur)
    return out


def parse_name(name):
    n = norm(name)
    m = re.match(r"^(std|stdext)::(\w+)", n)
    if not m:
        raise Unsupported("not a std name")
    ns, tmpl = m.group(1), m.group(2)
    i = m.end()
    if i >= len(n) or n[i] != "<":
        raise Unsupported("no template arguments")
    j = match_close(n, i)
    args = split_args(n[i + 1 : j])
    rest = n[j + 1 :]
    if rest == "":
        return dict(ns=ns, tmpl=tmpl, args=args, member=None, params=None, text=n)
    if not rest.startswith("::"):
        raise Unsupported("odd name")
    member = rest[2:]
    params = None
    if "(" in member:
        k = member.index("(")
        member, params = member[:k], member[k:]
    if "::" in member or "<" in member:
        raise Unsupported("nested member " + member)
    return dict(ns=ns, tmpl=tmpl, args=args, member=member, params=params, text=n)


class Unit:
    def __init__(self, text, ident, args):
        self.text, self.ident, self.args = (
            text,
            ident,
            args,
        )  # args: None or list of type texts
        self.byval = False
        self.aux = False
        self.inner = []

    def __repr__(self):
        return "Unit(%s)" % self.text


def scan_units(text, units, aux=False):
    """Find the user types in a type text; appends Units (inner ones first) to `units` (dict text -> Unit)."""
    pos = 0
    while pos < len(text):
        m = IDENT.match(text, pos)
        if not m:
            if text[pos] in "(":
                raise Unsupported("function type")
            pos += 1
            continue
        ident = m.group(0)
        end = m.end()
        args = None
        argtext = None
        if end < len(text) and text[end] == "<":
            close = match_close(text, end)
            argtext = text[end + 1 : close]
            args = split_args(argtext)
            end = close + 1
        word = ident
        if word in BUILTIN or (word.split("::")[0] in BUILTIN and "::" not in word):
            pos = end
            continue
        if word.startswith(("std::", "stdext::")):
            if word.split("::")[-1] not in STD_OK:
                raise Unsupported("std type " + word)
            if argtext is not None:
                scan_units(argtext, units, aux)
            pos = end
            continue
        if re.search(
            r"(^|::)(iterator|const_iterator|reverse_iterator|_Tree|_Iter)\w*$", word
        ):
            raise Unsupported("iterator " + word)
        t = text[m.start() : end]
        u = units.get(t)
        if u is None:
            u = units[t] = Unit(t, word, args)
            if args is not None:
                for a in args:
                    if re.fullmatch(r"-?\d+|true|false|\d+u?", a):
                        raise Unsupported("non-type template argument")
                inner = {}
                scan_units(argtext, inner, True)
                for k, v in inner.items():
                    v.aux = True
                    if k not in units:
                        units[k] = v
                    u.inner.append(k)
        following = text[end : end + 1]
        if following not in ("*", "&") and not aux:
            u.byval = True
        pos = end


# ---------------------------------------------------------------- sizes

_STATE = {"elements": None, "widen": False}


def known_elements(addr):
    """Element sizes addr-lib-agent's bytes-to-name pass proved for addr (DAOAddressLibrary build/for-decomp/
    stl-elements.tsv: the generated instantiations whose code this function is). One size there is the size; several
    mean the code does not depend on it."""
    elements = _STATE["elements"]
    if elements is None:
        elements = {}
        p = daodb.ADDRLIB / "build" / "for-decomp" / "stl-elements.tsv"
        try:
            for line in p.read_text(encoding="utf-8").splitlines()[1:]:
                cols = line.split("\t")
                if len(cols) >= 4:
                    sizes = [int(m) for m in re.findall(r"(?:^|;\s*)(\d+) ", cols[3])]
                    elements[int(cols[0], 16)] = sorted(set(sizes))
        except OSError:
            pass
        _STATE["elements"] = elements
    return elements.get(addr, [])


def evidence_sizes(addr, f):
    cnt = {}
    for s in known_elements(
        addr
    ):  # proven by bytes: ahead of anything read from strides
        cnt[s] = cnt.get(s, 0) + 1000

    def add(v, w=1):
        if 1 <= v <= 512:
            cnt[v] = cnt.get(v, 0) + w

    def scan_dis(dis, w):
        for m in re.finditer(
            r"IMUL [^\n]*?,\s*(-?0x[0-9a-f]+|\d+)\s*$", dis, re.I | re.M
        ):
            add(int(m.group(1), 0), 3 * w)
        for m in re.finditer(r"SHL \w+, (0x[0-9a-f]+|\d+)\s*$", dis, re.I | re.M):
            k = int(m.group(1), 0)
            if 0 < k < 9:
                add(1 << k, 2 * w)
        for m in re.finditer(r"\*(0x[0-9a-f]+|\d+)\]", dis):
            s = int(m.group(1), 0)
            if s in (2, 4, 8):
                for k in range(0, 6):
                    add((s + 1) << k, w)
                    add(s << k, 0)
        for m in re.finditer(
            r"(?:ADD|SUB|CMP) \w+, (0x[0-9a-f]+)\s*$", dis, re.I | re.M
        ):
            add(int(m.group(1), 16), w)
        for m in re.finditer(r"\+ (0x[0-9a-f]+)\]", dis):
            add(int(m.group(1), 16), w)
        for m in re.finditer(
            r"(?:MOV|IMUL|MUL) [^\n]*?(0x[89a-f][0-9a-f]{7})", dis, re.I
        ):
            c = int(m.group(1), 16)
            for k in range(0, 8):
                d = round((1 << (32 + k)) / c)
                if 2 <= d <= 400 and abs(c * d - (1 << (32 + k))) <= d:
                    add(d, 4 * w)
        for m in re.finditer(r"\bSAR \w+, (0x[0-9a-f]+|\d+)\s*$", dis, re.I | re.M):
            k = int(m.group(1), 0)
            if 0 < k < 9:
                add(1 << k, 2 * w)

    scan_dis(f.get("disassembly", ""), 2)
    for c in f.get("callees", [])[:6]:
        if c.get("external"):
            continue
        try:
            cf_ = daodb.facts(int(c["address"], 16))
        except Exception:
            cf_ = None
        if cf_:
            scan_dis(cf_.get("disassembly", ""), 1)
        for mm in re.finditer(r"(?:Elem|Rec|Entry)(\d+)", c.get("name") or ""):
            add(int(mm.group(1)), 50)
    names = [daodb.table().get(addr, {}).get("name") or ""]
    for nm in names:
        for mm in re.finditer(r"(?:Elem|Rec)(\d+)", nm):
            add(int(mm.group(1)), 100)
    cnt.pop(1, None)
    return [
        k for k, _ in sorted(cnt.items(), key=lambda kv: (-kv[1], kv[0])) if cnt[k] > 0
    ]


# ---------------------------------------------------------------- struct declarations


def valid_kind(size, flags):
    if "V" in flags and (size < 12 or (size - 12) % 4):
        return False
    if "W" in flags and (size < 28 or (size - 28) % 4):
        return False
    if "P" in flags and (size < 4 or size % 4):
        return False
    return True


def struct_body(short, size, flags, kw="struct"):
    """(class text, out-of-line text). flags: A/a operator=, D/d destructor, C/c copy constructor (capital: inline),
    V a std::vector<int> member, W a std::wstring member, P a vptr (virtual function)."""
    base = short.split("<")[0]
    rest = size
    fields = []
    if "V" in flags:
        fields.append("std::vector<int> v;")
        rest -= 12
    if "W" in flags:
        fields.append("std::wstring w;")
        rest -= 28
    if "P" in flags:
        fields.append("virtual void vf() {}")
        rest -= 4
    n, r = divmod(rest, 4)
    if n:
        fields.append("int d[%d];" % n)
    if r:
        fields.append("char x[%d];" % r)
    if not n and not r and rest == 0 and not fields:
        fields.append("char x[1];")
    first = "d[0]" if n else "x[0]" if r else None

    def copy_body(o):
        parts = []
        if "V" in flags:
            parts.append("v = %s.v;" % o)
        if "W" in flags:
            parts.append("w = %s.w;" % o)
        parts += ["d[%d] = %s.d[%d];" % (i, o, i) for i in range(n)]
        parts += ["x[%d] = %s.x[%d];" % (i, o, i) for i in range(r)]
        return " ".join(parts)

    def init_list(o):
        parts = []
        if "V" in flags:
            parts.append("v(%s.v)" % o)
        if "W" in flags:
            parts.append("w(%s.w)" % o)
        return (" : " + ", ".join(parts)) if parts else ""

    def copy_rest(o):
        parts = ["d[%d] = %s.d[%d];" % (i, o, i) for i in range(n)]
        parts += ["x[%d] = %s.x[%d];" % (i, o, i) for i in range(r)]
        return " ".join(parts)

    inl, out = [], []
    if "C" in flags:
        inl.append(
            "%s(const %s& o)%s { %s }" % (base, short, init_list("o"), copy_rest("o"))
        )
    if "c" in flags:
        inl.append("%s(const %s&);" % (base, short))
        out.append(
            "%s::%s(const %s& o)%s { %s }"
            % (short, base, short, init_list("o"), copy_rest("o"))
        )
    if "A" in flags:
        inl.append(
            "%s& operator=(const %s& o) { %s return *this; }"
            % (short, short, copy_body("o"))
        )
    if "a" in flags:
        inl.append("%s& operator=(const %s&);" % (short, short))
        out.append(
            "%s& %s::operator=(const %s& o) { %s return *this; }"
            % (short, short, short, copy_body("o"))
        )
    if "D" in flags:
        inl.append("~%s() {}" % base)
    if "d" in flags:
        inl.append("~%s();" % base)
        out.append("%s::~%s() {}" % (short, base))
    ctor = "%s() {}" % base if ("C" in flags or "c" in flags) else ""
    cmp_ = (
        "bool operator==(const %s& o) const { return %s; } bool operator<(const %s& o) const { return %s; }"
        % (
            short,
            ("%s == o.%s" % (first, first)) if first else "true",
            short,
            ("%s < o.%s" % (first, first)) if first else "false",
        )
    )
    head = "%s %s {" % (kw, short)
    return "%s %s %s %s %s };" % (
        head,
        " ".join(fields),
        ctor,
        " ".join(inl),
        cmp_,
    ), out


STRUCT_KINDS = sorted(
    {
        m + o + d + c
        for m in ("", "V", "W", "P")
        for o in ("", "A", "a")
        for d in ("", "D", "d")
        for c in ("", "C", "c")
    },
    key=lambda k: (len(k), k),
)


def ns_wrap(ident, body_fn):
    """Wrap a declaration in the namespaces of a qualified id; body_fn(short) -> text. Returns one line."""
    parts = ident.split("::")
    short = parts[-1]
    txt = body_fn(short)
    for p in reversed(parts[:-1]):
        txt = "namespace %s { %s }" % (p, txt)
    return txt


def one_line(s):
    return re.sub(r"\s*\n\s*", " ", s)


def fix_gt(s):
    while ">>" in s:
        s = s.replace(">>", "> >")
    return s


# ---------------------------------------------------------------- plans


class Plan:
    """Everything known about one function: how to build a file for an assignment of variants to units."""

    def __init__(self, addr, name, alt=0):
        self.addr, self.name, self.alt = addr, name, alt
        self.p = parse_name(name)
        t, args = self.p["tmpl"], self.p["args"]
        if (
            t == "_Destroy_range"
            and len(args) == 1
            and (not args[0].endswith("*") or alt)
        ):
            # the library's `std::_Destroy_range<X>` (one argument, not a pointer) is really vector<X>::_Destroy
            self.p = dict(
                self.p, ns="std", tmpl="vector", member="_Destroy", params=None
            )
            t = "vector"
        elif alt:
            raise Unsupported("no alternative form")
        self.units = {}
        free = self.p["member"] is None
        self.kind = "free" if free else "class"
        if free:
            if t not in FREE:
                raise Unsupported("free template %s not handled" % t)
            e = args[0].strip() if args else ""
            if t in ("_Allocate", "_Construct", "swap") or (
                t == "_Destroy_range" and len(args) >= 2
            ):
                self.E = e
            elif e.endswith("*"):
                self.E = e[:-1]
            else:
                raise Unsupported("first argument is not a pointer")
            scan_units(self.E, self.units)
            for a in args[1:]:
                scan_units(a, self.units)
            self.diff = "unsigned int"
            if (
                t
                in (
                    "_Uninit_fill_n",
                    "uninitialized_fill_n",
                    "_Uninitialized_fill_n",
                    "_Push_heap",
                    "_Adjust_heap",
                )
                and len(args) > 1
                and args[1].strip() in ("int", "unsigned int")
            ):
                self.diff = args[1].strip()
            if (
                t == "_Rotate"
                and len(args) > 1
                and args[1].strip() in ("int", "unsigned int")
            ):
                self.diff = args[1].strip()
        else:
            if t not in CLASSES:
                raise Unsupported("class template %s not handled" % t)
            for a in args:
                scan_units(a, self.units)
            if self.p["params"]:
                scan_units(self.p["params"].strip("()"), self.units)
            self.check_class()
        for u in self.units.values():
            if u.ident == "?" and u.args is not None:
                raise Unsupported("?")
        if self.kind == "free":
            e_units = {}
            scan_units(self.E, e_units)
            for k, u in self.units.items():
                if not u.aux and not e_units.get(k, None):
                    u.byval = u.byval or False
            # E itself is by value
            for k in e_units:
                if k in self.units and self.E.strip() == k:
                    self.units[k].byval = True
        self.vary = [u for u in self.units.values() if u.byval and not u.aux]
        if not self.vary and not self.units:
            self.vary = []

    def check_class(self):
        t, args = self.p["tmpl"], self.p["args"]
        if t == "_Tree":
            if len(args) != 1 or not re.match(r"std::_T(map|set)_traits<", args[0]):
                raise Unsupported("_Tree traits form")
        if t == "vector" and args and args[0].strip() == "bool":
            raise Unsupported("vector<bool>")

    # ---- text with replacements
    def subst(self, text, repl, ann=False):
        for k in sorted(repl, key=len, reverse=True):
            text = re.sub(
                r"(?<![\w:])" + re.escape(k) + r"(?!\w)", lambda m, v=repl[k]: v, text
            )
        if ann:
            text = re.sub(r"\x08const\x08 ?", "", text).strip()
            text = text.replace("std::wstring", "std::basic_string<wchar_t>").replace(
                "std::string", "std::basic_string<char>"
            )
            return text
        return fix_gt(text)

    def declare(self, assign, real):
        """Declaration lines for the units. assign: unit text -> (repl, flags, size) for varied units."""
        lines = []
        emitted = set()

        def emit(u):
            if u.text in emitted or u.ident == "?" and u.text not in assign:
                return
            emitted.add(u.text)
            for k in u.inner:
                emit(self.units[k])
            if u.text in assign:
                repl, flags, size = assign[u.text]
                if flags is None:
                    return  # scalar: typedef text, nothing to declare
                if real:
                    if u.args is not None:
                        n = len(u.args)
                        prim = ", ".join("class T%d" % i for i in range(n))
                        lines.append(
                            ns_wrap(
                                u.ident, lambda s: "template<%s> struct %s;" % (prim, s)
                            )
                        )
                        body, out = struct_body(
                            u.ident.split("::")[-1] + "<" + ",".join(u.args) + ">",
                            size,
                            flags,
                        )
                        lines.append(
                            ns_wrap(
                                u.ident,
                                lambda s: "template<> " + body + " " + " ".join(out),
                            )
                        )
                    elif u.ident == "?":
                        body, out = struct_body(repl, size, flags)
                        lines.append(body + " " + " ".join(out))
                    else:
                        body, out = struct_body(u.ident.split("::")[-1], size, flags)
                        lines.append(
                            ns_wrap(u.ident, lambda s: body + " " + " ".join(out))
                        )
                else:
                    body, out = struct_body(repl, size, flags)
                    lines.append(body + " " + " ".join(out))
                return
            # aux / pointer-only unit under its real name
            if u.args is not None:
                n = len(u.args)
                prim = ", ".join("class T%d" % i for i in range(n))
                lines.append(
                    ns_wrap(u.ident, lambda s: "template<%s> struct %s;" % (prim, s))
                )
                if u.aux or u.byval:
                    lines.append(
                        ns_wrap(
                            u.ident,
                            lambda s: (
                                "template<> struct %s<%s> { int a; };"
                                % (s, ",".join(u.args))
                            ),
                        )
                    )
            else:
                if u.aux or u.byval:
                    lines.append(
                        ns_wrap(u.ident, lambda s: "struct %s { int a; };" % s)
                    )
                else:
                    lines.append(ns_wrap(u.ident, lambda s: "struct %s;" % s))

        for u in self.units.values():
            if u.ident == "?" and u.text not in assign:
                lines.append("struct UnkPtr;")
                continue
            emit(u)
        return [fix_gt(one_line(line)) for line in lines]


# ---- class templates
CLASSES = {
    "vector",
    "list",
    "map",
    "set",
    "deque",
    "_Tree",
    "pair",
    "allocator",
    "hash_map",
    "multimap",
    "multiset",
}
TREE_MEMBERS = None


def class_items(plan, repl):
    """[(annotation names, instantiation text)] for a class-template member."""
    t, args = plan.p["tmpl"], plan.p["args"]
    mem = plan.p["member"]
    params = plan.p["params"] or ""

    def S(x, ann=False):
        return plan.subst(x, repl, ann)

    a_code = [S(a) for a in args]
    a_ann = [S(a, True) for a in args]
    ps = S(params, True) if params else ""
    if t == "_Tree":
        tr = args[0]
        m = re.match(r"std::_T(map|set)_traits<(.*)>$", tr)
        kind, inner = m.group(1), split_args(m.group(2))
        inner_c = [S(x) for x in inner]
        if kind == "map":
            k, v = inner_c[0], inner_c[1]
            code = (
                "template class std::_Tree<std::_Tmap_traits<%s,%s,std::less<%s >,std::allocator<std::pair<const %s,%s > >,false > >;"
                % (k, v, k, k, v)
            )
        else:
            k = inner_c[0]
            code = (
                "template class std::_Tree<std::_Tset_traits<%s,std::less<%s >,std::allocator<%s >,false > >;"
                % (k, k, k)
            )
        ann = "std::_Tree<std::_T%s_traits<%s>>::%s%s" % (
            kind,
            ",".join(S(x, True) for x in inner),
            mem,
            ps,
        )
        return [([ann], fix_gt(code))]
    if t in ("map", "multimap"):
        k, v = a_code[0], a_code[1]
        code = "template class std::%s<%s,%s >;" % (t, k, v)
        tree = (
            "template class std::_Tree<std::_Tmap_traits<%s,%s,std::less<%s >,std::allocator<std::pair<const %s,%s > >,%s > >;"
            % (k, v, k, k, v, "true" if t == "multimap" else "false")
        )
        anns = [
            "std::%s<%s>::%s%s" % (t, ",".join(a_ann[:2]), mem, ps),
            "std::_Tree<std::_Tmap_traits<%s,%s>>::%s%s"
            % (a_ann[0], a_ann[1], mem, ps),
        ]
        return [(anns, fix_gt(code + " " + tree))]
    if t in ("set", "multiset"):
        k = a_code[0]
        code = "template class std::%s<%s >;" % (t, k)
        tree = (
            "template class std::_Tree<std::_Tset_traits<%s,std::less<%s >,std::allocator<%s >,%s > >;"
            % (k, k, k, "true" if t == "multiset" else "false")
        )
        anns = [
            "std::%s<%s>::%s%s" % (t, a_ann[0], mem, ps),
            "std::_Tree<std::_Tset_traits<%s>>::%s%s" % (a_ann[0], mem, ps),
        ]
        return [(anns, fix_gt(code + " " + tree))]
    if t == "hash_map":
        code = "template class stdext::hash_map<%s >;" % ",".join(a_code)
        return [
            (["stdext::hash_map<%s>::%s%s" % (",".join(a_ann), mem, ps)], fix_gt(code))
        ]
    ns_ = "std"
    code = "template class %s::%s<%s >;" % (ns_, t, ",".join(a_code))
    if t == "pair":
        code = "template struct std::pair<%s >;" % ",".join(a_code)
    return [(["%s::%s<%s>::%s%s" % (ns_, t, ",".join(a_ann), mem, ps)], fix_gt(code))]


# ---- free function templates. Each recipe: (compiled name, template args, return, params) given E, scalar flag
def free_items(plan, repl, scalar):
    t = plan.p["tmpl"]
    E = plan.subst(plan.E, repl)
    P = E + "*"
    A = "std::allocator<%s >" % E
    D = plan.diff
    RC = "std::_Range_checked_iterator_tag"
    NS = "std::_Nonscalar_ptr_iterator_tag"
    SC = "std::_Scalar_ptr_iterator_tag"
    RA, FW = "std::random_access_iterator_tag", "std::forward_iterator_tag"
    rec = []  # (name, targs, ret, params)
    if t in ("copy", "_Copy"):
        rec.append(("std::copy", [P, P], P, [P, P, P]))
        rec.append(("stdext::unchecked_copy", [P, P], P, [P, P, P]))
    elif t in ("copy_backward", "_Copy_backward"):
        rec.append(("std::copy_backward", [P, P], P, [P, P, P]))
        rec.append(("stdext::unchecked_copy_backward", [P, P], P, [P, P, P]))
    elif t in ("_Copy_opt", "_Copy_backward_opt"):
        nm = "std::" + t
        rec.append((nm, [P, P], P, [P, P, P, RA, NS, RC]))
        for io in (RA, FW):
            rec.extend((nm, [P, P, io], P, [P, P, P, io, tag, RC]) for tag in (NS, SC))
    elif t in ("fill", "_Fill"):
        rec.append(("std::" + t, [P, E], "void", [P, P, "const %s&" % E]))
    elif t == "_Uninit_copy":
        for tag in (NS, SC):
            rec.append(("std::_Uninit_copy", [P, P], P, [P, P, P, tag, RC]))
            rec.append(("std::_Uninit_copy", [P, P, A], P, [P, P, P, A + "&", tag, RC]))
    elif t == "_Uninit_fill_n":
        for tag in (NS, SC):
            rec.append(
                (
                    "std::_Uninit_fill_n",
                    [P, D, E],
                    "void",
                    [P, D, "const %s&" % E, tag, RC],
                )
            )
            rec.append(
                (
                    "std::_Uninit_fill_n",
                    [P, D, E, A],
                    "void",
                    [P, D, "const %s&" % E, A + "&", tag, RC],
                )
            )
    elif t == "uninitialized_copy":
        rec.append(("std::uninitialized_copy", [P, P], P, [P, P, P]))
    elif t == "_Uninitialized_copy":
        rec.append(("std::_Uninitialized_copy", [P, P, A], P, [P, P, P, A + "&"]))
    elif t == "uninitialized_fill_n":
        rec.append(
            ("std::uninitialized_fill_n", [P, D, E], "void", [P, D, "const %s&" % E])
        )
    elif t == "_Uninitialized_fill_n":
        rec.append(
            (
                "std::_Uninitialized_fill_n",
                [P, D, E, A],
                "void",
                [P, D, "const %s&" % E, A + "&"],
            )
        )
    elif t == "_Destroy_range":
        rec.append(("std::_Destroy_range", [E, A], "void", [P, P, A + "&"]))
        rec.extend(
            ("std::_Destroy_range", [E, A], "void", [P, P, A + "&", tag])
            for tag in (NS, SC)
        )
    elif t == "_Construct":
        rec.append(("std::_Construct", [E, E], "void", [P, "const %s&" % E]))
    elif t == "_Allocate":
        rec.append(("std::_Allocate", [E], P, ["unsigned int", P]))
    elif t == "find":
        rec.append(("std::find", [P, E], P, [P, P, "const %s&" % E]))
    elif t == "swap":
        rec.append(("std::swap", [E], "void", [E + "&", E + "&"]))
    elif t == "_Rotate":
        rec.append(("std::_Rotate", [P, D, E], "void", [P, P, P, D + "*", P]))
    elif t in ("_Sort_heap", "_Make_heap", "_Insertion_sort"):
        rec.append(("std::" + t, [P], "void", [P, P]))
    elif t == "_Unguarded_partition":
        rec.append(
            ("std::_Unguarded_partition", [P], "std::pair<%s,%s >" % (P, P), [P, P])
        )
    elif t in ("_Med3", "_Median"):
        rec.append(("std::" + t, [P], "void", [P, P, P]))
    elif t == "_Sort":
        rec.append(("std::_Sort", [P, "int"], "void", [P, P, "int"]))
    elif t in ("_Push_heap", "_Adjust_heap"):
        rec.append(("std::" + t, [P, D, E], "void", [P, D, D, E]))
    return rec


FREE = {
    "copy",
    "_Copy",
    "copy_backward",
    "_Copy_backward",
    "_Copy_opt",
    "_Copy_backward_opt",
    "fill",
    "_Fill",
    "_Uninit_copy",
    "_Uninit_fill_n",
    "uninitialized_copy",
    "_Uninitialized_copy",
    "uninitialized_fill_n",
    "_Uninitialized_fill_n",
    "_Destroy_range",
    "_Construct",
    "_Allocate",
    "find",
    "swap",
    "_Rotate",
    "_Sort_heap",
    "_Make_heap",
    "_Insertion_sort",
    "_Unguarded_partition",
    "_Med3",
    "_Median",
    "_Sort",
    "_Push_heap",
    "_Adjust_heap",
}


def is_scalar_text(e):
    e = e.strip()
    if e.endswith("*"):
        return True
    words = set(re.findall(r"[A-Za-z_]\w*", e))
    return bool(words) and words <= BUILTIN


# ---------------------------------------------------------------- variants & files


def build_variants(plan, sizes, kinds):
    """All assignments: list of dict unit_text -> (repl, flags, size). Scalars have flags None."""
    vary = plan.vary
    if not vary:
        return [dict()]
    opts = [[(sz, k) for sz in sizes for k in kinds] for _u in vary]
    if len(vary) > 1:
        opts = [o[: max(6, 60 // len(vary))] for o in opts]
    return list(itertools.product(*opts))


def make_assign(plan, combo, vi, real):
    assign = {}
    for ui, (u, (sz, k)) in enumerate(zip(plan.vary, combo, strict=True)):
        if real and u.ident != "?":
            repl = u.text
        elif real:
            repl = "Elem%d" % sz
        else:
            repl = "Xv%du%d" % (vi, ui)
        if k.startswith("S:"):
            assign[u.text] = (k[2:], None, sz)
        else:
            assign[u.text] = (repl, k, sz)
    return assign


def gen_source(plan, variants, real=False, ann_pick=None):
    """variants: list of (vi, combo). Returns (source text, {line number: item id})."""
    lines = [
        "#include <vector>",
        "#include <list>",
        "#include <map>",
        "#include <set>",
        "#include <deque>",
        "#include <string>",
        "#include <algorithm>",
        "#include <memory>",
        "#include <utility>",
        "#include <hash_map>",
        "",
    ]
    items = {}
    for vi, combo in variants:
        assign = make_assign(plan, combo, vi, real)
        repl = {k: v[0] for k, v in assign.items()}
        for u in plan.units.values():
            if u.ident == "?" and u.text not in repl:
                repl["?"] = "UnkPtr"
        for line in plan.declare(assign, real):
            if line not in lines:
                lines.append(line)
        if not plan.vary and not any(u.ident == "?" for u in plan.units.values()):
            repl = {}
        addr = plan.addr
        if plan.kind == "class":
            its = class_items(plan, repl)
            for anns, code in its:
                picked_anns = (
                    ([anns[ann_pick]] if ann_pick < len(anns) else [])
                    if ann_pick is not None
                    else anns
                )
                if not picked_anns:
                    continue
                lines.extend("// FUNCTION: 0x%08X %s" % (addr, a) for a in picked_anns)
                lines.append(code)
                items[len(lines)] = vi
        else:
            Etext = plan.subst(plan.E, repl)
            scalar = is_scalar_text(Etext) or any(
                v[1] is None for v in assign.values() if v[0] == Etext
            )
            recs = free_items(plan, repl, scalar)
            if not recs:
                continue
            ann = "%s<%s*>" % (recs[0][0], plan.subst(plan.E, repl, True))
            lines.append("// FUNCTION: 0x%08X %s" % (addr, ann))
            for k, (nm, targs, ret, params) in enumerate(recs):
                lines.append(
                    fix_gt(
                        "void* g_%d_%d = (void*)(%s(*)(%s))&%s<%s >;"
                        % (vi, k, ret, ",".join(params), nm, ",".join(targs))
                    )
                )
                items[len(lines)] = (vi, k)
    return "\n".join(lines) + "\n", items


# ---------------------------------------------------------------- running daocheck


def run_check(src_path, timeout=600):
    p = subprocess.run(
        [sys.executable, str(REPO / "tools" / "daocheck.py"), str(src_path), "--json"],
        capture_output=True,
        text=True,
        errors="replace",
        timeout=timeout,
        stdin=subprocess.DEVNULL,
        check=False,
    )
    out = p.stdout
    if out.startswith("COMPILE ERROR"):
        return None, out
    m = re.search(r"^\[\s*$", out, re.M) or re.search(r"^\[\]$", out, re.M)
    if not m:
        return None, out
    try:
        return json.loads(out[m.start() :]), out
    except ValueError:
        return None, out


def checked(plan, workdir, name, variants, real=False, ann_pick=None, retries=6):
    """Write and check one file; on compile errors drop the offending item lines and retry."""
    workdir.mkdir(parents=True, exist_ok=True)
    src_path = workdir / name
    text, items = gen_source(plan, variants, real, ann_pick)
    dropped = set()
    for _ in range(retries):
        src_path.write_text(text)
        res, out = run_check(src_path)
        if res is not None:
            return res, text, out
        bad = {
            int(m.group(1))
            for m in re.finditer(re.escape(src_path.name) + r"\((\d+)\)", out)
        }
        bad_items = [ln for ln in bad if ln in items]
        if not bad_items:
            return None, text, out
        lines = text.split("\n")
        for ln in bad_items:
            lines[ln - 1] = ""
            # a class item has annotation lines right before: blank them (they stay harmless but may not resolve)
            k = ln - 2
            while k >= 0 and lines[k].startswith("// FUNCTION"):
                lines[k] = ""
                k -= 1
            items.pop(ln, None)
        dropped.update(bad_items)
        text = "\n".join(lines)
    return None, text, out


def variant_of(r):
    m = re.search(r"Xv(\d+)u\d+", r.get("name", "") + " " + r.get("symbol", ""))
    return int(m.group(1)) if m else None


# ---------------------------------------------------------------- per-function search


def combo_text(plan, combo):
    parts = []
    for u, (sz, k) in zip(plan.vary, combo, strict=True):
        if k.startswith("S:"):
            parts.append("%s scalar %s" % (u.text, k[2:]))
        else:
            parts.append("%s struct %d bytes %s" % (u.text, sz, describe(k)))
    return "; ".join(parts)


def describe(k):
    if not k:
        return "trivial"
    names = {
        "A": "operator=",
        "a": "operator= out of line",
        "D": "~dtor",
        "d": "~dtor out of line",
        "C": "copy ctor",
        "c": "copy ctor out of line",
        "V": "std::vector<int> member",
        "W": "std::wstring member",
        "P": "virtual function (vptr)",
    }
    return "+".join(names[c] for c in k)


_PROVEN = {}


def proven_sizes():
    if not _PROVEN:
        p = REPO / "dev" / "proven-class-sizes.tsv"
        if p.exists():
            for line in p.read_text(encoding="utf-8").splitlines()[1:]:
                c = line.split("\t")
                if len(c) >= 2 and c[1].isdigit() and int(c[1]) > 1:
                    _PROVEN[c[0]] = int(c[1])
        _PROVEN[" "] = 0
    return _PROVEN


def search(addr, name, f, depth, log):
    try:
        r = search1(addr, name, f, depth, log, Plan(addr, name))
    except Unsupported:
        r = None
        first_err = sys.exc_info()[1]
    if r is not None and r["status"] == "match":
        return r
    try:
        alt = Plan(addr, name, 1)
    except Unsupported:
        if r is None:
            raise first_err from None
        return r
    r2 = search1(addr, name, f, depth, log, alt)
    if r2["status"] == "match" or r is None:
        return r2
    r["checks"] += r2["checks"]
    return r


def search1(addr, name, f, depth, log, plan):
    workroot = SCR / ("0x%08X" % addr)
    ev = [s for s in (evidence_sizes(addr, f) if plan.vary else []) if s <= 256]
    best = [None, 10**9]
    tops = []
    checks = 0
    seen = set()
    scalars = [("S:" + r[1], r[2]) for r in SCALAR_REPL]

    def stage_combos(sizes, kinds, with_scalars):
        if not plan.vary:
            return [()]
        base = [(sz, k) for sz in sizes for k in kinds if valid_kind(sz, k)]
        if with_scalars:
            base += [(sz, k) for k, sz in scalars]
        if len(plan.vary) == 1:
            return [(c,) for c in base]
        cut = base[: max(6, int(200 ** (1.0 / len(plan.vary))))]
        return list(itertools.product(*([cut] * len(plan.vary))))

    # Narrow candidates from evidence (coordinator, 2026-11-19): proven class size, strides, callee names.
    names = " ".join((c.get("name") or "") for c in f.get("callees", []))
    for c in f.get("callees", []):
        names += " " + (daodb.table().get(int(c["address"], 16), {}).get("name") or "")
    opeq = ["A", "a"] if re.search(r"operator=", names) else ["", "A"]
    dtor = ["D", "d"] if re.search(r"~|_Destroy_range|::_Destroy", names) else ["", "D"]
    members = [""]
    if re.search(r"std::(wstring|basic_string)", names):
        members.append("W")
    if re.search(r"std::vector<(int|\?|unsigned int)>", names):
        members.append("V")
    widen = _STATE["widen"]
    if widen:
        members = ["", "V", "W", "P"]
    kinds = [
        m + o + d + cc
        for m in members
        for o in opeq
        for d in dtor
        for cc in (["", "C"] if widen else [""])
    ]
    kinds = list(dict.fromkeys(kinds))[: (40 if widen else 8)]
    proven = proven_sizes()
    sizes = []
    for u in plan.vary:
        ps = proven.get(u.ident)
        if ps and ps not in sizes:
            sizes.append(ps)
    sizes += [x for x in ev[:3] if x not in sizes]
    if not sizes:
        sizes = [4, 8, 12, 16]
    sizes = sizes[: (2 if widen else 4)]
    plan_stages = [(sizes, kinds, not any(u.ident in proven for u in plan.vary))]
    if not plan.vary:
        plan_stages = [([], [], False)]
    for sizes, kinds, with_scalars in plan_stages:
        combos = [c for c in stage_combos(sizes, kinds, with_scalars) if c not in seen]
        seen.update(combos)
        # scalars have no synthetic name to tell them apart in a batch: each is checked as a real file
        scal = [
            c for c in combos if plan.vary and any(k.startswith("S:") for _, k in c)
        ]
        stru = [c for c in combos if c not in scal]
        for combo in scal:
            checks += 1
            got = verify(plan, workroot, combo, log)
            if got:
                return dict(
                    status="match", checks=checks, plan=plan, combo=combo, note=got
                )
        CH = 24 if plan.kind == "class" else 40
        chunks = [stru[i : i + CH] for i in range(0, len(stru), CH)]
        for ci, chunk in enumerate(chunks):
            variants = list(enumerate(chunk))
            res, text, out = checked(
                plan, workroot / "stage1", "stage1_%d.cpp" % ci, variants
            )
            checks += 1
            if res is None:
                log(
                    "compile failed: %s"
                    % (
                        out.strip().splitlines()[-1][:160]
                        if out.strip()
                        else "no output"
                    )
                )
                continue
            cands = []
            for r in res:
                vi = variant_of(r)
                if vi is None and len(variants) == 1:
                    vi = 0
                if vi is None or vi >= len(chunk):
                    continue
                ok = r["byte_diffs"] == 0 and not any(
                    e.startswith("size:") for e in r["errors"]
                )
                tops.append((r["score"], combo_text(plan, chunk[vi]), r["name"][:60]))
                if r["score"] < best[1]:
                    best = [(r["name"], chunk[vi]), r["score"]]
                if ok:
                    cands.append(vi)
            for vi in dict.fromkeys(cands):
                combo = chunk[vi]
                checks += 1
                got = verify(plan, workroot, combo, log)
                if got:
                    return dict(
                        status="match", checks=checks, plan=plan, combo=combo, note=got
                    )
    tops.sort()
    return dict(
        status="nomatch",
        checks=checks,
        best=best,
        plan=plan,
        sizes=ev[:10],
        tops=tops[:4],
    )


def verify(plan, workroot, combo, log):
    """Stage 2: the real names; returns a note on MATCH (file written to candidate.cpp), else None."""
    forms = (
        2
        if plan.kind == "class"
        and plan.p["tmpl"] in ("map", "set", "multimap", "multiset")
        else 1
    )
    last = None
    for pick in range(forms) if forms > 1 else [None]:
        res, text, out = checked(
            plan, workroot, "candidate.cpp", [(0, combo)], real=True, ann_pick=pick
        )
        if res is None:
            last = out
            continue
        for r in res:
            if r["match"]:
                # keep a single annotation: the file as written already holds only the picked one for the map/set forms
                (workroot / "candidate.cpp").write_text(text)
                return combo_text(plan, combo) or "only std types"
            last = "%s: %s" % (r["score"], "; ".join(r["errors"])[:300])
    if last and res is not None:
        for r in res:
            if (
                r["byte_diffs"] == 0
                and r["errors"]
                and all(
                    "names differ" in e or "fills two places" in e for e in r["errors"]
                )
            ):
                with LOCK:
                    with (REPO / "dev" / "stl-bytes-match-name-disagrees.tsv").open(
                        "a", encoding="utf-8"
                    ) as fh:
                        fh.write(
                            "\t".join(
                                [
                                    "0x%08X" % plan.addr,
                                    plan.name,
                                    combo_text(plan, combo) or "std types only",
                                    " | ".join(r["errors"])[:500].replace("\t", " "),
                                ]
                            )
                            + "\n"
                        )
    if last:
        (not any(k.startswith("S:") for _, k in combo)) and log(
            "stage2 failed for %s: %s"
            % (combo_text(plan, combo), str(last)[:300].replace("\n", " "))
        )
        with LOCK:
            (SCR / "stage2_failures.txt").open("a").write(
                "0x%08X\t%s\t%s\n"
                % (
                    plan.addr,
                    combo_text(plan, combo),
                    str(last)[:400].replace("\n", " "),
                )
            )
    return None


# ---------------------------------------------------------------- driver


def targets():
    done, cov, held = nx.matched(), nx.library_covered(), nx.claimed()
    out = []
    for a, t in daodb.table().items():
        if (
            t["kind"] != "function"
            or a in done
            or a in cov
            or a in held
            or not t["name"]
        ):
            continue
        if not daodb.subsystem(a).startswith("ThirdParty:STL"):
            continue
        if not t["name"].startswith(("std::", "stdext::")):
            continue
        out.append((daodb.extent(a) or 0, a, t["name"]))
    out.sort()
    return out


def tried():
    out = {}
    if RESULTS.exists():
        for line in RESULTS.read_text(encoding="utf-8").splitlines():
            try:
                r = json.loads(line)
            except ValueError:
                continue
            out[int(r["address"], 16)] = r
    return out


def record(rec):
    with LOCK:
        SCR.mkdir(parents=True, exist_ok=True)
        with RESULTS.open("a", encoding="utf-8") as fh:
            fh.write(json.dumps(rec) + "\n")


def claim(addr):
    CLAIMS.mkdir(parents=True, exist_ok=True)
    try:
        with open(CLAIMS / ("0x%08X" % addr), "x") as fh:
            fh.write(MODEL)
        return True
    except FileExistsError:
        return False


def unclaim(addr):
    (CLAIMS / ("0x%08X" % addr)).unlink(missing_ok=True)


def prove(addr, name, plan, combo, note):
    with LOCK:
        PROVEN.parent.mkdir(exist_ok=True)
        new = not PROVEN.exists()
        with PROVEN.open("a", encoding="utf-8") as fh:
            if new:
                fh.write("address\ttemplate\telement\tsize\tkind\n")
            for u, (sz, k) in zip(plan.vary, combo, strict=True):
                kind = (
                    ("scalar " + k[2:])
                    if k.startswith("S:")
                    else "struct " + describe(k)
                )
                fh.write("0x%08X\t%s\t%s\t%d\t%s\n" % (addr, name, u.text, sz, kind))


def work(addr, name, depth, dry):
    t0 = time.time()
    tag = "0x%08X" % addr

    def log(m):
        print("[%s] %s" % (tag, m), flush=True)

    base = dict(address=tag, name=name)
    try:
        f = daodb.facts(addr)
        if not f:
            record(dict(base, status="skipped", why="no facts"))
            return "skipped"
        try:
            r = search_wrap(addr, name, f, depth, log)
        except Unsupported as e:
            record(dict(base, status="unsupported", why=str(e)))
            log("unsupported: %s" % e)
            return "unsupported"
        if r["status"] == "match":
            plan = r["plan"]
            if dry:
                record(dict(base, status="match-dry", note=r["note"]))
                return "match"
            if not claim(addr):
                record(dict(base, status="skipped", why="claimed"))
                return "skipped"
            try:
                p = subprocess.run(
                    [
                        sys.executable,
                        str(REPO / "tools" / "accept.py"),
                        str(SCR / tag / "candidate.cpp"),
                        "--model",
                        MODEL,
                        "--checks",
                        str(r["checks"]),
                        "--notes",
                        r["note"],
                    ],
                    capture_output=True,
                    text=True,
                    stdin=subprocess.DEVNULL,
                    check=False,
                )
            finally:
                unclaim(addr)
            log("accept: " + p.stdout.strip().replace("\n", " "))
            if p.returncode == 0:
                prove(addr, name, plan, r["combo"], r["note"])
                record(
                    dict(
                        base,
                        status="match",
                        note=r["note"],
                        checks=r["checks"],
                        secs=round(time.time() - t0),
                    )
                )
                return "match"
            record(
                dict(base, status="accept-failed", note=r["note"], out=p.stdout[-300:])
            )
            return "nomatch"
        record(
            dict(
                base,
                status="nomatch",
                checks=r["checks"],
                best=str(r["best"]),
                sizes=r.get("sizes"),
                tops=r.get("tops"),
                secs=round(time.time() - t0),
            )
        )
        log("no match (checks %d, best %s)" % (r["checks"], r["best"]))
        return "nomatch"
    except Exception as e:  # keep the run going
        import traceback

        record(
            dict(base, status="error", why=repr(e), tb=traceback.format_exc()[-500:])
        )
        log("error %r" % e)
        return "error"


def search_wrap(addr, name, f, depth, log):
    return search(addr, name, f, depth, log)


def stratified(rows, n, seed=7):
    rnd = random.Random(seed)
    groups = {}
    for sz, a, nm in rows:
        try:
            p = parse_name(nm)
        except Unsupported:
            continue
        key = (p["tmpl"], p["member"])
        groups.setdefault(key, []).append((sz, a, nm))
    keys = sorted(groups, key=lambda k: -len(groups[k]))
    pick = []
    i = 0
    while len(pick) < n and any(groups.values()):
        for k in keys:
            if groups[k] and len(pick) < n:
                pick.append(groups[k].pop(rnd.randrange(len(groups[k]))))
        i += 1
        if i > 50:
            break
    return pick


def main():
    ap = argparse.ArgumentParser(
        description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter
    )
    ap.add_argument("--only", action="append", help="an address (repeatable)")
    ap.add_argument("--limit", type=int)
    ap.add_argument(
        "--sample",
        type=int,
        help="N functions chosen across template kinds, small ones first",
    )
    ap.add_argument("--max-size", type=int, default=100000)
    ap.add_argument("--jobs", type=int, default=4)
    ap.add_argument(
        "--depth",
        type=int,
        default=5,
        help="how many search stages (size/kind groups) to try",
    )
    ap.add_argument("--retry", action="store_true", help="also functions already tried")
    ap.add_argument(
        "--widen",
        action="store_true",
        help="also try std::vector/wstring members, vptr and copy-ctor kinds (about 10x the candidates)",
    )
    ap.add_argument("--dry", action="store_true", help="do not file matches")
    ap.add_argument(
        "--list",
        action="store_true",
        help="only show the targets and why they are or are not supported",
    )
    a = ap.parse_args()
    _STATE["widen"] = a.widen
    rows = targets()
    if a.only:
        want = {int(x, 16) for x in a.only}
        rows = [r for r in rows if r[1] in want]
    done = {} if a.retry else tried()
    rows = [r for r in rows if r[1] not in done and r[0] <= a.max_size]
    if a.sample:
        rows = stratified(rows, a.sample)
    if a.list:
        reasons = {}
        for _sz, ad, nm in rows:
            try:
                Plan(ad, nm)
                reasons.setdefault("supported", []).append(nm)
            except Unsupported as e:
                reasons.setdefault("unsupported: " + str(e)[:40], []).append(nm)
            except Exception as e:
                reasons.setdefault("error " + repr(e)[:40], []).append(nm)
        for k, v in sorted(reasons.items(), key=lambda kv: -len(kv[1])):
            print("%5d %s   e.g. %s" % (len(v), k, v[0][:100]))
        return 0
    if a.limit:
        rows = rows[: a.limit]
    print("%d functions" % len(rows), flush=True)
    stats = {}
    with cf.ThreadPoolExecutor(max_workers=a.jobs) as ex:
        futs = {
            ex.submit(work, ad, nm, a.depth, a.dry): (ad, nm) for sz, ad, nm in rows
        }
        for fu in cf.as_completed(futs):
            ad, nm = futs[fu]
            st = fu.result()
            stats[st] = stats.get(st, 0) + 1
            print(
                "0x%08X %-12s %s   [%s]"
                % (
                    ad,
                    st,
                    nm[:90],
                    ", ".join("%s %d" % kv for kv in sorted(stats.items())),
                ),
                flush=True,
            )
    print(stats)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
