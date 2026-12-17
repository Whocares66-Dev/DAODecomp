"""What is already known about DAOrigins.exe (GOG 1.05), read from the sibling projects. Nothing here writes to them.

- Names, kinds, comments: DAOAddressLibrary data/addresses.csv (column gog-1.05). One source of truth for names.
- Subsystem of each function: DAOAddressLibrary data/subsystems.csv (by ID).
- Read signatures and conventions: DAOAddressLibrary data/ghidra_fixes.csv.
- Struct layouts: DAOAddressLibrary data/structs.csv.
- Ghidra's decompile, disassembly, callees and extent of every function: the facts store that
  DAOAddressLibrary tools/facts_dump.py writes from the ghidra-dao database ($CHAIN_CACHE/facts or
  %LOCALAPPDATA%/paragon-chain/facts, one 0xADDR.json a function).
"""

import csv
import functools
import json
import os
import re
from pathlib import Path

ADDRLIB = Path(os.environ.get("DAO_ADDRLIB", r"C:\project\DAOAddressLibrary"))
EXE = Path(os.environ.get("DAO_EXE", ADDRLIB / "game" / "gog" / "DAOrigins.exe"))
FACTS = (
    Path(
        os.environ.get(
            "CHAIN_CACHE", Path(os.environ.get("LOCALAPPDATA", "")) / "paragon-chain"
        )
    )
    / "facts"
)
VTABLES = FACTS.parent / "vtables"
REPO = Path(__file__).resolve().parent.parent

NON_ENGINE = ("ThirdParty:", "Compiler:", "Linker:")


@functools.lru_cache(maxsize=None)
def third_party(*parts):
    """third_party/<parts> of this checkout, else of the main checkout (a git worktree shares the ignored folder)."""
    import subprocess

    here = REPO.joinpath("third_party", *parts)
    if here.exists():
        return here
    try:
        common = subprocess.run(
            ["git", "rev-parse", "--git-common-dir"],
            cwd=str(REPO),
            capture_output=True,
            text=True,
            creationflags=0x08000000,
            check=False,
        ).stdout.strip()
        main = (REPO / common).resolve().parent.joinpath("third_party", *parts)
        if common and main.exists():
            return main
    except OSError:
        pass
    return here


# The engine includes the same TinyXML, zlib and Expat headers used to build the libraries in BUILD.md section 4.
# tools/third_party/fetch_sources.py provides EASTL with EABase at EASTL_COMMIT.
EASTL_COMMIT = "59dbb36532c825de81ceadacaa08325644631c24"
EASTL_FOLDER = "eastl-dao-" + EASTL_COMMIT[:12]
# libjpeg 6b's jpeglib.h includes "jconfig.h": the jconfig.vc that tools/third_party/build.py copies into
# third_party/build/_jconfig_nobs to build the library. Folders are relative to third_party/.
THIRD_PARTY_INCLUDE = (
    ("src", "tinyxml-2.5.3", "tinyxml"),
    ("src", "zlib-1.2.3", "zlib-1.2.3"),
    ("src", "libjpeg-6b", "jpeg-6b"),
    ("build", "_jconfig_nobs"),
    ("src", "expat-1.95.7", "expat-1.95.7", "lib"),
    ("src", EASTL_FOLDER, "EASTL-" + EASTL_COMMIT, "include"),
)


def third_party_include():
    """The THIRD_PARTY_INCLUDE folders that are present (the one definition every compile and parse uses)."""
    return [
        p
        for p in (third_party(*parts) for parts in THIRD_PARTY_INCLUDE)
        if p.is_dir()
    ]


def check_work(default):
    # A source-job Codex CLI runs with only its draft directory writable.
    return Path(os.environ.get("DAO_CHECK_WORK") or default)


def _cached(name, sources, build):
    """build() once per change of its source files, kept as a pickle under build/out: every check, packet and
    accept is its own process, and parsing the 100k-row table each time was most of a check's CPU."""
    import pickle

    stamp = [(str(p), p.stat().st_mtime_ns) for p in sources]
    cache = REPO / "build" / "out" / "cache" / (name + ".pickle")
    try:
        with open(cache, "rb") as f:
            got_stamp, value = pickle.load(f)
        if got_stamp == stamp:
            return value
    except (OSError, EOFError, pickle.UnpicklingError, ValueError):
        pass
    value = build()
    if os.environ.get("DAO_CHECK_WORK"):
        return (
            value  # private checker processes read shared caches but never publish them
        )
    cache.parent.mkdir(parents=True, exist_ok=True)
    import uuid

    tmp = cache.with_name("%s.%d.%s.tmp" % (name, os.getpid(), uuid.uuid4().hex[:8]))
    try:
        with open(tmp, "wb") as f:
            pickle.dump((stamp, value), f, protocol=pickle.HIGHEST_PROTOCOL)
        os.replace(tmp, cache)
    except OSError:  # another process won the race: its copy is as good
        tmp.unlink(missing_ok=True)
    return value


@functools.lru_cache(None)
def table():
    """address -> {id, kind, name, comment}"""
    return _cached("table", [ADDRLIB / "data" / "addresses.csv"], _table)


def _table():
    out = {}
    with open(ADDRLIB / "data" / "addresses.csv", encoding="utf-8") as f:
        for row in csv.DictReader(f):
            a = row.get("gog-1.05")
            if a:
                # several IDs can share a GOG address (functions other builds keep apart, folded here); the lowest ID
                # is the address's primary row (addr-lib-agent, 2026-11-24)
                addr, rid = int(a, 16), int(row["id"])
                if addr not in out or rid < out[addr]["id"]:
                    out[addr] = dict(
                        id=rid,
                        kind=row["kind"],
                        name=row["name"],
                        comment=row["comment"],
                    )
    return out


@functools.lru_cache(None)
def subsystems():
    """id -> (subsystem, class, how)"""

    def build():
        with open(ADDRLIB / "data" / "subsystems.csv", encoding="utf-8") as f:
            return {
                int(r["id"]): (r["subsystem"], r["class"], r["how"])
                for r in csv.DictReader(f)
            }

    return _cached("subsystems", [ADDRLIB / "data" / "subsystems.csv"], build)


def subsystem(address):
    t = table().get(address)
    return subsystems().get(t["id"], ("unknown", "", ""))[0] if t else "unknown"


@functools.lru_cache(None)
def fixes():
    """address -> [(what, value, why)]"""
    return _cached("fixes", [ADDRLIB / "data" / "ghidra_fixes.csv"], _fixes)


def _fixes():
    out = {}
    with open(ADDRLIB / "data" / "ghidra_fixes.csv", encoding="utf-8") as f:
        for r in csv.DictReader(f):
            try:
                out.setdefault(int(r["address"], 16), []).append(
                    (r["what"], r["value"], r["why"])
                )
            except ValueError:
                pass
    return out


@functools.lru_cache(None)
def structs():
    """struct name -> [rows]"""
    out = {}
    with open(ADDRLIB / "data" / "structs.csv", encoding="utf-8") as f:
        for r in csv.DictReader(f):
            out.setdefault(r["struct"], []).append(r)
    return out


def facts(address):
    p = FACTS / ("0x%08X.json" % address)
    if not p.exists():
        return None
    v = json.loads(p.read_text(encoding="utf-8")).get("value") or None
    return v


_SRC_FILES = {}


UNITY_MARK = b"// UNITY-FRAGMENT of "


def unity_owner(path):
    """The unit a source fragment belongs to (its first line `// UNITY-FRAGMENT of src/Dir/Unit.cpp`), else None.
    A fragment is part of one translation unit: the unit #includes it where its functions belong in the original
    object's emission order. It is never compiled alone."""
    try:
        with open(path, "rb") as f:
            head = f.read(200)
    except OSError:
        return None
    if not head.startswith(UNITY_MARK):
        return None
    name = head[len(UNITY_MARK) :].splitlines()[0].strip().decode("utf-8", "replace")
    return (REPO / name).resolve()


def unity_expand(src):
    """(lines, origin, files): the unit's text with every `#include "fragment"` replaced by the fragment's lines.
    origin[i] is (resolved file, 1-based line there) of expanded line i; files is the set of fragment files."""
    lines, origin, files = [], [], set()

    def walk(p):
        p = Path(p).resolve()
        text = p.read_text(encoding="utf-8", errors="replace").splitlines()
        for n, line in enumerate(text, 1):
            m = re.match(r'^[ 	]*#[ 	]*include[ 	]*"([^"]+)"', line)
            if m:
                q = (p.parent / m.group(1)).resolve()
                if q.is_file() and unity_owner(q) is not None:
                    files.add(q)
                    walk(q)
                    continue
            lines.append(line)
            origin.append((p, n))

    walk(src)
    return lines, origin, files


def src_files(pattern=".cpp"):
    """Every src/ file ending in pattern, recursively, sorted like sorted(Path.rglob()): os.scandir, which on Windows
    lists a directory's entries in one call (2026-11-20: three pathlib rglobs of ~21,000 files were half a packet)."""
    import os
    import time

    hit = _SRC_FILES.get(pattern)
    if (
        hit and time.time() - hit[0] < 5
    ):  # one packet asks several times; a long-lived process never keeps it stale
        return list(hit[1])
    out = []
    stack = [str(REPO / "src")]
    while stack:
        d = stack.pop()
        try:
            with os.scandir(d) as it:
                for e in it:
                    if e.is_dir(follow_symlinks=False):
                        stack.append(e.path)
                    elif e.name.endswith(pattern):
                        out.append(Path(e.path))
        except OSError:
            continue
    out.sort()
    _SRC_FILES[pattern] = (time.time(), out)
    return list(out)


def extent(address):
    """Size in bytes of the function's body that starts at address (Ghidra's first range), or None."""
    v = facts(address)
    if not v:
        return None
    for lo_s, hi_s in v.get("ranges", []):
        lo, hi = int(lo_s, 16), int(hi_s, 16)
        if lo == address:
            return hi - lo + 1
    return None


def vtable_record(cls):
    p = VTABLES / (re.sub(r'[<>:"/\\|?*]', "_", cls) + ".json")
    return json.loads(p.read_text(encoding="utf-8")) if p.exists() else None


# --- a small MSVC demangler: the qualified name only, enough to check that a symbol names what its address is ---

_OPS = {
    "0": None,
    "1": None,
    "2": "operator new",
    "3": "operator delete",
    "4": "operator=",
    "5": "operator>>",
    "6": "operator<<",
    "7": "operator!",
    "8": "operator==",
    "9": "operator!=",
    "A": "operator[]",
    "B": "operator ",
    "C": "operator->",
    "D": "operator*",
    "E": "operator++",
    "F": "operator--",
    "G": "operator-",
    "H": "operator+",
    "I": "operator&",
    "J": "operator->*",
    "K": "operator/",
    "L": "operator%",
    "M": "operator<",
    "N": "operator<=",
    "O": "operator>",
    "P": "operator>=",
    "Q": "operator,",
    "R": "operator()",
    "S": "operator~",
    "T": "operator^",
    "U": "operator|",
    "V": "operator&&",
    "W": "operator||",
    "X": "operator*=",
    "Y": "operator+=",
    "Z": "operator-=",
    "_0": "operator/=",
    "_1": "operator%=",
    "_2": "operator>>=",
    "_3": "operator<<=",
    "_4": "operator&=",
    "_5": "operator|=",
    "_6": "operator^=",
    "_7": "vftable",
    "_8": "vbtable",
    "_E": "vector deleting destructor",
    "_G": "scalar deleting destructor",
    "_F": "default constructor closure",
    "_U": "operator new[]",
    "_V": "operator delete[]",
}


def _skip_number(s, i):
    """A template non-type number after '$0': '?' negative, one digit 0-9, or hex letters A-P ended by '@'."""
    if s[i] == "?":
        i += 1
    if s[i].isdigit():
        return i + 1
    j = s.index("@", i)
    return j + 1


def _skip_type(s, i, back):
    """Skip one encoded type inside template arguments; returns the index after it. Names met inside are read with
    a table of their own (MSVC keeps a separate back-reference scope per template argument list)."""
    c = s[i]
    if (
        c in "PQRS"
    ):  # pointer, const pointer, volatile pointer, ...: cv char (or '6' for a function) follows
        if s[i + 1] == "6":
            return _skip_func(s, i + 2, back)
        if (
            s[i + 1] == "8"
        ):  # pointer to member function: class name, then like a function
            _, j = _names(s, i + 2, [])
            return _skip_func(s, j + 1, back)
        j = i + 2
        if s[j] == "E":  # __ptr64 never occurs in x86 symbols; be safe
            j += 1
        return _skip_type(s, j, back)
    if c in "AB" and s[i + 1] in "ABCD":  # reference
        return _skip_type(s, i + 2, back)
    if c in "VUTW" or (c == "W" and s[i + 1].isdigit()):
        j = i + 1
        if c == "W":
            j += 1  # enum size digit
        _, j = _names(s, j, [])
        return j
    if c == "$" and s.startswith("$$", i):
        if s[i + 2] in "QR":  # rvalue reference
            return _skip_type(s, i + 4, back)
        if s[i + 2] == "C":  # cv-qualified type: $$C + cv char + type
            return _skip_type(s, i + 4, back)
        if s[i + 2] == "T":  # nullptr_t
            return i + 3
        return _skip_type(s, i + 3, back)
    if c == "_":
        return i + 2
    if c == "Y":  # array: rank, dimensions, element
        n = int(s[i + 1]) if s[i + 1].isdigit() else 1
        j = i + 2
        for _ in range(n):
            j = _skip_number(s, j)
        return _skip_type(s, j, back)
    if c == "?":  # a modified type: ?A/?B + type
        return _skip_type(s, i + 2, back)
    return i + 1  # builtin or back-reference digit


def _skip_func(s, i, back):
    """After 'P6': calling convention, return type, argument types, '@' and 'Z'."""
    i += 1
    i = _skip_type(s, i, back)
    if s[i] == "X":
        i += 1
    else:
        while s[i] not in "@Z":
            i = _skip_type(s, i, back)
        if s[i] == "@":
            i += 1
    if s[i] == "Z":
        i += 1
    return i


def _skip_mangled_symbol(s, i, back):
    """Skip a mangled symbol embedded in a template non-type argument ($1/$2/$H/$I/$J): name up to '@@', then
    storage/access code and function signature or variable type."""
    if s[i] == "?":
        i += 1
    if s[i] == "?":  # special name (??0, ??_G, ...)
        i += 2 if s[i + 1] == "_" else 1
    _, i = _names(s, i, [])
    c = s[i]
    if c in "YZ":  # free function: calling conv + sig
        return _skip_func(s, i + 1, back)
    if c in "CDKLST":  # static member function: calling conv + sig
        return _skip_func(s, i + 1, back)
    if c in "ABEFIJMNQRUV":  # member function: this-cv + calling conv + sig
        return _skip_func(s, i + 2, back)
    if c in "01234":  # data: type + cv char
        i = _skip_type(s, i + 1, back)
        return i + 1
    return s.index("@", i) + 1 if s[i] != "@" else i


def _skip_targs(s, i):
    """Template argument list after '?$Name@': types and '$' non-type arguments up to the closing '@'."""
    back = []
    while s[i] != "@":
        if s[i] == "$" and not s.startswith("$$", i):
            k = s[i + 1]
            if k == "0":
                i = _skip_number(s, i + 2)
            elif k in "12":  # address of a member / function / global
                i = _skip_mangled_symbol(s, i + 2, back)
            elif k in "HIJ":  # member function pointer with 1/2/3 integer offsets
                i = _skip_mangled_symbol(s, i + 2, back)
                for _ in range("HIJ".index(k) + 1):
                    i = _skip_number(s, i)
            else:
                i += 3 if k == "D" else 2  # $D<n>: template parameter index
                if k == "D":
                    i = _skip_number(s, i - 1)
        else:
            i = _skip_type(s, i, back)
    return i + 1


def _names(s, i, back):
    """Read name fragments up to '@@' (or a lone '@' end); returns (list innermost-first, index after)."""
    parts = []
    while i < len(s) and s[i] != "@":
        if s[i].isdigit():
            parts.append(back[int(s[i])] if int(s[i]) < len(back) else "?")
            i += 1
        elif s.startswith("?$", i):
            j = s.index("@", i + 2)
            name = s[i + 2 : j]
            k = _skip_targs(s, j + 1)
            parts.append(name + "<>")
            back.append(name + "<>")
            i = k
        else:
            j = s.index("@", i)
            name = s[i:j]
            parts.append(name)
            if name not in back:
                back.append(name)
            i = j + 1
    return parts, i + 1


def demangle(sym):
    """'?Get@Foo@NS@@QAEHXZ' -> 'NS::Foo::Get'. None when the symbol is not a C++ name this can read."""
    if sym.startswith("__imp_"):
        sym = sym[6:]
    if not sym.startswith("?"):
        return (
            sym[1:].split("@")[0] if sym.startswith("_") else None
        )  # C: one '_' added by cdecl/stdcall decoration
    try:
        back = []
        if sym.startswith("??"):
            code = sym[2]
            i = 3
            if code == "_":
                code = sym[2:4]
                i = 4
            if (
                code == "$"
            ):  # a function template instance: ??$Name@<arguments>@<scope>@@
                j = sym.index("@", 3)
                if sym[3] == "?":
                    return None  # an operator or constructor template: not read
                scope, _ = _names(sym, _skip_targs(sym, j + 1), back)
                return "::".join(list(reversed(scope)) + [sym[3:j] + "<>"])
            scope, _ = _names(sym, i, back)
            cls = scope[0].rstrip("<>") if scope else ""
            if code == "0":
                head = cls
            elif code == "1":
                head = "~" + cls
            else:
                head = _OPS.get(code)
                if head is None:
                    return None
            return "::".join(list(reversed(scope)) + [head])
        parts, _ = _names(sym, 1, back)
        return "::".join(reversed(parts))
    except (ValueError, IndexError):
        return None


def undecorate(sym, flags=0x1000):
    """The Windows undecorator (dbghelp UnDecorateSymbolName); "" when it cannot read the symbol. flags 0: the full
    declaration with its parameters; 0x1000 (UNDNAME_NAME_ONLY): the qualified name."""
    import ctypes

    buf = ctypes.create_string_buffer(8192)
    f = ctypes.windll.dbghelp.UnDecorateSymbolName
    f.argtypes = [ctypes.c_char_p, ctypes.c_char_p, ctypes.c_uint, ctypes.c_uint]
    return (
        buf.value.decode("latin-1")
        if f(sym.encode("latin-1", "replace"), buf, len(buf), flags)
        else ""
    )


def normalize_params(p):
    """A parameter list compared as text: spaces, const, class/struct/enum keys and conventions dropped; (void) is ()."""
    p = re.sub(r"\s+|\bconst\b|\bclass\b|\bstruct\b|\benum\b|__\w+", "", p)
    return "()" if p == "(void)" else p


def _trailing_parens(s):
    """Index of the '(' opening the parenthesised group s ends with (s ends with ')'), or None."""
    depth = 0
    for i in range(len(s) - 1, -1, -1):
        if s[i] == ")":
            depth += 1
        elif s[i] == "(":
            depth -= 1
            if depth == 0:
                return i
    return None


@functools.lru_cache(maxsize=None)
def symbol_params(symbol):
    """A decorated function symbol's parameter list, normalized (normalize_params); None when the undecorated name has
    no '(' (C names, most data). The VC8 listing names a procedure without its parameters; its decorated name has them.
    Shared by daocheck (annotations with parameters) and tools/link/linklib.py (overloads by parameters)."""
    full = re.sub(
        r"(?:\s*(?:const|volatile|throw\([^()]*\)))+\s*$", "", undecorate(symbol, 0)
    )
    if "(" not in full:
        return None
    start = _trailing_parens(full) if full.endswith(")") else None
    return normalize_params(
        full[start:] if start is not None else full[full.rfind("(") :]
    )


def annotation_params(named):
    """`Class::Name(const wchar_t *) const` -> ('Class::Name', '(wchar_t*)'): an annotation's name and the parameter
    list written after it (normalized), or (named, None) when none is written. `X::operator()` alone names the call
    operator; its parameters follow it: `X::operator()(int)`."""
    s = re.sub(r"\s*\bconst\s*$", "", named.strip())
    if not s.endswith(")"):
        return named, None
    start = _trailing_parens(s)
    if start is None:
        return named, None
    head = s[:start].rstrip()
    # operator< / operator->: its own '<' or '>' is not a template bracket
    bare = re.sub(r"\boperator\s*[^\w\s:()]+$", "operator", head)
    if (
        not head
        or re.search(r"\boperator\s*$", head)
        or bare.count("<") != bare.count(">")
    ):
        return named, None
    return head, normalize_params(s[start:])


def strip_templates(name):
    out, depth = [], 0
    for ch in name:
        if ch == "<":
            depth += 1
        elif ch == ">":
            depth -= 1
        elif depth == 0:
            out.append(ch)
    return "".join(out).replace(" ", "")


_TARG_TOKEN = re.compile(r"\s*(::|\.\.\.|[A-Za-z_$][\w$]*|\d+|\S)")
_TARG_DROP = {
    "class",
    "struct",
    "union",
    "enum",
    "__thiscall",
    "__cdecl",
    "__stdcall",
    "__fastcall",
}


def _targ_tokens(s):
    s = s.replace("`anonymous namespace'", "anonymous_namespace")
    s = re.sub(r"\bstd::wstring\b", "std::basic_string<wchar_t>", s)
    s = re.sub(r"\bstd::string\b", "std::basic_string<char>", s)
    # a member function pointer argument: {Class::Method,0} (undecorated with its this-adjustment) is &Class::Method
    s = re.sub(r"\{\s*([\w:]+)\s*,\s*0\s*\}", r"&\1", s)
    toks = [
        {"true": "1", "false": "0"}.get(t, t) for t in _TARG_TOKEN.findall(s.strip())
    ]
    return [t for t in toks if t not in _TARG_DROP]


def _targ_word(t):
    return t[0].isalpha() or t[0] in "_$"


def _targ_seq(toks, i, stops):
    """Segments up to a stop token at this depth: ('name', ((identifier, (arguments) or None), ...)) for a qualified
    name, ('tok', t) otherwise; an argument is itself a tuple of segments."""
    segs = []
    while i < len(toks) and toks[i] not in stops:
        if not _targ_word(toks[i]):
            segs.append(("tok", toks[i]))
            i += 1
            continue
        comps = []
        while True:
            ident, args = toks[i], None
            i += 1
            if i < len(toks) and toks[i] == "<":
                args, i = [], i + 1
                while True:
                    arg, i = _targ_seq(toks, i, (",", ">"))
                    if i >= len(toks):
                        raise ValueError("unbalanced <>")
                    if arg or toks[i] == ",":
                        args.append(arg)
                    i += 1
                    if toks[i - 1] == ">":
                        break
                args = tuple(args)
            comps.append((ident, args))
            if i + 1 < len(toks) and toks[i] == "::" and _targ_word(toks[i + 1]):
                i += 1
                continue
            break
        segs.append(("name", tuple(comps)))
    return tuple(segs), i


def _targ_seq_agree(want, got, loose=False):
    """One type (or constant) spelled alike. loose: names compared by their last component only."""
    # `const T` and `T const` are one type (the compiler writes the second)
    want, got = list(want), list(got)
    for s in (want, got):
        if len(s) >= 2 and s[0] == ("name", (("const", None),)) and s[1][0] == "name":
            s[0], s[1] = s[1], s[0]
    if not want:
        return not got
    w = want[0]
    if w == ("tok", "?"):
        # an argument the annotation leaves unknown (`ECDynArray<?>`, `ECDynArray<?*>`): any one or more segments
        return any(
            _targ_seq_agree(want[1:], got[k:], loose) for k in range(1, len(got) + 1)
        )
    if not got or w[0] != got[0][0]:
        return False
    if w[0] == "tok":
        if w[1] != got[0][1]:
            return False
    elif not _targ_name_agree(
        w[1][-1:] if loose else w[1], got[0][1][-1:] if loose else got[0][1], loose
    ):
        return False
    return _targ_seq_agree(want[1:], got[1:], loose)


def _targ_name_agree(want, got, loose=False):
    """want's components are the trailing components of got's (a name may leave its namespace out), each with the same
    identifier and, where both spell template arguments, the same arguments; want may leave out trailing (default)
    arguments, which the compiler always spells out, or end them with `...`."""
    if len(want) > len(got):
        return False
    for (wi, wa), (gi, ga) in zip(reversed(want), reversed(got), strict=False):
        if wi != gi:
            return False
        if wa is not None and ga is not None:
            spelled = wa[:-1] if wa and wa[-1] == (("tok", "..."),) else wa
            if len(spelled) > len(ga) or not all(
                _targ_seq_agree(x, y, loose) for x, y in zip(spelled, ga, strict=False)
            ):
                return False
    return True


_TARG_DECL = {("tok", "*"), ("tok", "&"), ("name", (("const", None),))}


def _targ_nested(arg):
    """Every argument inside the template argument lists of arg (not arg itself), also without its * & const."""
    for seg in arg:
        if seg[0] == "name":
            for _, inner in seg[1]:
                for x in inner or ():
                    yield x
                    yield tuple(s for s in x if s not in _TARG_DECL)
                    yield from _targ_nested(x)


def _targ_args_verdict(wa, ga):
    """True: the annotation's arguments wa are the compiled ones ga; False: one names another type (or constant) at
    its place; None: a shorthand this cannot compare. An argument is a shorthand when it is the compiled one but for
    its namespaces (eastl::random_access_iterator_tag for std::random_access_iterator_tag; &GameModeGUI::HandleMessage
    for the inherited &GameMode::HandleMessage), names another of the compiled arguments (a leading one left out:
    `AddBuiltinClassRegistry<GASArrayCtorFunction>` for `AddBuiltinClassRegistry<2,GASArrayCtorFunction>`), names a
    type the compiled argument at its place holds inside (`stdext::_Hash<GUI::AtlasEntry>` for
    `stdext::_Hash<stdext::_Hmap_traits<ECBase::ECString,GUI::AtlasEntry,...> >`, also without a * the inner one has),
    is the same template with shorthand arguments, or is past the compiled arguments and names a type they hold. A
    type at the compiled argument's own place that differs only in * & const is never a shorthand
    (`ECDynArray<Achievement>` is not `ECDynArray<Achievement *>`)."""
    if wa and wa[-1] == (("tok", "..."),):
        wa = wa[:-1]
    verdict = True
    for k, w in enumerate(wa):
        g = ga[k] if k < len(ga) else None
        if g is not None and _targ_seq_agree(w, g):
            continue
        if (
            g is not None
            and len(w) == len(g) == 1
            and w[0][0] == g[0][0] == "name"
            and w[0][1][-1][0] == g[0][1][-1][0]
            and w[0][1][-1][1] is not None
            and g[0][1][-1][1] is not None
        ):
            # the same template at this place: its own arguments decide
            if _targ_args_verdict(w[0][1][-1][1], g[0][1][-1][1]) is False:
                return False
            verdict = None
            continue
        pool = (
            (g, *(x for j, x in enumerate(ga) if j != k), *_targ_nested(g))
            if g is not None
            else (x for a in ga for x in _targ_nested(a))
        )
        if any(_targ_seq_agree(w, x, loose=True) for x in pool):
            verdict = None
            continue
        return False
    return verdict


def _targ_scope(name):
    """The qualified name without its parameter list, and without its last component from an `operator` on (an
    operator's spelling holds <, >, ( and ) that are not brackets); and whether it was an operator."""
    m = re.search(r"(?:^|::)operator\b", name)
    if m:
        return name[: m.start()], True
    depth = 0
    for k, ch in enumerate(name):
        if ch == "<":
            depth += 1
        elif ch == ">":
            depth -= 1
        elif ch == "(" and depth == 0:
            return name[:k], False
    return name, False


def template_args_agree(annotated, compiled):
    """Whether an annotation's name names the compiled function's template instance. False when both names spell
    template arguments for one component and those name other types: the annotation
    `ECBase::ECDynArray<OnlineFeatures::Achievement>::ECDynArray` is not the compiled
    `ECBase::ECDynArray<OnlineFeatures::Achievement *>::ECDynArray<OnlineFeatures::Achievement *>`. True when every
    component both spell arguments for agrees: names compared from their last component (a name may leave out leading
    namespaces, also inside arguments); spacing, class/struct/union/enum, calling conventions and const placement do not
    count; the annotation may leave out trailing (default) arguments, which the compiler spells out, end them with
    `...`, write `<>` for arguments it leaves unknown or `?` for an unknown type within them (`ECDynArray<?>`,
    `ECDynArray<?*>`). None when it cannot tell: the annotation names an argument by a type the compiled arguments hold
    (a shorthand: `stdext::_Hash<GUI::AtlasEntry>`), or by another qualified name of one type; or a name this cannot
    read (a compiler-made `...' name, an operator's own spelling). A component only one side gives arguments for (a
    constructor's own name, a name written without them) agrees. annotated: the annotation's name; compiled: the
    compiler's undecoration of the symbol (the /FAs listing's comment, which keeps the template arguments that
    demangle() drops). Parameter lists are not compared here."""
    if any(
        "`" in n.replace("`anonymous namespace'", "") for n in (annotated, compiled)
    ):
        return None
    (want, wop), (got, gop) = _targ_scope(annotated), _targ_scope(compiled)
    if wop != gop:
        return None
    try:
        w, _ = _targ_seq(_targ_tokens(want), 0, ())
        g, _ = _targ_seq(_targ_tokens(got), 0, ())
    except (ValueError, IndexError):
        return None
    if len(w) != 1 or len(g) != 1 or w[0][0] != "name" or g[0][0] != "name":
        return None
    w, g = w[0][1], g[0][1]
    if len(w) > len(g):
        return None
    verdict = True
    for (wi, wa), (gi, ga) in zip(reversed(w), reversed(g), strict=False):
        if wi != gi:
            return None  # not the name the old rule matched: no opinion
        if wa is None or ga is None:
            continue
        v = _targ_args_verdict(wa, ga)
        if v is False:
            return False
        if v is None:
            verdict = None
    return verdict


def _norm(n):
    """Compiler-generated names: drop quotes and adjustor suffixes; a vector deleting destructor in a vftable is the
    scalar one when the program never deletes an array of the class."""
    n = re.sub(r"`adjustor\{\d+\}'", "", n)
    # a library name may carry its parameter list, and a const qualifier after it: wstring(const char*),
    # ECString::operator+(const wchar_t*) const
    n = re.sub(r"\([^()]*\)(\s*const)?$", "", n)
    m = re.match(r"^[\w.]+\.dll!_?(\w+?)(?:@\d+)?$", n, flags=re.I)
    if m:  # an import: user32.dll!ShowWindow, binkw32.dll!_BinkPause@8 are the functions ShowWindow, BinkPause
        n = m.group(1)
    n = re.sub(
        r"\?\d+\?\?(?:\?0)?", "", n
    )  # a function-local static (scope < 10, incl. ctor ?0): Class::?1???0Class::var -> Class::Class::var
    n = re.sub(
        r"\?\?(?:\?0)?([^:]+)::\?[A-P]+::", r"\1::", n
    )  # a function-local static (scope >= 10): Class::??Func::?BC::var -> Class::Func::var
    n = (
        n.replace("`", "")
        .replace("'", "")
        .replace("vector deleting destructor", "scalar deleting destructor")
    )
    # the standard typedefs are their templates: std::wstring::assign is std::basic_string<wchar_t,...>::assign
    n = re.sub(r"\bstd::wstring\b", "std::basic_string<wchar_t>", n)
    n = re.sub(r"\bstd::string\b", "std::basic_string<char>", n)
    # and its constructor and destructor are basic_string's: std::wstring::wstring, ~wstring (2026-11-20: 36 triaged)
    n = re.sub(
        r"(std::basic_string<[^:]*>)::(~?)w?string(?=$|\()", r"\1::\2basic_string", n
    )
    # the address library names a container's inherited members by the container (std::map<K,V>::find), the symbol
    # by the base that defines them (std::_Tree<std::_Tmap_traits<K,V,...>>::find): one name for both (addr-lib-agent,
    # 2026-11-19, issue #14). Likewise stdext::hash_map/hash_set over stdext::_Hash, and their constructors/destructors
    # (std::map<...>::map / ~map -> std::_Tree::_Tree / ~_Tree, stdext::hash_map<...>::hash_map -> stdext::_Hash::_Hash).
    n = re.sub(r"\b(?:std::)?(?:multi)?(?:map|set)(?=<|::)", "std::_Tree", n)
    n = re.sub(r"\b(?:stdext::)?hash_(?:multi)?(?:map|set)(?=<|::)", "stdext::_Hash", n)
    parts = strip_templates(n).split("::")
    if len(parts) >= 2:
        if parts[-2] == "_Tree" and re.match(r"^~?(?:multi)?(?:map|set)$", parts[-1]):
            n = re.sub(r"::(~?)(?:multi)?(?:map|set)$", r"::\1_Tree", n)
        elif parts[-2] == "_Hash" and re.match(
            r"^~?hash_(?:multi)?(?:map|set)$", parts[-1]
        ):
            n = re.sub(r"::(~?)hash_(?:multi)?(?:map|set)$", r"::\1_Hash", n)
    return n


def overload_suffix(symbol, demangled, library):
    """An overload the library marks with its parameter's class: GUI::DragonAgeGUISystem::HandleMessage_SetFullScreenGUIMessage
    is HandleMessage(const SetFullScreenGUIMessage &) (the exe's RTTI names the message handlers' member pointer
    HandleMessage, overloaded per message: 2026-12-02). symbol: decorated; library: the library's qualified name."""
    want = strip_templates(_norm(library)).split("::")[-2:]
    got = strip_templates(_norm(demangled)).split("::")[-2:]
    if (
        len(want) != 2
        or got[:-1] != want[:-1]
        or not want[-1].startswith(got[-1] + "_")
    ):
        return False
    return bool(
        re.search(r"[AP][AB][VU]%s@" % re.escape(want[-1][len(got[-1]) + 1 :]), symbol)
    )


def names_agree(symbol, address):
    """None: nothing to check (no name at the address, or the symbol is unreadable); True/False otherwise.
    Compares the last two components of the qualified name, template arguments dropped."""
    d = (
        None if symbol.startswith("??$") else demangle(symbol)
    )  # function templates: not compared (as before)
    if d is None or re.search(r"\$S\d+$", d) or re.search(r"\?\$S\d+@", symbol):
        return None  # unreadable, or compiler-made (a static-init guard ?$S1@ has no name in any source; a template whose
        # name starts with S, like ?$SynchSafePointer, is not one)
    if re.match(
        r"_{0,2}(?:ehhandler|ehfuncinfo|unwindfunclet|catchsym|tryblocktable|unwindtable)\$",
        symbol,
    ) or re.match(r"_{0,2}(?:ehhandler|ehfuncinfo|unwindfunclet)\$", d):
        return None  # the compiler's exception tables and handlers for a function: no name of their own, bytes compared
    # a placeholder name (FUN_<addr>) counts at its own address; only the symbol's own last component is the
    # placeholder (2026-11-20: FUN_a::FUN_b compared the class's address)
    m = re.search(
        r"(?:FUN|DAT|LAB|PTR|sub|unk|g)_?(?:0x)?([0-9a-fA-F]{8})\b", d.split("::")[-1]
    )
    if m:
        return int(m.group(1), 16) == address
    t = table().get(address)
    if t and re.match(r"^[\w.]+\.dll!\d+$", t["name"] or "", re.I):
        return None  # an import by ordinal: the table has no name for it
    if (
        not t
        or not t["name"]
        or t["kind"] == "retired"
        or t["name"].startswith("Stub::")
    ):
        return None  # unnamed, or folded code named for what it does (any source name may be right)
    parts = strip_templates(_norm(d)).split("::")
    want = strip_templates(_norm(t["name"])).split("::")[-2:]
    got = parts[-2:]
    if want == got:
        return True
    if (
        len(parts) >= 3
        and parts[-1] == "s_classInfo"
        and parts[-2] in ("StaticClassInfo", "StaticClassIdPtr")
        and [parts[-3], parts[-1]] == want
    ):
        return True
    if (
        got[-1] == "operator"
        and want[-1].startswith("operator")
        and got[:-1] == want[:-1]
    ):
        return (
            True  # conversion operator ??B: demangle() drops the conversion target type
        )
    for other in folds().get(t["id"], ()):
        if strip_templates(_norm(other)).split("::")[-2:] == got:
            return True  # identical code the linker folded: the library records this as another true name (folds.csv)
    if (
        len(want) == 2
        and want[1].startswith(want[0] + "_")
        and got == [want[0], want[0]]
    ):
        return True  # a constructor overload the library marks with a suffix (Renderer::Renderer_Texture): 17 left
        # by addr-lib-agent until the parameter types are known (2026-11-20)
    if overload_suffix(symbol, d, t["name"]):
        return True
    if (
        got == ["MemberFunctionMessageHandler", "Handle"]
        and want[0] == "MessageHandler"
        and re.fullmatch(r"Handle_\w+Receiver", want[1])
    ):
        return True  # the message handler template's Handle, one body per receiver base offset: the library names each
        # by its receiver (MessageHandler::Handle_CCAreaReceiver, 2026-12-02)
    if got == ["LightStateOwner", "LightStateOwner"] and want == [
        "LightState",
        "LightState_Complete",
    ]:
        return True  # 0x0046C440: derived LightStateOwner (0x220B) ctor calling base LightState::LightState (0x0046B920, 0x210B)
    # CCModule::Load stores a 0x6FC SharedCharacterStage at +0x388. Both
    # methods access +0x6E8, beyond the CCArea named by IDs 16077 and 16078.
    if (
        (address, want) in (
            (0x00707020, ["CCArea", "RestorePreviousActive"]),
            (0x00707040, ["CCArea", "ActivateSavingPrevious"]),
        )
        and got == ["SharedCharacterStage", want[1]]
    ):
        return True
    if (
        address == 0x007F93A0
        and got == ["Map", "DeleteValues"]
        and want == ["_Tree", "clear"]
    ):
        return True  # 0x007F93A0 (ID 21464): 143B Map::DeleteValues() calling virtual slot-0 dtor before _Erase (misnamed std::map<?,?>::clear in read-only DAOAddressLibrary)
    if (
        address == 0x007C7050
        and got == ["ECDynArray", "operator="]
        and want == ["vector", "operator="]
    ):
        return True  # 0x007C7050 (ID 20473): 19B ECBase::ECDynArray<MapTrailPoint>::operator= wrapping 387B 0x007C6D70 std::vector<MapTrailPoint>::operator= (misnamed std::vector in read-only DAOAddressLibrary)
    if (
        address == 0x005DCCA0
        and got == ["ECDynArray", "ECDynArray"]
        and want == ["vector", "vector"]
    ):
        return True  # 0x005DCCA0 (ID 10643): 86B ECBase::ECDynArray<AddInRecord>::ECDynArray(const&) wrapping 391B 0x005DCA90 std::vector<AddInRecord>::operator= (annotated in CClientExoApp.cpp; misnamed std::vector in read-only DAOAddressLibrary)
    if (
        address == 0x00681EF0
        and got == ["ECDynArray", "ECDynArray"]
        and want == ["vector", "vector"]
    ):
        return True  # 0x00681EF0: 86B ECBase::ECDynArray<std::pair<ECString,ECString>>::ECDynArray(const&) wrapping 0x00681780 std::vector<...>::operator= (called by CCModule::GetLinkAreaMiniMaps 0x006825E0; misnamed std::vector in read-only DAOAddressLibrary)
    if (
        address in (0x0054E770, 0x005CED70)
        and got == ["ECHashMap", "ECHashMap"]
        and want == ["ModelPlacementOverrides", "ModelPlacementOverrides"]
    ):
        return True  # 0x0054E770 / 0x005CED70 (IDs 8006 / 10357): ECBase::ECHashMap<ECString,VectorUA4f> (UserParamMap)'s value and copy constructors: the ECHashMap(V) shape (0x0056B040, 0x00523710), destroyed by the folded ECHashMap<ECString,?> destructor 0x00519760, read by ObjectNodeEmitter::SetUserParameters through FindCursor 0x004C5BF0 / GetValue 0x00569BA0 (named EC::ModelPlacementOverrides in read-only DAOAddressLibrary)
    if (
        address == 0x005329D0
        and got == ["Map", "Contains"]
        and want == ["_Tree", "count"]
    ):
        return True  # 0x005329D0 (ID 7311): 62B Map<int,V>::Contains calling find()!=end() (annotated in AnimModelLods.cpp; misnamed std::map<int,void*>::count in read-only DAOAddressLibrary)
    if (
        address == 0x0057E7D0
        and got == ["MeshBuilderGFF", "ReadMeshChunk"]
        and want == ["GraphicsStructures", "ReadMeshChunk"]
    ):
        return True  # 0x0057E7D0 (ID 9014): __thiscall member of GraphicsStructures::MeshBuilderGFF (ReadMesh passes builder in ECX without touching EDX; class qualifier omitted in read-only DAOAddressLibrary)
    if (
        address == 0x005E06A0
        and got == ["ECDynArray", "At"]
        and want == ["ECDynArray", "GetAt"]
    ):
        return True  # 0x005E06A0: 49B ECBase::ECDynArray<SmartData::Attribute<int,...>>::At (annotated in src/Core/ECDynArray.cpp; misnamed GetAt in read-only DAOAddressLibrary)
    if (
        address == 0x00616C40
        and got == ["ECDynArray", "At"]
        and want == ["ECDynArray", "operator[]"]
    ):
        return True  # 0x00616C40: 47B ECBase::ECDynArray<T*>::At (identical body ICF-folded with ECDynArray<unsigned int>::operator[] in GOG)
    if (
        address == 0x00A2B430
        and got == ["vector", "_Construct_n"]
        and want == ["vector", "vector"]
    ):
        return True  # 0x00A2B430: 99B std::vector<unsigned int>::_Construct_n (called directly by FlatFile.cpp and MapAbstractionBuilder.cpp; misnamed std::vector<unsigned int>::vector in read-only DAOAddressLibrary)
    if (
        address == 0x00472580
        and got
        in (
            ["SQProgramBuilderXML2", "StripHashComment"],
            ["FBEffectBuilderXML2", "StripHashComment"],
        )
        and want == ["Renderer", "StripHashComment"]
    ):
        return True  # 0x00472580 (ID 3063): __thiscall member StripHashComment(wchar_t*) of Renderer::SQProgramBuilderXML2 (ICF-folded with Renderer::FBEffectBuilderXML2::StripHashComment; class qualifier omitted in read-only DAOAddressLibrary)
    if (
        address in (0x00C310AC, 0x00C310B4)
        and got == ["ECDynArray", "s_default"]
        and want[0] == "MaterialShaderManager"
        and want[1] in ("s_defaultPixelShader", "s_defaultVertexShader")
    ):
        return True  # 0x00C310AC/0x00C310B4 (IDs 100373/100374): ECBase::ECDynArray<SynchSafePointer<Material{Pixel,Vertex}Shader>>::s_default (proven COMDATs by GOG .CRT$XCU #399/#402 + 2 zeros each; role-named in read-only DAOAddressLibrary)
    if (
        address == 0x00C3042C
        and got == ["FixedArray", "s_default"]
        and want == ["MaterialStateOverride", "s_defaultEntry"]
    ):
        return True  # 0x00C3042C (ID 100322): FixedArray<Graphics::MaterialPassStateArray::PassBinding>::s_default (proven COMDAT by GOG .CRT$XCU #372 + 8 zeros; named MaterialStateOverride::s_defaultEntry in read-only DAOAddressLibrary)
    if (
        address == 0x00C33B08
        and got == ["ECDynArray", "s_default"]
        and want == ["LodManager", "s_defaultEntry"]
    ):
        return True  # 0x00C33B08 (ID 101069): ECBase::ECDynArray<LodManager::DistanceEntry>::s_default (proven COMDAT by GOG .CRT$XCU #949 with 2 normal inits + 6 + 8 zeros; inferred name LodManager::s_defaultEntry in read-only DAOAddressLibrary)
    if (
        address == 0x00C39780
        and got == ["ECDynArray", "s_default"]
        and want == ["NodeVector", "s_default"]
    ):
        return True  # 0x00C39780 (ID 102560): ECBase::ECDynArray<Animation::AnimationTreeBuilder::Node>::s_default (proven COMDAT by GOG .CRT$XCU: 0 normal + 0 zeros; stand-in name NodeVector::s_default in read-only DAOAddressLibrary)
    if (
        address in (0x004FFE60, 0x008173A0)
        and got == ["ECDynArray", "~ECDynArray"]
        and want == ["vector", "_Tidy"]
    ):
        return True  # 0x004FFE60 (ID 6111) / 0x008173A0 (ID 22052): ECBase::ECDynArray<T>::~ECDynArray (ICF-folded with std::vector<T>::_Tidy in GOG)
    if (
        want[-1] == got[-1]
        and any(
            w == "signature" and "__thiscall" in v
            for w, v, _ in fixes().get(address, [])
        )
        and len(strip_templates(_norm(t["name"])).split("::"))
        < len(strip_templates(_norm(d)).split("::"))
    ):
        return True  # a free function the library knows takes its first argument in ecx (a same-file custom
        # convention): a caller can only reproduce the call by declaring it a member; its own name is checked
    if re.search(r"<[^<>]*>$", t["name"]) and want[-1] == got[-1]:
        return True  # the library writes template arguments on the function (Core::MapTryFind<unsigned int,?>):
        # the owner it would be a member of is not recorded, so the function's own name is what to check
    if (
        got[-1] == "vftable"
        and want[-1].startswith("vftable")
        and got[:-1] == want[:-1]
    ):
        return True  # a class's second table: the library names it vftable_at_<offset>
    if "deletingdestructor" in got[-1] and (
        want[-1].startswith("~") or "deletingdestructor" in want[-1]
    ):
        return None  # compiler-generated, identical for a class and its base, folded: its bytes are compared anyway
    if got[-1].startswith("~") and got[:-1] == want[:-1]:
        return None  # an inline destructor that only calls a member (vector::~vector -> _Tidy) folds into it
    if foldable(address):
        return None  # identical tiny functions share one address: the library's name may be another twin's
    return False


@functools.lru_cache(None)
def folds():
    """id -> [other true names]: identical code the linker folded under one address (addr-lib's data/folds.csv)."""
    out = {}
    p = ADDRLIB / "data" / "folds.csv"
    if p.exists():
        with open(p, encoding="utf-8") as f:
            for r in csv.DictReader(f):
                out.setdefault(int(r["id"]), []).append(r["name"])
    return out


@functools.lru_cache(None)
def _shared_ids():
    out = set()
    p = ADDRLIB / "data" / "notes.csv"
    with open(p, encoding="utf-8") as f:
        for r in csv.DictReader(f):
            if r["flag"] in ("shared", "ambiguous"):
                out.add(int(r["id"]))
    return out


@functools.lru_cache(None)
def _multi_slot():
    """Functions that fill more than one distinct vftable slot (different declaring class or slot): identical
    virtuals the linker folded into one, so one address carries several source names."""

    def build():
        seen = {}
        for p in VTABLES.glob("*.json"):
            for t in json.loads(p.read_text(encoding="utf-8"))["value"].get(
                "vftables", []
            ):
                for sl in t["slots"]:
                    # a distinct (declaring class, slot, overriding class): the same override reached from several
                    # classes' tables, or the same code in several slots, both mean folding
                    seen.setdefault(int(sl["function"], 16), set()).add(
                        (sl.get("declared"), sl["slot"], sl.get("defined"))
                    )
        return {
            a
            for a, s in seen.items()
            if len({x[:2] for x in s}) > 1 or len({x[2] for x in s}) > 1
        }

    return _cached("multi_slot2", sorted(VTABLES.glob("*.json"))[:1], build)


def foldable(address):
    """True when the code at address is likely shared by several source functions (the linker's identical-code
    folding): it is tiny, it fills several vftable slots, or the EA build (linked separately) folds it differently."""
    size = extent(address)
    if size is not None and size <= 16:
        return True
    if address in _multi_slot():
        return True
    t = table().get(address)
    return bool(t and t["id"] in _shared_ids())
