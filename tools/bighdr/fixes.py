"""Compiler-error-driven fixes for a unit moved onto the real string type. Each fix keeps the generated code the same
(apply.py measures every result and keeps it only when no function gets worse).

  C2664 / C2440 'const wchar_t *' -> 'T *': the stand-in's c_str() returned a non-const pointer; cast the real one
         at that line ((T*)x.c_str()), which compiles to the same instructions.
  C2039 'storage' (and its .ptr / .buf): the stand-in exposed basic_string's inline c_str() as fields; the real
         c_str() is that very inline code: `a.capacity >= 8 ? a.storage.ptr : (T)&a.storage` and the three-line
         `T p = a.storage.ptr; if (a.capacity < 8) p = (T)&a.storage.buf;` become `(T)a.c_str()`.
  C3867 basic_string::size / length / capacity: a stand-in data member used as a field; the real member function
         (inline, the same load) is called instead at that line.
fix_errors(text, errors) -> (new_text, description) or (None, None)
"""

import re

CONV = re.compile(
    r"\((\d+)\) : error C(?:2664|2440): .*?from \'const wchar_t \*\' to \'([\w:]+ \*)\'"
)
FIELDCALL = re.compile(
    r"\((\d+)\) : error C3867: 'std::basic_string<_Elem,_Traits,_Ax>::(size|length|capacity)'"
)
EXPR = r"([A-Za-z_][\w]*(?:(?:\.|->)[A-Za-z_]\w*|\[[^\]]*\])*)"
CSTR_TERNARY = re.compile(
    r"(?P<open>\(\s*)?(?P<e>"
    + EXPR[1:-1]
    + r")\.capacity(?:\(\))?\s*>=\s*8\s*(?(open)\))\s*\?\s*(?P=e)\.\w+\.ptr\s*:\s*\((?P<t>[^()]*)\)\s*&\s*(?P=e)\.(?:storage|\w+)(?:\.buf)?"
)
CSTR_IF = re.compile(
    r"^([ \t]*)((?:const\s+)?[\w:]+\s*\*)\s*(\w+)\s*=\s*"
    + EXPR
    + r"\.\w+\.ptr;[ \t]*\r?\n"
    r"[ \t]*if\s*\(\s*\4\.capacity(?:\(\))?\s*<\s*8\s*\)\s*\{?[ \t]*\r?\n?[ \t]*\3\s*=\s*(?:\([^()]*\)\s*)?&?\s*\4\.\w+(?:\.buf)?;[ \t]*(?:\}[ \t]*)?",
    re.M,
)


def fix_errors(text, errors):
    lines = text.split("\n")
    changed = []
    for e in errors:
        m = CONV.search(e)
        if not m:
            continue
        n, typ = int(m.group(1)) - 1, m.group(2).replace(" ", "")
        if n >= len(lines):
            continue
        line = lines[n]
        new = re.sub(r"(?<![\w)])(\b[\w\.\->\[\]]+\.c_str\(\))", r"(%s)\1" % typ, line)
        new = new.replace("(%s)(%s)" % (typ, typ), "(%s)" % typ)
        if new != line:
            lines[n] = new
            changed.append(n + 1)
    for e in errors:
        m = FIELDCALL.search(e)
        if not m:
            continue
        n, member = int(m.group(1)) - 1, m.group(2)
        if n < len(lines):
            new = re.sub(r"\.%s\b(?!\s*\()" % member, ".%s()" % member, lines[n])
            if new != lines[n]:
                lines[n] = new
                changed.append(n + 1)
    text2 = "\n".join(lines)
    what = ["lines " + ",".join(map(str, changed))] if changed else []
    if any(
        re.search(r"'(storage|ptr|buf|capacity|_Mysize|_Myres)'|::capacity'", e)
        for e in errors
    ):
        t3, k1 = CSTR_TERNARY.subn(
            lambda m: "(%s)%s.c_str()" % (m.group("t"), m.group("e")), text2
        )
        t3, k2 = CSTR_IF.subn(
            lambda m: (
                "%s%s %s = (%s)%s.c_str();"
                % (
                    m.group(1),
                    m.group(2).strip(),
                    m.group(3),
                    m.group(2).strip(),
                    m.group(4),
                )
            ),
            t3,
        )
        if k1 + k2:
            text2 = t3
            what.append("c_str() for %d inline stand-in reads" % (k1 + k2))
    if not what:
        return None, None
    return text2, "fixes: " + "; ".join(what)
