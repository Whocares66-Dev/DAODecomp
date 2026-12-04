"""Headers using the DAO_DECL_<NAME> guard protocol (the first header to declare a type defines DAO_DECL_<NAME>; later
ones skip their copy): replace the library-type copies (wstring, ECString, vector, ECDynArray) with the real headers,
and define the guard macros, so every later guarded header skips its own copy and uses the real type too.

usage: python tools/bighdr/guarded_switch.py <ec|keep> <header> ... [-- <file> ...]
  ec:   std::wstring -> ECBase::ECString in the headers and in the files after --.
"""

import re
import sys

KINDS = ["WSTRING", "ECSTRING", "VECTOR", "ECDYNARRAY"]
PRELUDE = (
    '#include "ECBase/ECString.h"\n#include "ECBase/ECDynArray.h"\n'
    "// the real library types: guarded headers skip their own copies\n"
    + "".join(
        "#ifndef DAO_DECL_%s\n#define DAO_DECL_%s\n#endif\n" % (k, k) for k in KINDS
    )
)


def strip_guarded(t, kind):
    """Remove `#if !defined(DAO_DECL_<kind>) ... #endif` blocks (the guard with its nested #if/#define/#endif)."""
    out, i, n = [], 0, 0
    pat = re.compile(r"#if !defined\(DAO_DECL_%s\)[^\n]*\n" % kind)
    while True:
        m = pat.search(t, i)
        if not m:
            out.append(t[i:])
            break
        out.append(t[i : m.start()])
        depth, j = 1, m.end()
        while depth:
            k = re.search(r"^\s*#\s*(if|ifdef|ifndef|endif)\b[^\n]*\n?", t[j:], re.M)
            if not k:
                raise SystemExit("unbalanced guard for %s" % kind)
            depth += -1 if k.group(1) == "endif" else 1
            j += k.end()
        i = j
        n += 1
    return "".join(out), n


def clean_empty_ns(t):
    return re.sub(r"namespace (std|ECBase) \{\s*\}\s*\n", "", t)


def main(argv):
    mode = argv[0]
    rest = argv[1:]
    files = []
    if "--" in rest:
        k = rest.index("--")
        rest, files = rest[:k], rest[k + 1 :]
    for h in rest:
        s = open(h, encoding="utf-8", newline="").read()
        crlf = "\r\n" in s
        t = s.replace("\r\n", "\n")
        counts = {}
        for kind in KINDS + ["VECTOR_ITERATOR"]:
            t, counts[kind] = strip_guarded(t, kind)
        t = clean_empty_ns(t)
        if PRELUDE not in t:
            t = (
                t.replace("#pragma once\n", "#pragma once\n" + PRELUDE, 1)
                if t.startswith("#pragma once\n")
                else PRELUDE + t
            )
        if mode == "ec":
            t = re.sub(r"\bstd::wstring\b", "ECBase::ECString", t)
        open(h, "w", encoding="utf-8", newline="").write(
            t.replace("\n", "\r\n") if crlf else t
        )
        print(h, {k: v for k, v in counts.items() if v})
    for f in files:
        s = open(f, encoding="utf-8", newline="").read()
        t, n = (
            re.subn(r"\bstd::wstring\b", "ECBase::ECString", s)
            if mode == "ec"
            else (s, 0)
        )
        if n:
            open(f, "w", encoding="utf-8", newline="").write(t)
        print(" ", f, n)


if __name__ == "__main__":
    main(sys.argv[1:])
