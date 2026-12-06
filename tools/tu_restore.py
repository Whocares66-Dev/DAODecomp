"""Restore an original translation unit: the src files that make up one tools/tu_map.py object, merged into one file.

  plan     per object (tu_map's build/tu/map.json): the src files and annotated functions that make it up, which of
           them move and which stay (and why), and whether the merge can be done by script (problems listed).
  restore  writes the merged file and takes the moved functions out of their old files (a file left with no annotated
           function is deleted; the target's functions of other objects go to their own objects' files, below); dev/nonmatching.tsv and dev/hack-matches.tsv rows follow their function's file.
           --check then runs tools/daocheck.py on the new file and on every file that lost functions and compares each
           function with its status before (build/link/plain/manifest.json results); --revert-on-fail puts every file
           back when a function that matched no longer does.

What moves: every annotated definition in the object's extent, in the engine's files (not src/ThirdParty_*), except
template code (`template ...` explicit instantiations and specialisations: COMDATs the original emitted from its
headers wherever they were used; they stay in their template files and the link's /ORDER places them).

The merge (one file per object, functions in exe address order):
  - each file is cut into scope-tagged pieces: glue (includes, declarations, file-local helpers and types) and
    function definitions (from the comment run above `// FUNCTION:` to the end of the body), inside their namespace /
    extern "C" blocks; an annotation inside a class body is not cut (the object is reported, not merged);
  - the preamble is every file's glue before its first function, files in the order of their first function, each
    declaration or directive once (same scope and same text without comments and spacing; #include lines resolved to
    the same header); the glue between two functions goes with the function after it;
  - functions sorted by their lowest annotated address, namespaces reopened around them as needed;
  - refused (reported): `// FLAGS:` or `// TOOLCHAIN:` lines that differ, different #define/#undef/#pragma switches in
    the files' preambles (a switch changes the header for every function after it), two different definitions of
    one file-local name, a relative #include that does not resolve from the new folder.
The file keeps the name and folder of the file holding most of the moved functions, unless --name gives one; when
that file is a holding file (<stem>_Rest.cpp, 0x<address>_*.cpp) the unit is named for its object instead.

Pragmas: a `#pragma` between a function's annotation and its definition (`inline_depth(0)`) is part of the function,
as are the pragmas right after its body that close it (`inline_depth()`, `warning(pop)`); a pragma between two
functions goes with the function after it and is never deduplicated. Preamble pragma states (net per pragma, the
barrier intrinsics and balanced push/pop pairs aside) that differ between the files refuse the merge.

Section pragmas (`bss_seg`/`data_seg`/`const_seg`/`init_seg` push/pop): a definition (with its initializer annotation)
standing between a push and its pop is one block with them; they are never deduplicated. Before a merge is accepted
every global keeps its subsection (pragma state and const-ness) and, within a subsection, its order among the same
file's globals; a pop without push or a push left open refuses.

Initializers: addresses from .text$x on (0x00A6E9A0: unwind funclets, `.text$yc` initializers, `.text$yd` atexit
destructors) belong to no object's extent; an initializer moves with the other functions of its file, never to
another object's file. A restore of an object already in one file in address order writes nothing.

Displaced functions (never a holding file): when the target also holds functions of other objects, each of those goes
to the file of its OWN tu_map object first: the existing file (not the target, not a holding file) that holds most of
that object's functions, else a new file named for that object in the target's folder: <MainClass>.cpp (the class most
of its functions belong to, then its other keys), else <MainClass>_<FirstFunction>.cpp when that name is a file of
other objects; never an address, never _Rest. No new file is made for an object that tu_map identifies only with low
confidence or that is a single function: the restore refuses and reports it (--check still guards every byte). A restore refuses when it would create a holding file. A file left
without annotated functions is deleted (a _Rest or 0x file dissolves). --file F restores every object with functions in
F in one step (address order), so F dissolves. A unit restored with --end (its first line records the range) counts
as one object. Steps are planned in memory and written together; --check covers every file written.

Environment: TU_ONLY_DIRS=Rendering,Video moves only functions of those src folders (parallel restores split by
folder); TU_SKIP_FILES=src/A.cpp,src/B.cpp leaves those files' functions where they are.

usage: python tools/tu_restore.py plan [0xSTART ...] [--all] [--json OUT]
       python tools/tu_restore.py restore 0xSTART [--name src/Sub/Name.cpp] [--check] [--revert-on-fail] [--dry]
       python tools/tu_restore.py restore --file src/Sub/X_Rest.cpp [--check] [--revert-on-fail] [--dry]
"""

import argparse
import bisect
import collections
import json
import os
import re
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
from consolidate import mask  # noqa: E402  (comments and literals blanked, same length)

REPO = HERE.parent
SRC = REPO / "src"
INCLUDE = REPO / "include"
# TU_MAP overrides the object map (e.g. build/tu/map_proven.json from tools/tu_bounds.py: only proven objects);
# a relative path is taken from the repository root
TU_MAP = REPO / os.environ.get("TU_MAP", "build/tu/map.json")
PLAIN = REPO / "build" / "link" / "plain" / "manifest.json"
FUNC = re.compile(r"^[ \t]*//[ \t]*FUNCTION:[ \t]*(0x[0-9A-Fa-f]+)", re.M)
SWITCH = re.compile(r"^[ \t]*#[ \t]*(define|undef|pragma)\b")
INC = re.compile(r'^[ \t]*#[ \t]*include[ \t]*([<"])([^">]+)[">]')
# `.text$x` (unwind funclets) starts here; after it come `.text$yc` (dynamic initializers) and `.text$yd` (atexit
# destructors): the linker places them from every object's COMDAT-like sections, so they are in no object's .text
# extent (dev/layout.md). tu_map's objects there are pseudo-objects, never a unit to restore.
TEXT_X = 0x00A6E9A0
PRAGMA_LINE = re.compile(r"^[ \t]*#[ \t]*pragma\b")
# a pragma that undoes an earlier one: it travels with the function whose leading pragma it closes
PRAGMA_RESET = re.compile(
    r"^[ \t]*#[ \t]*pragma[ \t]+(inline_depth[ \t]*\([ \t]*\)|warning[ \t]*\([ \t]*pop\b|pack[ \t]*\([ \t]*(pop\b|\))"
    r"|optimize[ \t]*\([^)]*\bon\b|auto_inline[ \t]*\([ \t]*on\b|inline_recursion[ \t]*\([ \t]*off\b"
    r"|pointers_to_members[ \t]*\([ \t]*(pop|best)\b|runtime_checks[ \t]*\([^)]*restore)"
)
# pragmas that may wrap one function's definition
PRAGMA_LEAD = re.compile(
    r"^[ \t]*#[ \t]*pragma[ \t]+(inline_depth|inline_recursion|auto_inline|optimize|intrinsic|function|"
    r"pointers_to_members|runtime_checks|check_stack|strict_gs_check|fp_contract|fenv_access|float_control|vtordisp|"
    r"warning|pack)\b"
)
# section pragmas: the definitions between a push and its pop live in another subsection
PRAGMA_SECTION = re.compile(
    r"^[ \t]*#[ \t]*pragma[ \t]+(bss_seg|data_seg|const_seg|code_seg|init_seg|section|push_macro|pop_macro)\b"
)
# pragmas that change the code of the functions after them (not diagnostics, include guards, linker comments)
PRAGMA_CODEGEN = re.compile(
    r"^[ \t]*#[ \t]*pragma[ \t]+(inline_depth|inline_recursion|auto_inline|optimize|intrinsic|function|"
    r"pointers_to_members|runtime_checks|check_stack|strict_gs_check|fp_contract|fenv_access|float_control|vtordisp)\b"
)
NOWIN = 0x08000000 | 0x00004000  # CREATE_NO_WINDOW | BELOW_NORMAL_PRIORITY_CLASS


class Unsupported(Exception):
    pass


# a restore's planned file states (repo-relative src path -> text, None: deleted), built step by step and written at
# the end: each step reads the files as the earlier steps left them
PENDING = {}


# Files that stay out of a merge. VC8 /EHsc infers nothrow from callee bodies in the same unit, which changes
# constructors' unwind state and register use; these functions only match compiled apart (dev/compiler_tips.md).
SEPARATE_FILES = {
    "src/Rendering/SpeedTreeInstance_2.cpp": "compiled apart (EH nothrow inference)",
    "src/Rendering/SpeedTreeModel_CreateInstance.cpp": "compiled apart (EH nothrow inference)",
    "src/Rendering/SpeedTreeFadedInstances.cpp": "compiled apart (EH nothrow inference)",
    "src/Rendering/KindGeometry.cpp": "compiled apart (EH nothrow inference)",
    "src/Rendering/SpeedTreeForest_Ctor.cpp": "compiled apart (EH nothrow inference)",
    "src/Rendering/SpawnVolumeMesh.cpp": "compiled apart (same-unit aliasing knowledge)",
    "src/Rendering/ObjectNodeMesh_WorldTransform.cpp": "compiled apart (EH frame / nothrow inference)",
    "src/Resources/Gff4_Funcs_Apart.cpp": "compiled apart (neighbours in the unit change codegen)",
    "src/Resources/ListReader_Apart.cpp": "compiled apart (neighbours in the unit change codegen)",
    "src/Resources/StructReader_Apart.cpp": "compiled apart (neighbours in the unit change codegen)",
    "src/Rendering/AgeMap_Apart.cpp": "compiled apart (neighbours in the unit change codegen)",
    "src/Rendering/GraphicsStructures_unit_01_Apart.cpp": "compiled apart (neighbours in the unit change codegen)",
    "src/Rendering/ClothDescription_Apart.cpp": "compiled apart (neighbours in the unit change codegen)",
    "src/Rendering/ModelNodeRecord.cpp": "compiled apart (neighbours in the unit change codegen)",
    "src/Rendering/ModelHierarchyReaderEmitter.cpp": "compiled apart (neighbours in the unit change codegen)",
    "src/Rendering/ModelHierarchyReaderReadEmitterAttachments.cpp": "compiled apart (neighbours in the unit change codegen)",
    "src/Rendering/ObjectNodeCrustBlueprint_GetHookID.cpp": "compiled apart (neighbours in the unit change codegen)",
    "src/Rendering/SpeedTreeLibrary.cpp": "compiled apart (EH nothrow inference)",
    "src/Rendering/XMLToGff4Converter_Dtor.cpp": "compiled apart (EH nothrow inference)",
}


def read_src(f):
    if f in PENDING:
        if PENDING[f] is None:
            raise Unsupported("%s is deleted by an earlier step" % f)
        return PENDING[f]
    return (REPO / f).read_text(encoding="utf-8").replace("\r\n", "\n")


def read_disk(f):
    return (REPO / f).read_text(encoding="utf-8").replace("\r\n", "\n")


HEAD_LINE = re.compile(
    r"// The original translation unit of the object 0x[0-9A-Fa-f]+\.\.0x[0-9A-Fa-f]+ "
)


def code_lines(text):
    """text as its non-blank lines with trailing spaces cut, less the head comment a restore writes."""
    return [
        ln.rstrip()
        for ln in text.splitlines()
        if ln.strip()
        and not HEAD_LINE.match(ln)
        and ln.strip() != "// (tools/tu_restore.py)."
    ]


def src_exists(f):
    return PENDING[f] is not None if f in PENDING else (REPO / f).is_file()


def holding(f):
    """A holding file: `<stem>_Rest.cpp` (functions an earlier restore displaced) or `0x<address>_*.cpp` (one
    function's file from the decompilation). A restore never creates one; one left without functions is deleted."""
    name = f.rsplit("/", 1)[-1]
    return name.endswith("_Rest.cpp") or name.lower().startswith("0x")


# ------------------------------------------------------------------------------------------------------ parsing
def _line_start(t, i):
    return t.rfind("\n", 0, i) + 1


def _line_end(t, i):
    j = t.find("\n", i)
    return len(t) if j < 0 else j + 1


def _match(m, i):
    """Index after the bracket closing the one at m[i] (masked text)."""
    op = m[i]
    cl = {"{": "}", "(": ")"}[op]
    d = 0
    for k in range(i, len(m)):
        if m[k] == op:
            d += 1
        elif m[k] == cl:
            d -= 1
            if d == 0:
                return k + 1
    raise Unsupported("unbalanced %s at %d" % (op, i))


def _def_end(t, m, i):
    """End of the definition starting at i: after its body's `}` (and a `;` on that line), or its `;`."""
    mac = re.match(r"\s*[A-Z][A-Z0-9_]*\s*\(", m[i:])
    if mac:  # a macro that expands to the definition, DAO_IMPLEMENT_CLASS_INFO(...): to its closing parenthesis
        e = _match(m, i + mac.end() - 1)
        if not m[e : _line_end(m, e)].strip().startswith(("{", ":")):
            return _line_end(t, e)
    depth = 0
    k = i
    while k < len(m):
        c = m[k]
        if c == "#" and m[_line_start(m, k) : k].strip() == "":
            k = _line_end(m, k)
            continue
        if c == "(":
            depth += 1
        elif c == ")":
            depth -= 1
        elif depth == 0 and c == ";":
            return _line_end(t, k)
        elif depth == 0 and c == "{":
            e = _match(m, k)
            rest = m[e : _line_end(m, e)]
            if rest.strip() == ";":
                e = _line_end(t, e)
            elif rest.strip() == "":
                e = _line_end(t, e)
            return e
        k += 1
    raise Unsupported("no end for the definition at %d" % i)


def looks_like_function(masked):
    """masked text of a definition: a body after a parameter list (not a variable `T x = ...;` / `T x(1);`)."""
    depth = 0
    for k, c in enumerate(masked):
        if c == "(":
            depth += 1
        elif c == ")":
            depth -= 1
        elif depth == 0 and c == ";":
            return False
        elif depth == 0 and c == "{":
            return ")" in masked[:k] and "=" not in masked[:k]
    return False


def section_wrap(t, s, end, addrs):
    """A definition whose section pragma push stands right before it and pop right after (`#pragma bss_seg(push,
    ".bss$x")` / initializer annotation / `static T x = ...;` / `#pragma bss_seg(pop)`) is one block with them: the
    pair never separates from the definition when the block moves."""
    k = s
    while k > 0:
        ps = _line_start(t, k - 1)
        ln = t[ps:k]
        if ln.strip() == "":
            k = ps
        elif PRAGMA_SECTION.match(ln) and re.search(r"\bpush\b", ln):
            break
        else:
            return (s, end, addrs)
    else:
        return (s, end, addrs)
    j = end
    while j < len(t):
        ln = t[j : _line_end(t, j)]
        if ln.strip() == "":
            j = _line_end(t, j)
        elif PRAGMA_SECTION.match(ln) and re.search(r"\bpop\b", ln):
            return (_line_start(t, k - 1), _line_end(t, j), addrs)
        else:
            break
    return (s, end, addrs)


def parse(path):
    """[(kind, scope, text, addrs)]: kind 'glue' | 'func' | 'open' | 'close'."""
    t = read_src(Path(path).relative_to(REPO).as_posix())
    m = mask(t)
    lines_at = [mm.start() for mm in re.finditer(r"^", t, re.M)]
    # function blocks
    blocks = []
    ann = [mm.start() for mm in FUNC.finditer(t)]
    used = set()
    for a in ann:
        if a in used:
            continue
        # the comment run around the annotation
        s = a
        while True:
            p = _line_start(t, s - 1) if s > 0 else 0
            if s > 0 and t[p:s].lstrip().startswith("//"):
                s = p
            else:
                break
        e = a
        while e < len(t) and t[e : _line_end(t, e)].lstrip().startswith("//"):
            e = _line_end(t, e)
        e2 = e
        lead = False  # `#pragma inline_depth(0)` between the annotation and the definition: part of the function
        while e2 < len(t):
            ln = t[e2 : _line_end(t, e2)]
            if ln.strip() == "":
                e2 = _line_end(t, e2)
            elif PRAGMA_LEAD.match(ln):
                lead = True
                e2 = _line_end(t, e2)
            else:
                break
        run = t[s:e]
        addrs = [int(x, 16) for x in FUNC.findall(run)]
        for mm in FUNC.finditer(run):
            used.add(s + mm.start())
        if (
            e2 >= len(t)
            or t[e2 : _line_end(t, e2)].lstrip().startswith(("//", "/*", "#"))
            or t[e2] == "}"
        ):
            # an annotation with no definition of its own: the function is emitted implicitly (bound by its name)
            blocks.append((s, e, addrs))
            continue
        end = _def_end(t, m, e2)
        if lead and not looks_like_function(m[e2:end]):
            # `#pragma warning(push)` and then a variable: the pragma and the variable are glue, not this function
            blocks.append((s, e, addrs))
            continue
        if lead:
            # the pragmas that close the leading ones (`#pragma inline_depth()`) right after the body go with it
            k2 = end
            while k2 < len(t):
                ln = t[k2 : _line_end(t, k2)]
                if ln.strip() == "":
                    k2 = _line_end(t, k2)
                elif PRAGMA_RESET.match(ln):
                    k2 = end = _line_end(t, k2)
                else:
                    break
        blocks.append(section_wrap(t, s, end, addrs))
    blocks.sort()
    for (_s1, e1, _), (s2, _e2, _) in zip(blocks, blocks[1:], strict=False):
        if s2 < e1:
            raise Unsupported(
                "annotation inside a definition at line %d" % (t.count("\n", 0, s2) + 1)
            )
    # walk the top level: namespaces, other braces (glue), function blocks
    out, scope, cur, k = [], [], 0, 0
    starts = {b[0]: b for b in blocks}

    def glue(upto):
        if upto > cur and t[cur:upto].strip():
            out.append(("glue", tuple(scope), t[cur:upto], None))

    while k < len(t):
        if k in starts:
            s, e, addrs = starts[k]
            glue(s)
            out.append(("func", tuple(scope), t[s:e], addrs))
            cur = k = e
            continue
        c = m[k]
        if c == "#" and m[_line_start(m, k) : k].strip() == "":
            k = _line_end(m, k)
            continue
        if c == "{":
            head = m[max(0, k - 200) : k]
            raw = t[max(0, k - 200) : k]
            ns = re.search(r"(?:^|[;{}\s])namespace(\s+\w+)?\s*$", head)
            ex = re.search(r'extern\s*"C"\s*$', raw)
            if ns or ex:
                kw = (
                    k
                    - (
                        len(head)
                        - (ns.start() + (1 if head[ns.start()] in ";{} \t\n" else 0))
                    )
                    if ns
                    else k - (len(raw) - ex.start())
                )
                glue(kw)
                scope.append((ns.group(1) or "").strip() if ns else 'extern "C"')
                out.append(("open", tuple(scope), None, None))
                cur = k = (
                    _line_end(t, k)
                    if t[k + 1 : _line_end(t, k)].strip() == ""
                    else k + 1
                )
                continue
            e = _match(m, k)
            inner = [b for b in starts if k < b < e]
            if inner:
                raise Unsupported(
                    "annotated definition inside a class or function body (line %d)"
                    % (t.count("\n", 0, min(inner)) + 1)
                )
            k = e
            continue
        if c == "}":
            if not scope:
                raise Unsupported("unbalanced } at line %d" % (t.count("\n", 0, k) + 1))
            glue(k)
            out.append(("close", tuple(scope), None, None))
            scope.pop()
            cur = k = _line_end(t, k)
            continue
        k += 1
    glue(len(t))
    del lines_at
    return out


def units(text):
    """A glue text cut into declarations and directives (a comment run goes with what follows it)."""
    m = mask(text)
    res, k, s, depth = [], 0, 0, 0
    while k < len(text):
        ls = _line_start(text, k)
        if k == ls and depth == 0:
            line = text[k : _line_end(text, k)]
            if line.lstrip().startswith("#"):
                e = _line_end(text, k)
                while text[k:e].rstrip("\n").endswith("\\") and e < len(text):
                    e = _line_end(text, e)
                if re.match(r"\s*#\s*if", line):
                    # a conditional group is one unit, to its #endif
                    nest = 1
                    while e < len(text) and nest:
                        ln = text[e : _line_end(text, e)]
                        if re.match(r"\s*#\s*if", ln):
                            nest += 1
                        elif re.match(r"\s*#\s*endif", ln):
                            nest -= 1
                        e = _line_end(text, e)
                col = line.find("//")
                if col > 0:
                    # a trailing comment continued on the next lines (aligned with it) belongs to the directive
                    while (
                        e < len(text)
                        and text[e : _line_end(text, e)].find("//") == col
                        and not text[e : e + col].strip()
                    ):
                        e = _line_end(text, e)
                if text[s:k].strip():
                    res.append(text[s:k])
                res.append(text[k:e])
                s = k = e
                continue
        c = m[k]
        if c in "({":
            depth += 1
        elif c in ")}":
            depth -= 1
            if depth == 0 and c == "}":
                rest = m[k + 1 : _line_end(m, k + 1)]
                if not rest.strip().startswith(";") and not re.match(r"\s*\w", rest):
                    e = _line_end(text, k)
                    res.append(text[s:e])
                    s = k = e
                    continue
        elif c == ";" and depth == 0:
            e = _line_end(text, k)
            res.append(text[s:e])
            s = k = e
            continue
        k += 1
    if text[s:].strip():
        res.append(text[s:])
    # a unit that is only comments joins the next one
    merged, carry = [], ""
    for u in res:
        if not mask(u).strip():
            carry += u
            continue
        merged.append(carry + u)
        carry = ""
    if carry.strip():
        merged.append(carry)
    return merged


def norm(unit, folder):
    """The dedupe key of a unit: an #include as the header it resolves to, else the code without comments/spacing."""
    mi = INC.match(unit.strip().splitlines()[-1]) if unit.strip() else None
    code = mask(unit)
    if mi and code.strip().startswith("#"):
        q, name = mi.groups()
        for c in ([folder / name] if q == '"' else []) + [INCLUDE / name]:
            if c.is_file():
                return "inc:" + str(c.resolve()).lower()
        return "inc:%s%s" % (q, name)
    return " ".join(uncomment(unit).split())


def uncomment(text):
    """text without its comments (string and character literals kept)."""
    out, i, n = [], 0, len(text)
    while i < n:
        if text.startswith("//", i):
            j = text.find("\n", i)
            i = n if j < 0 else j
        elif text.startswith("/*", i):
            j = text.find("*/", i + 2)
            i = n if j < 0 else j + 2
            out.append(" ")
        elif text[i] in "\"'":
            q, j = text[i], i + 1
            while j < n and text[j] != q and text[j] != "\n":
                j += 2 if text[j] == "\\" else 1
            out.append(text[i : j + 1])
            i = j + 1
        else:
            out.append(text[i])
            i += 1
    return "".join(out)


def defined_name(unit):
    """The file-local name a glue unit defines (static function/variable, class/struct/enum/typedef), or None."""
    code = " ".join(mask(unit).split())
    if code.startswith("#"):
        return None
    mm = re.match(
        r"(?:template\s*<[^>]*>\s*)?(class|struct|union|enum)\s+(\w+)\s*(?::[^{;]*)?\{",
        code,
    )
    if mm:
        return mm.group(2)
    mm = re.match(r"typedef\b.*?(\w+)\s*(?:\[[^\]]*\])?\s*;$", code)
    if mm:
        return mm.group(1)
    mm = re.match(r"static\b[^=;{(]*?(\w+)\s*(\(|=|\[|;)", code)
    if mm and (mm.group(2) != "(" or "{" in code):
        return mm.group(1)
    return None


def ctor_variable(code):
    """`T x(1, 0);` / `T C::s(12);`: a variable defined by a constructor call with literal arguments (a function
    declaration's parameters are types)."""
    mm = re.match(r"[\w:<>,\s\*&]+?[\s\*&>]([\w:]+)\s*\(([^()]+)\)\s*;$", code)
    if not mm or re.match(r"(return|typedef|using|friend|extern|static)\x08", code):
        return False
    args = [a.strip() for a in mm.group(2).split(",")]
    return all(
        re.match(r'(-?\d[\w.]*|L?"[^"]*"|true|false|nullptr|NULL)$', a) for a in args
    )


def strip_declspec(code):
    """code without its leading `__declspec(...)` groups (`__declspec(align(16)) struct`, `__declspec(noinline) inline`)."""
    while True:
        mm = re.match(r"__declspec\s*\(", code)
        if not mm:
            return code
        depth, k = 0, mm.end() - 1
        while k < len(code):
            depth += {"(": 1, ")": -1}.get(code[k], 0)
            k += 1
            if depth == 0:
                break
        code = code[k:].lstrip()


def function_name(unit):
    """The qualified name a function definition defines (`A::B::f`, `A::~A`), or None."""
    code = strip_declspec(" ".join(mask(unit).split()))
    head = re.sub(r"\s*::\s*", "::", code.split("{")[0])
    if re.search(r"\boperator\b", head):
        return None
    mm = re.match(r"(.*?)([\w:~]+)\s*\(", head)
    return mm.group(2) if mm and mm.group(2) not in ("__declspec", "operator") else None


def as_declaration(unit):
    """A free function's definition as its declaration (the text before its body, then `;`)."""
    m = mask(unit)
    lead = len(m) - len(m.lstrip())
    brace = m.find("{", lead)
    return unit[:brace].rstrip() + ";\n"


def no_pragmas(text):
    """text without its `#pragma` lines (a function block carries the pragmas that wrap its definition)."""
    return "".join(ln for ln in text.splitlines(True) if not PRAGMA_LINE.match(ln))


def moved_declaration(piece, remaining):
    """What a moved function leaves in a file that keeps functions: nothing, or its declaration when it is a free
    function (no header declares it: no class qualifier) that the code left behind still names."""
    piece = no_pragmas(piece)
    code = " ".join(mask(piece).split())
    name = function_name(piece)
    if (
        not name
        or "::" in name
        or re.match(r"(template\b|static\b)", strip_declspec(code))
        or "{" not in code
    ):
        return ""
    if not re.search(r"(?<![\w~:.>])" + re.escape(name) + r"\s*\(", remaining):
        return ""
    m = mask(piece)
    lead = len(m) - len(m.lstrip())
    return piece[lead : m.find("{", lead)].rstrip() + ";\n"


def external_definition(unit):
    """'variable' or 'function' when a glue unit defines something with external linkage (a namespace-scope variable
    that is not static/extern/const, a function body that is not static/inline/a template), else None."""
    code = strip_declspec(" ".join(mask(unit).split()))
    if not code or code.startswith(
        (
            "#",
            "static ",
            "extern ",
            "typedef ",
            "template",
            "using ",
            "class ",
            "struct ",
            "union ",
            "enum ",
            "namespace",
            "inline ",
            "__forceinline ",
            "friend ",
        )
    ):
        return None
    if re.search(r"\b(inline|__forceinline|static)\b", code.split("(")[0]):
        return None
    if re.search(r"\boperator\b", code.split("{")[0]):
        return (
            "function" if "{" in code else None
        )  # an operator's definition or declaration (`operator==`)
    head = code.split("=")[0]
    if ctor_variable(code):
        return "variable"
    if code.endswith(";") and "(" not in head and "{" not in head:
        last = re.sub(r"\s*::\s*", "::", head).split()[-1]
        if re.match(r"const\b", code) and "*" not in head and "::" not in last:
            return None  # a namespace-scope const: internal linkage (a static member's is external)
        return "variable"
    if "{" in code and ")" in code.split("{")[0]:
        return "function"
    return None


def as_extern(unit):
    """The definition `T x = init;` as the declaration `extern T x;` (comments before it kept)."""
    m = mask(unit)
    lead = len(m) - len(m.lstrip())
    body = unit[lead:]
    mb = mask(body)
    eq = mb.find("=")
    if eq < 0 and ctor_variable(" ".join(mb.split())):
        eq = mb.find("(")
    semi = mb.rfind(";")
    decl = body[: eq if eq >= 0 else semi].rstrip()
    if "::" in re.sub(r"\s*::\s*", "::", decl).split()[-1]:
        return unit[
            :lead
        ]  # a static data member's definition: the class already declares it
    return unit[:lead] + "extern " + decl + ";" + body[semi + 1 :]


def is_switch(unit):
    """A unit of #define lines only (maybe in an #if group): a switch that must come before every #include."""
    lines = [line.strip() for line in mask(unit).splitlines() if line.strip()]
    return (
        bool(lines)
        and all(
            re.match(r"#\s*(define|ifndef|ifdef|if|endif)\b", line) for line in lines
        )
        and any(re.match(r"#\s*define\b", line) for line in lines)
    )


def is_codegen_pragma(unit):
    """A unit of codegen `#pragma` lines only (inline_depth, optimize, ...)."""
    lines = [ln for ln in mask(unit).splitlines() if ln.strip()]
    return bool(lines) and all(PRAGMA_CODEGEN.match(ln) for ln in lines)


def split_pre(us):
    """A file's preamble units (scope, text) cut in the preamble proper and the run of codegen pragmas right before
    its first function: those belong to that function and travel with it, they are no preamble switch."""
    k = len(us)
    while k > 0 and is_codegen_pragma(us[k - 1][1]):
        k -= 1
    return us[:k], us[k:]


def pragma_state(lines):
    """The net effect of a preamble's pragma lines (without the leading `pragma`): per pragma name the last setting;
    push/pop kinds as the stack they leave; the barrier intrinsics, hdrstop and the macro/segment push/pop pairs
    that balance leave nothing. Two files whose states differ cannot share a preamble."""
    state, stacks = {}, collections.defaultdict(list)
    for ln in lines:
        mm = re.match(r"(\w+)\s*(?:\((.*)\))?\s*$", ln)
        if not mm:
            state[ln] = ln
            continue
        name, args = mm.group(1), " ".join((mm.group(2) or "").split())
        if name in ("hdrstop", "include_alias", "message", "deprecated"):
            continue
        if name == "intrinsic":
            keep = [
                a.strip()
                for a in args.split(",")
                if a.strip()
                and a.strip()
                not in ("_ReadBarrier", "_WriteBarrier", "_ReadWriteBarrier")
            ]
            state.setdefault("intrinsic", set()).update(keep)
        elif name in (
            "push_macro",
            "pop_macro",
            "bss_seg",
            "data_seg",
            "const_seg",
            "code_seg",
            "pack",
        ):
            a0 = args.split(",")[0].strip()
            fam = name.replace("pop_macro", "push_macro")
            if a0 == "push" or name == "push_macro":
                stacks[fam].append(args)
            elif a0 == "pop" or name == "pop_macro":
                if stacks[fam]:
                    stacks[fam].pop()
            else:
                state[name] = args
        elif (name, args) in (
            ("auto_inline", "on"),
            ("inline_depth", ""),
            ("inline_depth", "255"),
            ("inline_recursion", "off"),
        ):
            state.pop(name, None)  # back at the compiler's default
        else:
            state[name] = args
    state = {
        k: (frozenset(v) if isinstance(v, set) else v)
        for k, v in state.items()
        if v != frozenset()
    }
    state.update({k + " (stack)": tuple(v) for k, v in stacks.items() if v})
    return tuple(sorted(state.items(), key=lambda kv: kv[0]))


def is_template(text):
    """A template's code: an explicit instantiation or specialisation, a class template's member, or an annotation
    with no definition of its own naming a template."""
    code = " ".join(mask(no_pragmas(text)).split())
    if not code:
        names = re.findall(r"FUNCTION:[ 	]*0x[0-9A-Fa-f]+[ 	]+(\S.*)", text)
        return any("<" in re.sub(r"operator\s*\S+", "", n) for n in names)
    if code.startswith("template"):
        return True
    head = re.sub(r"\boperator\s*[^(\s]+\s*$", "operator", code.split("(")[0].rstrip())
    i, depth = len(head), 0
    while i > 0:
        c = head[i - 1]
        if c == ">":
            depth += 1
        elif c == "<":
            depth -= 1
        elif depth == 0 and not (c.isalnum() or c in "_:~"):
            break
        i -= 1
    return "<" in head[i:]


# ------------------------------------------------------------------------------------------------------ the map
def src_index():
    """address -> repo-relative src file (engine and third-party), from the `// FUNCTION:` annotations."""
    idx = {}
    for p in sorted(SRC.rglob("*.cpp")):
        if p.name.startswith("__tu_"):
            continue  # a trial's temporary file
        t = p.read_text(encoding="utf-8", errors="replace")
        for a in FUNC.findall(t):
            idx[int(a, 16)] = p.relative_to(REPO).as_posix()
    return idx


UNIT_HEAD = re.compile(
    r"// The original translation unit of the object (0x[0-9A-Fa-f]+)\.\.(0x[0-9A-Fa-f]+) "
)


def load_objects():
    """tu_map's objects, in address order. A unit restored with --end (one original object that tu_map cut in
    several; its file's first line records the range) is one object."""
    m = json.loads(TU_MAP.read_text(encoding="utf-8"))
    objs = sorted(
        ((int(o["start"], 16), int(o["end"], 16), o) for o in m["objects"]),
        key=lambda o: o[0],
    )
    idx = None
    for p in SRC.rglob("*.cpp"):
        with p.open(encoding="utf-8", errors="replace") as fh:
            mm = UNIT_HEAD.match(fh.readline())
        if not mm:
            continue
        s, e = int(mm.group(1), 16), int(mm.group(2), 16)
        # a head line is only a claim: honour it when the file holds most of the annotated functions in its range
        # (a stale or wrong range, e.g. a file later merged from several objects, would swallow other files' objects)
        if idx is None:
            idx = src_index()
        rel = p.relative_to(REPO).as_posix()
        in_range = [f for a, f in idx.items() if s <= a < e]
        own = sum(1 for f in in_range if f == rel)
        if own * 2 <= len(in_range):
            print(
                "ignored head range of %s: 0x%08X..0x%08X holds %d of its %d annotated functions"
                % (rel, s, e, own, len(in_range)),
                file=sys.stderr,
            )
            continue
        inside = [o for o in objs if s <= o[0] and o[1] <= e]
        if len(inside) < 2 or inside[0][0] != s or inside[-1][1] != e:
            continue
        one = dict(
            inside[0][2],
            end=mm.group(2),
            keys=[k for o in inside for k in o[2].get("keys", [])],
            functions=[x for o in inside for x in key_functions(o[2])],
        )
        objs = sorted(
            [o for o in objs if o not in inside] + [(s, e, one)], key=lambda o: o[0]
        )
    return objs


def engine(f):
    if os.environ.get("TU_THIRDPARTY"):
        return f.split("/")[1] in os.environ["TU_THIRDPARTY"].split(",")
    return not f.split("/")[1].startswith("ThirdParty_")


def plan_object(start, end, idx, obj=None):
    files = collections.OrderedDict()
    # .text$x / .text$yc / .text$yd are no object's extent: tu_map's objects there hold the unwind funclets and the
    # initializers of every object (nothing to restore)
    for a in sorted(x for x in idx if start <= x < end and start < TEXT_X):
        files.setdefault(idx[a], []).append(a)
    res = dict(
        start="0x%08X" % start,
        end="0x%08X" % end,
        keys=(obj or {}).get("keys", []),
        files=[],
        move=[],
        stay=[],
        problems=[],
    )
    pieces_of = {}
    for f, addrs in files.items():
        if not engine(f):
            # library code (its own flags, its own unit) that sits among the object's functions: it stays
            res["stay"].append(
                dict(file=f, address="0x%08X" % min(addrs), why="third-party")
            )
            continue
        only = os.environ.get("TU_ONLY_DIRS")
        skip = os.environ.get("TU_SKIP_FILES", "").split(",")
        if (only and f.split("/")[1] not in only.split(",")) or f in skip:
            # a folder another restore owns (parallel restores split by folder): its functions stay where they are
            res["stay"].append(
                dict(file=f, address="0x%08X" % min(addrs), why="outside TU_ONLY_DIRS or in TU_SKIP_FILES")
            )
            continue
        try:
            pieces = parse(REPO / f)
        except Unsupported as e:
            res["problems"].append("%s: %s" % (f, e))
            continue
        pieces_of[f] = pieces
        if f in SEPARATE_FILES:
            res["stay"].append(
                dict(
                    file=f,
                    address="0x%08X"
                    % min(x for p in pieces if p[0] == "func" for x in p[3]),
                    why=SEPARATE_FILES[f],
                )
            )
            continue
        total = sum(len(p[3]) for p in pieces if p[0] == "func")
        mv = []
        for kind, _scope, text, a in pieces:
            if kind != "func" or not any(start <= x < end for x in a):
                continue
            if not all(start <= x < end for x in a):
                # a definition that also claims a folded COMDAT copy's address belongs to the object of its
                # highest annotation (the function itself); the lower claim is a copy another unit placed
                if not start <= max(a) < end:
                    continue
                if len(a) < 2:
                    res["problems"].append(
                        "%s: one definition annotates addresses in and out of the object"
                        % f
                    )
            if is_template(text):
                res["stay"].append(
                    dict(file=f, address="0x%08X" % min(a), why="template")
                )
                continue
            mv.append(min(a))
        if mv:
            # the file's initializers (`dynamic initializer for 'g'`, atexit destructors, .text$yc/.yd) belong to the
            # globals the file defines: they move with the file's functions, never to another object's file
            for kind, _scope, text, a in pieces:
                if kind == "func" and min(a) >= TEXT_X:
                    if is_template(text):
                        res["stay"].append(
                            dict(file=f, address="0x%08X" % min(a), why="template")
                        )
                    else:
                        mv.append(min(a))
        res["files"].append(
            dict(file=f, functions=len(addrs), file_functions=total, moving=len(mv))
        )
        res["move"] += [dict(file=f, address="0x%08X" % x) for x in mv]
    res["pieces"] = pieces_of
    return res


# ------------------------------------------------------------------------------------------------------ merging
# objects whose merged includes bring windows.h in before a header that turns the min/max macros off
NOMINMAX = {0x0054FEE0, 0x0055D280, 0x00840B00}


SECTION_KINDS = ("bss_seg", "data_seg", "const_seg", "init_seg")
NOT_DATA = (
    "#", "class ", "struct ", "union ", "enum ", "typedef ", "using ", "template", "namespace", "extern ",
    "inline ", "__forceinline ", "friend ", "static_assert", "return ",
)  # fmt: skip


def section_scan(us):
    """Walk glue units (scope, text) in order, following the section pragmas (bss_seg/data_seg/const_seg/init_seg
    push/pop/set). Returns ([(name, section, const)] for each data definition, underflow, stacks left)."""
    stacks = {k: [] for k in SECTION_KINDS}
    defs, under = [], False
    for _sc, u in us:
        code = " ".join(mask(u).split())
        if code.startswith("#"):
            for line in uncomment(u).splitlines():
                mm = re.match(r"\s*#\s*pragma\s+(\w+)\s*\((.*)\)\s*$", line)
                if not mm or mm.group(1) not in stacks:
                    continue
                st, args = (
                    stacks[mm.group(1)],
                    [a.strip() for a in mm.group(2).split(",")],
                )
                name = next(
                    (a.strip('"') for a in reversed(args) if a.startswith('"')), None
                )
                if args[0] == "push":
                    st.append(name or (st[-1] if st else ""))
                elif args[0] == "pop":
                    if st:
                        st.pop()
                    else:
                        under = True
                elif st:
                    st[-1] = name or ""
                else:
                    st.append(name or "")  # a plain `bss_seg("x")` with nothing pushed
            continue
        if not code or code.startswith(NOT_DATA) or looks_like_function(code):
            continue
        head = code.split("=")[0]
        if "(" in head and "=" not in code.split("(")[0] and not ctor_variable(code):
            continue  # a function declaration
        head = re.sub(
            r"\[[^\]]*\]",
            "",
            head.split("(")[0] if "=" not in code.split("(")[0] else head,
        )
        names = re.findall(r"[\w:~]+", head)
        if not names or not code.endswith(";"):
            continue
        sect = tuple((k, st[-1]) for k, st in stacks.items() if st)
        defs.append((names[-1], sect, bool(re.search(r"\bconst\b", head))))
    return defs, under, {k: list(v) for k, v in stacks.items() if v}


def section_problems(inputs, out_units):
    """Problems when the merged units move a global or static to another subsection, reorder those of one file within
    a subsection, or leave a section pragma without its pop. inputs: {file: [(scope, unit)]}."""
    problems = []
    odefs, under, left = section_scan(out_units)
    if under:
        problems.append("merged text pops a section pragma that was not pushed")
    ins = {f: section_scan(us) for f, us in inputs.items()}
    if left and not any(s[2] for s in ins.values()):
        problems.append("merged text leaves a section pragma pushed: %s" % left)
    where = {}
    for i, (n, sect, c) in enumerate(odefs):
        where.setdefault(n, (i, sect, c))
    for f, (defs, _u, _l) in ins.items():
        seen_order = collections.defaultdict(list)
        for n, sect, c in defs:
            if n not in where:
                continue
            _i, osect, oc = where[n]
            if osect != sect or oc != c:
                problems.append(
                    "%s: %s moves from section %s to %s"
                    % (f, n, dict(sect), dict(osect))
                )
            seen_order[sect].append(n)
        for sect, names in seen_order.items():
            pos = [where[n][0] for n in dict.fromkeys(names)]
            if pos != sorted(pos):
                problems.append(
                    "%s: definitions in section %s change their order: %s"
                    % (f, dict(sect), names)
                )
    return problems


def merge(plan, target, late=False):
    """(text of the merged file, {old file: its new text or None to delete}, problems). late: every file's preamble
    but the first goes right before that file's first function instead of at the top (an earlier function then
    compiles without the later files' declarations and specialisations, as in its own file)."""
    moving = collections.defaultdict(set)
    for mv in plan["move"]:
        moving[mv["file"]].add(int(mv["address"], 16))
    files = sorted(moving, key=lambda f: min(moving[f]))
    problems = []
    folder = (REPO / target).parent
    # FLAGS / TOOLCHAIN and preamble switches must agree
    texts = {f: read_src(f) for f in files}
    if target not in texts and src_exists(target):
        problems.append(
            "the target %s exists and is not one of the object's files" % target
        )
    for tag in ("FLAGS", "TOOLCHAIN"):
        vals = {
            f: tuple(
                re.findall(
                    r"^[ \t]*//[ \t]*%s:[ \t]*(.*?)[ \t]*$" % tag, texts[f], re.M
                )
            )
            for f in files
        }

        # include paths and the default flag string are not a difference of unit
        def norm_flags(v):
            out = []
            for x in v:
                norm = " ".join(re.sub(r"/I\S+", "", x).split())
                if norm != "/O2 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR":
                    out.append(norm)
            return tuple(out)

        if len(set(norm_flags(v) for v in vals.values())) > 1:
            problems.append("%s lines differ: %s" % (tag, vals))
    # pragmas (other than warning/once/comment) must agree; differing #define switches go to the top of the file
    pragmas, defines = {}, {}
    for f in files:
        pr, de = [], []
        head_us = []
        for kind, scope, text, _a in plan["pieces"][f]:
            if kind == "func":
                break
            if kind == "glue":
                head_us += [(scope, u) for u in units(text)]
        for _sc, u in split_pre(head_us)[0]:
            for line in mask(u).splitlines():
                mm = re.match(r"\s*#\s*(pragma|define|undef)\s+(.*)", line)
                if not mm:
                    continue
                if mm.group(1) == "pragma":
                    if not re.match(r"(warning|once|comment)\b", mm.group(2)):
                        pr.append(" ".join(mm.group(2).split()))
                else:
                    de.append(mm.group(1) + " " + " ".join(mm.group(2).split()))
        pragmas[f], defines[f] = pragma_state(pr), tuple(sorted(set(de)))
    # differing switches are not refused: the check decides (a switch that changes another file's code shows as a
    # function that no longer matches); they are noted
    plan.setdefault("notes", [])
    if len(set(pragmas.values())) > 1:
        # a pragma state that differs between the files' preambles would apply to the other files' functions too
        problems.append(
            "#pragma states differ: %s" % {f: v for f, v in pragmas.items()}
        )
    hoist = len(set(defines.values())) > 1
    if hoist and any(d.startswith("undef") for v in defines.values() for d in v):
        plan["notes"].append(
            "#undef switches differ: %s" % {f: v for f, v in defines.items() if v}
        )
    if hoist:
        plan["notes"].append(
            "#define switches differ (put first): %s"
            % {f: v for f, v in defines.items() if v}
        )
    # relative includes must resolve from the new folder
    for f in files:
        for line in texts[f].splitlines():
            mi = INC.match(line)
            if mi and mi.group(1) == '"':
                name = mi.group(2)
                here = (REPO / f).parent / name
                if (
                    here.is_file()
                    and not (folder / name).is_file()
                    and not (INCLUDE / name).is_file()
                ):
                    problems.append("%s includes %s relative to its folder" % (f, name))
    # files that keep functions (of other objects) keep their definitions of globals: the copy here declares them
    kept = {
        f
        for f in files
        if any(p[0] == "func" and min(p[3]) not in moving[f] for p in plan["pieces"][f])
    }

    # what stays in the kept files, and the code that moves (for the helpers' references below)
    remaining = {}
    for f in kept:
        t = texts[f]
        for kind, _scope, ptext, a in plan["pieces"][f]:
            if kind == "func" and min(a) in moving[f]:
                t = t.replace(ptext, "", 1)
        remaining[f] = mask(t)
    moved_code = mask(
        "\n".join(
            p[2]
            for f in files
            for p in plan["pieces"][f]
            if p[0] == "func" and min(p[3]) in moving[f]
        )
    )
    moved_code += mask(
        "\n".join(
            p[2]
            for f in files
            if f not in kept
            for p in plan["pieces"][f]
            if p[0] == "glue"
        )
    )
    helpers_out = collections.defaultdict(
        list
    )  # kept file -> helper definitions that move to the unit

    def adapt(u, f):
        if f not in kept:
            return u
        kind = external_definition(u)
        if kind == "variable":
            return as_extern(u)
        if kind == "function":
            # a non-inline helper defined in the glue of a file that keeps functions: one definition only. It moves
            # with the unit when only the moved code names it; otherwise it stays, and the unit declares a free one
            # (a member's declaration is its class's)
            name = function_name(u)
            if not name:
                problems.append(
                    "%s defines a non-inline function outside the moved ones, and keeps other functions: "
                    "%s" % (f, " ".join(mask(u).split())[:80])
                )
                return u
            short = name.split("::")[-1]
            word = re.compile(r"(?<![\w~])" + re.escape(short) + r"\b")
            in_kept = len(word.findall(remaining[f])) > len(word.findall(mask(u)))
            if word.search(moved_code) and not in_kept:
                helpers_out[f].append(u)
                plan["notes"].append("%s: helper %s moves with the unit" % (f, name))
                return u
            plan["notes"].append("%s: helper %s stays" % (f, name))
            return "" if "::" in name else as_declaration(u)
        return u

    # the pieces: preamble units, then functions with the glue before them
    pre, funcs, seen, defs = [], [], set(), {}
    for f in files:
        pending, first = [], True
        fold = (REPO / f).parent
        for kind, scope, text, a in plan["pieces"][f]:
            if kind in ("open", "close"):
                continue
            if kind == "glue":
                pending.append((scope, text))
                continue
            take = a and min(a) in moving[f]
            if first:
                head_us = [(sc, u) for sc, tx in pending for u in units(tx)]
                pre_us, lead_us = split_pre(head_us)
                pre += [(sc, u, fold, f) for sc, u in pre_us]
                pending, first = lead_us, False
            if take:
                funcs.append(
                    (
                        min(a),
                        scope,
                        [(sc, u, fold, f) for sc, tx in pending for u in units(tx)],
                        text,
                        f,
                    )
                )
            pending = []  # glue before a function that stays is its own (kept in its file)
        # glue after the last function: with the last moved function of this file
        if pending and moving[f]:
            last = max((x for x in funcs if x[4] == f), key=lambda x: x[0])
            funcs.append(
                (
                    last[0] + 0.5,
                    last[1],
                    [(sc, u, fold, f) for sc, tx in pending for u in units(tx)],
                    "",
                    f,
                )
            )
    funcs.sort(key=lambda x: x[0])

    def keep(sc, u, fold, f, between=False):
        head = mask(u).lstrip()
        if PRAGMA_SECTION.match(head) or (between and PRAGMA_LINE.match(head)):
            # a pragma between functions changes the functions after it, once per place it stands: never deduped
            return True
        key = (sc, norm(u, fold))
        if key in seen:
            return False
        name = defined_name(u)
        if name:
            prev = defs.get((sc, name))
            if prev and prev[0] != key[1] and prev[1] != f:
                plan["notes"].append(
                    "%s defines %s differently from %s" % (f, name, prev[1])
                )
            defs.setdefault((sc, name), (key[1], f))
        seen.add(key)
        return True

    first_file = files[0]
    top = [
        x
        for x in pre
        if not late or x[3] == first_file or (hoist and x[0] == () and is_switch(x[1]))
    ]
    items = [(sc, adapt(u, f)) for sc, u, fold, f in top if keep(sc, u, fold, f)]
    if hoist:
        sw = [x for x in items if x[0] == () and is_switch(x[1])]
        items = sw + [x for x in items if x not in sw]
    opened = {first_file} if late else set(files)
    for _, scope, glue_units, text, f in funcs:
        if f not in opened:
            opened.add(f)
            items += [
                (sc, adapt(u, ff))
                for sc, u, fold, ff in pre
                if ff == f and keep(sc, u, fold, ff)
            ]
        items += [
            (sc, adapt(u, ff))
            for sc, u, fold, ff in glue_units
            if keep(sc, u, fold, ff, between=True)
        ]
        if text:
            items.append((scope, text))
    _mc = {}

    def cmask(t):
        r = _mc.get(t)
        if r is None:
            r = _mc[t] = mask(t)
        return r

    # a function defined twice in the unit (an unannotated copy in some file's glue, and the annotated definition):
    # the glue copy goes; the annotated definition is the one the exe has
    def pkey(params):
        out = []
        for q in params.split(","):
            norm_q = " ".join(q.split())
            m2 = re.match(r"(.*?[\s\*&])(\w+)$", norm_q)
            out.append(
                m2.group(1).strip()
                if m2 and m2.group(1).strip() not in ("const", "unsigned", "struct")
                else norm_q
            )
        return ",".join(out)

    def head_key(code):
        code = " ".join(cmask(code).split())
        hd = code.split("{")[0]
        hd = re.sub(
            r"\b(inline|__forceinline|static|__declspec\(noinline\)|extern)\b", "", hd
        )
        mm = re.search(r"([~\w:<>]+)\s*\(([^)]*)\)\s*(const)?\s*(:|$)", hd.strip())
        return (
            (
                "::".join(mm.group(1).split("::")[-2:]),
                pkey(mm.group(2)),
                bool(mm.group(3)),
            )
            if mm
            else None
        )

    annotated = set()
    for _sc, u in items:
        if "// FUNCTION:" in u:
            k = head_key(re.sub(r"(?m)^\s*//.*$", "", u))
            if k:
                annotated.add(k)

    def dup_copy(sc, u):
        code = cmask(u)
        if (
            "// FUNCTION:" in u
            or "{" not in code
            or code.lstrip().startswith(("#", "template", "class", "struct"))
        ):
            return False
        k = head_key(u)
        return bool(k) and k in annotated

    items = [(sc, u) for sc, u in items if not dup_copy(sc, u)]
    # a file-local helper defined after an earlier-sorted function that calls it (its own file had it first): hoist
    # it right before that first caller
    for _ in range(12):
        moved = False
        for k in range(len(items)):
            sc, u = items[k]
            code = cmask(u).lstrip()
            nm = (
                defined_name(u)
                if code.startswith("static ") and "(" in code.split("{")[0]
                else None
            )
            if nm and not nm.startswith("~"):
                pat = re.compile(r"(?<![\w:])%s\s*\(" % re.escape(nm))
                j = next((j for j in range(k) if pat.search(cmask(items[j][1]))), None)
                if j is not None:
                    items.insert(j, items.pop(k))
                    moved = True
        if not moved:
            break
    # globals keep their data subsection and order (section pragmas stay balanced around the same definitions)
    problems += section_problems(
        {
            f: [
                (sc, u)
                for kind, sc, tx, _a in plan["pieces"][f]
                if kind == "glue"
                for u in units(tx)
            ]
            for f in files
        },
        items,
    )
    # emit with namespace transitions
    out, cur, prev_pp = (
        [
            "// The original translation unit of the object %s..%s (tools/tu_map.py), functions in exe "
            "order (tools/tu_restore.py).\n" % (plan["start"], plan["end"])
        ],
        (),
        False,
    )
    for sc, u in items:
        n = 0
        while n < min(len(cur), len(sc)) and cur[n] == sc[n]:
            n += 1
        pp = mask(u).strip().startswith("#")
        if not (pp and prev_pp) or n < len(cur) or n < len(sc):
            out.append("\n")
        out.extend("}\n\n" for _ in range(len(cur) - n))
        out.extend(
            ("%s\n{\n" % name)
            if name == 'extern "C"'
            else ("namespace %s\n{\n" % name)
            if name
            else "namespace\n{\n"
            for name in sc[n:]
        )
        cur, prev_pp = sc, pp
        out.append(u.strip("\n") + "\n")
    out += ["}\n"] * len(cur)
    text = "".join(out)
    text = re.sub(r"\n{3,}", "\n\n", text).lstrip("\n")
    # a file restored before (merged into again): its old first line goes, the new one says what the unit is now
    head = text.index("\n") + 1
    text = text[:head] + re.sub(
        r"// The original translation unit of the object 0x[0-9A-Fa-f]+\.\.0x[0-9A-Fa-f]+ "
        r"\(tools/tu_map\.py\)[^\n]*\n(//[ \t]*\(tools/tu_restore\.py\)\.\n)?",
        "",
        text[head:],
    )
    if (
        int(plan["start"], 16) in NOMINMAX
    ):  # PhysX NxMath.h: #error min or max is #defined (windows.h came first)
        text = text.replace("\n", "\n#define NOMINMAX\n", 1)
    # what is left of the old files
    rest = {}
    for f in files:
        t = texts[f]
        left = sum(
            1
            for p in plan["pieces"][f]
            if p[0] == "func" and min(p[3]) not in moving[f]
        )
        if not left:
            rest[f] = None
            continue
        for kind, _scope, ptext, a in plan["pieces"][f]:
            if kind == "func" and min(a) in moving[f]:
                t = t.replace(ptext, moved_declaration(ptext, remaining.get(f, "")), 1)
        for u in helpers_out.get(f, []):
            t = t.replace(u.strip("\n"), "", 1)
        rest[f] = re.sub(r"\n{3,}", "\n\n", t)
    return text, rest, problems


def clang_format(path):
    import lint

    cf = lint.find_clang_format()
    if cf:
        subprocess.run(
            [cf, "-i", "--style=file", str(path)],
            cwd=str(REPO),
            creationflags=NOWIN,
            check=False,
        )


def write(path, text):
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_bytes(
        text.encode("utf-8")
    )  # LF: the repository's line ending (.gitattributes eol=lf)


def daocheck(f):
    r = subprocess.run(
        [sys.executable, str(HERE / "daocheck.py"), str(REPO / f), "--json"],
        cwd=str(REPO),
        capture_output=True,
        text=True,
        creationflags=NOWIN,
        check=False,
    )
    try:
        data = json.loads(
            r.stdout[r.stdout.index("[") :] if "[" in r.stdout else r.stdout
        )
    except ValueError:
        return None, r.stdout[:6000]
    if isinstance(data, dict):
        data = data.get("results", [])
    return {
        int(x["address"], 16): bool(x["match"] or x.get("nonmatching")) for x in data
    }, ""


def registries(homes):
    """Rows of dev/nonmatching.tsv / dev/hack-matches.tsv follow their functions to their new files."""
    for name in ("nonmatching.tsv", "hack-matches.tsv"):
        p = REPO / "dev" / name
        if not p.is_file():
            continue
        raw = p.read_bytes().decode("utf-8")
        nl = "\r\n" if "\r\n" in raw else "\n"
        lines = raw.split(nl)
        head = lines[0].split("\t")
        if "file" not in head:
            continue
        fi, changed = head.index("file"), False
        for i, line in enumerate(lines[1:], 1):
            cols = line.split("\t")
            addr = cols[0].upper().replace("0X", "0x") if cols else ""
            if addr in homes and len(cols) > fi and cols[fi] != homes[addr]:
                cols[fi] = homes[addr]
                lines[i] = "\t".join(cols)
                changed = True
        if changed:
            p.write_bytes(nl.join(lines).encode("utf-8"))


def key_functions(obj):
    """An object's function rows from tu_map (some objects carry only a count)."""
    fns = (obj or {}).get("functions")
    return [x for x in fns if isinstance(x, dict)] if isinstance(fns, list) else []


def class_names(obj):
    """Names for an object's own file, best first: the class (or namespace) most of its keyed functions belong to,
    then its other tu_map keys. Never an address."""
    c = collections.Counter()
    for fn in key_functions(obj):
        if not isinstance(fn, dict) or fn.get("kind") != "key":
            continue
        name = fn.get("name") or ""
        while True:
            plain = re.sub(r"<[^<>]*>", "", name)
            if plain == name:
                break
            name = plain
        parts = name.split("::")
        if len(parts) >= 2:
            c[parts[-2]] += 1
    out = [n for n, _ in c.most_common()] + [
        k.split("::")[-1] for k in (obj or {}).get("keys", [])
    ]
    out = [
        n
        for n in dict.fromkeys(out)
        if re.match(r"[A-Za-z_]\w*$", n)
        and not re.match(r"(FUN|DAT|LAB|Stub|std|stdext)(_|$)", n)
    ]
    # the class's name taken (one class's functions in several objects): the class and the object's first function
    for fn in key_functions(obj):
        if isinstance(fn, dict) and fn.get("kind") == "key":
            parts = re.sub(r"<[^<>]*>", "", fn.get("name") or "").split("::")
            if len(parts) >= 2 and parts[-2] in out:
                out.append(
                    "%s_%s"
                    % (parts[-2], re.sub(r"\W", "", parts[-1].replace("~", "Destroy_")))
                )
    return list(dict.fromkeys(out))


def canonical(f):
    """f with the case of the file on disk when one exists (Windows: Foo.cpp and foo.cpp are one file)."""
    p = REPO / f
    if p.parent.is_dir() and p.exists():
        for q in p.parent.iterdir():
            if q.name.lower() == p.name.lower():
                return q.relative_to(REPO).as_posix()
    return f


def object_file(ob, folder, exclude, idx):
    """The file named for an object: <folder>/<MainClass>.cpp, else <MainClass>_<FirstFunction>.cpp; a name is taken
    when a file of that name holds functions of other objects (or is excluded). None when every name is taken."""
    s, e, obj = ob
    low = {x.lower() for x in exclude}
    for n in class_names(obj):
        f = canonical("%s/%s.cpp" % (folder, n))
        if f.lower() in low or holding(f):
            continue
        if src_exists(f) and any(g == f and not s <= a < e for a, g in idx.items()):
            continue
        return f
    return None


def choose_target(plan, ob, idx):
    """The file holding most of the moved functions (on a tie, the one with the lowest address). When that is a
    holding file (<stem>_Rest.cpp, 0x<address>_*.cpp), the file named for the object in its folder."""
    # the initializers that travel with a file (.text$yc/.yd) do not count: they say nothing of the object's home
    mvs = [m for m in plan["move"] if int(m["address"], 16) < TEXT_X] or plan["move"]
    counts = collections.Counter(mv["file"] for mv in mvs)
    first = {
        f: min(int(m["address"], 16) for m in mvs if m["file"] == f) for f in counts
    }
    best = max(counts, key=lambda f: (counts[f], -first[f]))
    if not holding(best):
        return best
    return object_file(ob, best.rsplit("/", 1)[0], set(), idx) or best


def take_target_templates(plan, target):
    """Template code of the object that sits in the target file, or in a _Rest file (an earlier restore put it there
    with the target's other functions), moves with the rest (it stays in this object)."""
    take = lambda f: f == target or f.endswith("_Rest.cpp")  # noqa: E731
    keep = [x for x in plan["stay"] if take(x["file"])]
    plan["stay"] = [x for x in plan["stay"] if not take(x["file"])]
    plan["move"] += [dict(file=x["file"], address=x["address"]) for x in keep]
    for x in plan["files"]:
        x["moving"] += sum(1 for k in keep if k["file"] == x["file"])


def object_at(objects, a):
    """The tu_map object (start, end, obj) whose extent holds address a, or None."""
    if a >= TEXT_X:
        return None
    k = bisect.bisect_right([o[0] for o in objects], a) - 1
    return objects[k] if k >= 0 and objects[k][0] <= a < objects[k][1] else None


def home_of(ob, idx, exclude, folder, why=None):
    """Where an object's functions go when a restore displaces them: the file (not excluded, not a holding file)
    holding most of the object's functions, else the file named for the object in `folder`."""
    s, e, obj = ob
    low = {x.lower() for x in exclude}
    files = [
        f
        for a, f in idx.items()
        if s <= a < e and f.lower() not in low and engine(f) and not holding(f)
    ]
    if files:
        counts = collections.Counter(files)
        first = {
            f: min(a for a, g in idx.items() if g == f and s <= a < e) for f in counts
        }
        return max(counts, key=lambda f: (counts[f], -first[f]))
    f = object_file(ob, folder, exclude, idx)
    if f and why is not None:
        # a new file for displaced functions is only made for an object that is identified with confidence: a
        # single function (or a medium/low guess) interleaves with its neighbours' template helpers and is likely
        # part of another object
        n = obj.get("functions")
        n = (
            n
            if isinstance(n, int)
            else sum(1 for x in n or [] if x.get("kind") != "neutral")
        )
        if obj.get("confidence") not in ("high", "medium") or n <= 1:
            why.append(
                "new file %s for the functions of object 0x%08X refused: %s, %d function(s)"
                % (f, s, "confidence %s" % obj.get("confidence"), n)
            )
            return None
    return f


def apply_step(target, text, rest, idx):
    """A merge's result into PENDING; idx follows (address -> file)."""
    PENDING.update({f: t for f, t in rest.items() if f != target})
    PENDING[target] = text
    for f in set(rest) | {target}:
        for a in [a for a, g in idx.items() if g == f]:
            del idx[a]
        if PENDING[f]:
            for a in FUNC.findall(PENDING[f]):
                idx[int(a, 16)] = f


def move_to(dest, sources, ob, idx, late, rep):
    """One step: the functions `sources` ({file: lowest annotated addresses}) merge into dest with every function
    dest has (dest's text is rebuilt as the unit of object ob, functions in address order)."""
    s, e, obj = ob
    files = list(sources) + ([dest] if src_exists(dest) else [])
    pieces, move = {}, []
    for f in files:
        try:
            pieces[f] = parse(REPO / f)
        except Unsupported as ex:
            rep["problems"].append("%s: %s" % (f, ex))
            return
        for kind, _scope, _text, a in pieces[f]:
            if kind == "func" and (f == dest or min(a) in sources.get(f, ())):
                move.append(dict(file=f, address="0x%08X" % min(a)))
    plan = dict(
        start="0x%08X" % s,
        end="0x%08X" % e,
        keys=obj.get("keys", []),
        files=[],
        move=move,
        stay=[],
        problems=[],
        pieces=pieces,
        notes=[],
    )
    text, rest, problems = merge(plan, dest, late=late)
    rep["notes"] += plan["notes"]
    if problems:
        rep["problems"] += problems
        return
    apply_step(dest, text, rest, idx)
    rep["steps"].append(
        dict(
            object="0x%08X" % s,
            to=dest,
            functions=sum(len(v) for v in sources.values()),
            **{"from": sorted(sources)},
        )
    )


def gather_object(ob, idx, late=False):
    """--gather: pull the object's functions that sit in other files into the file that already holds most of them
    (move_to: that file keeps all its own functions, the gathered ones join in address order). Nothing else moves:
    no displacement of the file's other objects, no new files."""
    s, e, obj = ob
    plan = plan_object(s, e, idx, obj)
    rep = dict(
        object=plan["start"], end=plan["end"], keys=plan["keys"], target=None, steps=[], moved=0,
        stayed=plan["stay"], notes=[], problems=list(plan["problems"]),
    )
    counts = collections.Counter(m["file"] for m in plan["move"])
    if not counts:
        rep["problems"].append("nothing to move")
        return rep
    main = max(counts, key=lambda f: (counts[f], f))
    rep["target"] = main
    if holding(main):
        rep["problems"].append("main file %s is a holding file" % main)
        return rep
    sources = collections.defaultdict(set)
    for m in plan["move"]:
        if m["file"] != main:
            sources[m["file"]].add(int(m["address"], 16))
    if not sources:
        rep["notes"].append("already in one file: nothing to gather")
        return rep
    if rep["problems"]:
        return rep
    move_to(main, dict(sources), ob, idx, late, rep)
    rep["moved"] = sum(len(v) for v in sources.values())
    return rep


def restore_object(ob, idx, objects, name=None, late=False, keep_head=False):
    """Plan one object's restore in PENDING. First the target's functions of other objects go to their own objects'
    files (home_of), then the object's functions merge into the target. A report (problems listed)."""
    if os.environ.get("TU_GATHER"):
        return gather_object(ob, idx, late=late)
    s, e, obj = ob
    plan = plan_object(s, e, idx, obj)
    rep = dict(
        object=plan["start"],
        end=plan["end"],
        keys=plan["keys"],
        target=None,
        steps=[],
        moved=0,
        stayed=plan["stay"],
        notes=[],
        problems=list(plan["problems"]),
    )
    if not plan["move"]:
        rep["problems"].append("nothing to move")
        return rep
    target = canonical(name) if name else choose_target(plan, ob, idx)
    rep["target"] = target
    if holding(target):
        rep["problems"].append(
            "no file name for the object (its functions are in holding files and tu_map names "
            "no class): give --name"
        )
    if rep["problems"]:
        return rep
    # 1. the target's functions of other objects: to their own objects' files
    if src_exists(target):
        take_target_templates(plan, target)
        own = {int(m["address"], 16) for m in plan["move"]}
        groups, who = collections.OrderedDict(), {}
        for kind, _scope, _text, a in parse(REPO / target):
            if kind == "func" and min(a) not in own:
                ob2 = object_at(objects, min(a))
                key = ob2[0] if ob2 else None
                who[key] = ob2
                groups.setdefault(key, set()).add(min(a))
        for key, addrs in groups.items():
            other = who[key]
            if other is None:
                rep["problems"].append(
                    "%s: functions outside every tu_map object: %s"
                    % (target, " ".join("0x%08X" % a for a in sorted(addrs)))
                )
                continue
            refused = []
            dest = home_of(other, idx, {target}, target.rsplit("/", 1)[0], refused)
            if refused:
                rep["problems"] += ["%s: %s" % (target, r) for r in refused]
                continue
            if not dest:
                rep["problems"].append(
                    "%s: no file for the functions of object 0x%08X (names taken or none: %s)"
                    % (target, other[0], ", ".join(class_names(other[2])))
                )
                continue
            only = os.environ.get("TU_ONLY_DIRS")
            if only and dest.split("/")[1] not in only.split(","):
                rep["problems"].append(
                    "%s: the functions of object 0x%08X would go to %s, outside TU_ONLY_DIRS" % (target, other[0], dest)
                )
                continue
            move_to(dest, {target: addrs}, other, idx, late, rep)
        if rep["problems"]:
            return rep
    # 2. the object into the target
    plan = plan_object(s, e, idx, obj)
    take_target_templates(plan, target)
    rep["stayed"] = plan["stay"]
    if not rep["steps"] and not keep_head and src_exists(target):
        own = {int(m["address"], 16) for m in plan["move"]}
        order = [
            min(a)
            for kind, _sc, _tx, a in parse(REPO / target)
            if kind == "func" and min(a) in own
        ]
        if {m["file"] for m in plan["move"]} == {target} and order == sorted(order):
            rep["notes"].append("already one file in address order: nothing to write")
            return rep
    text, rest, problems = merge(plan, target, late=late)
    rep["notes"] += plan.get("notes", [])
    rep["problems"] += plan["problems"] + problems
    if rest.get(target):
        rep["problems"].append("%s keeps functions of other objects" % target)
    if rep["problems"]:
        return rep
    apply_step(target, text, rest, idx)
    rep["moved"] = len(plan["move"])
    return rep


def before_state(files, check):
    """address -> matched, for the functions of the files as they are now: the plain build's manifest when it has
    every annotated function of the file, else (with --check) daocheck now."""
    man = json.loads(PLAIN.read_text(encoding="utf-8")) if PLAIN.is_file() else {}
    before = {}
    for f in files:
        if not (REPO / f).is_file():
            continue
        have = {
            int(a, 16)
            for a in FUNC.findall(
                (REPO / f).read_text(encoding="utf-8", errors="replace")
            )
        }
        rows = {
            int(r["address"], 16): bool(r.get("match") or r.get("nonmatching"))
            for r in (man.get(f, {}).get("results") or [])
        }
        if have <= set(rows) or not check:
            before.update({a: ok for a, ok in rows.items() if a in have})
        else:  # a file written since the manifest was built (an earlier restore): check it as it is now
            r, _ = daocheck(f)
            before.update(r or {})
    return before


def restore(args, objects, idx):
    PENDING.clear()
    if bool(args.start) == bool(args.file):
        sys.exit("give 0xSTART or --file")
    idx0 = dict(idx)
    if args.file:
        f = canonical(args.file.replace("\\", "/"))
        if not (REPO / f).is_file():
            sys.exit("no file %s" % args.file)
        if args.name or args.end:
            sys.exit("--file names every unit itself (no --name, no --end)")
        found = [object_at(objects, a) for a, g in idx.items() if g == f and a < TEXT_X]
        if not found:
            sys.exit("%s has no annotated function" % f)
        if None in found:
            sys.exit("%s: functions outside every tu_map object" % f)
        jobs = [
            (o, None)
            for o in sorted({o[0]: o for o in found}.values(), key=lambda o: o[0])
        ]
    else:
        start = int(args.start, 16)
        hit = [o for o in objects if o[0] == start]
        if not hit:
            sys.exit("no tu_map object starts at %s" % args.start)
        s, e, obj = hit[0]
        if args.end:
            # one original object that tu_map cut in several (evidence in the caller's notes): its objects up to END
            e = int(args.end, 16)
            obj = dict(
                obj,
                keys=[
                    k for o in objects if s <= o[0] < e for k in o[2].get("keys", [])
                ],
                functions=[
                    x for o in objects if s <= o[0] < e for x in key_functions(o[2])
                ],
            )
        jobs = [((s, e, obj), args.name)]
    reps = []
    for ob, name in jobs:
        rep = restore_object(
            ob, idx, objects, name=name, late=args.late, keep_head=bool(args.end)
        )
        reps.append(rep)
        if rep["problems"]:
            break
    problems = [p for r in reps for p in r["problems"]]
    if not problems:
        # a file the merge only reflowed (blank lines, the unit's head comment) is not rewritten
        for f in [
            f for f, t in PENDING.items() if t is not None and (REPO / f).is_file()
        ]:
            if code_lines(PENDING[f]) == code_lines(read_disk(f)):
                del PENDING[f]
    files = {
        f: ("deleted" if t is None else "changed" if (REPO / f).is_file() else "new")
        for f, t in PENDING.items()
    }
    files = {
        f: k
        for f, k in files.items()
        if not (k == "deleted" and not (REPO / f).is_file())
    }
    made = sorted(f for f, k in files.items() if k == "new" and holding(f))
    if made:
        problems.append("would create holding files: %s" % made)
    report = (
        reps[0]
        if len(reps) == 1 and not args.file
        else dict(file=args.file, objects=reps)
    )
    report.update(files=dict(sorted(files.items())), problems=problems)
    if args.file and src_exists(canonical(args.file.replace("\\", "/"))):
        report["notes_file"] = "%s keeps functions (template code stays)" % args.file
    if problems or args.dry:
        print(json.dumps(report, indent=1))
        PENDING.clear()
        return 1 if problems else 0
    before = before_state(files, args.check)
    saved = {f: (REPO / f).read_bytes() for f in files if (REPO / f).is_file()}
    written = [f for f, t in PENDING.items() if t is not None]
    for f, t in PENDING.items():
        if t is None:
            if (REPO / f).is_file():
                (REPO / f).unlink()
        else:
            write(REPO / f, t)
    PENDING.clear()
    for f in written:
        clang_format(REPO / f)
    homes = {"0x%08X" % a: f for a, f in idx.items() if idx0.get(a) != f}
    if args.check:
        after, errs = {}, []
        for f in written:
            r, err = daocheck(f)
            if r is None:
                errs.append("%s: %s" % (f, err))
                continue
            after.update(r)
        lost = sorted(
            "0x%08X" % a for a, ok in before.items() if ok and not after.get(a, False)
        )
        gained = sorted(
            "0x%08X" % a for a, ok in after.items() if ok and not before.get(a, True)
        )
        report.update(
            lost=lost,
            gained=gained,
            errors=errs,
            checked=len(after),
            matched_before=sum(before.values()),
        )
        if (lost or errs) and args.revert_on_fail:
            for f in files:
                if f in saved:
                    (REPO / f).write_bytes(saved[f])
                elif (REPO / f).is_file():
                    (REPO / f).unlink()
            report["reverted"] = True
    if not report.get("reverted"):
        registries(homes)
    print(json.dumps(report, indent=1))
    return 1 if report.get("lost") or report.get("errors") else 0


def trial_one(s, e, o, idx, late, before):
    """Merge one object into a temporary file next to its target and check it; nothing else is written."""
    pl = plan_object(s, e, idx, o)
    res = dict(
        start=pl["start"],
        end=pl["end"],
        keys=pl["keys"][:3],
        late=late,
        moved=len(pl["move"]),
    )
    if not pl["move"]:
        return dict(res, status="nothing")
    target = choose_target(pl, (s, e, o), idx)
    take_target_templates(pl, target)
    res.update(target=target, moved=len(pl["move"]), files=len(pl["files"]))
    text, rest, probs = merge(pl, target, late=late)
    if pl["problems"] or probs:
        return dict(res, status="refused", problems=pl["problems"] + probs)
    tmp = (REPO / target).parent / (
        "__tu_trial_%08X%s.cpp" % (s, "_late" if late else "")
    )
    write(tmp, text)
    try:
        r, err = daocheck(tmp.relative_to(REPO).as_posix())
    finally:
        tmp.unlink()
    if r is None:
        codes = sorted(set(re.findall(r"error (C\d{4})", err)))
        first = next(
            (line for line in err.splitlines() if " error " in line),
            err.strip().splitlines()[-1:] or [""],
        )
        first = first if isinstance(first, str) else first[0]
        return dict(
            res,
            status="compile",
            codes=codes,
            notes=pl.get("notes", []),
            error=first.split(": ", 1)[-1][:300],
        )
    moved = {int(m["address"], 16) for m in pl["move"]}
    lost = sorted("0x%08X" % a for a in moved if before.get(a) and not r.get(a))
    return dict(
        res,
        status="lost" if lost else "ok",
        lost=lost,
        notes=pl.get("notes", []),
        matched=sum(1 for a in moved if r.get(a)),
        was=sum(1 for a in moved if before.get(a)),
    )


def trial(args, objects, idx):
    from concurrent.futures import ThreadPoolExecutor

    want = {int(x, 16) for x in args.starts}
    man = json.loads(PLAIN.read_text(encoding="utf-8"))
    before = {
        int(r["address"], 16): bool(r.get("match") or r.get("nonmatching"))
        for v in man.values()
        for r in (v.get("results") or [])
    }
    todo = []
    for s, e, o in objects:
        if want and s not in want:
            continue
        if s >= TEXT_X:
            continue
        fs = {idx[a] for a in idx if s <= a < e}
        if not want and (len(fs) < 2 or not all(engine(f) for f in fs)):
            continue
        todo.append((s, e, o))
    out = []

    def one(x):
        r = trial_one(*x, idx, False, before)
        if r["status"] in ("compile", "lost") and args.late:
            r2 = trial_one(*x, idx, True, before)
            if r2["status"] == "ok" or (
                r["status"] == "compile" and r2["status"] == "lost"
            ):
                r2["top"] = {
                    k: r[k] for k in ("status", "codes", "error", "lost") if k in r
                }
                return r2
        return r

    with ThreadPoolExecutor(args.jobs) as ex:
        for k, r in enumerate(ex.map(one, todo)):
            out.append(r)
            print(
                "%4d/%d %s %s %s"
                % (
                    k + 1,
                    len(todo),
                    r["start"],
                    r["status"],
                    r.get("error") or r.get("lost") or r.get("problems") or "",
                ),
                flush=True,
            )
    Path(args.json).write_text(json.dumps(out, indent=1), encoding="utf-8")
    c = collections.Counter(r["status"] for r in out)
    print(
        dict(c),
        "functions in ok objects: %d"
        % sum(r["moved"] for r in out if r["status"] == "ok"),
    )
    return 0


def main():
    ap = argparse.ArgumentParser(
        description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter
    )
    sub = ap.add_subparsers(dest="cmd", required=True)
    p = sub.add_parser("plan")
    p.add_argument("starts", nargs="*")
    p.add_argument(
        "--all",
        action="store_true",
        help="every engine object with functions in several files",
    )
    p.add_argument("--json")
    r = sub.add_parser("restore")
    r.add_argument("start", nargs="?")
    r.add_argument(
        "--file",
        help="restore every object with functions in this src file (it dissolves)",
    )
    r.add_argument("--name", help="repo-relative path of the restored file")
    r.add_argument(
        "--end", help="the object's end, when tu_map cut one original object in several"
    )
    r.add_argument("--check", action="store_true")
    r.add_argument("--revert-on-fail", action="store_true")
    r.add_argument("--dry", action="store_true")
    r.add_argument(
        "--late",
        action="store_true",
        help="the later files' preambles before their first function",
    )
    t = sub.add_parser(
        "trial",
        help="merge each object into a temporary file and check it (writes nothing else)",
    )
    t.add_argument("starts", nargs="*")
    t.add_argument("--jobs", type=int, default=12)
    t.add_argument(
        "--late",
        action="store_true",
        help="retry a failing object with --late preambles",
    )
    t.add_argument("--json", default=str(REPO / "build" / "tu" / "restore-trial.json"))
    args = ap.parse_args()
    objects, idx = load_objects(), src_index()
    if args.cmd == "trial":
        return trial(args, objects, idx)
    if args.cmd == "restore":
        return restore(args, objects, idx)
    want = {int(x, 16) for x in args.starts}
    out = []
    for s, e, o in objects:
        if want and s not in want:
            continue
        if s >= TEXT_X:
            continue
        fs = {idx[a] for a in idx if s <= a < e}
        if not want and (len(fs) < 2 or not all(engine(f) for f in fs)):
            continue
        pl = plan_object(s, e, idx, o)
        if pl["move"]:
            pl["target"] = choose_target(pl, (s, e, o), idx)
            take_target_templates(pl, pl["target"])
            _, _, probs = merge(pl, pl["target"])
            pl["problems"] += probs
        pl.pop("pieces")
        out.append(pl)
        if not args.json:
            print(
                "%s..%s %s: %d move, %d stay, files %s%s"
                % (
                    pl["start"],
                    pl["end"],
                    ",".join(pl["keys"][:3]),
                    len(pl["move"]),
                    len(pl["stay"]),
                    ", ".join(
                        "%s(%d/%d)" % (x["file"], x["moving"], x["file_functions"])
                        for x in pl["files"]
                    ),
                    ("\n    " + "\n    ".join(pl["problems"]))
                    if pl["problems"]
                    else "",
                )
            )
    if args.json:
        Path(args.json).write_text(json.dumps(out, indent=1), encoding="utf-8")
        print(
            "%d objects, %d with problems"
            % (len(out), sum(1 for x in out if x["problems"]))
        )
    return 0


if __name__ == "__main__":
    sys.exit(main())
