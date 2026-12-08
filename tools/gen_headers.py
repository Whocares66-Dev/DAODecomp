#!/usr/bin/env python3
"""Draft a real header for every engine class that only has private copies in src/ files.

usage: python tools/gen_headers.py --list                     the candidate classes (private copies in 2+ src files, no real header)
       python tools/gen_headers.py Cls [Cls...] [--compare]    draft those classes (also ones that already have a header);
                                                               --compare diffs the draft with include/'s hand-written header
       python tools/gen_headers.py --all [-j N] [--limit N]    draft and check every candidate, write build/genhdr/summary.tsv

Output goes to build/genhdr/<Namespace>/<Class>.h (never include/), with <Class>.report.json beside it. A draft is a
starting point for an agent to verify and fix, built from what the matched files prove (everything classview.py reads):
- members: the union of the private views (dev/proven-layouts.tsv) merged by offset; a conflict at one offset is decided
  by the data/structs.csv row, then by the type most views use; every offset is named (structs.csv name, else the
  most used view name, else unk<offset>); gaps nothing proves are char pad_XXXX[n];
- vftable: the exe's slots in order (daodb vtables), named from the library, signatures from the matched definitions,
  then the library's signature rows; overrides are listed after the class's own slots;
- bases from RTTI (direct bases, with their include or, when the base has no real header, bytes of padding);
  size from structs.csv (operator new / constructor), else the single size the matched files agree on;
- member functions: the matched files' definitions and calls (name, signature, address as a comment);
- includes: the real header of every type a member or signature names, forward declarations otherwise, and a char[n]
  of the proven width where a by-value type has no header yet;
- compile-time checks (typedef char trick): sizeof, and offsetof of every named member; cl compiles the draft alone
  (/Zs) and a failing line is replaced by its fallback (a virtual keeps its slot as vfNN, a member becomes bytes).
  The checks exist only while drafting: the written header has none (the original had no layout-assert typedefs,
  and each one is a declaration VC8 counts; dev/linking.md section 2).
The report says: compiles alone, size verified, offsets verified, conflicts left, repairs made.
"""

import argparse
import ast
import csv
import json
import re
import subprocess
import sys
from collections import Counter, defaultdict
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import daodb  # noqa: E402
from header_spans import split_params  # noqa: E402
import classview as cv  # noqa: E402
import packet  # noqa: E402

REPO = daodb.REPO
INCLUDE = REPO / "include"
OUT = REPO / "build" / "genhdr"
NOWIN = getattr(subprocess, "CREATE_NO_WINDOW", 0) | getattr(
    subprocess, "BELOW_NORMAL_PRIORITY_CLASS", 0
)

KEYWORDS = {
    "char",
    "short",
    "int",
    "long",
    "float",
    "double",
    "bool",
    "void",
    "wchar_t",
    "unsigned",
    "signed",
    "const",
    "volatile",
    "struct",
    "class",
    "enum",
    "union",
    "__int64",
    "__m128",
    "__m128i",
    "__m128d",
    "__forceinline",
    "static",
    "virtual",
    "inline",
    "extern",
    "__thiscall",
    "__cdecl",
    "__stdcall",
    "__fastcall",
    "__restrict",
    "operator",
    "typename",
    "template",
    "this",
    "new",
    "delete",
    "sizeof",
    "unsigned__int64",
    "size_t",
    "ptrdiff_t",
    "wint_t",
    "va_list",
    "FILE",
    "HANDLE",
    "HWND",
    "DWORD",
    "WORD",
    "BYTE",
    "BOOL",
    "LPVOID",
    "HINSTANCE",
    "HMODULE",
    "LPCSTR",
    "LPSTR",
    "LPCWSTR",
    "LPWSTR",
    "UINT",
    "ULONG",
    "LONG",
    "HRESULT",
    "CRITICAL_SECTION",
    "GUID",
    "SOCKET",
    "HDC",
    "HGLRC",
    "HICON",
    "HCURSOR",
    "RECT",
    "POINT",
    "LARGE_INTEGER",
}
CXX_RESERVED = KEYWORDS | {
    "auto",
    "break",
    "case",
    "catch",
    "continue",
    "default",
    "do",
    "else",
    "for",
    "goto",
    "if",
    "namespace",
    "private",
    "protected",
    "public",
    "register",
    "return",
    "switch",
    "throw",
    "try",
    "typedef",
    "using",
    "while",
    "and",
    "or",
    "not",
    "xor",
    "export",
    "mutable",
    "explicit",
    "friend",
    "asm",
    "union",
    "main",
    "NULL",
    "near",
    "far",
    "interface",
    "small",
}
STD_HEADERS = {
    "string": "string",
    "wstring": "string",
    "basic_string": "string",
    "vector": "vector",
    "list": "list",
    "set": "set",
    "multiset": "set",
    "map": "map",
    "multimap": "map",
    "deque": "deque",
    "pair": "utility",
    "queue": "queue",
    "stack": "stack",
    "bitset": "bitset",
    "stringstream": "sstream",
    "wstringstream": "sstream",
    "less": "functional",
    "greater": "functional",
}
FIXNAMES = {
    "int8": "signed char",
    "int16": "short",
    "int32": "int",
    "int64": "__int64",
    "uint8": "unsigned char",
    "uint16": "unsigned short",
    "uint32": "unsigned int",
    "uint64": "unsigned __int64",
    "float32": "float",
    "float64": "double",
    "uint8_t": "unsigned char",
    "uint16_t": "unsigned short",
    "uint32_t": "unsigned int",
    "uint64_t": "unsigned __int64",
    "int8_t": "signed char",
    "int16_t": "short",
    "int32_t": "int",
    "int64_t": "__int64",
    "BOOL": "int",
    "undefined1": "char",
    "undefined2": "short",
    "undefined4": "int",
    "undefined8": "__int64",
    "uint": "unsigned int",
    "ushort": "unsigned short",
    "uchar": "unsigned char",
    "byte": "unsigned char",
    "ulong": "unsigned long",
    "dword": "unsigned int",
    "word": "unsigned short",
    "longlong": "__int64",
    "ulonglong": "unsigned __int64",
    "undefined": "char",
}
PTR = 4


# ------------------------------------------------------------------------------ the existing headers

TOKEN = re.compile(
    r'//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'|'
    r"\bnamespace\s+(\w+)\s*\{|\b(class|struct|union|enum)\s+(?:__declspec\([^)]*\)\s*)?(\w+)\s*(?=[{:])|"
    r"\btypedef\b[^;{]*?\b(\w+)\s*(?:\[[^\]]*\])?\s*;|\busing\s+(\w+)\s*=|([{}])",
    re.S,
)


class HeaderIndex:
    """qualified type name -> header (relative to include/) for every class/struct/enum/typedef defined in include/."""

    def __init__(self, root=INCLUDE):
        self.q = {}
        self.namespaces = set()
        self.fwdnames = set()
        self.all = {}
        self.short = defaultdict(set)
        self.kind = {}
        self.templates = set()
        for p in sorted(root.rglob("*.h")):
            rel = p.relative_to(root).as_posix()
            if rel.endswith(".wip.h"):
                continue
            try:
                self._scan(rel, p.read_text(encoding="utf-8", errors="replace"))
            except OSError:
                pass

    def _scan(self, rel, text):
        for m in re.finditer(r"^\s*(?:class|struct)\s+(\w+)\s*;", text, re.M):
            self.fwdnames.add(m.group(1))
        stack = []  # entries: ('ns'|'cls', name) or None for other braces
        pending = None
        for m in TOKEN.finditer(text):
            if m.group(1):
                stack.append(("ns", m.group(1)))
                self.namespaces.add(
                    "::".join(e[1] for e in stack if e and e[0] == "ns")
                )
                continue
            if m.group(2):
                kind, name = m.group(2), m.group(3)
                before = text[max(0, m.start() - 80) : m.start()]
                tail = text[m.end() : m.end() + 1]
                if tail == ":" and text[m.end() : m.end() + 2] == "::":
                    continue
                qual = (
                    "::".join(n for k, n in [e for e in stack if e] if True)
                    + ("::" if stack else "")
                    + name
                )
                qual = "::".join([n for e in stack if e for n in [e[1]]] + [name])
                self._add(
                    qual, rel, kind, bool(re.search(r"template\s*<[^;{]*>\s*$", before))
                )
                pending = (kind, name)
                continue
            if m.group(4) or m.group(5):
                name = m.group(4) or m.group(5)
                ns = [e[1] for e in stack if e]
                self._add("::".join(ns + [name]), rel, "typedef", False)
                continue
            br = m.group(6)
            if br == "{":
                if pending:
                    stack.append(("cls", pending[1]))
                    pending = None
                else:
                    stack.append(None)
            elif br == "}":
                if stack:
                    stack.pop()

    def _add(self, qual, rel, kind, template):
        self.all.setdefault(qual, {})
        k0 = self.all[qual].get(rel)
        if k0 is None or kind in ("class", "struct"):
            self.all[qual][rel] = kind
        self.short[qual.split("::")[-1]].add(qual)
        if template:
            self.templates.add(qual)

    def _pick(self, qual):
        """Among the headers that define a name (legacy ones carry stand-ins of other classes' types) the one named after it."""
        cands = self.all.get(qual)
        if not cands:
            return None
        short = qual.split("::")[-1]

        def rank(rel):
            stem = rel.rsplit("/", 1)[-1][:-2]
            kind = cands[rel]
            return (
                stem != short,
                kind not in ("class", "struct"),
                rel.count("/") != qual.count("::"),
                rel,
            )

        rel = min(cands, key=rank)
        self.kind[qual] = cands[rel]
        return rel

    def header(self, qual):
        if qual not in self.q:
            self.q[qual] = self._pick(qual)
        return self.q[qual]


_CACHE = {}


def index():
    if "index" not in _CACHE:
        _CACHE["index"] = HeaderIndex()
    return _CACHE["index"]


# ------------------------------------------------------------------------------ which classes

BADNAME = re.compile(r"[<`$?]|^FUN_|unnamed|^[A-Z]$|lambda|\bStub\b|^_")
PRIVATE = re.compile(
    r"^\s*(?:class|struct)\s+(?:__declspec\([^)]*\)\s*)?([A-Za-z_]\w*)\s*(?::[^;{]*)?\{",
    re.M,
)


def private_copies():
    """short class name -> set of src files that define a class of that name."""
    out = defaultdict(set)
    for f in daodb.src_files(".cpp"):
        try:
            t = f.read_text(encoding="utf-8", errors="replace")
        except OSError:
            continue
        for m in PRIVATE.finditer(t):
            out[m.group(1)].add(f)
    return out


def known_classes():
    """every qualified class name the sources know: definition owners, layout keys, struct names, vftable records"""
    names = set(cv.definitions()[0]) | set(cv.layouts()) | set(daodb.structs())
    names |= {p.stem for p in daodb.VTABLES.glob("*.json")}
    return {
        n
        for n in names
        if n and not BADNAME.search(n) and "::" not in n.split("(")[0][:0] + ""
    }


def engine(cls):
    """True unless the class's matched/known functions all sit in a ThirdParty/Compiler/Linker bucket."""
    seen = set()
    for r in cv.class_defs(cls):
        seen.add(daodb.subsystem(r["addr"]))
    if not seen:
        v = cv.vt(cls)
        for t in v.get("vftables", []):
            for s in t["slots"]:
                if s.get("defined") == cls:
                    seen.add(daodb.subsystem(int(s["function"], 16)))
    if not seen:
        return True
    return any(not s.startswith(("ThirdParty", "Compiler", "Linker")) for s in seen)


def candidates():
    priv = private_copies()
    idx = index()
    out = []
    for cls in sorted(known_classes()):
        short = cls.split("::")[-1]
        if len(priv.get(short, ())) < 2:
            continue
        if cls in idx.all or (short in idx.short and "::" not in cls):
            continue  # a real header already declares it
        if (
            "::" in cls
            and short in idx.short
            and cls not in idx.all
            and any(q.split("::")[-1] == short and q == cls for q in idx.short[short])
        ):
            continue
        if not (
            cv.layout_rows(cls)
            or cv.class_defs(cls)
            or daodb.structs().get(cls)
            or cv.vt(cls).get("vftables")
        ):
            continue
        if not engine(cls):
            continue
        out.append(cls)
    return out


# ------------------------------------------------------------------------------ type handling

NAME = re.compile(r"(?<![\w:])(?:::)?[A-Za-z_]\w*(?:::[A-Za-z_]\w*)*")


def eval_dim(s):
    s = s.strip()
    if re.fullmatch(r"0x[0-9a-fA-F]+|\d+", s):
        return int(s, 0)
    if re.fullmatch(r"[0-9a-fxA-FX+\-*/() ]+", s):
        try:
            node = ast.parse(s.replace("/", "//"), mode="eval")
            return int(eval(compile(node, "<dim>", "eval"), {"__builtins__": {}}))
        except Exception:
            return None
    return None


def norm_type(t):
    """Types as the tsv writes them -> declarable text; array dimensions evaluated."""
    t = t.strip().lstrip(":")
    t = re.sub(r"\b(?:struct|class|enum)\s+(?=[A-Za-z_])", "", t)
    for k, v in FIXNAMES.items():
        t = re.sub(r"(?<![\w:])%s\b" % k, v, t)

    def dim(m):
        v = eval_dim(m.group(1))
        return "[%d]" % v if v is not None and v > 0 else "[?]"

    t = re.sub(r"\[([^\]]*)\]", dim, t)
    return re.sub(r"\s+", " ", t).replace(" *", "*").replace(" &", "&")


class Needs:
    def __init__(self):
        self.includes, self.std, self.fwd = set(), set(), set()
        self.unresolved = set()
        self.byvalue = set()


def _after(t, end):
    """The first character after a name at t[:end], past its template arguments and spaces."""
    i = end
    while i < len(t) and t[i] == " ":
        i += 1
    if i < len(t) and t[i] == "<":
        d = 0
        while i < len(t):
            d += t[i] == "<"
            d -= t[i] == ">"
            i += 1
            if d == 0:
                break
        while i < len(t) and t[i] == " ":
            i += 1
    return t[i] if i < len(t) else ""


def scan_type(t, needs, owner_ns, mode="member"):
    """Register what type text t needs. mode 'member': a by-value class type needs its header; mode 'decl' (a
    signature) and pointers/references only need a declaration. Returns (text, known): known False when an unknown
    by-value / template type makes the text undeclarable (the caller falls back to bytes)."""
    idx = index()
    ok = True
    for m in NAME.finditer(t):
        tok = m.group(0).lstrip(":")
        first = tok.split("::")[0]
        if tok in CXX_RESERVED or first in CXX_RESERVED:
            continue
        in_args = t[: m.start()].count("<") > t[: m.start()].count(">")
        if tok.startswith("std::"):
            n = tok.split("::")[1]
            needs.std.add(STD_HEADERS.get(n, "string"))
            continue
        nxt = _after(t, m.end())
        ptr = nxt in ("*", "&")
        hdr = idx.header(tok)
        if hdr is None and owner_ns:  # a name relative to the class's own namespace
            for k in range(len(owner_ns), 0, -1):
                q = "::".join(owner_ns[:k]) + "::" + tok
                if idx.header(q):
                    tok, hdr = q, idx.header(q)
                    break
        if hdr is None and "::" not in tok and len(idx.short.get(tok, ())) == 1:
            q = next(iter(idx.short[tok]))
            if "::" not in q:
                tok, hdr = q, idx.header(q)
        if hdr:
            idx.header(tok)
            kind = idx.kind.get(tok)
            prefix = tok.rsplit("::", 1)[0] if "::" in tok else ""
            idx.header(prefix) if prefix else None
            nested = prefix and idx.kind.get(prefix) in ("class", "struct")
            if (
                (ptr or mode == "decl")
                and kind in ("class", "struct")
                and tok not in idx.templates
                and not nested
            ):
                needs.fwd.add(tok)
            else:
                needs.includes.add(hdr)
                if (
                    not ptr
                    and not in_args
                    and mode == "member"
                    and kind in ("class", "struct", "typedef")
                ):
                    needs.byvalue.add(tok)
            continue
        # unknown
        if nxt == "<" or re.match(r"\s*<", t[m.end() :]):
            ok = ok and (ptr or mode == "decl")
            needs.unresolved.add(tok)
            continue
        if not re.match(r"^[A-Z]|^[A-Za-z_]\w*::", tok) and "::" not in tok:
            needs.unresolved.add(tok)
            ok = ok and (ptr or mode == "decl")
            continue
        needs.fwd.add(tok)
        if not (ptr or in_args or mode == "decl"):
            ok = False
    return t, ok


FIRST = ("SmartData/", "ECBase/", "Messages/", "Math/", "Core/")


def order_includes(incs):
    """The structured headers first: legacy top-level ones forward declare templates (SmartData::Attribute...) that
    the real ones must define before."""

    def rank(h):
        for i, pre in enumerate(FIRST):
            if h.startswith(pre):
                return (i, h)
        return (len(FIRST) + (0 if "/" in h else 1), h)

    return sorted(incs, key=rank)


def fwd_text(names, defined=()):
    """forward declarations, namespace-wrapped; a name whose prefix is a class cannot be forward declared."""
    out = []
    byns = defaultdict(list)
    for n in sorted(names):
        if n in defined:
            continue
        parts = n.split("::")
        byns["::".join(parts[:-1])].append(parts[-1])
    for ns, ns_names in sorted(byns.items()):
        opens = "".join("namespace %s { " % p for p in ns.split("::")) if ns else ""
        close = "}" * (ns.count("::") + 1) if ns else ""
        out.append(
            "%sclass %s;%s"
            % (
                opens,
                "; class ".join(sorted(set(ns_names))),
                (" " + close) if close else "",
            )
        )
    return out


PRIMSIZE = {
    "char": 1,
    "unsigned char": 1,
    "signed char": 1,
    "bool": 1,
    "short": 2,
    "unsigned short": 2,
    "wchar_t": 2,
    "int": 4,
    "unsigned int": 4,
    "long": 4,
    "unsigned long": 4,
    "float": 4,
    "double": 8,
    "__int64": 8,
    "unsigned __int64": 8,
    "__m128": 16,
}


def _width(m, typ):
    """Size of a member whose Member.size classview could not read (a hex size from structs.csv, an unknown type)."""
    t = typ
    am = re.match(r"^(.*?)((?:\[\d+\])+)$", t)
    n = 1
    if am:
        t = am.group(1).strip()
        for d in re.findall(r"\[(\d+)\]", am.group(2)):
            n *= int(d)
    if t.endswith(("*", "&")):
        return 4 * n
    if t in PRIMSIZE:
        return PRIMSIZE[t] * n
    return 0


def valid_type(t):
    """False for junk the tsv sometimes carries ('int f14c,', 'float current, duration')."""
    if not PLAUSIBLE.fullmatch(t) or t in ("struct", "class", "union", "enum", "void"):
        return False
    flat, d = "", 0
    for c in t:
        d += c == "<"
        d -= c == ">"
        if d == 0 and c != ">":
            flat += c
    flat = re.sub(r"\[[^\]]*\]", "", flat)
    if "," in flat:
        return False
    words = [w for w in re.findall(r"[A-Za-z_][\w:]*", flat) if w not in KEYWORDS]
    return len(words) <= 1


PLAUSIBLE = re.compile(r"[\w:<>,\*& \[\]]+")


def _family(t):
    """A type reduced to what makes two views really disagree: signedness, bool/char and typedef spellings are one."""
    t = re.sub(r"\x08(?:unsigned|signed|const)\s*", "", t).strip()
    t = {"bool": "char", "wchar_t": "short", "long": "int", "float": "float"}.get(t, t)
    if t.endswith("*") or t.endswith("&"):
        return "ptr"
    return t


def sanitize(name, fallback):
    n = re.sub(r"\W", "_", name or "")
    if not n or n[0].isdigit():
        n = "_" + n if n else fallback
    if n in CXX_RESERVED:
        n += "_"
    return n


# ------------------------------------------------------------------------------ definitions -> declarations


def matching_paren(s, i):
    d = 0
    for j in range(i, len(s)):
        if s[j] == "(":
            d += 1
        elif s[j] == ")":
            d -= 1
            if d == 0:
                return j
    return -1


def decl_from_definition(defn, owner):
    """In-class declaration from a definition line: owner qualifier removed, initializer list and body cut."""
    d = cv.member_decl(defn, owner).rstrip(";")
    d = re.sub(r"\s*\bnoexcept\b", "", d)
    p = d.find("(")
    if p < 0:
        return None
    q = matching_paren(d, p)
    if q < 0:
        return None
    tail = d[q + 1 :]
    keep = " const" if re.match(r"\s*const\b", tail) else ""
    return d[: q + 1] + keep + ";"


def decl_from_sig(address, name, virtual):
    sig, _ = packet.signature(address)
    sp = packet.split_sig(sig) if sig else None
    base = packet.short(name)
    if "deleting destructor" in name:
        return None
    if sp:
        ret, conv, ps = sp
        cv_ = "" if conv == "__thiscall" else conv + " "
        ps = [re.sub(r"\bthis\b", "self", p) for p in ps]
        if base.startswith("~"):
            return "%s%s();" % ("virtual " if virtual else "", base)
        return "%s%s %s%s(%s);" % (
            "virtual " if virtual else "",
            ret,
            cv_,
            base,
            ", ".join(ps),
        )
    return None


_htext = {}


def base_decl(classes, name, nparams, slot=None):
    """The declaration of virtual `name` (same parameter count) in the real headers of the given ancestor classes."""
    idx = index()
    for c in classes:
        h = idx.header(c)
        if not h:
            continue
        if h not in _htext:
            t = (INCLUDE / h).read_text(encoding="utf-8", errors="replace")
            _htext[h] = re.sub(r"//[^\n]*|/\*.*?\*/", "", t, flags=re.S)
        pat = (
            r"virtual\s+([^;{}]*?\b%s\s*\(([^;{}]*?)\)\s*(?:const)?)\s*(?:=\s*0)?\s*[;{]"
            % re.escape(name)
        )
        for m in re.finditer(pat, _htext[h]):
            if len(split_params(m.group(2))) == nparams:
                return "virtual " + re.sub(r"\s+", " ", m.group(1)).strip() + ";"
    return None


def short_of(decl):
    m = re.search(r"([~\w]+)\s*\(", decl.split("=")[0])
    return m.group(1) if m else ""


def param_key(decl):
    m = re.search(r"\((.*)\)", decl)
    return re.sub(r"\s+", "", m.group(1)) if m else ""


# ------------------------------------------------------------------------------ the draft


class Line:
    def __init__(self, text, fallback=None, kind="", member=None):
        self.text, self.fallback, self.kind, self.member = text, fallback, kind, member


class Draft:
    def __init__(self, cls):
        self.cls = cls
        parts = cls.split("::")
        self.name = parts[-1]
        self.ns = parts[:-1]
        self.needs = Needs()
        self.repairs = []
        self.conflicts = []
        self.notes = []
        self.declared = set()  # names of methods, to keep members from clashing
        self.work = None
        self.size_src = ""
        self.size_check = True
        self.size_actual = "?"

    # -- size
    def size(self):
        self.size_src = "structs.csv"
        for r in daodb.structs().get(self.cls, []):
            if r["field"] == "sizeof":
                return int(r["size"], 0)
        self.size_src = "matched files"
        sizes = Counter()
        try:
            for row in _proven_sizes().get(self.cls, ()):
                sizes[row] += 1
        except Exception:
            pass
        if len(sizes) == 1:
            return next(iter(sizes))
        return None

    def build(self):
        cls = self.cls
        v = cv.vt(cls)
        direct = [b for b in v.get("bases", []) if b.get("direct")]
        self.all_bases = v.get("bases", [])
        tables = v.get("vftables", [])
        has_virt = bool(tables) or any(
            r["field"].lower() in ("vftable", "vptr") and int(r["offset"], 0) == 0
            for r in daodb.structs().get(cls, [])
        )
        size = self.size()
        idx = index()
        L = []  # Line objects of the class body
        # --- bases
        base_names, base_lines, real_bases, base_sizes = [], [], [], {}
        missing_base = False
        for b in direct:
            bc = b["class"]
            hdr = idx.header(bc)
            bsz = _size_of(bc)
            base_sizes[bc] = bsz
            if hdr:
                self.needs.includes.add(hdr)
                base_names.append(
                    ("virtual " if b.get("virtual") else "") + "public " + bc
                )
                real_bases.append((bc, b["offset"]))
            else:
                missing_base = True
                base_lines.append((bc, b["offset"], bsz))
                self.notes.append(
                    "base %s has no real header: its bytes are padding" % bc
                )
        self.padded_bases = base_lines
        self.has_own_vptr = has_virt and not direct
        self.work = getattr(self, "work", None)
        # --- the virtuals and the ordinary methods (signatures add their declarations)
        vlines = self.virtuals(cls, tables, missing_base)
        mlines = self.methods(cls, v, vlines)
        for ln in vlines + mlines:
            self.declared.add(short_of(ln.text))
        self.declared.discard("")
        self.declared_names = set(self.declared)
        # --- members
        all_m = cv.gather_members(cls)
        members, start = self.choose_members(all_m, size, real_bases, base_sizes)
        if (
            size
            and self.size_src != "structs.csv"
            and members
            and max(p["off"] + p["size"] for p in members) > size
        ):
            self.notes.append(
                "size %d from matched files is smaller than the members: dropped" % size
            )
            size = None
        # --- class info
        info = None
        defs = cv.class_defs(cls)
        for r in defs:
            if r["library_name"].endswith("::StaticClassInfo"):
                info = r
        L.append(Line("public:"))
        if info and not missing_base and direct:
            L.append(
                Line(
                    "    DAO_DECLARE_CLASS_INFO_OUT_OF_LINE()       // StaticClassInfo %s"
                    % info["address"],
                    kind="info",
                )
            )
            self.needs.includes.add("Messages/ClassInfo.h")
        L += vlines
        L += mlines
        mem = self.member_lines(members, start, size, base_lines)
        L += mem
        self.start = start
        self.members = members
        self.size_value = size
        self.base_names = base_names
        self.start = start
        self.missing_base = missing_base
        self.lines = L
        self.has_virt = has_virt
        self.nvirt_new = sum(1 for ln in vlines if ln.kind == "vnew")
        self.nvirt_over = sum(1 for ln in vlines if ln.kind == "vover")

    # -- members
    def choose_members(self, all_m, size, real_bases, base_sizes):
        """-> (placed members, start). real_bases: [(class, offset)] with headers; base_sizes: class -> size or None."""
        sizes_by_off = {}
        for r in daodb.structs().get(self.cls, []):
            try:
                sizes_by_off[(int(r["offset"], 0), r["field"])] = int(r["size"], 0)
            except ValueError:
                pass
        by_off = defaultdict(list)
        for m in all_m:
            by_off[m.off].append(m)
        winners = []
        for off, ms in by_off.items():
            types = Counter()
            names = defaultdict(Counter)
            for m in ms:
                t = norm_type(m.typ) if m.typ != "?" else "?"
                if t != "?" and not valid_type(t):
                    t = "?"
                w = max(m.files, 1) * (1000 if m.role == "structs.csv" else 1)
                types[t] += w
                names[t][m.name] += w
            concrete = [t for t, _ in types.most_common() if t != "?"]
            tbest = concrete[0] if concrete else "?"
            if len({_family(t) for t in concrete}) > 1:
                self.conflicts.append(
                    "+0x%X: %s"
                    % (off, " | ".join("%s(%d)" % (t, types[t]) for t in concrete[:4]))
                )
            rep = max(
                (
                    m
                    for m in ms
                    if (norm_type(m.typ) if m.typ != "?" else "?") == tbest
                    or tbest == "?"
                ),
                key=lambda m: (m.role == "structs.csv", m.files),
            )
            nm = names[tbest].most_common(1)[0][0] if names[tbest] else ""
            st = [m for m in ms if m.role == "structs.csv"]
            if st and norm_type(st[0].typ) == tbest:
                nm = st[0].name
            winners.append(dict(off=off, typ=tbest, name=nm, rep=rep, ms=ms))
        # what each winner's type needs; an undeclarable by-value type becomes bytes of its proven width
        for w in winners:
            rep, typ = w["rep"], w["typ"]
            width = (
                rep.size
                if rep.size > 0
                else (_width(rep, typ) or sizes_by_off.get((w["off"], rep.name), 0))
            )
            w["width"] = width
            decl_t, suffix, dims = typ, "", 1
            am = re.match(r"^(.*?)((?:\[\d+\])+)$", typ)
            if am:
                decl_t, suffix = am.group(1).strip(), am.group(2)
                for d in re.findall(r"\[(\d+)\]", suffix):
                    dims *= int(d)
            w.update(decl=decl_t, suffix=suffix, dims=dims, bytes=False)
            if typ == "?" or "[?]" in typ:
                s_ = width or 4
                small = s_ in (1, 2, 4)
                w.update(
                    decl={1: "char", 2: "short", 4: "int"}.get(s_, "char"),
                    suffix="" if small else "[%d]" % s_,
                    dims=1 if small else s_,
                )
                w["elem"] = s_ if small else 1
                continue
            _, known = scan_type(decl_t, self.needs, self.ns)
            if not known:
                self.repairs.append(
                    "+0x%X %s: type %s has no header: bytes"
                    % (w["off"], w["name"], typ)
                )
                w.update(
                    decl="char",
                    suffix="[%d]" % width if width else "",
                    dims=width or 1,
                    bytes=True,
                    elem=1,
                )
        # true sizes and alignments by compiling the headers the draft will include
        want = {
            w["decl"]
            for w in winners
            if w["decl"] not in PRIMSIZE and not w["decl"].endswith(("*", "&"))
        }
        probed = self.probe(sorted(want), [b for b, _ in real_bases])
        start = 0
        for b, boff in real_bases:
            sz = probed.get(("size", b)) or base_sizes.get(b)
            if sz is None:
                self.notes.append("size of base %s unknown" % b)
            start = max(start, boff + (sz or 0))
        for _bc, boff, bsz in self.padded_bases:
            start = max(start, boff + (bsz or 0))
        if self.has_own_vptr:
            start = max(start, 4)

        def tsize(w):
            d = w["decl"]
            if w.get("elem"):
                return (w["dims"] if w["elem"] == 1 else w["elem"]), min(w["elem"], 4)
            if d.endswith(("*", "&")):
                return 4 * w["dims"], 4
            if d in PRIMSIZE:
                return PRIMSIZE[d] * w["dims"], min(PRIMSIZE[d], 16)
            sz, al = probed.get(("size", d)), probed.get(("align", d))
            if sz:
                return sz * w["dims"], al or 4
            return w["width"], 4

        placed = []

        def strength(w):
            return (
                w["rep"].role == "structs.csv" and w["typ"] != "?",
                sum(x.files for x in w["ms"]),
                cv.RANK[w["rep"].role],
            )

        for w in sorted(winners, key=strength, reverse=True):
            off = w["off"]
            if off < start:
                continue
            size_, al = tsize(w)
            if size_ <= 0 or (size and off >= size and self.size_src == "structs.csv"):
                continue
            hit = [
                p
                for p in placed
                if off < p["off"] + p["size"] and p["off"] < off + size_
            ]
            if hit:
                self.conflicts.append(
                    "+0x%X %s overlaps +0x%X %s"
                    % (off, w["name"] or "?", hit[0]["off"], hit[0]["name"])
                )
                continue
            if al > 1 and off % al and not w["bytes"]:
                self.conflicts.append(
                    "+0x%X %s misaligned for %s" % (off, w["name"], w["decl"])
                )
                continue
            placed.append(
                dict(
                    off=off,
                    type=w["decl"],
                    suffix=w["suffix"],
                    size=size_,
                    name=w["name"],
                    rep=w["rep"],
                    raw=w["typ"],
                    bytes=w["bytes"],
                    known=True,
                )
            )
        placed.sort(key=lambda p: p["off"])
        used = set(self.declared_names)
        for p in placed:
            n = sanitize(p["name"], "unk%X" % p["off"])
            if not p["name"]:
                n = "unk%X" % p["off"]
            while n in used or n == self.name:
                n += "_%X" % p["off"]
            used.add(n)
            p["name"] = n
        return placed, start

    def probe(self, types, bases):
        """sizeof / alignof of the by-value types and bases, read from cl's error text (template<int> SZ undefined)."""
        out = {}
        items = [("t", t) for t in types] + [("b", b) for b in bases]
        if not items or not self.work:
            return out
        incs = set(self.needs.includes)
        for b in bases:
            h = index().header(b)
            if h:
                incs.add(h)
        incs = order_includes(incs)
        lines = ['#include "%s"' % i for i in incs] + [
            "#include <%s>" % x for x in sorted(self.needs.std)
        ]
        lines += fwd_text(set(self.needs.fwd), set())
        lines += ["template<int N> struct SZ;", "template<int N> struct AL;"]
        for i, (_k, t) in enumerate(items):
            lines.append("SZ<sizeof(%s)> s%d; AL<__alignof(%s)> a%d;" % (t, i, t, i))
        cpp = Path(self.work) / "probe.cpp"
        cpp.write_text("\n".join(lines) + "\n", encoding="utf-8")
        import daocheck

        cmd = [
            str(daocheck.MSVC / "VC" / "Bin" / "cl.exe"),
            "/nologo",
            "/Zs",
            "/EHsc",
            "/GR",
            "/W0",
            str(cpp),
        ]
        pr = subprocess.run(
            cmd,
            env=cl_env(self.work),
            capture_output=True,
            text=True,
            errors="replace",
            stdin=subprocess.DEVNULL,
            creationflags=NOWIN,
            cwd=str(self.work),
            check=False,
        )
        txt = pr.stdout + pr.stderr
        for m in re.finditer(
            r"'([sa])(\d+)' uses undefined (?:class|struct) '(?:SZ|AL)<(?:N|(\d+))>'(?:\s*with\s*\[\s*N=(\d+)\s*\])?",
            txt,
        ):
            i = int(m.group(2))
            if i < len(items):
                out[("size" if m.group(1) == "s" else "align", items[i][1])] = int(
                    m.group(3) or m.group(4)
                )
        return out

    def member_lines(self, members, start, size, base_lines):
        L = [Line("")]
        pos = 0
        for bc, off, bsz in base_lines:
            if bsz:
                L.append(
                    Line(
                        "    char base_%s[%d];  // +0x%X %s, no real header yet"
                        % (re.sub(r"\W", "_", bc), bsz, off, bc)
                    )
                )
        pos = start
        for p in members:
            if p["off"] > pos:
                L.append(
                    Line(
                        "    char pad_%04X[0x%X];  // +0x%X nothing proves a field here"
                        % (pos, p["off"] - pos, pos),
                        kind="pad",
                    )
                )
            t = p["type"]
            fallback = "    char %s[%d];  // +0x%X, type %s not declarable here" % (
                p["name"],
                p["size"],
                p["off"],
                p["raw"],
            )
            if p["bytes"]:
                L.append(
                    Line(
                        "    char %s%s;  // +0x%X, type %s has no real header yet: bytes"
                        % (
                            p["name"],
                            p["suffix"] or "[%d]" % p["size"],
                            p["off"],
                            p["raw"],
                        ),
                        kind="bytes",
                        member=p,
                    )
                )
            else:
                role = p["rep"].role
                note = {"structs.csv": "structs.csv"}.get(role, "")
                L.append(
                    Line(
                        "    %s %s%s;  // +0x%X%s"
                        % (
                            t,
                            p["name"],
                            p["suffix"],
                            p["off"],
                            (" " + note) if note else "",
                        ),
                        fallback,
                        kind="member",
                        member=p,
                    )
                )
            pos = p["off"] + p["size"]
        if size and pos < size:
            L.append(
                Line(
                    "    char pad_%04X[0x%X];  // +0x%X to the end, nothing proves a field"
                    % (pos, size - pos, pos),
                    kind="pad",
                )
            )
        return L

    # -- virtuals
    def virtuals(self, cls, tables, missing_base):
        out, seen = [], defaultdict(set)
        defs_by_addr = cv.definitions()[1]
        prim = [t for t in tables if t.get("offset", 0) == 0]
        for t in tables:
            primary = t in prim
            for s in t["slots"]:
                new, over = s.get("declared") == cls, s.get("defined") == cls
                if not (new or over):
                    continue
                fn = int(s["function"], 16)
                fname = s["name"] or ""
                if "`" in fname and "deleting destructor" not in fname:
                    continue
                slot = s["slot"]
                kind = "vnew" if new and primary else "vover"
                comment_only = (not primary) or (kind == "vover" and missing_base)
                if "deleting destructor" in fname:
                    d = "virtual ~%s();" % self.name
                    fb = d
                    if (primary, "~") in seen and kind == "vover":
                        continue
                    seen[primary].add("~")
                else:
                    d = None
                    mt = defs_by_addr.get(fn)
                    if mt and fname and not fname.startswith(("FUN_", "Stub::")):
                        d = decl_from_definition(mt["proven_definition"], cls)
                        if d and not d.startswith("virtual"):
                            d = "virtual " + d.replace("static ", "")
                    if (
                        not d
                        and fname
                        and not fname.startswith(("FUN_", "Stub::"))
                        and "_purecall" not in fname
                    ):
                        d = decl_from_sig(fn, fname, True)
                    pure = fn == packet.PURECALL
                    if not d:
                        alt = packet.slot_names().get((s.get("declared"), slot))
                        nm, addr = alt if alt else ("", fn)
                        if nm and not nm.startswith(("FUN_", "Stub::")):
                            d = decl_from_sig(addr, nm, True)
                            if not d:
                                d = "virtual void %s();" % packet.short(nm)
                        if not d:
                            d = "virtual void vf%02X();" % (int(s["offset"], 16))
                    if kind == "vover" and not missing_base:
                        nm0 = short_of(d)
                        bd = base_decl(
                            [b["class"] for b in self.all_bases if b.get("direct")]
                            + [s.get("declared")]
                            + [b["class"] for b in self.all_bases],
                            nm0,
                            len(split_params(re.search(r"\((.*)\)", d).group(1)))
                            if re.search(r"\((.*)\)", d)
                            else 0,
                        )
                        if bd:
                            d = bd
                    d = d.rstrip(";")
                    if pure:
                        d += " = 0"
                    d += ";"
                    fb = "virtual void vf%02X();" % int(s["offset"], 16) + (
                        "" if not pure else ""
                    )
                    if pure:
                        fb = "virtual void vf%02X() = 0;" % int(s["offset"], 16)
                    key = (short_of(d), param_key(d))
                    if key in seen[primary]:
                        # the exe has two slots of one name and signature: keep the slot, rename it
                        d = d.replace(
                            short_of(d) + "(", "%s_slot%d(" % (short_of(d), slot), 1
                        )
                    seen[primary].add(key)
                    # an override of a function called in a differing way is still an override by name; nothing to check here
                    if short_of(d) in CXX_RESERVED:
                        d = d.replace(short_of(d) + "(", short_of(d) + "_(", 1)
                where = "slot %d" % slot + (
                    " of the table at +%d" % t["offset"] if t.get("offset") else ""
                )
                tag = "new" if new else "override"
                text = "    %s  // %s %s, 0x%08X" % (d, tag, where, fn)
                if comment_only:
                    out.append(
                        Line(
                            "    // "
                            + d
                            + "  // %s %s, 0x%08X (not declared: %s)"
                            % (
                                tag,
                                where,
                                fn,
                                "secondary table"
                                if not primary
                                else "base has no header",
                            ),
                            kind="vcomment",
                        )
                    )
                    continue
                self._scan_decl(d)
                if kind == "vover":
                    fb = "// " + d
                out.append(
                    Line(
                        text,
                        "    "
                        + fb
                        + "  // %s %s, 0x%08X (signature not declarable here)"
                        % (tag, where, fn),
                        kind=kind,
                    )
                )
        # slot order for the class's own new slots (overrides keep exe order after them)
        news = [ln for ln in out if ln.kind == "vnew"]
        overs = [ln for ln in out if ln.kind not in ("vnew",)]
        return news + overs

    def _scan_decl(self, d):
        d0 = re.sub(
            r"\b(?:virtual|static|inline|__forceinline|__thiscall|__cdecl|__stdcall|__fastcall)\b",
            " ",
            d,
        )
        # the text before '(' is the return type and name, inside is the parameters
        head, _, rest = d0.partition("(")
        ret = re.sub(r"[~\w]+\s*$", "", head).strip()
        body = rest.rsplit(")", 1)[0]
        for raw_part in [ret] + split_params(body):
            part = re.sub(r"=.*$", "", raw_part)
            part = re.sub(r"\b(?:const|volatile)\b", " ", part)
            ty = strip_param_name(part.strip())
            if ty:
                scan_type(ty, self.needs, self.ns, "decl")

    # -- methods
    def methods(self, cls, v, vlines):
        defs = cv.class_defs(cls)
        virt_addrs = set()
        for ln in vlines:
            mm = re.search(r"0x([0-9A-F]{8})", ln.text)
            if mm:
                virt_addrs.add(int(mm.group(1), 16))
        got = {}
        has_vt = bool(v.get("vftables"))
        for r in sorted(
            defs, key=lambda r: (cv.split_owner(r["library_name"])[1], r["addr"])
        ):
            if r["addr"] in virt_addrs:
                continue
            if r["library_name"].endswith("::StaticClassInfo"):
                continue
            d = decl_from_definition(r["proven_definition"], cls)
            if not d:
                continue
            if r["kind"] == "static" and not d.startswith("static"):
                d = "static " + d
            if r["kind"] == "virtual" and not has_vt and not d.startswith("virtual"):
                d = "virtual " + d
            if "~" in d.split("(")[0] and has_vt and not d.startswith("virtual"):
                d = "virtual " + d
            if "~" in d.split("(")[0]:
                if any("~" in k for k in got) or any(
                    "~" in ln.text.split("(")[0]
                    and not ln.text.lstrip().startswith("//")
                    for ln in vlines
                ):
                    continue
            got.setdefault(d, []).append(r["addr"])
        # unmatched callees of matched files: declared from the library's signature
        for r in _callees().get(cls, []):
            if r["addr"] in got.get("__addr__", []) or r["addr"] in virt_addrs:
                continue
            if any(r["addr"] in a for a in got.values()):
                continue
            nm = cv.split_owner(r["library_name"])[1]
            if (
                nm.startswith("~")
                or "deleting destructor" in nm
                or nm.startswith("`")
                or nm.startswith("FUN_")
            ):
                continue
            d = decl_from_sig(r["addr"], r["library_name"], False)
            if d and r["kind"] == "static":
                d = "static " + d
            if d and r["kind"] == "virtual" and not has_vt:
                d = "virtual " + d
            if not d:
                continue
            if "virtual" in d and has_vt:
                continue  # a virtual the table listing did not cover (folded): left to the vftable report
            got.setdefault(d, []).append(r["addr"])
        out = []
        seen_sig = set()
        for d, addrs in got.items():
            key = (short_of(d), param_key(d))
            if key in seen_sig:
                continue
            seen_sig.add(key)
            self._scan_decl(d)
            fb = "// " + d
            c = ", ".join("0x%08X" % a for a in addrs[:3]) + (
                " +%d more" % (len(addrs) - 3) if len(addrs) > 3 else ""
            )
            out.append(
                Line(
                    "    %s  // %s" % (d, c),
                    "    " + fb + "  // %s (signature not declarable here)" % c,
                    kind="method",
                )
            )
        return out

    # -- text
    def render(self, checks=True):
        cls, name = self.cls, self.name
        head = [
            "#pragma once",
            "// Drafted by tools/gen_headers.py for %s: verify and fix; every line is from what matched files prove."
            % cls,
        ]
        if self.size_value:
            head.append(
                "// sizeof 0x%X (structs.csv / matched files), %d virtual slots own, %d overrides."
                % (self.size_value, self.nvirt_new, self.nvirt_over)
            )
        incs = order_includes(
            self.needs.includes - {"%s.h" % "/".join(cls.split("::"))}
        )
        head.extend('#include "%s"' % i for i in incs)
        head.extend("#include <%s>" % s for s in sorted(self.needs.std))
        if checks:
            head.append("#include <stddef.h>")  # offsetof, for the drafting checks
        defined = {cls}
        head += fwd_text(set(self.needs.fwd), defined)
        body = [""]
        body.extend("namespace %s {" % n for n in self.ns)
        body.append(
            "class %s%s {"
            % (name, (" : " + ", ".join(self.base_names)) if self.base_names else "")
        )
        body += [ln.text for ln in self.lines]
        body.append("};")
        body.extend("}" for _ in self.ns)
        chk = []
        if not checks:
            return "\n".join(head + body) + "\n"
        q = cls
        tag = re.sub(r"\W", "_", cls)
        for p in self.members:
            if p["name"].startswith("pad_"):
                continue
            chk.append(
                "typedef char %s_off_%s[offsetof(%s, %s) == 0x%X ? 1 : -1];"
                % (tag, p["name"], q, p["name"], p["off"])
            )
        if self.size_value and self.size_check:
            chk.append(
                "typedef char %s_size[sizeof(%s) == 0x%X ? 1 : -1];"
                % (tag, q, self.size_value)
            )
        elif self.size_value:
            chk.append(
                "// size check left out: sizeof(%s) is %s here, the exe has 0x%X"
                % (q, self.size_actual, self.size_value)
            )
        return "\n".join(head + body + chk) + "\n"

    def line_of(self, text_line_no, rendered):
        """map a rendered line number to a body Line, or ('check', member name)"""
        return None


def strip_param_name(part):
    """'void* out' -> 'void*', 'unsigned int n' -> 'unsigned int', 'Foo* p[3]' -> 'Foo*'"""
    part = re.sub(r"\[[^\]]*\]\s*$", "", part).strip()
    m = re.match(r"^(.*[\*&>])\s*(\w+)$", part)
    if m:
        return m.group(1).strip()
    m = re.match(r"^(.*\w)\s+(\w+)$", part)
    if m and not re.fullmatch(
        r"(?:(?:unsigned|signed|const)\s+)*(?:char|short|int|long|float|double|bool|void|__int64)(?:\s+(?:int|long|char))?",
        part,
    ):
        return m.group(1).strip()
    return part


def _proven_sizes():
    if "sizes" not in _CACHE:
        sizes = defaultdict(list)
        with open(
            REPO / "dev" / "proven-class-sizes.tsv", encoding="utf-8", newline=""
        ) as f:
            for r in csv.DictReader(f, delimiter="\t"):
                try:
                    sizes[r["class"]].append(int(r["sizeof"]))
                except ValueError:
                    pass
        _CACHE["sizes"] = sizes
    return _CACHE["sizes"]


def _size_of(cls):
    for r in daodb.structs().get(cls, []):
        if r["field"] == "sizeof":
            return int(r["size"], 0)
    s = set(_proven_sizes().get(cls, ()))
    return next(iter(s)) if len(s) == 1 else None


def _callees():
    if "callee_rows" not in _CACHE:
        callee_rows = defaultdict(list)
        with open(
            REPO / "dev" / "proven-callees.tsv", encoding="utf-8", newline=""
        ) as f:
            for r in csv.DictReader(f, delimiter="\t"):
                if r["kind"] == "free" or "::" not in r["library_name"]:
                    continue
                r["addr"] = int(r["address"], 16)
                owner, _ = cv.split_owner(r["library_name"])
                callee_rows[owner].append(r)
        _CACHE["callee_rows"] = callee_rows
    return _CACHE["callee_rows"]


# ------------------------------------------------------------------------------ compiling


def cl_env(work):
    import daocheck

    return daocheck.compiler_environment(Path(work), REPO)


def compile_draft(path, work):
    import daocheck

    cpp = Path(work) / (Path(path).stem + "_chk.cpp")
    cpp.write_text(
        '#include "%s"\n' % Path(path).resolve().as_posix(), encoding="utf-8"
    )
    cmd = [
        str(daocheck.MSVC / "VC" / "Bin" / "cl.exe"),
        "/nologo",
        "/Zs",
        "/EHsc",
        "/GR",
        "/W1",
        str(cpp),
    ]
    p = subprocess.run(
        cmd,
        env=cl_env(work),
        capture_output=True,
        text=True,
        errors="replace",
        stdin=subprocess.DEVNULL,
        creationflags=NOWIN,
        cwd=str(work),
        check=False,
    )
    return p.returncode, (p.stdout + p.stderr)


ERR = re.compile(r"^(.*?)\((\d+)\)\s*:\s*(?:fatal )?error (C\d+): (.*)$", re.M)


def actual_size(path, cls, work):
    """sizeof the drafted class as cl lays it out, read from an undefined-template error."""
    cpp = Path(work) / "size_probe.cpp"
    cpp.write_text(
        '#include "%s"\ntemplate<int N> struct SZ;\nSZ<sizeof(%s)> s0;\n'
        % (Path(path).resolve().as_posix(), cls),
        encoding="utf-8",
    )
    import daocheck

    pr = subprocess.run(
        [
            str(daocheck.MSVC / "VC" / "Bin" / "cl.exe"),
            "/nologo",
            "/Zs",
            "/EHsc",
            "/W0",
            str(cpp),
        ],
        env=cl_env(work),
        capture_output=True,
        text=True,
        errors="replace",
        stdin=subprocess.DEVNULL,
        creationflags=NOWIN,
        cwd=str(work),
        check=False,
    )
    m = re.search(r"N=(\d+)", pr.stdout + pr.stderr)
    return int(m.group(1)) if m else "?"


def generate(cls, work=None, rounds=10):
    """Draft one class; returns (text, report)."""
    work = Path(work or (OUT / ".work")).resolve()
    work.mkdir(parents=True, exist_ok=True)
    parts = cls.split("::")
    kc = _known()
    for k in range(1, len(parts)):
        pre = "::".join(parts[:k])
        if (
            pre in kc
            or (pre in index().fwdnames and pre not in index().namespaces)
            or index().kind.get(pre) in ("class", "struct")
            or (index().header(pre) and index().kind.get(pre) in ("class", "struct"))
        ):
            return "", dict(
                cls=cls,
                compiles=False,
                size_verified=False,
                offsets_verified=False,
                members=0,
                size=None,
                conflicts=[],
                repairs=[],
                notes=[],
                errors=[
                    "skipped: nested in class %s (a nested class is declared inside its outer class)"
                    % pre
                ],
                base_missing=False,
                unresolved=[],
                skipped=True,
            )
    d = Draft(cls)
    d.work = work
    d.build()
    report = dict(
        cls=cls,
        members=len(d.members),
        conflicts=d.conflicts[:],
        notes=d.notes[:],
        repairs=[],
        size=d.size_value,
        virtuals_new=d.nvirt_new,
        virtuals_over=d.nvirt_over,
        base_missing=d.missing_base,
    )
    rel = Path(*cls.split("::")[:-1]) / (sanitize(d.name, "X") + ".h")
    path = OUT / rel
    path.parent.mkdir(parents=True, exist_ok=True)
    rc, out = 0, ""
    for _rnd in range(rounds):
        text = d.render()
        path.write_text(text, encoding="utf-8", newline="\n")
        rc, out = compile_draft(path, work)
        if rc == 0:
            break
        errs = [
            (int(m.group(2)), m.group(3), m.group(4))
            for m in ERR.finditer(out)
            if Path(m.group(1)).name == path.name
        ]
        if not errs:
            break
        lines = text.split("\n")
        fixed = 0
        # body lines are rendered in order after the class opener; find them by identity of their text
        by_text = {}
        for ln in d.lines:
            by_text.setdefault("\n" + ln.text, ln)
        offs = []
        for no, code, msg in errs:
            if no < 1 or no > len(lines):
                continue
            src = lines[no - 1]
            mq = re.search(r"'%s::(\~?\w+)'" % re.escape(d.name), msg)
            if (
                mq
                and code in ("C2555", "C2535", "C2662", "C2433", "C2059")
                and not any(x.text == src for x in d.lines)
            ):
                ln = next(
                    (
                        x
                        for x in d.lines
                        if x.kind in ("vover", "method")
                        and short_of(x.text) == mq.group(1)
                        and x.fallback
                        and x.fallback != x.text
                    ),
                    None,
                )
                if ln:
                    report["repairs"].append(
                        "%s: %s %s" % (ln.kind, code, ln.text.strip()[:90])
                    )
                    ln.text = ln.fallback
                    fixed += 1
                    continue
            ln = next((x for x in d.lines if x.text == src), None)
            if ln is not None and ln.fallback and ln.fallback != ln.text:
                report["repairs"].append(
                    "%s: %s %s" % (ln.kind, code, src.strip()[:90])
                )
                ln.text = ln.fallback
                if ln.kind == "member" and ln.member:
                    ln.member["bytes"] = True
                fixed += 1
                continue
            if code == "C2118" and re.search(r"_size\[sizeof", src) and d.size_check:
                d.size_check = False
                d.size_actual = actual_size(path, cls, work)
                report["size_mismatch"] = d.size_actual
                report["repairs"].append(
                    "size: sizeof is %s, the exe has 0x%X: check left out"
                    % (d.size_actual, d.size_value)
                )
                fixed += 1
                continue
            m = re.search(r"_off_(\w+)\b", src)
            if m and code == "C2118":
                ln = next(
                    (
                        x
                        for x in d.lines
                        if x.member
                        and x.member["name"] == m.group(1)
                        and x.kind == "member"
                    ),
                    None,
                )
                if ln:
                    offs.append((ln.member["off"], ln))
        if offs and not fixed:
            off, ln = min(offs, key=lambda x: x[0])
            report["repairs"].append(
                "offset of %s wrong: member dropped to bytes" % ln.member["name"]
            )
            ln.text = ln.fallback
            ln.kind = "bytes"
            d.members = [p for p in d.members if p["name"] != ln.member["name"]]
            fixed += 1
        if not fixed:
            break
    # the header itself carries no layout-assert typedefs: write it again without the drafting checks
    path.write_text(d.render(checks=False), encoding="utf-8", newline="\n")
    report["bytes_members"] = d.repairs[:]
    report["compiles"] = rc == 0
    report["errors"] = (
        []
        if rc == 0
        else [" ".join(m.groups()[1:]) for m in ERR.finditer(out)][:8] or [out[:300]]
    )
    offs = [p for p in d.members if not p["name"].startswith("pad_")]
    report["offsets_verified"] = rc == 0 and bool(offs)
    report["size_verified"] = rc == 0 and bool(d.size_value) and d.size_check
    report["unresolved"] = sorted(d.needs.unresolved)
    report["path"] = str(path.relative_to(REPO))
    (path.with_suffix(".report.json")).write_text(
        json.dumps(report, indent=1), encoding="utf-8"
    )
    return path.read_text(encoding="utf-8"), report


# ------------------------------------------------------------------------------ comparing with a real header


def _private_short():
    if "ps" not in _CACHE:
        _CACHE["ps"] = set(private_copies())
    return _CACHE["ps"]


def _known():
    if "kc" not in _CACHE:
        _CACHE["kc"] = {
            n
            for n in set(cv.definitions()[0])
            | {p.stem for p in daodb.VTABLES.glob("*.json")}
            if "::" not in n or True
        }
    return _CACHE["kc"]


def real_header_of(cls):
    idx = index()
    h = idx.header(cls)
    return (INCLUDE / h) if h else None


def header_facts(text):
    """members {offset: (type, name)} from `type name; // +0xNN` lines, method/virtual names."""
    mem, meth = {}, set()
    for m in re.finditer(
        r"^\s+([\w:<>,\*& ]+?)\s+(\w+)((?:\[[^\]]*\])*);[^\n]*?//[^\n]*?\+0x([0-9A-Fa-f]+)\b",
        text,
        re.M,
    ):
        if m.group(2).startswith("pad"):
            continue
        mem[int(m.group(4), 16)] = (m.group(1).strip() + m.group(3), m.group(2))
    for m in re.finditer(
        r"^\s+(?:virtual |static |__forceinline |inline )*[\w:<>\*&, ]+?[\s\*&]([~\w]+)\s*\([^;{]*\)[^;{]*;",
        text,
        re.M,
    ):
        meth.add(m.group(1))
    for m in re.finditer(r"^\s+(?:virtual\s+)?(~?\w+)\s*\([^;{]*\)\s*;", text, re.M):
        meth.add(m.group(1))
    return mem, meth


def compare(cls):
    real = real_header_of(cls)
    if not real:
        return None
    rt = real.read_text(encoding="utf-8", errors="replace")
    text, rep = generate(cls)
    rm, rmeth = header_facts(rt)
    dm, dmeth = header_facts(text)
    same_off = set(rm) & set(dm)
    same_name = [o for o in same_off if rm[o][1] == dm[o][1]]
    same_type = [
        o
        for o in same_off
        if re.sub(r"\s", "", rm[o][0]) == re.sub(r"\s", "", dm[o][0])
    ]
    vreal = set(re.findall(r"virtual\s+[\w:<>\*&, ~]+?[\s\*&]?(~?\w+)\s*\(", rt))
    vdraft = set(re.findall(r"virtual\s+[\w:<>\*&, ~]+?[\s\*&]?(~?\w+)\s*\(", text))
    res = dict(
        cls=cls,
        real=str(real.relative_to(REPO)),
        real_members=len(rm),
        draft_members=len(dm),
        offsets_in_both=len(same_off),
        names_equal=len(same_name),
        types_equal=len(same_type),
        only_real_offsets=sorted(set(rm) - set(dm))[:20],
        only_draft_offsets=sorted(set(dm) - set(rm))[:20],
        real_methods=len(rmeth),
        draft_methods=len(dmeth),
        methods_both=len(rmeth & dmeth),
        methods_only_real=sorted(rmeth - dmeth)[:25],
        methods_only_draft=sorted(dmeth - rmeth)[:25],
        virtuals_real=len(vreal),
        virtuals_draft=len(vdraft),
        virtuals_both=len(vreal & vdraft),
        compiles=rep["compiles"],
        size_verified=rep["size_verified"],
        repairs=len(rep["repairs"]),
    )
    return res


# ------------------------------------------------------------------------------ main


def run_all(limit, jobs, only=None):
    cands = only or candidates()
    if limit:
        cands = cands[:limit]
    OUT.mkdir(parents=True, exist_ok=True)

    def one(c):
        w = OUT / ".work" / re.sub(r"\W", "_", c)
        try:
            return generate(c, w)[1]
        except Exception as e:  # a class must never stop the run
            return dict(
                cls=c,
                compiles=False,
                size_verified=False,
                offsets_verified=False,
                errors=["tool: %r" % e],
                conflicts=[],
                repairs=[],
                notes=[],
                members=0,
                size=None,
                base_missing=False,
                unresolved=[],
            )

    with ThreadPoolExecutor(jobs) as ex:
        reps = list(ex.map(one, cands))
    cols = [
        "cls",
        "compiles",
        "size_verified",
        "offsets_verified",
        "members",
        "size",
        "conflicts",
        "repairs",
        "base_missing",
        "path",
    ]
    with open(OUT / "summary.tsv", "w", encoding="utf-8", newline="") as f:
        w = csv.writer(f, delimiter="\t")
        w.writerow(cols)
        for r in reps:
            w.writerow(
                [
                    len(r[c]) if isinstance(r.get(c), list) else r.get(c, "")
                    for c in cols
                ]
            )
    skipped = [r for r in reps if r.get("skipped")]
    reps2 = [r for r in reps if not r.get("skipped")]
    n = len(reps2)
    print(
        "candidates %d: nested classes skipped %d; drafted %d"
        % (len(reps), len(skipped), n)
    )
    print(
        "drafted %d: compile alone %d, size verified %d, offsets verified %d, no conflicts left %d, no repairs %d, base without header %d"
        % (
            n,
            sum(r["compiles"] for r in reps2),
            sum(r["size_verified"] for r in reps2),
            sum(r["offsets_verified"] for r in reps2),
            sum(not r["conflicts"] for r in reps2),
            sum(not r["repairs"] for r in reps2),
            sum(r["base_missing"] for r in reps2),
        )
    )
    print(
        "compile and size verified (or no size known) and offsets verified: %d"
        % sum(
            r["compiles"]
            and (r["size_verified"] or not r.get("size"))
            and r["offsets_verified"]
            for r in reps2
        )
    )
    return reps


def main():
    ap = argparse.ArgumentParser(
        description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter
    )
    ap.add_argument("classes", nargs="*")
    ap.add_argument("--list", action="store_true")
    ap.add_argument("--all", action="store_true")
    ap.add_argument("--compare", action="store_true")
    ap.add_argument("--limit", type=int, default=0)
    ap.add_argument("-j", type=int, default=4)
    a = ap.parse_args()
    if a.list:
        for c in candidates():
            print(c)
        return 0
    if a.all:
        run_all(a.limit, a.j)
        return 0
    if not a.classes:
        print(__doc__)
        return 0
    for c in a.classes:
        if a.compare:
            print(json.dumps(compare(c), indent=1))
        else:
            text, rep = generate(c)
            print(json.dumps({k: v for k, v in rep.items()}, indent=1))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
