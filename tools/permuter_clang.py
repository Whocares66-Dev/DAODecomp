"""Structural mutations for tools/permuter.py, from libclang's AST (the same parse settings as tools/rename.py).

edits(path, address) parses the file and returns every applicable mutation of the function annotated with address, as
(kind, [(start, end, replacement), ...]) over the file's text: exact source ranges from the AST, so operands and
statements are never cut, and types and variable uses are known. The permuter applies one, lets daocheck judge it,
and reparses only when a variant is kept. Mutations (all meant to keep the meaning, and to change what the compiler
does with registers, order and lifetimes):

- swap:      two adjacent statements of one block that share no variable and neither declares what the other uses
- commute:   a + b, a * b, a & b, a | b, a ^ b, a == b, a != b  ->  operands swapped
- mirror:    a < b  ->  b > a  (and <=, >, >=)
- if-flip:   if (c) {A} else {B}  ->  if (!(c)) {B} else {A}
- inline:    T t = e; ... one use of t ...  ->  the use replaced by (e), the declaration dropped
- temp:      an argument or right-hand side e of type T  ->  T tmpN = e; before the statement, e replaced by tmpN
- sign:      a local int/char/short  <->  unsigned
- compound:  x += y  <->  x = x + y   (and -=, *=, &=, |=, ^=)
- incr:      i++ <-> ++i as a statement
- sink:      a declaration without initializer moved to just before its first use in the same block
"""

import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))

_STATE = {}


def _ci():
    ci = _STATE.get("ci")
    if ci is None:
        import rename

        ci = rename
        _STATE["ci"] = ci
    return ci


COMMUTE = {"+", "*", "&", "|", "^", "==", "!="}
MIRROR = {"<": ">", ">": "<", "<=": ">=", ">=": "<="}
COMPOUND = {"+=": "+", "-=": "-", "*=": "*", "&=": "&", "|=": "|", "^=": "^"}
_tmp_n = [0]


def _in_file(c, path):
    f = c.location.file
    return f is not None and Path(f.name).resolve() == path


def _text(src, c):
    return src[c.extent.start.offset : c.extent.end.offset]


def _op_token(c, lhs):
    """The operator token of a binary or compound-assignment cursor: the first token after its left operand."""
    end = lhs.extent.end.offset
    for t in c.get_tokens():
        if t.extent.start.offset >= end and t.kind.name == "PUNCTUATION":
            return t
    return None


def _refs(c):
    """Names of variables a cursor refers to."""
    out = set()
    for d in c.walk_preorder():
        if (
            d.kind.name == "DECL_REF_EXPR"
            and d.referenced is not None
            and d.referenced.kind.name in ("VAR_DECL", "PARM_DECL")
        ):
            out.add(d.spelling)
    return out


def _declared(c):
    return {d.spelling for d in c.walk_preorder() if d.kind.name == "VAR_DECL"}


def _function(tu, path, src, address):
    m = re.search(r"//\s*FUNCTION:\s*0x0*%X\b" % address, src, re.I)
    if not m:
        return None
    after = m.end()
    best = None
    for c in tu.cursor.walk_preorder():
        if (
            c.kind.name
            in (
                "FUNCTION_DECL",
                "CXX_METHOD",
                "CONSTRUCTOR",
                "DESTRUCTOR",
                "CONVERSION_FUNCTION",
            )
            and c.is_definition()
            and _in_file(c, path)
            and c.extent.start.offset >= after
        ):
            if best is None or c.extent.start.offset < best.extent.start.offset:
                best = c
    if best is None:
        return None
    return next(
        (k for k in best.get_children() if k.kind.name == "COMPOUND_STMT"), None
    )


def edits(path, address):
    path = Path(path).resolve()
    # libclang's offsets are bytes of the raw file (CR LF included): latin-1 maps each byte to one character
    src = path.read_bytes().decode("latin-1")
    try:
        ci, tu = _ci().parse(path)
    except Exception:
        return None
    body = _function(tu, path, src, address)
    if body is None:
        return None
    out = []
    for c in body.walk_preorder():
        k = c.kind.name
        kids = list(c.get_children())
        if k == "COMPOUND_STMT":
            stmts = [s for s in kids if _in_file(s, path)]
            for a, b in zip(stmts, stmts[1:], strict=False):
                if a.kind.name in (
                    "RETURN_STMT",
                    "BREAK_STMT",
                    "CONTINUE_STMT",
                    "GOTO_STMT",
                    "LABEL_STMT",
                ) or b.kind.name in ("RETURN_STMT", "LABEL_STMT"):
                    continue
                ra, rb = _refs(a) | _declared(a), _refs(b) | _declared(b)
                if ra & rb:
                    continue
                ta, tb = _text(src, a), _text(src, b)
                # a statement's extent stops before its ';' when it is an expression: take the ';' along
                ea, eb = a.extent.end.offset, b.extent.end.offset
                if src[ea : ea + 1] == ";":
                    ta, ea = ta + ";", ea + 1
                if src[eb : eb + 1] == ";":
                    tb, eb = tb + ";", eb + 1
                out.append(
                    (
                        "swap",
                        [
                            (a.extent.start.offset, ea, tb),
                            (b.extent.start.offset, eb, ta),
                        ],
                    )
                )
            # inline a temporary used once later in this block, never assigned again
            for i, s in enumerate(stmts):
                if s.kind.name != "DECL_STMT":
                    continue
                vs = [v for v in s.get_children() if v.kind.name == "VAR_DECL"]
                if len(vs) != 1:
                    continue
                v = vs[0]
                init = [
                    x
                    for x in v.get_children()
                    if x.kind.name not in ("TYPE_REF", "NAMESPACE_REF", "TEMPLATE_REF")
                ]
                if (
                    not init
                    or v.type.kind.name in ("RECORD", "ELABORATED")
                    or "&" in v.type.spelling
                ):
                    continue
                uses = [
                    d
                    for t in stmts[i + 1 :]
                    for d in t.walk_preorder()
                    if d.kind.name == "DECL_REF_EXPR"
                    and d.referenced is not None
                    and d.referenced == v
                ]
                if len(uses) != 1:
                    continue
                u = uses[0]
                e = s.extent.end.offset + (
                    1
                    if src[s.extent.end.offset : s.extent.end.offset + 1] == ";"
                    else 0
                )
                if u.extent.start.offset < e:
                    continue
                out.append(
                    (
                        "inline",
                        [
                            (s.extent.start.offset, e, ""),
                            (
                                u.extent.start.offset,
                                u.extent.end.offset,
                                "(%s)" % _text(src, init[-1]),
                            ),
                        ],
                    )
                )
            # sink a declaration without initializer to just before its first use
            for i, s in enumerate(stmts):
                if s.kind.name != "DECL_STMT":
                    continue
                vs = [v for v in s.get_children() if v.kind.name == "VAR_DECL"]
                if len(vs) != 1 or [
                    x for x in vs[0].get_children() if x.kind.name not in ("TYPE_REF",)
                ]:
                    continue
                v = vs[0]
                first = next(
                    (
                        j
                        for j in range(i + 1, len(stmts))
                        if v.spelling in _refs(stmts[j])
                    ),
                    None,
                )
                if first is None or first == i + 1:
                    continue
                e = s.extent.end.offset + (
                    1
                    if src[s.extent.end.offset : s.extent.end.offset + 1] == ";"
                    else 0
                )
                decl = src[s.extent.start.offset : e]
                at = stmts[first].extent.start.offset
                out.append(
                    ("sink", [(s.extent.start.offset, e, ""), (at, at, decl + " ")])
                )
        elif k == "BINARY_OPERATOR" and len(kids) == 2:
            t = _op_token(c, kids[0])
            if t is None:
                continue
            op = t.spelling
            lt, rt = _text(src, kids[0]), _text(src, kids[1])
            if not lt or not rt:
                continue
            if op in COMMUTE:
                out.append(
                    (
                        "commute",
                        [
                            (
                                kids[0].extent.start.offset,
                                kids[0].extent.end.offset,
                                rt,
                            ),
                            (
                                kids[1].extent.start.offset,
                                kids[1].extent.end.offset,
                                lt,
                            ),
                        ],
                    )
                )
            elif op in MIRROR:
                out.append(
                    (
                        "mirror",
                        [
                            (
                                c.extent.start.offset,
                                c.extent.end.offset,
                                "%s %s %s" % (rt, MIRROR[op], lt),
                            )
                        ],
                    )
                )
        elif k == "COMPOUND_ASSIGNMENT_OPERATOR" and len(kids) == 2:
            t = _op_token(c, kids[0])
            if t is not None and t.spelling in COMPOUND:
                lt, rt = _text(src, kids[0]), _text(src, kids[1])
                out.append(
                    (
                        "compound",
                        [
                            (
                                c.extent.start.offset,
                                c.extent.end.offset,
                                "%s = %s %s (%s)" % (lt, lt, COMPOUND[t.spelling], rt),
                            )
                        ],
                    )
                )
        elif (
            k == "IF_STMT"
            and len(kids) == 3
            and kids[1].kind.name == "COMPOUND_STMT"
            and kids[2].kind.name == "COMPOUND_STMT"
        ):
            cond, a, b = kids
            out.append(
                (
                    "if-flip",
                    [
                        (
                            cond.extent.start.offset,
                            cond.extent.end.offset,
                            "!(%s)" % _text(src, cond),
                        ),
                        (a.extent.start.offset, a.extent.end.offset, _text(src, b)),
                        (b.extent.start.offset, b.extent.end.offset, _text(src, a)),
                    ],
                )
            )
        elif k == "UNARY_OPERATOR" and c.semantic_parent is not None:
            tx = _text(src, c)
            m = re.fullmatch(r"(\w+)\+\+|\+\+(\w+)|(\w+)--|--(\w+)", tx)
            if m:
                rep = {1: "++%s", 2: "%s++", 3: "--%s", 4: "%s--"}[
                    m.lastindex
                ] % m.group(m.lastindex)
                out.append(
                    ("incr", [(c.extent.start.offset, c.extent.end.offset, rep)])
                )
        elif k == "VAR_DECL" and c.semantic_parent is not None:
            ts = c.type.spelling
            sw = {
                "int": "unsigned int",
                "unsigned int": "int",
                "char": "unsigned char",
                "unsigned char": "char",
                "short": "unsigned short",
                "unsigned short": "short",
            }.get(ts)
            if sw:
                toks = list(c.get_tokens())
                kw = [
                    x
                    for x in toks
                    if x.spelling in ("int", "char", "short", "unsigned", "signed")
                ]
                if (
                    kw
                    and toks
                    and toks[0].spelling
                    in ("int", "char", "short", "unsigned", "signed", "const")
                ):
                    st, en = kw[0].extent.start.offset, kw[-1].extent.end.offset
                    if st >= c.extent.start.offset and en <= c.extent.end.offset:
                        out.append(("sign", [(st, en, sw)]))
        elif k == "CALL_EXPR":
            for arg in list(c.get_arguments())[:6]:
                ty = arg.type.spelling
                if (
                    not ty
                    or ty == "void"
                    or "(" in ty
                    or "lambda" in ty
                    or arg.kind.name
                    in ("INTEGER_LITERAL", "DECL_REF_EXPR", "UNEXPOSED_EXPR")
                    or arg.type.kind.name in ("RECORD", "ELABORATED")
                ):
                    continue
                stmt = _enclosing_statement(body, arg)
                if stmt is None:
                    continue
                _tmp_n[0] += 1
                name = "tmp%d" % _tmp_n[0]
                at = stmt.extent.start.offset
                out.append(
                    (
                        "temp",
                        [
                            (at, at, "%s %s = %s; " % (ty, name, _text(src, arg))),
                            (arg.extent.start.offset, arg.extent.end.offset, name),
                        ],
                    )
                )
    out += _idioms(src, body, path)
    out += _declarations(src, tu, path, body)
    return src, out


ZERO = {(">", "0"): "!=", ("!=", "0"): ">", ("<=", "0"): "==", ("==", "0"): "<="}


def _idioms(src, body, path):
    """Same meaning, another idiom: zero comparisons, ?: <-> if/else, a[i] <-> *(a + i), a member read once into a
    local, a declaration moved to the top of its block."""
    out = []
    for c in body.walk_preorder():
        k = c.kind.name
        kids = list(c.get_children())
        if k == "BINARY_OPERATOR" and len(kids) == 2:
            t = _op_token(c, kids[0])
            rt = _text(src, kids[1]).strip()
            if t is not None and (t.spelling, rt) in ZERO:
                out.append(
                    (
                        "zero",
                        [
                            (
                                t.extent.start.offset,
                                t.extent.end.offset,
                                ZERO[(t.spelling, rt)],
                            )
                        ],
                    )
                )
            if (
                t is not None
                and t.spelling == "="
                and kids[1].kind.name
                in ("CONDITIONAL_OPERATOR", "UNEXPOSED_EXPR", "PAREN_EXPR")
            ):
                cond = next(
                    (
                        x
                        for x in kids[1].walk_preorder()
                        if x.kind.name == "CONDITIONAL_OPERATOR"
                    ),
                    None,
                )
                stmt = _enclosing_statement(body, c)
                if (
                    cond is not None
                    and stmt is not None
                    and stmt.extent.start.offset == c.extent.start.offset
                ):
                    ck = list(cond.get_children())
                    if len(ck) == 3:
                        lhs = _text(src, kids[0])
                        e = stmt.extent.end.offset + (
                            1
                            if src[stmt.extent.end.offset : stmt.extent.end.offset + 1]
                            == ";"
                            else 0
                        )
                        out.append(
                            (
                                "ternary",
                                [
                                    (
                                        stmt.extent.start.offset,
                                        e,
                                        "if (%s) { %s = %s; } else { %s = %s; }"
                                        % (
                                            _text(src, ck[0]),
                                            lhs,
                                            _text(src, ck[1]),
                                            lhs,
                                            _text(src, ck[2]),
                                        ),
                                    )
                                ],
                            )
                        )
        elif k == "RETURN_STMT" and kids:
            cond = (
                kids[0]
                if kids[0].kind.name == "CONDITIONAL_OPERATOR"
                else next(
                    (
                        x
                        for x in kids[0].walk_preorder()
                        if x.kind.name == "CONDITIONAL_OPERATOR"
                    ),
                    None,
                )
            )
            if cond is not None and _text(src, kids[0]).strip().lstrip("(").startswith(
                _text(src, cond).strip()[:8]
            ):
                ck = list(cond.get_children())
                if len(ck) == 3:
                    e = c.extent.end.offset + (
                        1
                        if src[c.extent.end.offset : c.extent.end.offset + 1] == ";"
                        else 0
                    )
                    out.append(
                        (
                            "ternary",
                            [
                                (
                                    c.extent.start.offset,
                                    e,
                                    "if (%s) { return %s; } return %s;"
                                    % (
                                        _text(src, ck[0]),
                                        _text(src, ck[1]),
                                        _text(src, ck[2]),
                                    ),
                                )
                            ],
                        )
                    )
        elif k == "ARRAY_SUBSCRIPT_EXPR" and len(kids) == 2:
            a, i = _text(src, kids[0]), _text(src, kids[1])
            if a and i:
                out.append(
                    (
                        "subscript",
                        [
                            (
                                c.extent.start.offset,
                                c.extent.end.offset,
                                "(*(%s + %s))" % (a, i),
                            )
                        ],
                    )
                )
                out.append(
                    (
                        "subscript",
                        [
                            (
                                c.extent.start.offset,
                                c.extent.end.offset,
                                "(*(%s + %s))" % (i, a),
                            )
                        ],
                    )
                )
        elif k == "COMPOUND_STMT":
            stmts = [s for s in kids if _in_file(s, path)]
            # a member read twice or more in this block: read it once into a local first
            seen = {}
            for s in stmts:
                for m in s.walk_preorder():
                    if (
                        m.kind.name == "MEMBER_REF_EXPR"
                        and m.type.spelling
                        and "(" not in m.type.spelling
                        and m.type.kind.name
                        not in ("RECORD", "ELABORATED", "CONSTANTARRAY")
                    ):
                        seen.setdefault(_text(src, m), []).append((s, m))
            for expr, uses in seen.items():
                if len(uses) < 2 or len(expr) > 60 or "(" in expr:
                    continue
                first_stmt = uses[0][0]
                _tmp_n[0] += 1
                name = "hoist%d" % _tmp_n[0]
                at = first_stmt.extent.start.offset
                ed = [(at, at, "%s %s = %s; " % (uses[0][1].type.spelling, name, expr))]
                ed += [
                    (m.extent.start.offset, m.extent.end.offset, name) for _, m in uses
                ]
                out.append(("hoist", ed))
            # a declaration without initializer moved up to the top of its block (stack slot order)
            if stmts:
                top = stmts[0].extent.start.offset
                for s in stmts[1:]:
                    if s.kind.name == "DECL_STMT":
                        vs = [v for v in s.get_children() if v.kind.name == "VAR_DECL"]
                        if len(vs) == 1 and not [
                            x for x in vs[0].get_children() if x.kind.name != "TYPE_REF"
                        ]:
                            e = s.extent.end.offset + (
                                1
                                if src[s.extent.end.offset : s.extent.end.offset + 1]
                                == ";"
                                else 0
                            )
                            out.append(
                                (
                                    "raise",
                                    [
                                        (s.extent.start.offset, e, ""),
                                        (
                                            top,
                                            top,
                                            src[s.extent.start.offset : e] + " ",
                                        ),
                                    ],
                                )
                            )
    return out


SIGN = {
    "int": "unsigned int",
    "unsigned int": "int",
    "char": "unsigned char",
    "unsigned char": "char",
    "short": "unsigned short",
    "unsigned short": "short",
    "long": "unsigned long",
    "unsigned long": "long",
}
RET = {
    "int": ["bool", "unsigned int", "unsigned char"],
    "bool": ["int", "unsigned char"],
    "unsigned int": ["int", "bool"],
    "unsigned char": ["bool", "int"],
    "char": ["unsigned char", "int"],
}


def _type_tokens(c, src):
    """(start, end) of the leading scalar type keywords of a declaration (int, unsigned int, ...), or None."""
    toks = [t for t in c.get_tokens() if t.extent.start.offset >= c.extent.start.offset]
    kw = []
    for t in toks:
        if (
            t.spelling in ("const", "volatile", "static", "virtual", "inline")
            and not kw
        ):
            continue
        if t.spelling in ("int", "char", "short", "long", "unsigned", "signed", "bool"):
            kw.append(t)
        else:
            break
    if not kw:
        return None
    return kw[0].extent.start.offset, kw[-1].extent.end.offset


def _declarations(src, tu, path, body):
    """Declarations outside the function that its code depends on: the signedness of the members and parameters it
    uses (same size, so the layout stays), and the return types of the functions it calls."""
    used_fields, called = set(), set()
    for c in body.walk_preorder():
        if (
            c.kind.name == "MEMBER_REF_EXPR"
            and c.referenced is not None
            and c.referenced.kind.name == "FIELD_DECL"
        ):
            used_fields.add(c.referenced.get_usr())
        elif c.kind.name == "CALL_EXPR" and c.referenced is not None:
            called.add(c.referenced.get_usr())
    fn = body.semantic_parent
    out = []
    for c in tu.cursor.walk_preorder():
        if not _in_file(c, path):
            continue
        k = c.kind.name
        if (
            k == "FIELD_DECL"
            and c.get_usr() in used_fields
            or (k == "PARM_DECL" and fn is not None and c.semantic_parent == fn)
        ):
            sw = SIGN.get(c.type.spelling)
            r = _type_tokens(c, src) if sw else None
            if r:
                out.append(("decl-sign", [(r[0], r[1], sw)]))
        elif (
            k in ("FUNCTION_DECL", "CXX_METHOD")
            and not c.is_definition()
            and c.get_usr() in called
        ):
            rt = c.result_type.spelling
            r = _type_tokens(c, src) if rt in RET else None
            if r:
                out.extend(("decl-return", [(r[0], r[1], alt)]) for alt in RET[rt])
    return out


def _enclosing_statement(body, node):
    """The statement of a block that contains node (where a temporary can be declared just before it)."""
    best = None
    for c in body.walk_preorder():
        if c.kind.name == "COMPOUND_STMT":
            for s in c.get_children():
                if (
                    s.extent.start.offset <= node.extent.start.offset
                    and node.extent.end.offset <= s.extent.end.offset
                    and s.kind.name not in ("COMPOUND_STMT",)
                ):
                    if best is None or (s.extent.end.offset - s.extent.start.offset) < (
                        best.extent.end.offset - best.extent.start.offset
                    ):
                        best = s
    return best


def apply(src, edit):
    """The text with one mutation's edits applied (they never overlap; applied from the end). Write the result with
    write(path, text): it is latin-1 over the raw bytes."""
    out = src
    for st, en, rep in sorted(edit, key=lambda e: -e[0]):
        out = out[:st] + rep + out[en:]
    return out


def write(path, text):
    Path(path).write_bytes(text.encode("latin-1"))
