#!/usr/bin/env python3
"""Absorb a file's private copies of classes into the real headers, all at once.

usage: python tools/absorb_file.py --files list.txt [--jobs 6] [--json out.json] [--dry-run] [--keep-dir DIR]
       python tools/absorb_file.py --all [--limit N]

For each listed .cpp (repo-relative, one per line) the tool
  1. finds every private `class|struct Name {...};` (also inside `namespace X {...}`) whose class has a clean real header
     in include/ (a header named after the class, no stand-in machinery of its own, tools/workgraph.py rules), and every
     fake `namespace std {...}` block that is not only `template<> ...;` declarations;
  2. removes them all at once and puts the real includes in their place (deduplicated; <string>, <vector>, <list>,
     <map>, <set>, <utility> for the fake std);
  3. renames every member the private view named differently to the real member at the same offset, using cl's
     /d1reportSingleClassLayout<Class> on the original file and on a probe including the header (a name used for
     different real members by different classes is renamed only inside that class's member-function bodies);
  4. rewrites the signature of every member function DEFINED in the file to the header's declaration (return type,
     parameter types) and casts the `return` expressions where the type changed (pointer/integer returns);
  5. keeps the result only if every function that matched before still MATCHes (daocheck); otherwise the file is left
     untouched and the first reason is logged.
Only the listed .cpp files are ever written.
"""

import argparse
import json
import re
import subprocess
import sys
import tempfile
from concurrent.futures import ProcessPoolExecutor, ThreadPoolExecutor
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import daocheck as D  # noqa: E402
from header_spans import split_params  # noqa: E402

REPO = Path(D.daodb.REPO).resolve()
INCLUDE = REPO / "include"
CRLF, LF = chr(13) + chr(10), chr(10)
CNW = getattr(subprocess, "CREATE_NO_WINDOW", 0) | getattr(
    subprocess, "BELOW_NORMAL_PRIORITY_CLASS", 0
)

DIRTY = re.compile(
    r"namespace\s+std\s*\{|#\s*define\s+(std|wstring|string|vector|allocator|ECBase|Vector4f|Messages)\b"
    r"|\b(class|struct)\s+(wstring|basic_string)\b"
)
INC = re.compile(r'^[ \t]*#[ \t]*include[ \t]*[<"]([^">]+)[">]', re.M)
STD_NAMES = {
    "wstring": "<string>",
    "basic_string": "<string>",
    "string": "<string>",
    "vector": "<vector>",
    "list": "<list>",
    "map": "<map>",
    "multimap": "<map>",
    "set": "<set>",
    "pair": "<utility>",
    "allocator": "<memory>",
    "char_traits": "<string>",
    "_Container_base": "<vector>",
}


# ----------------------------------------------------------------------------------------------- text scanning
def match_brace(text, i):
    """Index of the `}` matching the `{` at text[i], skipping comments, strings and character literals; -1 if none."""
    depth, n = 0, len(text)
    while i < n:
        c = text[i]
        if c == "/" and text.startswith("//", i):
            j = text.find("\n", i)
            i = n if j < 0 else j
        elif c == "/" and text.startswith("/*", i):
            j = text.find("*/", i + 2)
            i = n if j < 0 else j + 1
        elif c in "\"'":
            q = c
            i += 1
            while i < n and text[i] != q:
                i += 2 if text[i] == "\\" else 1
        elif c == "{":
            depth += 1
        elif c == "}":
            depth -= 1
            if depth == 0:
                return i
        i += 1
    return -1


CLASS_START = re.compile(
    r"^(?P<tmpl>[ \t]*template\s*<[^>\n]*>[ \t]*\n)?[ \t]*(?:template\s*<[^>\n]*>\s*)?(?P<kw>class|struct)\s+(?:__declspec\([^)]*\)\s+)?(?P<name>[A-Za-z_]\w*)\s*(?::[^{;]*)?\{",
    re.M,
)
NS_START = re.compile(r"^[ \t]*namespace\s+(?P<name>[A-Za-z_]\w*)\s*\{", re.M)


def scan(text, lo=0, hi=None, ns=()):
    """Items at nesting depth 0 of text[lo:hi]: ('class', name, start, end, ns) and ('ns', name, start, end, ns, items)."""
    hi = len(text) if hi is None else hi
    items = []
    pos = lo
    pat = re.compile(
        CLASS_START.pattern
        + "|"
        + NS_START.pattern.replace("(?P<name>", "(?P<nsname>"),
        re.M,
    )
    while pos < hi:
        m = pat.search(text, pos, hi)
        if not m:
            break
        brace = (
            text.index("{", m.end() - 1) if text[m.end() - 1] == "{" else m.end() - 1
        )
        close = match_brace(text, brace)
        if close < 0:
            break
        if m.group("nsname"):
            inner = scan(text, brace + 1, close, ns + (m.group("nsname"),))
            end = close + 1
            items.append(("ns", m.group("nsname"), m.start(), end, ns, inner))
            pos = end
        else:
            end = close + 1
            tail = re.match(r"[ \t]*;[ \t]*\n?", text[end : end + 40])
            start = m.start()
            if m.group("tmpl"):
                pass
            if tail:
                head = text[start:brace]
                tm = re.search(r"template\s*<([^>]*)>", head)
                kind = "" if not tm else ("primary" if tm.group(1).strip() else "spec")
                items.append(
                    ("class", m.group("name"), start, end + tail.end(), ns, kind)
                )
            pos = end + (tail.end() if tail else 0)
    return items


def flatten(items):
    for it in items:
        if it[0] == "class":
            yield it
        else:
            yield from flatten(it[5])


# ----------------------------------------------------------------------------------------------- real headers
_registry = {}


def header_registry():
    """short class name -> [header rel path] for headers named after the class that are clean (transitively)."""
    if _registry:
        return _registry
    texts = {}
    for p in INCLUDE.rglob("*.h"):
        texts[p.relative_to(INCLUDE).as_posix()] = p.read_text(
            encoding="utf-8", errors="replace"
        )
    from workgraph import _strip_decl_only_std  # noqa: E402

    dirty = {
        rel: bool(DIRTY.search(_strip_decl_only_std(t))) for rel, t in texts.items()
    }
    memo = {}

    def bad(rel, seen=()):
        if rel in memo:
            return memo[rel]
        if rel in seen:
            return False
        r = dirty.get(rel, False)
        if not r:
            for inc in INC.findall(texts.get(rel, "")):
                inc_norm = inc.replace("\\", "/")
                cand = [inc_norm, (Path(rel).parent / inc_norm).as_posix()]
                for c in cand:
                    if c in texts and bad(c, seen + (rel,)):
                        r = True
                        break
                if r:
                    break
        memo[rel] = r
        return r

    for rel in texts:
        name = Path(rel).stem
        if not bad(rel) and re.search(
            r"\b(class|struct)\s+" + re.escape(name) + r"\b[^;]*\{", texts[rel]
        ):
            _registry.setdefault(name, []).append(rel)
    return _registry


def header_is_template(hdr, name):
    t = (INCLUDE / hdr).read_text(encoding="utf-8", errors="replace")
    return bool(
        re.search(
            r"template\s*<.*?>\s*(?:class|struct)\s+" + re.escape(name) + r"\b", t
        )
    )


_class_ns = {}


def header_class_namespaces(hdr, name):
    """Namespace paths under which hdr defines class `name` (top level of each namespace, not nested in a class)."""
    key = (hdr, name)
    if key not in _class_ns:
        t = (INCLUDE / hdr).read_text(encoding="utf-8", errors="replace")
        _class_ns[key] = {tuple(it[4]) for it in flatten(scan(t)) if it[1] == name}
    return _class_ns[key]


def pick_header(name, ns):
    """The real header for a private copy of `name` declared in namespace path `ns`: a clean header named after the
    class that defines it in the SAME namespace path (a private `Entry` is not InputMapper::Entry)."""
    cands = [
        c
        for c in header_registry().get(name, [])
        if tuple(ns) in header_class_namespaces(c, name)
    ]
    if not cands:
        return None
    if len(cands) == 1:
        return cands[0]
    for c in cands:
        if ns and Path(c).parent.as_posix() == "/".join(ns):
            return c
    return sorted(cands, key=len)[0]


# ----------------------------------------------------------------------------------------------- layouts
def compiler_env(work):
    return D.compiler_environment(work)


def layout_rows(src, cls, work):
    cmd = [
        str(D.MSVC / "VC" / "Bin" / "cl.exe"),
        "/nologo",
        "/c",
        "/Zs",
        "/EHsc",
        "/GR",
        "/MT",
        "/d1reportSingleClassLayout" + cls,
        str(src),
    ]
    p = subprocess.run(
        cmd,
        env=compiler_env(work),
        capture_output=True,
        text=True,
        errors="replace",
        stdin=subprocess.DEVNULL,
        cwd=str(work),
        creationflags=CNW,
        check=False,
    )
    out = p.stdout + p.stderr
    rows, seen, bars = [], False, 0
    for line in out.splitlines():
        if re.match(r"^(class|struct) " + re.escape(cls) + r"\b", line):
            seen = True
            rows, bars = [], 0
            continue
        if seen:
            if line.strip().startswith("+---"):
                bars += 1
                if bars == 2:
                    break
                continue
            m = re.match(r"^\s*(\d+)\s*\|\s*(.*)$", line)
            if m:
                d = m.group(2).strip()
                if d.startswith("{") or d.startswith("<") or not d:
                    continue
                rows.append((int(m.group(1)), d.split()[-1]))
    return rows, seen, out


_real_cache = {}


def real_members(cls, header, work):
    key = (cls, header)
    if key not in _real_cache:
        probe = work / ("probe_%s.cpp" % re.sub(r"\W", "_", cls))
        probe.write_text('#include "%s"\n' % header)
        rows, seen, _ = layout_rows(probe, cls, work)
        _real_cache[key] = (
            {o: n for o, n in rows if not re.match(r"^pad\w*$", n)},
            seen,
        )
    return _real_cache[key]


# ----------------------------------------------------------------------------------------------- signatures
def header_methods(header_text, cls):
    """name -> [(ret, params)] from the declarations in the class body of cls."""
    m = re.search(
        r"\b(?:class|struct)\s+" + re.escape(cls) + r"\b[^;{]*\{", header_text
    )
    if not m:
        return {}
    close = match_brace(header_text, m.end() - 1)
    body = header_text[m.end() : close]
    out = {}
    depth = 0
    flat = []
    for ch in body:  # only depth-0 text: drop inline bodies and nested classes
        if ch == "{":
            depth += 1
            if depth == 1:
                flat.append(";")
            continue
        if ch == "}":
            depth -= 1
            continue
        if depth == 0:
            flat.append(ch)
    flat = re.sub(r"//[^\n]*", "", "".join(flat))
    for decl in flat.split(";"):
        d = " ".join(decl.split())
        d = re.sub(r"^(?:public|private|protected):\s*", "", d)
        mm = re.match(
            r"^(?:(?:virtual|static|inline|__forceinline|explicit)\s+)*(?P<ret>[\w:<>\*&,\s]*?[\w>\*&])\s*(?:__\w+\s+)?(?P<name>~?[A-Za-z_]\w*)\s*\((?P<params>.*)\)\s*(?:const)?\s*(?:=\s*0)?$",
            d,
        )
        if mm and mm.group("name") not in ("if", "while", "return"):
            out.setdefault(mm.group("name"), []).append(
                (mm.group("ret").strip(), mm.group("params").strip())
            )
    return out


def param_name(p):
    m = re.search(r"([A-Za-z_]\w*)\s*(?:\[[^\]]*\])?\s*$", p)
    if not m:
        return None
    # a lone type (`int`, `void*`, `const T&`) has no name
    rest = p[: m.start()].strip()
    return (
        m.group(1)
        if rest
        and not rest.endswith(("::", "<", ","))
        and m.group(1)
        not in (
            "int",
            "char",
            "float",
            "void",
            "short",
            "long",
            "double",
            "unsigned",
            "bool",
        )
        else None
    )


def norm(t):
    return re.sub(
        r"\s+", "", t.replace("const", "").replace("struct", "").replace("class", "")
    )


def is_castable(ret):
    r = ret.strip()
    return r.endswith("*") or r in (
        "int",
        "unsigned",
        "unsigned int",
        "char",
        "unsigned char",
        "bool",
        "short",
        "unsigned short",
        "float",
        "double",
        "unsigned long",
        "long",
    )


def rewrite_signatures(text, cls, methods):
    pat = re.compile(
        r"^(?P<pre>(?:[ \t]*//[^\n]*\n)*)(?P<ret>[A-Za-z_][\w:<>\*&,\s]*?[\w>\*&])\s+(?:(?:__stdcall|__cdecl|__fastcall)\s+)?"
        + re.escape(cls)
        + r"::(?P<name>~?[A-Za-z_]\w*)\s*\((?P<params>[^)]*)\)\s*(?P<const>const)?\s*(?P<init>:[^{;]*)?\{",
        re.M,
    )
    out, pos = [], 0
    notes = []
    for m in pat.finditer(text):
        if m.start() < pos:
            continue
        name = m.group("name")
        cands = methods.get(name)
        ret_old = m.group("ret").strip()
        ret_old = re.sub(r"^(?:static|virtual|inline|__forceinline)\s+", "", ret_old)
        params_old = split_params(m.group("params"))
        if not cands:
            continue
        cand = [c for c in cands if len(split_params(c[1])) == len(params_old)] or None
        if not cand:
            notes.append(
                "no declaration of %s::%s with %d parameters"
                % (cls, name, len(params_old))
            )
            continue
        ret_new, params_new = cand[0]
        new_params = []
        for pn, po in zip(split_params(params_new), params_old, strict=True):
            nm = param_name(po)
            param = pn + " " + nm if param_name(pn) is None and nm else pn
            new_params.append(param)
        if name == cls or name.startswith("~"):
            ret_new = ""
        if (
            name != cls
            and not name.startswith("~")
            and (
                norm(ret_new) != norm(ret_old)
                or [norm(x) for x in split_params(params_new)]
                != [norm(x) for x in params_old]
            )
        ):
            notes.append(
                "changed %s::%s: %s(%s) -> %s(%s)"
                % (cls, name, ret_old, m.group("params").strip(), ret_new, params_new)
            )
        end_body = match_brace(text, m.end() - 1)
        body = text[m.end() : end_body]
        if (
            ret_new
            and norm(ret_new) != norm(ret_old)
            and ret_new != "void"
            and is_castable(ret_new)
        ):
            body = re.sub(
                r"\breturn\s+([^;]+);",
                lambda r, ret_new=ret_new: "return (%s)(%s);" % (ret_new, r.group(1)),
                body,
            )
        head = (
            (ret_new + " " if ret_new else "")
            + cls
            + "::"
            + name
            + "("
            + ", ".join(new_params)
            + ")"
            + (" const" if m.group("const") else "")
        )
        if m.group("init"):
            head += " " + m.group("init").strip()
        out.append(text[pos : m.start()] + m.group("pre") + head + "\n{" + body)
        pos = end_body
    out.append(text[pos:])
    return "".join(out), notes


# ----------------------------------------------------------------------------------------------- the transform
def std_includes(block):
    inc = set()
    for n in re.findall(r"\b(?:class|struct)\s+(\w+)", block):
        if n in STD_NAMES:
            inc.add(STD_NAMES[n])
    return inc


def only_template_decls(body):
    lines = [line.split("//")[0].strip() for line in body.splitlines()]
    lines = [line for line in lines if line]
    return bool(lines) and all(
        line.startswith("template<>") and line.endswith(";") for line in lines
    )


def plan(text, items=None, extra=()):
    """[(start, end, includes(list), classinfo or None)] spans to remove."""
    if items is None:
        items = scan(text)
    spans, classes = [], []

    def visit(its, ns=()):
        for it in its:
            if it[0] == "class":
                hdr = None if it[4] and it[4][0] == "std" else pick_header(it[1], ns)
                if hdr and (
                    it[5] == ""
                    and not header_is_template(hdr, it[1])
                    or it[5] == "primary"
                    and header_is_template(hdr, it[1])
                ):
                    spans.append((it[2], it[3], [hdr]))
                    classes.append((it[1], hdr, ns, it[2]))
                elif it[1] in extra and not (it[4] and it[4][0] == "std"):
                    # a private copy of a class an included header now defines (cl said: redefinition)
                    spans.append((it[2], it[3], []))
            else:
                name = it[1]
                body = text[text.index("{", it[2]) + 1 : it[3] - 1]
                if name == "std":
                    if not only_template_decls(body):
                        spans.append((it[2], it[3], sorted(std_includes(body))))
                    continue
                inner_spans_before = len(spans)
                visit(it[5], ns + (name,))
                # the namespace shell goes when everything inside was removed
                removed = [s for s in spans[inner_spans_before:]]
                if removed:
                    rest = body
                    for s in sorted(removed, reverse=True):
                        rest = (
                            rest[: s[0] - (text.index("{", it[2]) + 1)]
                            + rest[s[1] - (text.index("{", it[2]) + 1) :]
                        )
                    rest = re.sub(r"//[^\n]*|/\*.*?\*/", "", rest, flags=re.S)
                    rest = re.sub(r"\b(?:class|struct)\s+\w+\s*;", "", rest)
                    if not rest.strip():
                        incs = [i for s in removed for i in s[2]]
                        del spans[inner_spans_before:]
                        spans.append((it[2], it[3], incs))

    visit(items)
    return spans, classes


def include_top(text):
    """Offset after the file's leading comment and blank lines: where the new includes go."""
    pos = 0
    while True:
        m = re.compile(r"[ \t]*//[^\n]*\n|[ \t]*\n").match(text, pos)
        if not m:
            return pos
        pos = m.end()


def plan_edits(text, spans):
    """[(start, end, replacement)]: every span removed, the includes put where the first one was."""
    spans = sorted(spans)
    clean = []
    for sp in spans:
        if clean and sp[0] < clean[-1][1]:
            continue
        clean.append(sp)
    incs, seen = [], set(i.replace("\\", "/") for i in INC.findall(text))
    for sp in clean:
        for i in sp[2]:
            key = i.strip("<>")
            if key not in seen:
                seen.add(key)
                incs.append(i if i.startswith("<") else '"%s"' % i)
    edits = [(sp[0], sp[1], "") for sp in clean]
    std_removed = any(i.startswith("<") for sp in clean for i in sp[2])
    if std_removed:
        for m in re.finditer(
            r"^[ \t]*#[ \t]*(?:define|undef)[ \t]+(?:wstring|string|vector|allocator|basic_string)\b[^\n]*\n",
            text,
            re.M,
        ):
            if not any(a0 <= m.start() < b0 for a0, b0, _ in edits):
                edits.append((m.start(), m.end(), ""))
    top = include_top(text)
    if incs:
        edits.append((top, top, "".join("#include %s\n" % i for i in incs)))
    return edits


def apply_edits(text, edits):
    out = text
    for st, en, rep in sorted(edits, key=lambda e: (e[0], e[1]), reverse=True):
        out = out[:st] + rep + out[en:]
    return out


def apply_plan(text, spans):
    return apply_edits(text, plan_edits(text, spans))


def rename_members(text, classes, renames):
    """renames: {cls: {old: new}}. Names mapped identically by all classes rename everywhere; clashes only in the
    bodies of that class's member functions (bare names)."""
    byname = {}
    for cls, mp in renames.items():
        for o, n in mp.items():
            byname.setdefault(o, {}).setdefault(n, []).append(cls)
    for o, targets in byname.items():
        if len(targets) == 1:
            n = next(iter(targets))
            text = re.sub(r"(?<![\w])" + re.escape(o) + r"(?![\w])", n, text)
        else:
            for n, cl in targets.items():
                for cls in cl:
                    text = rename_in_bodies(text, cls, o, n)
    return text


def rename_in_bodies(text, cls, old, new):
    pat = re.compile(
        r"\b" + re.escape(cls) + r"::~?\w+\s*\([^)]*\)\s*(?:const)?\s*(?::[^{;]*)?\{"
    )
    out, pos = [], 0
    for m in pat.finditer(text):
        if m.start() < pos:
            continue
        end = match_brace(text, m.end() - 1)
        if end < 0:
            break
        body = re.sub(
            r"(?<![\w.>])" + re.escape(old) + r"(?![\w])", new, text[m.end() : end]
        )
        out.append(text[pos : m.end()] + body)
        pos = end
    out.append(text[pos:])
    return "".join(out)


# ----------------------------------------------------------------------------------------------- clang layer
_clang = {}


def clang_index():
    """The libclang Index, or None when the bindings are unavailable."""
    if "idx" not in _clang:
        try:
            import clang.cindex as ci

            lib = Path(r"C:\Program Files\LLVM\bin\libclang.dll")
            if lib.exists():
                ci.Config.set_library_file(str(lib))
            _clang["ci"] = ci
            _clang["idx"] = ci.Index.create()
        except Exception:
            _clang["idx"] = None
    return _clang["idx"]


def clang_args(extra_include=None):
    a = [
        "--target=i686-pc-windows-msvc",
        "-fms-compatibility",
        "-fms-extensions",
        "-fms-compatibility-version=14.00",
        "-fdelayed-template-parsing",
        "-nostdinc",
        "-nostdinc++",
        "-isystem",
        str(D.MSVC / "VC" / "INCLUDE"),
        "-isystem",
        str(D.MSVC / "SDK" / "Include"),
        "-I",
        str(INCLUDE),
        "-x",
        "c++",
        "-w",
        "-Wno-everything",
    ]
    for p in D.PHYSX_INCLUDE + D.FMOD_INCLUDE + D.THIRD_PARTY_INCLUDE + D.pch_build.include_dirs()[-1:]:
        a += ["-isystem", str(p)]
    if extra_include:
        a += ["-I", str(extra_include)]
    return a


def clang_parse(path, extra_include=None):
    idx = clang_index()
    if idx is None:
        return None
    try:
        return idx.parse(str(path), clang_args(extra_include))
    except Exception:
        return None


def _is_main(c, fname):
    f = c.location.file
    return f is not None and Path(f.name).resolve() == fname


def scan_clang(tu, fname, text):
    """Same item tuples as scan(), from clang's cursors (exact extents). Returns (items, cursors by start offset)."""
    ci = _clang["ci"]
    K = ci.CursorKind
    cursors = {}

    def line_start(o):
        j = text.rfind("\n", 0, o) + 1
        return j if not text[j:o].strip() else o

    def conv(children, ns):
        items = []
        for c in children:
            if not _is_main(c, fname):
                continue
            k = c.kind
            if k == K.LINKAGE_SPEC:
                items += conv(c.get_children(), ns)
            elif k == K.NAMESPACE:
                s, e = c.extent.start.offset, c.extent.end.offset
                items.append(
                    (
                        "ns",
                        c.spelling,
                        line_start(s),
                        e,
                        ns,
                        conv(c.get_children(), ns + (c.spelling,)),
                    )
                )
            elif (
                k in (K.CLASS_DECL, K.STRUCT_DECL, K.CLASS_TEMPLATE)
                and c.is_definition()
            ):
                s, e = c.extent.start.offset, c.extent.end.offset
                tail = re.match(r"[ \t]*;[ \t]*\n?", text[e : e + 40])
                if not tail:
                    continue
                head = text[s : text.index("{", s)] if "{" in text[s:] else ""
                if re.match(r"\s*template\s*<\s*>", head):
                    kind = "spec"
                elif k == K.CLASS_TEMPLATE or re.match(r"\s*template\s*<", head):
                    kind = "primary"
                else:
                    kind = ""
                    try:
                        if c.type.get_num_template_arguments() > 0:
                            kind = "spec"
                    except Exception:
                        pass
                ls = line_start(s)
                items.append(("class", c.spelling, ls, e + tail.end(), ns, kind))
                cursors[ls] = c
        return items

    return conv(tu.cursor.get_children(), ()), cursors


def is_anon(node):
    return not node.spelling or node.spelling.startswith(("(anonymous", "(unnamed"))


def clang_fields(cur, expand=False):
    """[(offset, name)] of the class's own named fields, offsets in bytes (MS ABI). expand: also the elements of array
    members (v[0], v[1] ...) and the members of anonymous unions/structs, for the real class."""
    ci = _clang["ci"]
    out = []

    def offset_of(name):
        try:
            return cur.type.get_offset(name)
        except Exception:
            return -1

    def visit(node):
        for f in node.get_children():
            if f.kind != ci.CursorKind.FIELD_DECL:
                if (
                    f.kind in (ci.CursorKind.UNION_DECL, ci.CursorKind.STRUCT_DECL)
                    and expand
                    and not f.spelling
                ):
                    visit(f)
                continue
            if not f.spelling:
                if expand:
                    d = f.type.get_declaration()
                    visit(d)
                continue
            off = offset_of(f.spelling)
            if off < 0:
                continue
            out.append((off // 8, f.spelling))
            if expand and f.type.kind == ci.TypeKind.CONSTANTARRAY:
                n = f.type.get_array_size()
                es = f.type.element_type.get_size()
                if es > 0:
                    out.extend(
                        (off // 8 + i * es, "%s[%d]" % (f.spelling, i))
                        for i in range(1, n)
                    )

    visit(cur)
    return out


_probe_cache = {}


def clang_real_fields(cls, hdr, work):
    key = (cls, hdr)
    if key not in _probe_cache:
        probe = work / ("cprobe_%s.cpp" % re.sub(r"\W", "_", cls))
        probe.write_text('#include "%s"\n' % hdr)
        tu = clang_parse(probe)
        res = None
        if tu is not None:
            ci = _clang["ci"]
            stack = list(tu.cursor.get_children())
            while stack:
                c = stack.pop()
                if (
                    c.kind in (ci.CursorKind.CLASS_DECL, ci.CursorKind.STRUCT_DECL)
                    and c.spelling == cls
                    and c.is_definition()
                ):
                    f = c.location.file
                    if (
                        f is not None
                        and Path(f.name).resolve() != (INCLUDE / hdr).resolve()
                        and res is not None
                    ):
                        continue
                    res = {o: n for o, n in clang_fields(c, True)}
                    # libclang lists only the class's own named fields and does not place the members of anonymous
                    # unions/structs: fill the gaps (base-class members, union members) from cl's layout
                    alt, ok = real_members(cls, hdr, work)
                    for o, n in alt.items():
                        res.setdefault(o, n)
                    if (
                        f is not None
                        and Path(f.name).resolve() == (INCLUDE / hdr).resolve()
                    ):
                        break
                if c.kind in (ci.CursorKind.NAMESPACE, ci.CursorKind.LINKAGE_SPEC):
                    stack += list(c.get_children())
        _probe_cache[key] = res
    return _probe_cache[key]


VEC_FIELDS = {"first": "VC8VectorFirst", "last": "VC8VectorLast"}


def member_ref_edits(
    tu, fname, renames_by_class, private_defs, text="", vec_classes=()
):
    """([(start, end, new)], needs_vc8) for every MemberRefExpr / member initializer naming a renamed private field.
    A read of the first/last words of a removed private vector (std::vector, ECDynArray: both now the real
    std::vector) becomes VC8VectorFirst/VC8VectorLast(vector), which read the same words (VC8VectorAccess.h)."""
    ci = _clang["ci"]
    K = ci.CursorKind
    edits, vec = [], False
    stack = [c for c in tu.cursor.get_children() if _is_main(c, fname)]
    while stack:
        c = stack.pop()
        if c.kind in (K.MEMBER_REF_EXPR, K.MEMBER_REF):
            ref = c.referenced
            if ref is not None and ref.kind == K.FIELD_DECL:
                par = ref.semantic_parent
                mp = renames_by_class.get(par.spelling) if par is not None else None
                if mp and ref.spelling in mp and _is_main(par, fname):
                    o = c.location.offset
                    edits.append((o, o + len(ref.spelling), mp[ref.spelling]))
                elif (
                    par is not None
                    and par.spelling in vec_classes
                    and ref.spelling in VEC_FIELDS
                    and c.kind == K.MEMBER_REF_EXPR
                    and _is_main(par, fname)
                ):
                    kids = list(c.get_children())
                    if len(kids) == 1:
                        bs, be = kids[0].extent.start.offset, kids[0].extent.end.offset
                        o = c.location.offset
                        op = text[be:o].strip()
                        base = text[bs:be]
                        if op in (".", "->") and base:
                            arg = base if op == "." else "*(%s)" % base
                            edits.append(
                                (
                                    bs,
                                    o + len(ref.spelling),
                                    "%s(%s)" % (VEC_FIELDS[ref.spelling], arg),
                                )
                            )
                            vec = True
        stack += list(c.get_children())
    return edits, vec


# ----------------------------------------------------------------------------------------------- cast repair
def compile_errors(path, work):
    """[(line, code, message)] of every error cl reports for path (syntax check only)."""
    cmd = [
        str(D.MSVC / "VC" / "Bin" / "cl.exe"),
        "/nologo",
        "/c",
        "/Zs",
        "/EHsc",
        "/GR",
        "/MT",
        str(Path(path).resolve()),
    ]
    p = subprocess.run(
        cmd,
        env=compiler_env(work),
        capture_output=True,
        text=True,
        errors="replace",
        stdin=subprocess.DEVNULL,
        cwd=str(work),
        creationflags=CNW,
        check=False,
    )
    out = []
    pn = re.escape(Path(path).name)
    for line in (p.stdout + p.stderr).splitlines():
        m = re.match(r"^.*?" + pn + r"\((\d+)\) : error (C\d+): (.*)$", line)
        if m:
            out.append((int(m.group(1)), m.group(2), m.group(3)))
    return out


def split_args(s):
    """Top-level comma split of a call's argument text, as (start, end) spans."""
    spans, depth, st = [], 0, 0
    for i, ch in enumerate(s):
        if ch in "([{<" and not (ch == "<" and s[i - 1 : i + 1] in ("<<", " <")):
            depth += 1
        elif ch in ")]}>" and not (ch == ">" and s[i - 1 : i] == "-"):
            depth -= 1
        elif ch == "," and depth == 0:
            spans.append((st, i))
            st = i + 1
    spans.append((st, len(s)))
    return spans


def _ptr_type(t):
    t = t.strip()
    return t if t.endswith("*") and "(" not in t else None


def cast_fix_line(line, code, msg):
    """The line with a pointer cast inserted where cl reported a pointer-to-pointer conversion; None if the line is not
    one of the simple forms (declaration/assignment/return, or a call with the argument on the line)."""
    if code == "C2440":
        m = re.match(
            r"'(initializing|=|return)' : cannot convert from '([^']*)' to '([^']*)'",
            msg,
        )
        if not m or not _ptr_type(m.group(2)) or not _ptr_type(m.group(3)):
            return None
        kind, to = m.group(1), _ptr_type(m.group(3))
        if kind == "return":
            mm = re.match(
                r"^(?P<pre>\s*return\s+)(?P<rhs>[^;]+?)(?P<post>\s*;.*)$", line
            )
        else:
            mm = re.match(
                r"^(?P<pre>[^;=]*?(?<![=!<>])=(?!=)\s*)(?P<rhs>[^;]+?)(?P<post>\s*;.*)$",
                line,
            )
        if not mm or mm.group("rhs").startswith("(%s)" % to):
            return None
        return "%s(%s)(%s)%s" % (mm.group("pre"), to, mm.group("rhs"), mm.group("post"))
    if code == "C2664":
        m = re.match(
            r"'([^']*)' : cannot convert parameter (\d+) from '([^']*)' to '([^']*)'",
            msg,
        )
        if not m or not _ptr_type(m.group(3)) or not _ptr_type(m.group(4)):
            return None
        fn = m.group(1).split("(")[0]
        fn = re.sub(r"<[^<>]*(?:<[^<>]*>[^<>]*)*>", "", fn)
        name = fn.split("::")[-1].strip().split()[-1]
        idx, to = int(m.group(2)) - 1, _ptr_type(m.group(4))
        for call in re.finditer(r"\b" + re.escape(name) + r"\s*\(", line):
            o = call.end()
            depth, j = 1, o
            while j < len(line) and depth:
                depth += (line[j] == "(") - (line[j] == ")")
                j += 1
            if depth:
                continue
            body = line[o : j - 1]
            spans = split_args(body)
            if idx < len(spans):
                a, b = spans[idx]
                arg = body[a:b]
                lead = len(arg) - len(arg.lstrip())
                core = arg.strip()
                if not core or core.startswith("(%s)" % to):
                    continue
                return (
                    line[:o]
                    + body[:a]
                    + arg[:lead]
                    + "(%s)(%s)" % (to, core)
                    + arg[len(arg.rstrip()) :]
                    + body[b:]
                    + line[j - 1 :]
                )
        return None
    return None


def repair_casts(text, errs):
    """text with one cast per reported line (a pointer conversion cl refused); (text, number of fixes)."""
    lines = text.split("\n")
    n, done = 0, set()
    for ln, code, msg in errs:
        if ln in done or not (0 < ln <= len(lines)):
            continue
        new = cast_fix_line(lines[ln - 1], code, msg)
        if new is not None:
            lines[ln - 1] = new
            done.add(ln)
            n += 1
    return "\n".join(lines), n


def vector_pad_edits(tu, fname, text):
    """[(start, end, new)]: a private stand-in std::vector member is 12 bytes, the real VC8 vector 16. Where the stand-in
    is followed by a padding array (`char pad[..]` / `int pad[..]`) that spelled out the real offsets, the padding gives
    4 bytes back so the later members stay where they were."""
    ci = _clang["ci"]
    K = ci.CursorKind
    edits = []

    def visit(node):
        kids = list(node.get_children())
        for i, f in enumerate(kids):
            if f.kind in (
                K.CLASS_DECL,
                K.STRUCT_DECL,
                K.NAMESPACE,
                K.LINKAGE_SPEC,
            ) and _is_main(f, fname):
                visit(f)
            if f.kind != K.FIELD_DECL or not _is_main(f, fname):
                continue
            try:
                t = f.type
                d = t.get_declaration()
                is_vec = d is not None and d.spelling == "vector" and t.get_size() == 12
            except Exception:
                is_vec = False
            if not is_vec or i + 1 >= len(kids):
                continue
            nx = kids[i + 1]
            if (
                nx.kind != K.FIELD_DECL
                or nx.type.kind != ci.TypeKind.CONSTANTARRAY
                or not nx.spelling.startswith("pad")
            ):
                continue
            es = nx.type.element_type.get_size()
            if es not in (1, 4) or nx.type.get_array_size() * es < 4 + (
                0 if es == 1 else 0
            ):
                continue
            a, b = nx.extent.start.offset, nx.extent.end.offset
            seg = text[a:b]
            m = re.search(r"\[([^\]]+)\]\s*$", seg)
            if not m:
                continue
            delta = 4 // es
            edits.append(
                (
                    a + m.start(1),
                    a + m.end(1),
                    "(%s) - %d" % (m.group(1).strip(), delta),
                )
            )

    visit(tu.cursor)
    return edits


def check(path):
    p = subprocess.run(
        [sys.executable, str(HERE / "daocheck.py"), str(path), "--json"],
        cwd=str(REPO),
        capture_output=True,
        text=True,
        timeout=900,
        creationflags=CNW,
        check=False,
    )
    t = p.stdout
    try:
        return {
            r["address"]: bool(r["match"]) for r in json.loads(t[t.find("[") :])
        }, ""
    except Exception:
        lines = (t + p.stderr).splitlines()
        err = [line for line in lines if "error" in line]
        miss = sorted(
            set(
                re.findall(
                    r"error C2039: '([^']*)' : is not a member of '([^']*)'",
                    t + p.stderr,
                )
            )
        )
        tail = (
            (
                "  [missing members: "
                + ", ".join("%s::%s" % (c, m) for m, c in miss)
                + "]"
            )
            if miss
            else ""
        )
        return None, (
            err[0].strip() if err else (t + p.stderr)[:200].replace("\n", " ")
        ) + tail


def _absorb(rel, dry, keep_dir, extra, redef, pre=None, force=False):
    path = REPO / rel
    raw = path.read_text(encoding="utf-8", errors="replace")
    crlf = "\r\n" in raw
    text = raw.replace("\r\n", "\n")
    if pre is not None:
        text = pre
    work = Path(
        tempfile.mkdtemp(prefix="absorb", dir=str((REPO / "build").resolve()))
    ).resolve()
    tu, items, cursors, ntmp = None, None, {}, None
    if text.isascii() and clang_index() is not None:
        ntmp = work / path.name
        ntmp.write_text(text, encoding="utf-8", newline="")
        tu = clang_parse(ntmp, path.parent)
        if tu is not None:
            items, cursors = scan_clang(tu, ntmp.resolve(), text)
            # a class the real headers (already included) define again is no definition to clang: the text scan sees it
            rx = scan(text)
            have = {(c[1], c[5]) for c in flatten(items)}
            if any((c[1], c[5]) not in have for c in flatten(rx)):
                items = rx
    spans, classes = plan(text, items, extra)
    if not spans:
        return "skipped", "no private copy of a class with a real header"
    before, err0 = check(path)
    renames = {}
    notes = []
    for cls, hdr, _ns, start in classes:
        if (
            tu is not None
            and start in cursors
            and cursors[start].kind.name == "CLASS_TEMPLATE"
        ):
            continue
        if tu is not None and start in cursors:
            rows = clang_fields(cursors[start])
            real = clang_real_fields(cls, hdr, work)
            if real is None:
                if force:
                    notes.append("header %s does not parse for class %s" % (hdr, cls))
                    continue
                return "left", "the header %s does not parse for class %s" % (hdr, cls)
        else:
            rows, seen, _ = layout_rows(path, cls, work)
            if not seen or not rows:
                continue
            real, ok = real_members(cls, hdr, work)
            if not ok:
                if force:
                    notes.append(
                        "header %s does not compile alone (class %s)" % (hdr, cls)
                    )
                    continue
                return "left", "the header %s does not compile alone (class %s)" % (
                    hdr,
                    cls,
                )
        if not rows:
            continue
        first = min(real) if real else 0
        mp = {}
        for off, name in rows:
            if re.match(r"^pad\w*$", name) or name.startswith("$"):
                continue
            if off in real:
                if real[off] != name:
                    mp[name] = real[off]
            elif off >= first:
                if force:
                    notes.append(
                        "%s: private field %s at 0x%X does not start a real member"
                        % (cls, name, off)
                    )
                    continue
                return (
                    "left",
                    "%s: private field %s at 0x%X does not start a real member"
                    % (cls, name, off),
                )
        renames[cls] = mp
    edits = plan_edits(text, spans)
    if tu is not None:
        vec_classes = {c[0] for c in classes if c[0] == "ECDynArray"}
        if any(sp[2] == ["<vector>"] or "<vector>" in sp[2] for sp in spans):
            vec_classes.add("vector")
        mre, need_vc8 = member_ref_edits(
            tu, ntmp.resolve(), renames, cursors, text, vec_classes
        )
        for st, en, rep in mre:
            if not any(a <= st < b for a, b, _ in edits):
                edits.append((st, en, rep))
        if need_vc8:
            edits.append(
                (include_top(text), include_top(text), '#include "VC8VectorAccess.h"\n')
            )
        if any("<vector>" in sp[2] for sp in spans):
            for st, en, rep in vector_pad_edits(tu, ntmp.resolve(), text):
                if not any(a <= st < b for a, b, _ in edits):
                    edits.append((st, en, rep))
        new = apply_edits(text, edits)
        new = re.sub(r"#include\s*<intrin\.h>", '#include "dao_vc8_intrin.h"', new)
    else:
        new = apply_edits(text, edits)
        new = re.sub(r"#include\s*<intrin\.h>", '#include "dao_vc8_intrin.h"', new)
        new = rename_members(new, classes, renames)
    for cls, hdr, _ns, _start in classes:
        ht = (INCLUDE / hdr).read_text(encoding="utf-8", errors="replace")
        methods = header_methods(ht, cls)
        if methods:
            new, nn = rewrite_signatures(new, cls, methods)
            notes += nn
    if crlf:
        new = new.replace("\n", "\r\n")
    tmp = (Path(keep_dir) if keep_dir else work) / ("absorbed_" + Path(rel).name)
    tmp.parent.mkdir(parents=True, exist_ok=True)
    tmp.write_text(new, encoding="utf-8", newline="")
    after, err = check(tmp)
    for _ in range(8):
        if after is not None:
            break
        errs = compile_errors(tmp, work)
        fixed, nfix = repair_casts(new.replace(CRLF, LF), errs)
        if not nfix:
            break
        new = fixed.replace(LF, CRLF) if crlf else fixed
        tmp.write_text(new, encoding="utf-8", newline="")
        after, err = check(tmp)
    if after is None and force:
        if not dry:
            path.write_text(new, encoding="utf-8", newline="")
        return "forced", "compile error: " + err + (
            " [notes: " + "; ".join(notes[:6]) + "]" if notes else ""
        )
    if after is None:
        for _ln, code, msg in compile_errors(tmp, work):
            m = re.match(
                r"'([\w:]+)' : (?:'\w+' type redefinition|non-class template has already been declared as a class template)",
                msg,
            )
            if code in ("C2011", "C2990") and m:
                redef.append(m.group(1).split("::")[-1])
        return "left", "compile error: " + err
    lost = [a for a, m in (before or {}).items() if m and not after.get(a)]
    if lost and force:
        if not dry:
            path.write_text(new, encoding="utf-8", newline="")
        ch = [n for n in notes if n.startswith("changed ")]
        return "forced", "function lost its match: " + ",".join(lost) + (
            "  [signature changes: " + "; ".join(ch) + "]" if ch else ""
        )
    if lost:
        ch = [n for n in notes if n.startswith("changed ")]
        return "left", "function lost its match: " + ",".join(lost) + (
            "  [signature changes: " + "; ".join(ch) + "]" if ch else ""
        )
    if not dry:
        path.write_text(new, encoding="utf-8", newline="")
    return "moved", "%d classes: %s%s" % (
        len(classes),
        ",".join(c[0] for c in classes),
        "" if tu is not None else " (regex)",
    )


def template_params(header_text, cls):
    m = re.search(
        r"template\s*<([^>]*)>\s*(?:class|struct)\s+" + re.escape(cls) + r"\b",
        header_text,
    )
    if not m:
        return None
    return [
        re.sub(r"^(?:class|typename)\s+", "", x.strip()).split("=")[0].strip()
        for x in split_params(m.group(1))
    ]


def instantiation_prepass(text):
    """A file of one member of a class template that the real header already defines (`template<class T> R C<T>::M`
    with explicit instantiations, or `template<> R C<A>::M` as a specialization): the definition goes and an explicit
    instantiation of the header's own member for each argument list takes its place, which makes the compiler emit
    that instantiation from the real body. None when the file is not of that shape."""
    fm = list(re.finditer(r"^[ \t]*// FUNCTION:[^\n]*\n", text, re.M))
    if len(fm) != 1:
        return None
    m = fm[0]
    head = re.compile(
        r"(?:template\s*<(?P<tp>[^>\n]*)>\s*)?(?P<ret>[^(\n;]*?)\s*(?P<cls>[A-Za-z_][\w:]*)<(?P<args>[^\n]*?)>::(?P<name>~?\w+)\s*\((?P<params>[^)]*)\)\s*(?P<const>const\b)?\s*(?::[^{;]*)?\{"
    )
    hm = head.match(text, m.end())
    if not hm:
        return None
    close = match_brace(text, hm.end() - 1)
    if close < 0:
        return None
    short = hm.group("cls").split("::")[-1]
    hdr = pick_header(short, tuple(hm.group("cls").split("::")[:-1]))
    if not hdr or not header_is_template(hdr, short):
        return None
    ht = (INCLUDE / hdr).read_text(encoding="utf-8", errors="replace")
    tparams = template_params(ht, short)
    if not tparams:
        return None
    rest = text[close + 1 :]
    inst = re.compile(
        r"^[ \t]*template\s+[^;(\n]*?"
        + re.escape(hm.group("cls"))
        + r"<(?P<a>[^\n]*?)>::"
        + re.escape(hm.group("name"))
        + r"\s*\([^;]*\)\s*(?:const)?\s*;[ \t]*\n?",
        re.M,
    )
    arglists = []
    if hm.group("tp") is None or hm.group("tp").strip() == "":
        arglists.append(hm.group("args"))  # a specialization names its arguments
    else:
        arglists += [x.group("a") for x in inst.finditer(rest)]
    rest = inst.sub("", rest)
    if not arglists:
        return None
    name = hm.group("name")
    params_file = [
        re.sub(r"\s*=.*$", "", x).strip() for x in split_params(hm.group("params"))
    ]
    cands = header_methods(ht, short).get(name, [])
    cands = [c for c in cands if len(split_params(c[1])) == len(params_file)]
    if cands:
        ret, params = cands[0]
        params = [re.sub(r"\s*=.*$", "", x).strip() for x in split_params(params)]
    elif name == short or name.startswith("~"):
        ret, params = "", params_file
    else:
        return None
    out = []
    for al in arglists:
        args = split_args_t(al)
        if len(args) != len(tparams):
            return None

        def sub(t, args=args):
            return re.sub(
                r"\b(" + "|".join(re.escape(x) for x in tparams) + r")\b",
                lambda mm: args[tparams.index(mm.group(1))],
                t,
            )

        sig = "%s%s::%s(%s)" % (
            (sub(ret) + " ") if ret else "",
            hm.group("cls") + "<" + al + ">",
            name,
            ", ".join(sub(x) for x in params),
        )
        out.append("template %s%s;\n" % (sig, " const" if hm.group("const") else ""))
    # the annotation names the function: an instantiated member has no source line of its own to map by
    addr = re.search(r"0x[0-9A-Fa-f]+", m.group(0)).group(0)
    annot = "// FUNCTION: %s %s<%s>::%s\n" % (addr, hm.group("cls"), arglists[0], name)
    return text[: m.start()] + annot + "".join(out) + rest.lstrip("\n")


def split_args_t(a):
    parts, depth, cur = [], 0, ""
    for ch in a:
        if ch in "<(":
            depth += 1
        elif ch in ">)":
            depth -= 1
        if ch == "," and depth == 0:
            parts.append(cur.strip())
            cur = ""
        else:
            cur += ch
    parts.append(cur.strip())
    return parts


def smartdata_prepasses(path, text):
    """Texts with the private SmartData view replaced by the real headers (absorb_smartdata's strip and retype): the
    non-template stand-in Attribute becomes SmartData::Attribute<T,L,S,N> (arguments from the library names of what the
    code calls), the rest of the private namespace goes. [] when the file has no private SmartData view."""
    if not re.search(r"^namespace SmartData\b", text, re.M):
        return []
    import absorb_smartdata as S

    out = []
    nontemplate = bool(re.search(r"^\s*(?:class|struct)\s+Attribute\b", text, re.M))
    variants = ["retype", "x"] if nontemplate else ["x", "retype"]
    for v in variants:
        args = S.attr_args_from_exe(path) if v == "retype" else None
        if v == "retype" and not args:
            continue
        t = S.strip_namespace_blocks(text)
        fw = ""
        if v == "retype":
            spec = "SmartData::Attribute<%s>" % ", ".join(args)
            new = re.sub(r"SmartData::Attribute\b(?!\s*<)", spec, t)
            if new == t:
                continue
            t = new
            fw = S.forward_decls(args[0], t) + S.includes_for(args[0])
        elif t == text:
            continue
        out.append(fw + S.needed_includes(t) + t.lstrip("\n"))
    return out


def absorb(rel, dry=False, keep_dir=None, force=False):
    path = REPO / rel
    text = path.read_text(encoding="utf-8", errors="replace").replace("\r\n", "\n")
    try:
        pres = smartdata_prepasses(path, text)
    except Exception:
        pres = []
    try:
        ip = instantiation_prepass(text)
    except Exception:
        ip = None
    if ip is not None:
        both = []
        for x in pres:  # the same rewrite on the text with the private SmartData view already replaced
            try:
                y = instantiation_prepass(x)
            except Exception:
                y = None
            if y is not None:
                both.append(y)
        pres = [ip] + both + pres
    first, first_try = None, None
    for pre in pres + [None]:
        extra = set()
        for _ in range(4):
            redef = []
            r = _absorb(rel, dry, keep_dir, extra, redef, pre)
            if r[0] != "left" or not (set(redef) - extra):
                break
            extra |= set(redef)
        if r[0] == "moved":
            return r
        if first is None or (first[0] == "skipped" and r[0] != "skipped"):
            first, first_try = r, (pre, set(extra))
    if force and first is not None and first[0] != "skipped":
        # keep the rewrite whatever it does: the first variant, with every redefinition found dropped
        pre, extra = first_try
        for _ in range(4):
            redef = []
            _absorb(rel, True, keep_dir, extra, redef, pre)
            if not (set(redef) - extra):
                break
            extra |= set(redef)
        return _absorb(rel, dry, keep_dir, extra, [], pre, True)
    return first


def _init_worker(registry):
    """Once per worker process: the header registry (built once by the parent) and libclang."""
    _registry.update(registry)
    clang_index()


def _one(job):
    f, dry, keep_dir, force = job
    err = ""
    for _attempt in range(2):  # one retry on an unexpected exception
        try:
            return f, absorb(f, dry, keep_dir, force)
        except Exception as e:  # noqa
            import traceback

            err = (
                repr(e)
                + " @ "
                + " | ".join(
                    line.strip() for line in traceback.format_exc().splitlines()[-6:-1]
                )
            )
    return f, ("error", err)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--files")
    ap.add_argument("--all", action="store_true")
    ap.add_argument("--limit", type=int, default=0)
    ap.add_argument("--jobs", type=int, default=6)
    ap.add_argument("--json")
    ap.add_argument("--dry-run", action="store_true")
    ap.add_argument(
        "--processes",
        action="store_true",
        help="one process per job instead of one thread (own caches per worker: slower on 20 cores)",
    )
    ap.add_argument(
        "--force",
        action="store_true",
        help="write every rewrite, also one that no longer compiles or matches (status forced, the first compile error or lost functions as the reason)",
    )
    ap.add_argument("--keep-dir")
    ap.add_argument(
        "--missing",
        help="write a TSV of members the real headers lack (class, member, files) from the rejects",
    )
    a = ap.parse_args()
    if a.all:
        files = sorted(
            p.relative_to(REPO).as_posix() for p in (REPO / "src").rglob("*.cpp")
        )
    else:
        files = [
            line.strip().replace("\\", "/") for line in open(a.files) if line.strip()
        ]
    header_registry()
    if a.all:
        files = [
            f
            for f in files
            if plan(
                (REPO / f)
                .read_text(encoding="utf-8", errors="replace")
                .replace("\r\n", "\n")
            )[0]
        ]
    if a.limit:
        files = files[: a.limit]

    todo = [(f, a.dry_run, a.keep_dir, a.force) for f in files]
    if a.processes:  # the Python work is not serialised by the GIL, but every worker redoes the layout probes
        with ProcessPoolExecutor(
            a.jobs, initializer=_init_worker, initargs=(dict(header_registry()),)
        ) as ex:
            res = dict(ex.map(_one, todo, chunksize=1))
    else:  # threads share the layout/probe caches: 200 files, 16 jobs, 20 cores: 2m52 against 7m35 with processes
        with ThreadPoolExecutor(a.jobs) as ex:
            res = dict(ex.map(_one, todo))
    for f, (st, why) in res.items():
        print("%-7s %s  %s" % (st, f, why[:160]))
    c = {}
    for st, _ in res.values():
        c[st] = c.get(st, 0) + 1
    print(c)
    if a.json:
        Path(a.json).write_text(json.dumps(res, indent=1))
    if a.missing:
        agg = {}
        for f, (_st, why) in res.items():
            k = why.find("[missing members:")
            if k >= 0:
                for c, m in re.findall(r"([\w:<>`]+)::(\w+)(?:,|\])", why[k:]):
                    agg.setdefault((c, m), []).append(f)
            for c, m in re.findall(r"changed ([\w:]+)::(\w+):", why):
                agg.setdefault(
                    (c, m + " (signature in the header differs from the exe)"), []
                ).append(f)
            for c, m in re.findall(
                r"(\w+): private field (\w+) at 0x[0-9A-F]+ does not start", why
            ):
                agg.setdefault((c, m + " (field beyond the real class)"), []).append(f)
        rows = sorted(agg.items(), key=lambda x: -len(x[1]))
        Path(a.missing).write_text(
            "".join("%s\t%s\t%d\t%s\n" % (c, m, len(fs), fs[0]) for (c, m), fs in rows)
        )


if __name__ == "__main__":
    main()
