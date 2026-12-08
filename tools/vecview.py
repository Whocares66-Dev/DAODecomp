"""vecview.py <tree> [--width N] [--units FILE] [--list] [--scratch DIR]

Replace pointer-view casts of a 16-byte vector object by its __m128 member:
  *(__m128 *)&E   -> E.v        (E an lvalue whose type has a data member `v` of type __m128, directly, in an
                                 anonymous union/struct, or in a base class)
  (__m128 *)&E    -> &E.v
  *(__m128 *)P    -> P->v       (P a pointer to such a type)
  (__m128 *)P     -> &P->v
(C-style and reinterpret_cast/static_cast spellings; a const pointee is allowed, volatile is not touched.)
Per unit: apply every site, compile, keep only when the object fingerprint (strip2) is unchanged, bisecting otherwise.
Same machinery as idcast.py (imported). Results: <tree>/build/vecview.jsonl; edits stay uncommitted in the tree.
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
    """name of the __m128 data member (v or simd) the record type `t` exposes, else None"""
    t = t.get_canonical()
    if t.kind != TK.RECORD:
        return None
    d = t.get_declaration()
    d = d.get_definition() or d
    return _rec_has_v(d, 0)


def _rec_has_v(d, depth):
    if depth > 4:
        return None
    for k in d.get_children():
        if k.kind == CK.FIELD_DECL and k.spelling in ("v", "simd") and k.type.get_canonical().spelling.endswith("__m128"):
            return k.spelling
        if k.kind in (CK.UNION_DECL, CK.STRUCT_DECL, CK.CLASS_DECL) and (not k.spelling or k.spelling.startswith('(anonymous')):
            r = _rec_has_v(k, depth + 1)
            if r:
                return r
        if k.kind == CK.FIELD_DECL and (not k.spelling or k.spelling.startswith('(anonymous')):
            td = k.type.get_canonical().get_declaration()
            td = (td.get_definition() or td) if td is not None else None
            r = _rec_has_v(td, depth + 1) if td is not None else None
            if r:
                return r
        if k.kind == CK.CXX_BASE_SPECIFIER:
            bd = k.type.get_canonical().get_declaration()
            bd = (bd.get_definition() or bd) if bd is not None else None
            r = _rec_has_v(bd, depth + 1) if bd is not None else None
            if r:
                return r
    return None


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


def classify(cast, text, want):
    """cast: a cast to __m128 *; returns (kind, inner_expr) or None; kind in addr/ptr"""
    ks = [k for k in cast.get_children() if k.kind.is_expression()]
    if not ks:
        return None
    op = strip_unexposed(ks[-1])
    if op is None:
        return None
    if op.kind == CK.UNARY_OPERATOR and first_token(op) == "&":
        ik = [k for k in op.get_children() if k.kind.is_expression()]
        if len(ik) == 1 and has_v(ik[0].type) and is_lvalue_ok(ik[0]):
            return "addr", ik[0], has_v(ik[0].type)
        return None
    t = op.type.get_canonical()
    if t.kind == TK.POINTER and has_v(t.get_pointee()) and simple(op):
        return "ptr", op, has_v(t.get_pointee())
    return None


def text_of(e, text):
    return text[e.extent.start.offset:e.extent.end.offset]


def paren(e, text):
    b = text_of(e, text)
    return b if simple(e) else "(" + b + ")"


def sites(tree, rel, text):
    src = str((tree / rel).resolve())
    tu = ci.Index.create().parse(src, tp.cl_args(str(tree), text))
    want = src.replace("\\", "/").lower()
    out = []

    def ok_file(k):
        f = k.location.file
        return f is not None and f.name.replace("\\", "/").lower() == want

    def walk(c, in_tmpl):
        for k in c.get_children():
            f = k.location.file
            if f is not None and f.name.replace("\\", "/").lower() != want:
                continue
            tmpl = in_tmpl or k.kind in (CK.FUNCTION_TEMPLATE, CK.CLASS_TEMPLATE,
                                         CK.CLASS_TEMPLATE_PARTIAL_SPECIALIZATION)
            if not tmpl:
                # deref form
                if k.kind == CK.UNARY_OPERATOR and first_token(k) == "*":
                    kids = [x for x in k.get_children() if x.kind.is_expression()]
                    inner = strip_unexposed(kids[0]) if kids else None
                    if inner is not None and inner.kind in CASTS and is_m128_ptr(inner.type):
                        r = classify(inner, text, want)
                        if r and k.extent.start.file and ok_file(k) and "#" not in text[k.extent.start.offset:k.extent.end.offset]:
                            kind, e, nm = r
                            new = paren(e, text) + ("." if kind == "addr" else "->") + nm
                            out.append((k.extent.start.offset, k.extent.end.offset, new))
                elif k.kind in CASTS and is_m128_ptr(k.type):
                    r = classify(k, text, want)
                    if r and ok_file(k) and "#" not in text[k.extent.start.offset:k.extent.end.offset]:
                        kind, e, nm = r
                        new = "&" + paren(e, text) + ("." if kind == "addr" else "->") + nm
                        out.append((k.extent.start.offset, k.extent.end.offset, new))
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
    logp = tree / "build" / ("vecview_list.jsonl" if a.list else "vecview.jsonl")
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
