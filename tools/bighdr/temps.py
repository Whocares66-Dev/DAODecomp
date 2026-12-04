"""Single-use named locals -> constructed temporaries, the shape the original code had.

With the real string type, VC8's /GS treats a named local holding a string (or a struct with a string member) as a
buffer and adds a cookie; a temporary constructed for an argument or an assignment gets none (tools/bighdr/gsprobe.py).
Where the exe has no such cookie, the original passed a temporary: `g(ECString(L"x"))`, `map[k] = Entry(a, b)`.
The stand-ins hid this (no array in them, no cookie either way), so their files name such values as locals.

to_temporaries(text) -> (new_text, count): `T name(args);` used once afterwards in the same function, as a plain
argument or right-hand side (`name`, not `&name`), becomes `T(args)` at that use.

to_temporaries(text, implicit=True): a single argument is passed as it is (`f(L"x")`), so the compiler converts it
through T's converting constructor itself. VC8 compiles the two forms differently: after an explicit `T(args)` it
pushes the constructor's returned `this` (eax); for an implicit conversion it takes the temporary's address again
(`lea eax, [esp+n]`) and schedules the surrounding loads around that. The exe has the second form at its string
temporaries (SetTintMask 0x00A5D210: MATCH only with `SetTextureParameter(L"mml_tTintMask", texture)`, 2026-11-23).
"""

import re

# a declaration on a line of its own, or right after a block's opening brace on the same line ({ T name(...); f(&name); })
DECL = re.compile(
    r"(?:^|(?<=\{))([ \t]+)((?:const\s+)?(?:[A-Za-z_]\w*::)*[A-Z_]\w*(?:<[^;{}()]*>)?)\s+(\w+)\s*"
    r"(\(([^;{}]*)\))?\s*;[ \t]*\n?",
    re.M,
)
BUILTIN = {
    "int",
    "unsigned",
    "char",
    "bool",
    "float",
    "double",
    "long",
    "short",
    "void",
    "return",
    "delete",
    "else",
    "goto",
    "case",
    "new",
    "throw",
    "typedef",
    "using",
    "namespace",
    "class",
    "struct",
    "public",
    "private",
}


def function_end(text, pos):
    """Index of the end of the function body containing pos: the next line that starts with '}'."""
    m = re.compile(r"^\}", re.M).search(text, pos)
    return m.start() if m else len(text)


def block_end(text, pos, limit):
    """End of the innermost brace block holding pos (a local's scope), at most limit: the same name declared in two
    sibling blocks ({ T name(...); f(&name); } twice) is two locals, each used once."""
    depth = 0
    for i in range(pos, limit):
        c = text[i]
        if c == "{":
            depth += 1
        elif c == "}":
            if depth == 0:
                return i
            depth -= 1
    return limit


FUNC = re.compile(r"^[A-Za-z_][^;{}\n]*\)[ \t]*(?:const)?[ \t]*\n?\{", re.M)


def in_function(text, pos):
    """True when pos is inside a function body (a column-0 definition opened before it and not yet closed)."""
    start = None
    for m in FUNC.finditer(text, 0, pos):
        start = m.end()
    if start is None:
        return False
    return not re.search(r"^\}", text[start:pos], re.M)


def call_site(body, at):
    """(callee name, argument index) of the call whose argument list contains body[at]; None if not a call."""
    depth, i, idx = 0, at, 0
    while i > 0:
        i -= 1
        c = body[i]
        if c == ")":
            depth += 1
        elif c == "(":
            if depth == 0:
                m = re.search(r"(\w+)\s*$", body[:i])
                return (m.group(1), idx) if m else None
            depth -= 1
        elif c == "," and depth == 0:
            idx += 1
        elif c in ";{}" and depth == 0:
            return None
    return None


def temporary(typ, args, implicit):
    """The expression that replaces the local at its one use."""
    args = (args or "").strip()
    if implicit and args and top_level_commas(args) == 0:
        return args
    return "%s(%s)" % (typ.replace("const ", ""), args)


def top_level_commas(args):
    depth, n = 0, 0
    for c in args:
        if c in "([{":
            depth += 1
        elif c in ")]}":
            depth -= 1
        elif c == "," and depth == 0:
            n += 1
    return n


def amp_to_ref(text, m, body, u, typ, args, end, implicit=False):
    site = call_site(body, u.start())
    if not site:
        return None
    callee, idx = site
    short = typ.split("::")[-1]
    decls = [
        d
        for d in re.finditer(
            r"\b%s\s*\(([^()]*)\)\s*(?:const\s*)?;" % re.escape(callee), text
        )
        if re.search(
            r"(?:^|[{;:])[ \t]*(?:virtual\s+|static\s+)?[\w:<>]+[\s*&]+(?:__\w+\s+)?$",
            text[text.rfind("\n", 0, d.start()) + 1 : d.start()],
        )
    ]
    if len(decls) != 1:
        return None  # declared in a header, overloaded or unknown: left for review
    d = decls[0]
    params = d.group(1).split(",")
    if idx >= len(params):
        return None
    if re.search(r"\b%s\s*\*" % re.escape(short), params[idx]):
        params[idx] = re.sub(
            r"(?:const\s+)?([\w:<>]*%s)\s*\*" % re.escape(short),
            r"const \1&",
            params[idx],
        )
    elif re.match(r"^\s*(?:const\s+)?void\s*\*\s*\w*\s*$", params[idx]):
        # a stand-in's void* for the string it takes: the real parameter is the string by const reference
        name = re.match(r"^\s*(?:const\s+)?void\s*\*\s*(\w*)\s*$", params[idx]).group(1)
        params[idx] = (
            " const %s& %s" % (typ.replace("const ", ""), name)
            if name
            else " const %s&" % typ.replace("const ", "")
        )
    else:
        return None
    temp = temporary(typ, args, implicit)
    amp = body.rfind("&", 0, u.start())
    body = body[:amp] + temp + body[u.end() :]
    # rebuild: text up to the declaration (with the callee's declaration fixed if before it), the body, the rest
    head = text[: m.start()]
    tail = text[end:]
    new_decl = d.group(0).replace(d.group(1), ",".join(params))
    if d.start() < m.start():
        head = head[: d.start()] + new_decl + head[d.end() :]
    elif d.start() >= end:
        off = d.start() - end
        tail = tail[:off] + new_decl + tail[off + len(d.group(0)) :]
    else:
        return None
    return head + body + tail


def to_temporaries(text, implicit=False):
    count = 0
    pos = 0
    while True:
        m = DECL.search(text, pos)
        if not m:
            return text, count
        indent, typ, name, paren, args = m.groups()
        pos = m.end()
        if (
            typ.split("::")[-1] in BUILTIN
            or typ in BUILTIN
            or not indent
            or not in_function(text, m.start())
        ):
            continue
        end = block_end(text, m.end(), function_end(text, m.end()))
        body = text[m.end() : end]
        uses = [u for u in re.finditer(r"(?<![\w.>])%s\b" % re.escape(name), body)]
        if len(uses) != 1:
            continue
        u = uses[0]
        before = body[: u.start()].rstrip()
        after = body[u.end() :].lstrip()
        if before.endswith("&") and not before.endswith("&&"):
            # f(..., &name, ...): pass a temporary by const reference, if f is declared in this file with T*
            new = amp_to_ref(text, m, body, u, typ, args, end, implicit)
            if new is not None:
                text = new
                pos = m.start()
                count += 1
            continue
        if after.startswith((".", "->", "[", "=", "++", "--")) or before.endswith(
            (".", "->")
        ):
            continue
        if not (before.endswith(("(", ",", "= ", "=")) or re.search(r"=\s*$", before)):
            continue
        # a right-hand side (`x = name`) stays an explicit temporary: only an argument converts implicitly
        temp = temporary(typ, args, implicit and not re.search(r"=\s*$", before))
        body = body[: u.start()] + temp + body[u.end() :]
        text = text[: m.start()] + text[m.end() : m.end()] + body + text[end:]
        pos = m.start()
        count += 1
