"""Stage 3a: a file's own stand-in `namespace std { template<class T> class vector {...}; }` onto ECBase::ECDynArray.

The engine's bounds-checked array is ECBase::ECDynArray<T> (include/ECBase/ECDynArray.h, proven), deriving from the
real std::vector with its own static s_default. Matched files carried a private copy of std::vector with an s_default
member and hand-made accessors, so their references name std::vector<T>::s_default where the address library (after
2026-11-23) names ECBase::ECDynArray<T>::s_default.

Per file: the stand-in's methods are read and mapped onto ECDynArray's by what their bodies do:
  - returns s_default out of range                 -> GetOrDefault (pointer; dereferenced where the stand-in returned T&)
  - a secure check (_invalid_parameter_noinfo/_Xran) -> ElementAt (VC8's operator[], the same check)
  - size/Size/count/GetSize, empty/IsEmpty, back, push_back, resize, begin, end, front -> the real member
Then std::vector< becomes ECBase::ECDynArray<, the stand-in block and its s_default definition go, and
ECBase/ECDynArray.h is included. A file whose code still reaches into the stand-in's data members (first, last,
_Myfirst...) or uses a method no rule covers is left for hand work (listed with the reason).

usage: python tools/bighdr/ecdyn_switch.py <files.txt> <out.jsonl> [--write]
"""

import json
import re
import sys
from pathlib import Path

ECDYN_OWN = {
    "RemoveAt",
    "Clear",
    "Resize",
    "Back",
    "Contains",
    "DeleteAll",
    "Remove",
    "InsertAt",
    "GetSize",
    "GetCount",
    "GetAt",
    "IndexOf",
    "ReserveIfAboveSize",
    "Reset",
    "ElementAt",
    "GetOrDefault",
    "At",
    "GetData",
}
REAL = {
    "size": "size",
    "Size": "size",
    "Count": "size",
    "count": "size",
    "GetSize": "size",
    "empty": "empty",
    "IsEmpty": "empty",
    "push_back": "push_back",
    "resize": "resize",
    "begin": "begin",
    "end": "end",
    "front": "front",
}
MEMBERS = re.compile(
    r"(?:->|\.)\s*(first|last|end_|_Myfirst|_Mylast|_Myend|unk0|_Alval)\b"
)


def std_block(t):
    """(start, end) of the first `namespace std {...}` that defines a vector, with any trailing newline."""
    for m in re.finditer(r"namespace\s+std\s*\{", t):
        i, d = m.end(), 1
        while d and i < len(t):
            d += {"{": 1, "}": -1}.get(t[i], 0)
            i += 1
        body = t[m.start() : i]
        if re.search(r"\b(class|struct)\s+vector\b", body):
            while i < len(t) and t[i] in " \t;":
                i += 1
            if t[i : i + 2] == "\r\n":
                i += 2
            elif t[i : i + 1] == "\n":
                i += 1
            return m.start(), i, body
    return None


KEYWORDS = {"if", "while", "for", "return", "sizeof", "throw", "switch", "catch"}


def class_body(block):
    m = re.search(r"\b(?:class|struct)\s+vector\b[^{;]*\{", block)
    i, d = m.end(), 1
    while d and i < len(block):
        d += {"{": 1, "}": -1}.get(block[i], 0)
        i += 1
    return block[m.end() : i - 1]


def methods(body):
    """name -> (returns, body text) for the stand-in's member functions defined inline."""
    body = class_body(body)
    body = re.sub(r"\bthrow\s*\(\s*\)", "", body)
    out = {}
    for m in re.finditer(
        r"([\w:<>*&\s]+?)\b(\w+|operator\s*\[\s*\])\s*\(([^)]*)\)\s*(?:const\s*)?\{",
        body,
    ):
        ret, name = m.group(1), re.sub(r"\s+", "", m.group(2))
        i, d = m.end(), 1
        while d and i < len(body):
            d += {"{": 1, "}": -1}.get(body[i], 0)
            i += 1
        if name not in KEYWORDS:
            out[name] = (ret.strip(), body[m.end() : i - 1])
    # declarations only, at class level (bodies removed first so calls inside them are not taken for members)
    flat = re.sub(r"\{[^{}]*\}", ";", body)
    flat = re.sub(r"\{[^{}]*\}", ";", flat)
    for m in re.finditer(
        r"(?:^|[;:}])\s*([\w:<>*&\s]+?)\b(\w+)\s*\(([^)]*)\)\s*(?:const\s*)?;", flat
    ):
        if m.group(2) not in KEYWORDS and m.group(1).strip():
            out.setdefault(m.group(2), (m.group(1).strip(), None))
    return out


def vector_names(t):
    """(identifier, is_pointer) of everything declared with a std::vector<...> type."""
    out = {}
    for m in re.finditer(r"std::vector\s*<", t):
        i, d = m.end(), 1
        while d and i < len(t):
            d += {"<": 1, ">": -1}.get(t[i], 0)
            i += 1
        n = re.match(r"\s*(\*?)\s*(\w+)\s*[;,)=\[]", t[i:])
        if n:
            out[n.group(2)] = bool(n.group(1))
    return out


def subscript_sites(t, names):
    """Rewrite checked [] on known vector names into GetOrDefault."""
    for name, ptr in names.items():
        if ptr:
            pat = re.compile(
                r"\(\s*\*\s*((?:[\w.]+(?:->|\.))?" + re.escape(name) + r")\s*\)\s*\["
            )
        else:
            pat = re.compile(
                r"(?<![\w>.])((?:[\w]+(?:->|\.))*" + re.escape(name) + r")\s*\["
            )
        pos = 0
        while True:
            m = pat.search(t, pos)
            if not m:
                break
            ob = t.find("[", m.end() - 1)
            d, j = 0, ob
            while j < len(t):
                d += {"[": 1, "]": -1}.get(t[j], 0)
                if d == 0:
                    break
                j += 1
            idx = t[ob + 1 : j]
            piece = "(*%s%sGetOrDefault(%s))" % (m.group(1), "->" if ptr else ".", idx)
            t = t[: m.start()] + piece + t[j + 1 :]
            pos = m.start() + len(piece)
    return t


def classify(name, ret, body):
    if name in REAL:
        if name in ("back",):
            return None
        return ("rename", REAL[name])
    if name == "back":
        return ("rename", "Back" if body and "s_default" in body else "back")
    if body is None:
        return (
            ("rename", name) if name in ECDYN_OWN else None
        )  # declared only: ECDynArray's own out-of-line member
    if "s_default" in body:
        if name == "operator[]":
            return ("checked_subscript", "GetOrDefault")
        return (
            ("default_ptr", "GetOrDefault")
            if ret.rstrip().endswith("*")
            else ("default_ref", "GetOrDefault")
        )
    if re.search(r"_invalid_parameter_noinfo|_Xran", body):
        if name == "operator[]":
            return (
                "keep",
                None,
            )  # ECDynArray's operator[] is VC8's, the same secure check
        return ("rename", "ElementAt")
    return None


def postfix_start(t, pos):
    """Index where the postfix expression ending at pos (just before '.'/'->') starts."""
    i = pos
    while i > 0:
        c = t[i - 1]
        if c in ")]":
            close, open_ = c, "(" if c == ")" else "["
            d, j = 0, i - 1
            while j >= 0:
                if t[j] == close:
                    d += 1
                elif t[j] == open_:
                    d -= 1
                    if d == 0:
                        break
                j -= 1
            i = j
        elif c.isalnum() or c == "_":
            i -= 1
        elif t[i - 2 : i] == "->" or t[i - 2 : i] == "::":
            i -= 2
        elif c == ".":
            i -= 1
        else:
            break
    return i


def args_end(t, open_paren):
    d, i = 0, open_paren
    while i < len(t):
        d += {"(": 1, ")": -1}.get(t[i], 0)
        if d == 0:
            return i + 1
        i += 1
    return -1


def remove_classes(t, cname):
    """Remove every `template<...> class|struct <cname>[<...>] {...};` definition; return (text, class bodies)."""
    bodies = []
    while True:
        m = re.search(
            r"template\s*<[^>]*>\s*(?:class|struct)\s+" + cname + r"\b[^;{]*\{", t
        )
        if not m:
            break
        i, d = m.end(), 1
        while d and i < len(t):
            d += {"{": 1, "}": -1}.get(t[i], 0)
            i += 1
        bodies.append(t[m.start() : i])
        j = i
        while j < len(t) and t[j] in " \t;":
            j += 1
        if t[j : j + 2] == "\r\n":
            j += 2
        elif t[j : j + 1] == "\n":
            j += 1
        t = t[: m.start()] + t[j:]
    return t, bodies


def data_layout(defn):
    """The stand-in's non-static data members, in order: 'p' for a pointer, 'i' for anything else (an int word)."""
    body = (
        class_body(defn)
        if re.search(r"\b(?:class|struct)\s+vector\b", defn)
        else defn[defn.find("{") + 1 :]
    )
    flat = body
    for _ in range(4):
        flat = re.sub(r"\{[^{}]*\}", ";", flat)
    out = []
    for raw_decl in re.split(r";", flat):
        decl = re.sub(r"\b(public|private|protected)\s*:", "", raw_decl).strip()
        if (
            not decl
            or "(" in decl
            or decl.startswith(
                ("static", "typedef", "template", "friend", "using", "enum")
            )
        ):
            continue
        out.extend("p" if "*" in part else "i" for part in decl.split(","))
    return "".join(out)


def class_methods(defn):
    m = re.search(r"\{", defn)
    return methods("class vector {" + defn[m.end() :])


def rewrite(t):
    blk = std_block(t)
    if not blk:
        return None, "no std vector block"
    s, e, body = blk
    lay = data_layout(body)
    if len(lay) < 3:
        # the real std::vector is {allocator word, first, last, end}: 16 bytes, first at +4. A stand-in with another
        # layout puts its container's fields at other offsets: that file needs its class layout fixed by hand
        return None, "stand-in layout %s: not the vector words" % (lay or "none")
    ms = methods(body)
    rest = t[:s] + t[e:]
    # a file-local ECBase::ECDynArray stand-in goes too: the real one comes from ECBase/ECDynArray.h
    rest, own = remove_classes(rest, "ECDynArray")
    rest = re.sub(r"namespace\s+ECBase\s*\{\s*\}[ \t]*\r?\n?", "", rest)
    for d in own:
        for k, v in class_methods(d).items():
            if k not in ("ECDynArray", "~ECDynArray"):
                ms.setdefault(k, v)
    plan = {}
    for name, (ret, b) in ms.items():
        if name in ("vector", "~vector"):
            continue
        c = classify(name, ret, b)
        if c is None:
            return None, "method %s: no rule" % name
        plan[name] = c
    rest = re.sub(
        r"^[ \t]*template\s*<\s*class\s+\w+\s*>\s*\w+\s+std::vector\s*<\s*\w+\s*>::s_default\s*;[ \t]*\r?\n",
        "",
        rest,
        flags=re.M,
    )
    if MEMBERS.search(rest):
        return (
            None,
            "code reaches into the stand-in data members (%s)"
            % MEMBERS.search(rest).group(1),
        )
    if plan.get("operator[]", ("",))[0] == "checked_subscript":
        rest = subscript_sites(rest, vector_names(rest))
    for name, (kind, new) in plan.items():
        if kind in ("keep", "checked_subscript") or name == "operator[]":
            continue
        if kind == "rename" and new == name:
            continue
        pat = re.compile(r"(->|\.)\s*" + re.escape(name) + r"\s*\(")
        pos = 0
        while True:
            m = pat.search(rest, pos)
            if not m:
                break
            op = rest.find("(", m.start())
            end = args_end(rest, op)
            if end < 0:
                return None, "unbalanced call to %s" % name
            if kind == "default_ref":
                start = postfix_start(rest, m.start())
                expr = rest[start : m.start()]
                piece = "(*" + expr + m.group(1) + new + rest[op:end] + ")"
                rest = rest[:start] + piece + rest[end:]
                pos = start + len(piece)
            else:
                piece = m.group(1) + new
                rest = rest[: m.start()] + piece + rest[op:]
                pos = m.start() + len(piece)
    if re.search(r"\bstd::vector\s*<", rest) is None:
        return None, "no std::vector use left"
    rest = re.sub(r"\bstd::vector\s*<", "ECBase::ECDynArray<", rest)
    nl = "\r\n" if "\r\n" in rest else "\n"
    rest = '#include "ECBase/ECDynArray.h"' + nl + rest
    return rest, "ok"


def main(listfile, out, write):
    res = []
    for f in Path(listfile).read_text().split():
        t = Path(f).read_bytes().decode("utf-8", "surrogateescape")
        new, why = rewrite(t)
        res.append(dict(file=f, result=why))
        if new is not None and write:
            Path(f).write_bytes(new.encode("utf-8", "surrogateescape"))
    Path(out).write_text("\n".join(json.dumps(r) for r in res) + "\n")
    from collections import Counter

    c = Counter(
        re.sub(
            r"\(.*\)|method \w+",
            lambda m: "method X" if m.group(0).startswith("method") else "(..)",
            r["result"],
        )
        for r in res
    )
    print(dict(c))


if __name__ == "__main__":
    main(sys.argv[1], sys.argv[2], "--write" in sys.argv)
