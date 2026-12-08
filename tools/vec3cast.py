"""vec3cast.py <tree> [--width N] [--units FILE] [--list]

Remove casts to Vector3 * (or const Vector3 *) whose operand is a pointer to another 16-byte vector class
(Math::Vector4f, Vector3f) when the callee accepts the operand's own type (the 3-vector API's forwarding
overloads, Math/Vector3Decl.h). Per unit: apply every site, compile, keep only when the object fingerprint
(strip2) is unchanged, bisecting otherwise. Same machinery as idcast.py. Results: <tree>/build/vec3cast.jsonl.
"""
import argparse, json, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

import os
HERE = Path(os.environ.get("TU4_SCRATCH", "C:/project/DAODecomp-claude-parity/scratch/tu4"))  # idcast.py, strip2.py, ti_parse.py
sys.path.insert(0, str(HERE))
import idcast  # noqa: E402
import strip2  # noqa: E402
import ti_parse as tp  # noqa: E402
import clang.cindex as ci  # noqa: E402
from clang.cindex import CursorKind as CK, TypeKind as TK  # noqa: E402

CASTS = {CK.CSTYLE_CAST_EXPR, CK.CXX_REINTERPRET_CAST_EXPR, CK.CXX_STATIC_CAST_EXPR}


def strip_unexposed(e):
    while e is not None and e.kind in (CK.UNEXPOSED_EXPR, CK.PAREN_EXPR):
        ks = [k for k in e.get_children() if k.kind.is_expression()]
        if len(ks) != 1:
            break
        e = ks[0]
    return e


def has_v(t):
    """does the record type `t` expose a __m128 data member named v?"""
    t = t.get_canonical()
    if t.kind != TK.RECORD:
        return False
    d = t.get_declaration()
    d = d.get_definition() or d
    return _rec_has_v(d, 0)


def _rec_has_v(d, depth):
    if depth > 4:
        return False
    for k in d.get_children():
        if k.kind == CK.FIELD_DECL and k.spelling == "v" and k.type.get_canonical().spelling.endswith("__m128"):
            return True
        if k.kind in (CK.UNION_DECL, CK.STRUCT_DECL, CK.CLASS_DECL) and (not k.spelling or k.spelling.startswith('(anonymous')):
            if _rec_has_v(k, depth + 1):
                return True
        if k.kind == CK.FIELD_DECL and (not k.spelling or k.spelling.startswith('(anonymous')):
            td = k.type.get_canonical().get_declaration()
            td = (td.get_definition() or td) if td is not None else None
            if td is not None and _rec_has_v(td, depth + 1):
                return True
        if k.kind == CK.CXX_BASE_SPECIFIER:
            bd = k.type.get_canonical().get_declaration()
            bd = (bd.get_definition() or bd) if bd is not None else None
            if bd is not None and _rec_has_v(bd, depth + 1):
                return True
    return False


def is_m128_ptr(t):
    t = t.get_canonical()
    if t.kind != TK.POINTER:
        return None
    p = t.get_pointee()
    if p.is_volatile_qualified():
        return None
    s = p.get_canonical().spelling.replace("const ", "").strip()
    return s == "__m128"


def first_token(c):
    for t in c.get_tokens():
        return t.spelling
    return None


def simple(e):
    e = strip_unexposed(e)
    return e is not None and e.kind in (CK.DECL_REF_EXPR, CK.MEMBER_REF_EXPR, CK.ARRAY_SUBSCRIPT_EXPR,
                                         CK.CXX_THIS_EXPR)


def is_lvalue_ok(e):
    e = strip_unexposed(e)
    return e is not None and e.kind in (CK.DECL_REF_EXPR, CK.MEMBER_REF_EXPR, CK.ARRAY_SUBSCRIPT_EXPR) or \
        (e is not None and e.kind == CK.UNARY_OPERATOR and first_token(e) == "*")



SRC_CLASSES = ("Math::Vector4f", "Vector3f")


def target_is_vec3(t):
    t = t.get_canonical()
    if t.kind != TK.POINTER:
        return False
    return t.get_pointee().get_canonical().spelling.replace("const ", "").strip() == "Vector3"


def operand_view(op):
    t = op.type.get_canonical()
    if t.kind != TK.POINTER:
        return False
    return t.get_pointee().get_canonical().spelling.replace("const ", "").strip() in SRC_CLASSES


def sites(tree, rel, text):
    src = str((tree / rel).resolve())
    tu = ci.Index.create().parse(src, tp.cl_args(str(tree), text))
    want = src.replace(chr(92), "/").lower()
    out = []

    def walk(c, in_tmpl):
        for k in c.get_children():
            f = k.location.file
            if f is not None and f.name.replace(chr(92), "/").lower() != want:
                continue
            tmpl = in_tmpl or k.kind in (CK.FUNCTION_TEMPLATE, CK.CLASS_TEMPLATE,
                                         CK.CLASS_TEMPLATE_PARTIAL_SPECIALIZATION)
            if not tmpl and k.kind in CASTS and target_is_vec3(k.type):
                kids = [x for x in k.get_children() if x.kind.is_expression()]
                op = strip_unexposed(kids[-1]) if kids else None
                s, e = k.extent.start, k.extent.end
                if (op is not None and operand_view(op) and s.file and
                        s.file.name.replace(chr(92), "/").lower() == want and "#" not in text[s.offset:e.offset]):
                    body = text[op.extent.start.offset:op.extent.end.offset]
                    out.append((s.offset, e.offset, body))
            walk(k, tmpl)

    walk(tu.cursor, False)
    out.sort()
    keep, end = [], -1
    for s, e, n in out:
        if s >= end:
            keep.append((s, e, n))
            end = e
    return keep


idcast.sites = sites


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("tree")
    ap.add_argument("--width", type=int, default=6)
    ap.add_argument("--units")
    ap.add_argument("--list", action="store_true")
    a = ap.parse_args()
    tree = Path(a.tree)
    strip2.WT = tree
    if a.units:
        units = [u.strip() for u in Path(a.units).read_text().splitlines() if u.strip()]
    else:
        units = [u for u in subprocess.run(["git", "ls-files", "src/*.cpp"], cwd=tree, capture_output=True,
                                           text=True).stdout.split() if "/ThirdParty_" not in u]
    logp = tree / "build" / ("vec3cast_list.jsonl" if a.list else "vec3cast.jsonl")
    done = set()
    if logp.exists() and not a.list:
        done = {json.loads(x).get("unit") for x in logp.read_text().splitlines() if x.strip()}
    units = [u for u in units if u not in done]

    def log(row):
        with idcast.LOCK:
            with open(logp, "a", encoding="utf-8") as f:
                f.write(json.dumps(row) + "\n")
            print(json.dumps(row), flush=True)

    with ThreadPoolExecutor(a.width) as ex:
        list(ex.map(lambda u: idcast.run_unit(tree, u, log, a.list), units))


if __name__ == "__main__":
    main()
