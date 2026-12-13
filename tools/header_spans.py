"""Class definitions and their spans in header text, for the header comparison tools (header_gen, header_measure,
header_compare): the opening pattern also accepts DLL annotations and out-of-class definitions of nested types."""

import functools
import os
import re
import subprocess

import classdb

_HEAD = r"\b(namespace|class|struct|union)\s+(?:__declspec\s*\(\w+(?:\([^()]*\))?\)\s*)*"
_NAME = r"[A-Za-z_]\w*(?:::[A-Za-z_]\w*)*"
_BODY = r"\s*(?::(?!:)[^{;()]*)?\{"
HEADER_OPEN = re.compile(_HEAD + "(" + _NAME + ")" + _BODY)
# Declaration lookup must preserve the specialization to resolve its nested
# types. The class inventory has its own policy on template arguments.
_SCOPE_OPEN = re.compile(_HEAD + "(" + _NAME + r"(?:\s*<[^;{}()]*?>)?)" + _BODY)


def class_spans(text, openings=HEADER_OPEN):
    """Qualified definitions and their exact spans in the supplied source."""
    code = classdb.strip(text)
    stack = []
    opens = {m.end() - 1: m for m in openings.finditer(code)}
    for i, ch in enumerate(code):
        if ch == "{":
            m = opens.get(i)
            if m:
                stack.append((m.group(1), m.group(2), m.start()))
            else:
                stack.append((None, None, i))
        elif ch == "}" and stack:
            kind, name, start = stack.pop()
            if kind in ("class", "struct", "union"):
                scope = [
                    n for k, n, _ in stack if k in ("namespace", "class", "struct")
                ]
                end = code.find(";", i)
                yield (
                    "::".join(scope + [name]),
                    start,
                    end + 1 if 0 <= end - i < 3 else i + 1,
                )


# a pad: an unproven extent kept as a byte array (pad*, pNN, unk*): the generator splits these, the strict check
# exempts them; one definition for both
PADRE = re.compile(
    r"^([ \t]*)((?:unsigned[ \t]+)?char)[ \t]+((?:pad|p[0-9A-Fa-f]{2,4}|unk)\w*)[ \t]*\[([^\]\n]+)\][ \t]*;[ \t]*$",
    re.M,
)


@functools.lru_cache(8)
def _brace_events(text):
    """[(index, name or None)] for each `{` (the scope it opens, None for a plain block) and (index, False) for each `}`."""
    code = classdb.strip(text)
    opens = {m.end() - 1: m for m in _SCOPE_OPEN.finditer(code)}
    out = []
    for i, ch in enumerate(code):
        if ch == "{":
            m = opens.get(i)
            out.append((i, m.group(2) if m and m.group(1) != "union" else None))
        elif ch == "}":
            out.append((i, False))
    return out


def scope_at(text, pos):
    """The enclosing namespaces and classes (outermost first) of a position in header text: the one definition of a
    declaration's scope, including class template arguments on specializations."""
    stack = []
    for i, name in _brace_events(text):
        if i >= pos:
            break
        if name is False:
            if stack:
                stack.pop()
        else:
            stack.append(name)
    return [n for n in stack if n]


@functools.lru_cache(8)
def _brace_kinds(text):
    """[(index, kind or None)] for each `{` (namespace/class/struct/union or None for a plain block), (index, False) for `}`."""
    code = classdb.strip(text)
    opens = {m.end() - 1: m for m in _SCOPE_OPEN.finditer(code)}
    out = []
    for i, ch in enumerate(code):
        if ch == "{":
            m = opens.get(i)
            out.append((i, m.group(1) if m else None))
        elif ch == "}":
            out.append((i, False))
    return out


def in_class_at(text, pos):
    """True when the innermost named scope at a position is a class/struct (a member), False for a namespace or file scope."""
    stack = []
    for i, kind in _brace_kinds(text):
        if i >= pos:
            break
        if kind is False:
            if stack:
                stack.pop()
        else:
            stack.append(kind)
    named = [k for k in stack if k]
    return bool(named) and named[-1] in ("class", "struct", "union")


def qualified_name(text, short):
    """The qualified name of the first `class|struct <short>` in the text (nested types are Outer::Inner)."""
    m = re.search(
        r"^\s*(?:class|struct)\s+(?:__declspec\([^)]*\)\s*)?%s\b" % re.escape(short),
        text,
        re.M,
    )
    if not m:
        raise AttributeError(short)
    return "::".join(scope_at(text, m.start()) + [short])


def split_params(s):
    """A parameter list split at its top-level commas: stripped pieces, a blank last piece dropped."""
    out, depth, cur = [], 0, ""
    for ch in s:
        if ch in "<([":
            depth += 1
        elif ch in ">)]":
            depth -= 1
        if ch == "," and depth == 0:
            out.append(cur.strip())
            cur = ""
        else:
            cur += ch
    if cur.strip():
        out.append(cur.strip())
    return out


def changed_lines(base, head, root="include"):
    """{file: set of new-side line numbers} of what the change from base to head adds or changes under root."""
    diff = subprocess.run(
        ["git", "diff", "-U0", base, head, "--", root],
        capture_output=True,
        text=True,
        errors="replace",
        check=False,
    ).stdout
    out, cur = {}, None
    for line in diff.split("\n"):
        if line.startswith("+++ b/"):
            cur = line[6:]
        elif line.startswith("@@") and cur:
            m = re.search(r"\+(\d+)(?:,(\d+))?", line)
            a, n = int(m.group(1)), int(m.group(2) or 1)
            out.setdefault(cur, set()).update(range(a, a + n))
    return out


_INCLUDE = re.compile(r'^[ \t]*#[ \t]*include[ \t]*"([^"]+)"', re.M)


def reverse_closure(tree, changed_headers):
    """src files that include (transitively) any of the changed headers, by include name."""
    base = {os.path.basename(h) for h in changed_headers}
    includers = {}
    for root in ("include", "src"):
        for dp, _, fs in os.walk(tree / root):
            for f in fs:
                if f.endswith((".h", ".inl", ".cpp")):
                    p = os.path.join(dp, f)
                    rel = os.path.relpath(p, tree).replace(os.sep, "/")
                    try:
                        incs = _INCLUDE.findall(
                            open(p, encoding="utf-8", errors="replace").read()
                        )
                    except OSError:
                        continue
                    for i in incs:
                        includers.setdefault(
                            os.path.basename(i.replace("\\", "/")), set()
                        ).add(rel)
    todo, seen, hit = list(base), set(base), set()
    while todo:
        b = todo.pop()
        for rel in includers.get(b, ()):
            if rel.startswith("src/"):
                hit.add(rel)
            else:
                nb = os.path.basename(rel)
                if nb not in seen:
                    seen.add(nb)
                    todo.append(nb)
    return hit
