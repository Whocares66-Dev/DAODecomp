#!/usr/bin/env python3
"""Move files off their private SmartData view (Attribute, ObserverNotification, InternalStorage, member lookups,
SmartObject) onto the real headers in include/SmartData/.

usage: python tools/absorb_smartdata.py [--files list.txt | --all] [--offset N --count M] [--jobs 8] [--dry-run]
           [--only ctor,dtor,lookup,strip] [--json out.json]

For each .cpp under src/ that declares `namespace SmartData { ... }` itself and does not include a SmartData header:
  ctor/dtor  a file of one function that is SmartData::Attribute<T,L,S,N>'s constructor or destructor: T,L,S,N are the
             address library's name at the function's address; the body is regenerated on the real Attribute.h
             (value, copy and copy-from-value constructor forms are tried in turn)
  lookup     a file of one IndexedPointerMemberLookup / IndexedMemberLookup GetMemberName: an explicit specialization on
             the real header with the array type from the library name
  strip      every other file: the private namespace SmartData blocks are removed and the real headers included
Each result is checked with daocheck; the file is replaced only if every annotated function matches (a compile error
counts as a failure). Nothing outside the listed files changes. Prints one line per file and a summary.
"""

import argparse
import json
import re
import subprocess
import sys
import tempfile
from collections import Counter
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import daodb  # noqa: E402

REPO = daodb.REPO
CNW = getattr(subprocess, "CREATE_NO_WINDOW", 0) | getattr(
    subprocess, "BELOW_NORMAL_PRIORITY_CLASS", 0
)
PRIM = {
    "int",
    "bool",
    "float",
    "short",
    "char",
    "unsigned",
    "long",
    "double",
    "void",
    "const",
    "wchar_t",
}


def balanced(s, i, o, c):
    """index of the bracket closing the one at s[i], or -1"""
    d = 0
    for j in range(i, len(s)):
        if s[j] == o:
            d += 1
        elif s[j] == c:
            d -= 1
            if d == 0:
                return j
    return -1


def split_args(a):
    out, d, cur = [], 0, ""
    for ch in a:
        if ch == "<":
            d += 1
        if ch == ">":
            d -= 1
        if ch == "," and d == 0:
            out.append(cur.strip())
            cur = ""
        else:
            cur += ch
    out.append(cur.strip())
    return out


def strip_namespace_blocks(t, names=("SmartData",)):
    """remove every top-level `namespace <name> { ... }`"""
    pat = re.compile(r"^namespace\s+(%s)\s*\{" % "|".join(names), re.M)
    out, i = "", 0
    while True:
        m = pat.search(t, i)
        if not m:
            return out + t[i:]
        e = balanced(t, m.end() - 1, "{", "}")
        if e < 0:
            return out + t[i:]
        out += t[i : m.start()]
        i = e + 1


ECBASE_STANDINS = {"ECHashMap", "ECHashParams", "ECDynArray"}


# private stand-in blocks that stand for a real header: namespace -> {declared name: header that brings in the real one}
REAL_OF = {
    "ECBase": {
        "ECHashMap": "ECBase/ECHashMap.h",
        "ECHashParams": "ECBase/ECHashMap.h",
        "ECDynArray": "ECBase/ECDynArray.h",
        "ECString": "ECBase/ECString.h",
    },
    "std": {
        "vector": "<vector>",
        "list": "<list>",
        "wstring": "<string>",
        "basic_string": "<string>",
        "string": "<string>",
        "less": "<functional>",
        "pair": "<utility>",
        "allocator": "<memory>",
        "map": "<map>",
        "set": "<set>",
    },
    "Messages": {
        "MessageReceiver": "Messages/MessageReceiver.h",
        "Observer": "Messages/Observer.h",
        "MessageObserver": "Messages/MessageObserver.h",
        "IObservable": "Messages/IObservable.h",
        "Observable": "Messages/Observable.h",
    },
}


OLD_REAL = {
    "ECBase": {"ECHashMap", "ECHashParams", "ECDynArray"},
    "std": {"vector", "list"},
}


def strip_ecbase_standins(t, std=True, old=False):
    """remove the private stand-ins for what the real headers bring in (REAL_OF): blocks `namespace X { ... }` that only
    declare such names (only vector/list of `std` when std is False). Returns the text with the real includes in front"""
    inc = []
    for ns, names in REAL_OF.items():
        if old and ns not in OLD_REAL:
            continue
        allowed = set(names) if (std or ns != "std") else {"vector", "list"}
        if old:
            allowed &= OLD_REAL[ns]
        t, got = strip_standin_blocks(t, ns, allowed)
        for n in got:
            h = names[n]
            line = "#include %s\n" % (h if h.startswith("<") else '"%s"' % h)
            if line not in inc and line not in t:
                inc.append(line)
    return "".join(inc) + t


def strip_standin_blocks(t, ns, allowed):
    pat = re.compile(r"^namespace\s+%s\s*\{" % ns, re.M)
    out, i, got = "", 0, []
    while True:
        m = pat.search(t, i)
        if not m:
            return out + t[i:], got
        e = balanced(t, m.end() - 1, "{", "}")
        if e < 0:
            return out + t[i:], got
        blk = t[m.start() : e + 1]
        names = set(
            re.findall(
                r"\b(?:class|struct)\s+(\w+)", re.sub(r"template\s*<[^>]*>", "", blk)
            )
        )
        drop = bool(names) and names <= allowed
        if drop:
            got += sorted(names)
        out += t[i : m.start()] + ("" if drop else blk)
        i = e + 1


def strip_private_stub(t):
    """a private `class Stub { ... };` (a few of the folded bodies) is dropped for the shared include/Stub.h, which
    declares them all under their address-derived names"""
    m = re.search(r"^class Stub\s*\{", t, re.M)
    if not m:
        return t
    e = balanced(t, m.end() - 1, "{", "}")
    if e < 0 or t[e + 1 : e + 2] != ";":
        return t
    t = t[: m.start()] + t[e + 2 :].lstrip("\n")
    return t if '"Stub.h"' in t else '#include "Stub.h"\n' + t


def lib_name(addr):
    row = daodb.table().get(addr)
    return row["name"] if row else ""


def targs(name, cls):
    """template arguments of `cls<...>` in a library name"""
    i = name.find(cls + "<")
    if i < 0:
        return None
    s = i + len(cls)
    e = balanced(name, s, "<", ">")
    return split_args(name[s + 1 : e]) if e > 0 else None


def tidy(x):
    return x.replace(" >", ">").replace(">>", "> >")


def forward_decls(T, body):
    out, seen = "", set()
    for q in re.findall(r"[A-Za-z_][A-Za-z_0-9:]*", T):
        if q in PRIM or q.startswith(("ECBase", "std", "SmartData")) or q in seen:
            continue
        seen.add(q)
        if re.search(
            r"\b(class|struct)\s+" + re.escape(q.split("::")[-1]) + r"\b", body
        ):
            continue
        if "::" in q:
            ns, n = q.rsplit("::", 1)
            out += "namespace %s { class %s; }\n" % (
                ns.replace("::", " { namespace "),
                n,
            )
        else:
            out += "class %s;\n" % q
    return out


def includes_for(T):
    inc = ""
    if "ECDynArray" in T:
        inc += '#include "ECBase/ECDynArray.h"\n'
    if "ECString" in T:
        inc += '#include "ECBase/ECString.h"\n'
    if "ECHash" in T:
        inc += '#include "ECBase/ECHashMap.h"\n'
    return inc


def clean_preamble(body):
    body = re.sub(
        r"^#\s*(define|undef)\s+(vector|std|_VECTOR_|_HASH_MAP_|msvc_vector)\b.*\n",
        "",
        body,
        flags=re.M,
    )
    body = re.sub(
        r'^#include\s+(<vector>|"Messages/Observable.h"|"SmartData/IAttribute.h"|"Stub.h"|"ECBase/[^"]*"'
        r'|"SmartData/Attribute.h")[^\n]*\n',
        "",
        body,
        flags=re.M,
    )
    body = re.sub(
        r"^inline\s+(SmartData::)?IAttribute::~IAttribute\(\)\s*\{\}\n",
        "",
        body,
        flags=re.M,
    )
    body = strip_namespace_blocks(body, ("SmartData", "ECBase"))
    body = re.sub(r"^//[^\n]*Observable[^\n]*\n", "", body, flags=re.M)
    body = re.sub(
        r"^template\s*<[^>]*>\s*(class|struct)\s+ECDynArray;\n", "", body, flags=re.M
    )
    return re.sub(r"\n{3,}", "\n\n", body).strip("\n")


def single_function(t):
    m = list(re.finditer(r"// FUNCTION: (0x[0-9A-Fa-f]+)", t))
    return (m[0], int(m[0].group(1), 16)) if len(m) == 1 else (None, None)


def build_attr(t, variant):
    """ctor / dtor of SmartData::Attribute: (text, kind) or None"""
    m, addr = single_function(t)
    if not m:
        return None
    head = t[m.start() :].split("{")[0]
    if "~Attribute" in head:
        kind = "dtor"
    elif re.search(r"Attribute::Attribute\(|>::Attribute\(", head):
        kind = "ctor"
    else:
        return None
    a = targs(lib_name(addr), "SmartData::Attribute")
    if not a or len(a) != 4:
        return None
    T, L, S, N = [tidy(x) for x in a]
    if kind == "ctor" and not S.endswith("InternalStorage"):
        return None

    def q(x):
        return x if x.startswith("SmartData::") else "SmartData::" + x

    cls = "SmartData::Attribute<%s, %s, %s, %s>" % (T, q(L), q(S), q(N))
    if kind == "dtor":
        fn = "template<>\n%s::~Attribute()\n{\n}\n" % cls
    elif variant == "value":
        fn = (
            "template<>\n%s::Attribute(%s const& value) : InternalStorage<%s>(value) {}\n"
            % (cls, T, T)
        )
    elif variant == "copy":
        fn = (
            "template<>\n%s::Attribute(const Attribute& other) : InternalStorage<%s>(other) {}\n"
            % (cls, T)
        )
    else:
        fn = (
            "template<>\n%s::Attribute(const Attribute& other) : InternalStorage<%s>(other.value) {}\n"
            % (cls, T)
        )
    body = t[: m.start()]
    keep = ""
    if kind == "dtor":
        # a destructor file keeps its vector specializations (they stand for the exe's vector _Tidy for the element)
        keep = "".join(
            x + "\n"
            for x in re.findall(
                r"^template\s*<>\s*void std::vector[^\n]*$", body, flags=re.M
            )
        )
        body = re.sub(
            r"^template\s*<>\s*void std::vector[^\n]*\n", "", body, flags=re.M
        )
        body = re.sub(
            r"^#\s*(define|undef)\s+(vector|std|_VECTOR_|_HASH_MAP_|msvc_vector)\b.*\n",
            "",
            body,
            flags=re.M,
        )
        keep = (
            '#include <vector>\n#include "Messages/Observable.h"\n#include "SmartData/IAttribute.h"\n'
            + keep
            + "inline SmartData::IAttribute::~IAttribute() {}\n"
        )
    body = clean_preamble(body)
    out = (
        keep
        + (body + "\n" if body else "")
        + forward_decls(T, body)
        + includes_for(T)
        + '#include "SmartData/Attribute.h"\n\n// FUNCTION: 0x%08X\n' % addr
        + fn
    )
    return out, kind


def build_lookup(t, _variant):
    """GetMemberName of IndexedPointerMemberLookup / IndexedMemberLookup"""
    m, addr = single_function(t)
    if not m or "IntToWide" not in t:
        return None
    nm = lib_name(addr)
    mm = re.match(r"SmartData::(IndexedPointerMemberLookup|IndexedMemberLookup)<", nm)
    if not mm:
        return None
    s = nm.index("<")
    e = balanced(nm, s, "<", ">")
    T = tidy(nm[s + 1 : e])
    cls = mm.group(1)
    if cls == "IndexedPointerMemberLookup":
        sig = (
            "void* SmartData::%s<%s>::GetMemberName(%s* array, unsigned int index)"
            % (cls, T, T)
        )
    else:
        if "static void* __stdcall" not in t:
            return None
        sig = (
            "void* __stdcall SmartData::%s<%s>::GetMemberName(%s* array, int index)"
            % (cls, T, T)
        )
    inc = (
        includes_for(T)
        + '#include "ECBase/ECString.h"\n#include "SmartData/%s.h"\n' % cls
    )
    body = "{\n    static ECBase::ECString s_name;\n    s_name.IntToWide(index);\n    return &s_name;\n}\n"
    return forward_decls(T, "") + inc + "\n// FUNCTION: 0x%08X\ntemplate<>\n%s\n%s" % (
        addr,
        sig,
        body,
    ), "lookup"


GMN_BODIES = {  # variants of a forwarding GetMemberName: the lookup base called on the stored value
    "gva": "return %(L)s<%(T)s>::GetMemberName(GetValueAddress(), key);",
    "addr": "return %(L)s<%(T)s>::GetMemberName(&this->value, key);",
    "val": "return %(L)s<%(T)s>::GetMemberName(this->value, key);",
    "get": "return %(L)s<%(T)s>::GetMemberName(Get(), key);",
    "keykey": "return %(L)s<%(T)s>::GetMemberName(key, key);",
    "keyaddr": "return %(L)s<%(T)s>::GetMemberName(&key, key);",
}


def build_gmn(t, variant):
    """GetMemberName of an Attribute whose member lookup is IndexedPointerMemberLookup / IndexedMemberLookup /
    ExplicitObjectIDMemberLookup: a forwarder to the lookup base class on the stored value"""
    m, addr = single_function(t)
    if not m:
        return None
    nm = lib_name(addr)
    mm = re.match(r"SmartData::Attribute<", nm)
    if not mm:
        return None
    s = nm.index("<")
    e = balanced(nm, s, "<", ">")
    if not nm[e:].startswith(">::GetMemberName"):
        return None
    a = split_args(nm[s + 1 : e])
    if len(a) != 4 or not re.search(r"MemberLookup$", a[1]):
        return None
    T, L, S, N = [tidy(x) for x in a]

    def q(x):
        return x if x.startswith("SmartData::") else "SmartData::" + x

    L, S, N = q(L), q(S), q(N)
    cls = "SmartData::Attribute<%s, %s, %s, %s>" % (T, L, S, N)
    hdr = '#include "SmartData/%s.h"\n' % L.split("::")[-1]
    fn = "template<>\nvoid* %s::GetMemberName(unsigned int key)\n{\n    %s\n}\n" % (
        cls,
        GMN_BODIES[variant] % dict(L=L, T=T),
    )
    body = clean_preamble(t[: m.start()])
    out = (
        (body + "\n" if body else "")
        + forward_decls(T, body)
        + includes_for(T)
        + '#include "SmartData/Attribute.h"\n'
        + hdr
        + "\n// FUNCTION: 0x%08X\n" % addr
        + fn
    )
    return out, "gmn"


def attr_args_from_exe(path):
    """template arguments of the Attribute a file's stand-in stands for: the library names of the Attribute member
    functions its code calls (daocheck's `learned`); one set, or None"""
    r = subprocess.run(
        [sys.executable, str(HERE / "daocheck.py"), str(path), "--json"],
        capture_output=True,
        text=True,
        errors="replace",
        stdin=subprocess.DEVNULL,
        creationflags=CNW,
        cwd=str(REPO),
        check=False,
    )
    try:
        res = json.loads(r.stdout[r.stdout.index("[") :])
    except Exception:
        return None
    sets = set()
    for f in res:
        for sym, addr in (f.get("learned") or {}).items():
            if "@Attribute@SmartData@@" not in sym:
                continue
            a = targs(lib_name(int(addr, 16)), "SmartData::Attribute")
            if a and len(a) == 4:
                sets.add(tuple(tidy(x) for x in a))
    if len(sets) == 1:
        return next(iter(sets))
    if sets:
        return None
    # the folded accessors (Get returns the value at +0xC for every value type of that size) carry no type in the
    # library: take the value type from the stand-in's own Get() return
    t = open(path, newline="").read()
    m = re.search(
        r"^(?:class|struct) Attribute\s*\{[^}]*?\n\s*((?:unsigned\s+)?[\w:]+\s*\*?)\s*Get\(\)",
        t,
        re.M,
    )
    if not m or "SmartData::Attribute<" in t:
        return None
    return (
        re.sub(r"\s+\*", "*", m.group(1).strip()),
        "SmartData::NoMemberLookup",
        "SmartData::InternalStorage",
        "SmartData::ObserverNotification",
    )


def build_strip(t, variant, args=None):
    keepstd = variant.endswith("+keepstd")
    variant = variant.replace("+keepstd", "")
    old = variant.endswith(
        "+old"
    )  # only the stand-ins of the first version of this tool
    variant = variant.replace("+old", "")
    out = strip_private_stub(
        strip_ecbase_standins(strip_namespace_blocks(t), not keepstd, old)
    )
    fw = ""
    if variant == "retype":
        if not args:
            return None
        spec = "SmartData::Attribute<%s>" % ", ".join(args)
        new = re.sub(r"SmartData::Attribute\b(?!\s*<)", spec, out)
        if new == out:
            return None
        out = new
        fw = forward_decls(args[0], out) + includes_for(args[0])
    elif out == t:
        return None
    return fw + needed_includes(out) + out.lstrip("\n"), "strip"


# names the stripped private views stood in for: header each real one comes from
HEADER_OF = {
    "SmartObject": "SmartData/SmartObject.h",
    "TokenManager": "SmartData/TokenManager.h",
    "TokenPath": "SmartData/TokenPath.h",
    "NullAttribute": "SmartData/NullAttribute.h",
    "ECDynArray": "ECBase/ECDynArray.h",
    "ECString": "ECBase/ECString.h",
    "MemberIterator": "SmartData/MemberIterator.h",
    "TokenStringNotifier": "SmartData/TokenStringNotifier.h",
    "TokenStringReplacer": "SmartData/TokenStringReplacer.h",
}


def needed_includes(out):
    """the real SmartData headers, and the header of every name from HEADER_OF the file uses without defining"""
    inc = '#include "SmartData/Attribute.h"\n'
    for name, hdr in HEADER_OF.items():
        if not re.search(r"\b" + name + r"\b", out):
            continue
        if (
            re.search(r"\b(class|struct)\s+" + name + r"\s*(:[^;{]*)?\{", out)
            or ('"%s"' % hdr) in out
        ):
            continue
        inc += '#include "%s"\n' % hdr
    return inc


STRATEGIES = {  # name -> (builder, variants tried in turn)
    "ctor": (build_attr, ("value", "copy", "copyv")),
    "dtor": (build_attr, ("dtor",)),
    "lookup": (build_lookup, ("x",)),
    "gmn": (build_gmn, ("gva", "get", "addr", "val", "keykey", "keyaddr")),
    "strip": (build_strip, ("x", "retype", "x+keepstd", "retype+keepstd", "x+old")),
}


def candidate(text):
    return (
        bool(re.search(r"^namespace SmartData\b", text, re.M))
        and 'include "SmartData/' not in text
    )


def check(path):
    """True if every annotated function of the file matches"""
    r = subprocess.run(
        [sys.executable, str(HERE / "daocheck.py"), str(path), "--json"],
        capture_output=True,
        text=True,
        errors="replace",
        stdin=subprocess.DEVNULL,
        creationflags=CNW,
        cwd=str(REPO),
        check=False,
    )
    try:
        res = json.loads(r.stdout[r.stdout.index("[") :])
    except Exception:
        err = re.findall(r"error C\d+: [^\r\n]*", r.stdout + r.stderr)
        return False, re.sub(r"'[^']*'", "'X'", err[0])[:90] if err else "no result"
    if res and all(x.get("match") for x in res):
        return True, ""
    return False, "MISMATCH"


def absorb(path, only, dry, tmp):
    t = open(path, newline="").read().replace("\r\n", "\n")
    if not candidate(t):
        return "skip"
    tried = []
    for name in ("ctor", "dtor", "lookup", "gmn", "strip"):
        if name not in only:
            continue
        builder, variants = STRATEGIES[name]
        for v in variants:
            if v.startswith("retype"):
                r = builder(t, v, attr_args_from_exe(path))
            else:
                r = builder(t, "value" if v == "dtor" else v)
            if r is None and name == "strip":
                continue
            if r is None and name == "gmn":
                break
            if r is None or (name in ("ctor", "dtor") and r[1] != name):
                break
            out = r[0].replace("\n", "\r\n")
            probe = Path(tmp) / Path(path).name
            open(probe, "w", newline="").write(out)
            good, why = check(probe)
            if good:
                if not dry:
                    open(path, "w", newline="").write(out)
                return "ok:" + name + ("/" + v if name == "ctor" else "")
            tried.append(name + "=" + why)
    return "fail:" + " | ".join(tried[-1:]) if tried else "none"


def main():
    ap = argparse.ArgumentParser(
        description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter
    )
    ap.add_argument("--files", help="file with one repo-relative .cpp per line")
    ap.add_argument("--all", action="store_true", help="every candidate under src/")
    ap.add_argument("--offset", type=int, default=0)
    ap.add_argument("--count", type=int, default=0, help="batch size (0 = all)")
    ap.add_argument("--jobs", type=int, default=8)
    ap.add_argument("--only", default="ctor,dtor,lookup,gmn,strip")
    ap.add_argument("--dry-run", action="store_true")
    ap.add_argument("--json")
    a = ap.parse_args()
    only = set(a.only.split(","))
    if a.files:
        files = [REPO / line.strip() for line in open(a.files) if line.strip()]
    elif a.all:
        files = []
        for p in sorted((REPO / "src").rglob("*.cpp")):
            if candidate(p.read_text(errors="replace").replace("\r\n", "\n")):
                files.append(p)
    else:
        ap.error("--files or --all")
    files = files[a.offset : a.offset + a.count] if a.count else files[a.offset :]
    print(len(files), "files", flush=True)
    with tempfile.TemporaryDirectory(prefix="absorb_") as tmp:
        # one probe directory per worker: same basename in different folders must not collide
        def run(p):
            d = Path(tmp) / str(abs(hash(str(p))))
            d.mkdir(exist_ok=True)
            try:
                r = absorb(p, only, a.dry_run, d)
            except Exception as e:  # keep the batch going
                r = "error:" + repr(e)[:80]
            print(r, p.relative_to(REPO).as_posix(), flush=True)
            return p.relative_to(REPO).as_posix(), r

        with ThreadPoolExecutor(a.jobs) as ex:
            res = list(ex.map(run, files))
    c = Counter(
        r.split(":")[0]
        + (":" + r.split(":")[1].split("/")[0] if r.startswith("ok") else "")
        for _, r in res
    )
    print("summary", dict(c))
    if a.json:
        json.dump(dict(res), open(a.json, "w"), indent=1)


if __name__ == "__main__":
    main()
