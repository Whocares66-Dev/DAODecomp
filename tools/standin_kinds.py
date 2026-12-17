"""Stand-ins the stand-in check of tools/lint.py (workgraph.DIRTY: std machinery, private class copies) does not see,
counted per file and kind. tools/lint.py --strict fails when a kind's total grows past dev/stand-in-baseline.json;
`tools/lint.py --standin-tsv FILE` lists them for the owners.

  fake overload       a second declaration of a function the exe has once: two decorated names of one qualified
                      name bound to one exe address (tools/link/name_splits.py's 'two declarations' rows); the files
                      of the names fewer files use
  placeholder         a placeholder used as if real: a member access or call to an unkNN / padNN / field_NN / FUN_
                      member, a class or struct named FUN_..., a `void *operator=(void *)`, a call to a Stub:: fold
                      name
  class copy          a class a src/ file defines that is a shared class, the standard library's, or a placeholder
                      name (tools/accept.py's standins rule), in every src/ file, the legacy and leftover ones
                      (0x*.cpp, *_block_*, *_Rest*) too; the Fesl names below are counted there, not here
  unmarked warning hack  a function a `#pragma warning(disable : 4716/4715/4033)` lets fall off its end without a return
                      (whatever EAX holds is the result) with no `// HACK(<address>)` marker and dev/hack-matches.tsv
                      row (missing_returns)
  Fesl stand-in       a made-up Fesl class name (FeslUnknown_<address>, Fesl<hex digits><Name> such as Fesl43CNode,
                      FeslBase / FeslDerived): distinct names per file, definitions and uses
  fnptr cast          function-pointer cast hacks in comment-stripped code: member-fn-ptr reinterpret_cast
                      (`->*reinterpret_cast<`, `.*reinterpret_cast<`), raw vtable-slot `*reinterpret_cast<void***>`,
                      inline fn-ptr `reinterpret_cast<...(*...)>`, typedef/call fn-ptr `reinterpret_cast<...>(...)(`,
                      and C-style fn-ptr casts `(ret (*)(args))expr`
  duplicate local type  a type name defined in two or more .cpp files (a private copy of one type), or a .cpp type
                      whose name is a type an include/ header defines: one item per defining file
  local overlay type  a type a .cpp defines and then uses through a pointer cast (`(T *)p`, `reinterpret_cast<T *>`)
                      to view another object's memory: one item per type and file
                      (both local type kinds skip the file's types dev/original-local-types.tsv lists for that kind:
                      the original's own file-private types, each row with its exe evidence; a row without evidence
                      exempts nothing)
  frame-layout struct, slot union, bound temporary
                      locals grouped into one object (or one union slot, or a reference-bound temporary) to pin the
                      stack frame instead of being written as the function's own locals (tools/frame_kinds.py);
                      dev/original-local-types.tsv rows of these kinds exempt the original's own record types
  forced barrier, forced volatile
                      a compiler barrier call, or a `volatile` that is not the original's own (atomics, Interlocked
                      operands, SDK thread state: tools/forced_kinds.py), forcing a load, store or order
  duplicate definition  a qualified function whose body two or more src/ .cpp files define (a private copy of
                      a member or template body the original defined once): one item per defining file and name
                      (tools/dup_definitions.py)
  reinterpret_cast    all remaining `reinterpret_cast<` occurrences not already counted under `fnptr cast` (disjoint
                      from `fnptr cast` so expressions are not double-counted)
"""

import json
import re
import sys
from collections import Counter, defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "link"))
import accept  # noqa: E402
import classdb  # noqa: E402
import dup_definitions  # noqa: E402
import forced_kinds  # noqa: E402
import frame_kinds  # noqa: E402
import name_splits  # noqa: E402
import nonmatching  # noqa: E402

BASELINE = ROOT / "dev" / "stand-in-baseline.json"
ORIGINAL_LOCAL_TYPES = ROOT / "dev" / "original-local-types.tsv"
KINDS = (
    "fake overload",
    "placeholder",
    "class copy",
    "Fesl stand-in",
    "unmarked warning hack",
    "fnptr cast",
    "reinterpret_cast",
    "duplicate local type",
    "local overlay type",
    "frame-layout struct",
    "slot union",
    "bound temporary",
    "forced barrier",
    "forced volatile",
    "forced noinline",
    "forced inline",
    "slot placement",
    "explicit constructor call",
    "dead branch",
    "duplicate definition",
)

FESL = re.compile(
    r"\bFesl(?:Unknown_[0-9A-Fa-f]{6,8}|(?=[0-9A-F]*\d)[0-9A-F]{3,}[A-Za-z]\w*|Base|Derived)\b"
)
PLACEHOLDERS = (
    (
        "member",
        re.compile(
            r"(?:->|\.)\s*(unk_?[0-9A-Fa-f]+|pad_?[0-9A-Fa-f]*|field_?[0-9A-Fa-f]+|FUN_[0-9A-Fa-f]{6,8})\b"
        ),
    ),
    ("FUN_ class", re.compile(r"\b(?:class|struct)\s+(\w*FUN_[0-9A-Fa-f]{6,8}\w*)")),
    ("operator=(void *)", re.compile(r"(void\s*\*\s*operator\s*=\s*\(\s*void\s*\*)")),
    ("Stub:: call", re.compile(r"\b(Stub::\w+)\s*\(")),
)
FNPTR_CAST = re.compile(
    r"(?P<member_fnptr>(?:->\*|\.\*)\s*reinterpret_cast\s*<)"
    r"|(?P<vtable_voidppp>\*\s*reinterpret_cast\s*<\s*void\s*\*\*\*\s*>)"
    r"|(?P<inline_fnptr>\breinterpret_cast\s*<[^>]*\(\s*(?:__cdecl|__stdcall|__thiscall|__fastcall)?\s*\*)"
    r"|(?P<call_fnptr>\breinterpret_cast\s*<[^>]+>\s*\([^)]*\)\s*\()"
    r"|(?P<c_fnptr>\([^(),;{}]*\(\s*(?:__cdecl|__stdcall|__thiscall|__fastcall)?\s*(?:[A-Za-z0-9_:]+::)?\*\s*\)\s*\([^()]*\)\s*\)(?=\s*[^;,{}]))"
)
REINTERPRET_CAST = re.compile(
    r"\breinterpret_cast\s*<"
    r"|\bstatic_cast\s*<(?:[^<>]|<[^<>]*>)+\>\s*\(\s*static_cast\s*<\s*(?:const\s+)?void\s*\*?\s*>"
)


def code_files():
    for base in ("include", "src"):
        for p in sorted((ROOT / base).rglob("*")):
            if p.suffix.lower() in (".h", ".hpp", ".cpp", ".c"):
                yield p


PRAGMA_WARN = re.compile(r"#\s*pragma\s+warning\s*\(([^)]*)\)")
PRAGMA_ACTION = re.compile(
    r"\b(disable|default|error|once|suppress|[1-4])\s*:\s*([0-9\s]+)"
)
WARNING_CODES = re.compile(r"\b(4716|4715|4033)\b")
ANNOT = re.compile(r"//\s*FUNCTION:\s*(?:DAO\s+)?(0x[0-9A-Fa-f]+)")
SIGNATURE = re.compile(r"\s*((?:[\w:<>,*&\s]|\([^)]*\))*?)([~\w:<>]+)\s*\(")
SPECIFIERS = re.compile(
    r"\b(?:inline|static|virtual|__forceinline|__cdecl|__stdcall|__thiscall|__fastcall|"
    r'__declspec\([^)]*\)|template\s*<[^>]*>)\s*|extern\s+"C"\s*'
)
GOTO_LABELS = re.compile(r"^(?:[A-Za-z_]\w*\s*:\s*)+")


def _disabled_spans(code):
    """[(start, end)] byte spans of code where warning 4716, 4715 or 4033 is disabled,
    tracking `#pragma warning(push)` / `pop` nesting and `disable` / `default` / `error` / level changes."""
    stack, active, spans, start = [], set(), [], None
    for m in PRAGMA_WARN.finditer(code):
        arg = m.group(1).strip()
        if re.fullmatch(r"push(?:\s*,\s*\d+)?", arg):
            stack.append(set(active))
        elif arg == "pop":
            active = stack.pop() if stack else set()
        else:
            for part in PRAGMA_ACTION.finditer(arg):
                action, nums = part.group(1), set(WARNING_CODES.findall(part.group(2)))
                if not nums:
                    continue
                if action == "disable":
                    active |= nums
                elif action in ("default", "error", "1", "2", "3", "4"):
                    active -= nums
        if active and start is None:
            start = m.end()
        elif not active and start is not None:
            spans.append((start, m.start()))
            start = None
    if start is not None:
        spans.append((start, len(code)))
    return spans


def missing_returns(text, registry=None):
    """[(address, name, closing-brace line, marked)] of the annotated functions a `#pragma warning(disable : 4716 / 4715
    / 4033)` covers (respecting `push`/`pop` nesting and `default`/`error` re-enables) that return a value and do not
    end with a return or throw statement: the warning silenced so that the function falls off its end with whatever EAX
    holds, a hack. marked: a `// HACK(<address>)` marker for it in the text and its row in dev/hack-matches.tsv."""
    if "pragma" not in text or not WARNING_CODES.search(text):
        return []
    code = classdb.strip(text)
    rows = registry if registry is not None else nonmatching.hack_registry()[0]
    marks = nonmatching.hack_markers(text)
    out, seen = [], set()
    for span_start, span_end in _disabled_spans(code):
        for f in ANNOT.finditer(text, span_start, span_end):
            addr = int(f.group(1), 16)
            if addr in seen:
                continue
            brace = code.find("{", f.end())
            if brace < 0:
                continue
            head = code[f.end() : brace]
            if (
                ";" in head
            ):  # a declaration-only annotation (a COMDAT the compiler makes)
                continue
            sig = SIGNATURE.match(head)
            if not sig:
                continue
            ret = SPECIFIERS.sub("", sig.group(1)).strip()
            name = sig.group(2)
            if not ret or ret == "void" or "~" in name:
                continue  # a constructor, destructor or void function
            depth, i = 0, brace
            while i < len(code):
                if code[i] == "{":
                    depth += 1
                elif code[i] == "}":
                    depth -= 1
                    if depth == 0:
                        break
                i += 1
            body = code[brace + 1 : i].rstrip()
            last = (
                re.split(r"[;{}]", body[:-1])[-1].strip() if body.endswith(";") else ""
            )
            last = GOTO_LABELS.sub("", last)
            if re.match(r"(?:return|throw)\b", last):
                continue
            seen.add(addr)
            out.append(
                (addr, name, text.count("\n", 0, i) + 1, addr in marks and addr in rows)
            )
    return out


def census(splits=name_splits.OUTPUT):
    """{kind: {file: [items]}}. The fake overloads need the measuring link's name_splits.json (None when absent)."""
    out = {k: defaultdict(list) for k in KINDS}
    hack_rows = nonmatching.hack_registry()[0]
    original = original_local_types()
    for p in code_files():
        rel = p.relative_to(ROOT).as_posix()
        text = p.read_text(encoding="utf-8", errors="replace")
        code = classdb.strip(text)
        fesl = sorted(set(FESL.findall(code)))
        out["Fesl stand-in"][rel] += fesl
        for what, rx in PLACEHOLDERS:
            out["placeholder"][rel] += ["%s %s" % (what, m) for m in rx.findall(code)]
        if rel.startswith("src/") and p.suffix.lower() == ".cpp":
            out["class copy"][rel] += [
                n for n in accept.standins(text) if not FESL.search(n)
            ]
        out["unmarked warning hack"][rel] += [
            "0x%08X %s" % (a, n)
            for a, n, _l, marked in missing_returns(text, hack_rows)
            if not marked
        ]
        fnptr_spans = []
        for m in FNPTR_CAST.finditer(code):
            fnptr_spans.append((m.start(), m.end()))
            out["fnptr cast"][rel].append(m.lastgroup)
        for rm in REINTERPRET_CAST.finditer(code):
            pos = rm.start()
            if not any(lo <= pos < hi for lo, hi in fnptr_spans):
                out["reinterpret_cast"][rel].append("reinterpret_cast")
        for k, items in frame_kinds.check_file(text, rel).items():
            out[k][rel] += [i for i in items if (rel, _frame_type(i), k) not in original]
        for k, items in forced_kinds.check_file(text, rel).items():
            out[k][rel] += items
    cpp = {}
    for p in code_files():
        if p.suffix.lower() == ".cpp" and p.relative_to(ROOT).as_posix().startswith("src/"):
            cpp[p.relative_to(ROOT).as_posix()] = p.read_text(
                encoding="utf-8", errors="replace"
            )
    for k, d in local_type_kinds(cpp).items():
        out[k].update(d)
    for rel, names in dup_definitions.duplicates(cpp).items():
        out["duplicate definition"][rel] += names
    fake = name_splits.fake_overloads(splits)
    if fake is None:
        out["fake overload"] = None
    else:
        for rel, items in fake.items():
            out["fake overload"][rel] += items
    return {
        k: ({f: v for f, v in d.items() if v} if d is not None else None)
        for k, d in out.items()
    }


def _frame_type(item):
    """The type name of a frame_kinds item `file:line Name vars`."""
    parts = item.split(" ")
    return parts[1] if len(parts) > 1 else ""


# an out-of-class definition `struct Outer::Name {` / `struct Outer::Name : Base {`
OUT_OF_CLASS = re.compile(r"\b(?:struct|class|union)\s+((?:\w+::)+\w+)\s*(?:\{|:(?!:))")


def local_types(text):
    """[qualified name] of every class, struct or union the .cpp text defines (inside functions too)."""
    import header_spans

    return [n for n, _, _ in header_spans.class_spans(text)]


def _header_types():
    import header_spans

    names = set()
    for p in (ROOT / "include").rglob("*.h"):
        names.update(
            n.split("::")[-1]
            for n, _, _ in header_spans.class_spans(
                p.read_text(encoding="utf-8", errors="replace")
            )
        )
    return names


def original_local_types(path=ORIGINAL_LOCAL_TYPES):
    """{(file, type, kind)} of the rows of dev/original-local-types.tsv (file, type, kind, evidence) that carry
    evidence: the original's own file-private types (a C module's state, a helper local to one function, a record of
    an external format), which the local type kinds do not count."""
    if not Path(path).exists():
        return set()
    rows = set()
    for line in Path(path).read_text(encoding="utf-8").splitlines()[1:]:
        cols = line.split("	")
        if len(cols) >= 4 and cols[3].strip():
            rows.add((cols[0].strip(), cols[1].strip(), cols[2].strip()))
    return rows


def local_type_kinds(texts, original=None):
    """{kind: {file: [items]}} for 'duplicate local type' and 'local overlay type'; texts = {rel: .cpp text}.
    original: the exempt {(file, type, kind)} (default: original_local_types())."""
    if original is None:
        original = original_local_types()
    defs = {rel: sorted(set(local_types(t))) for rel, t in texts.items()}
    # `struct Outer::Name {` completes the nested type Outer declares (`struct Name;` in its header): a definition,
    # not a copy of another class, so it is compared by its qualified name instead of its last part
    completed = {rel: set(OUT_OF_CLASS.findall(classdb.strip(t))) for rel, t in texts.items()}

    def key(rel, n):
        done = any(n == q or n.endswith("::" + q) for q in completed[rel])
        return n if done else n.split("::")[-1]

    where = defaultdict(set)
    for rel, names in defs.items():
        for n in names:
            where[key(rel, n)].add(rel)
    header = _header_types()
    out = {k: defaultdict(list) for k in ("duplicate local type", "local overlay type")}
    for rel, names in defs.items():
        code = classdb.strip(texts[rel])
        keys = {key(rel, n) for n in names}
        for k in sorted(keys):
            short = k.split("::")[-1]
            if (len(where[k]) > 1 or ("::" not in k and k in header)) and (
                rel,
                short,
                "duplicate local type",
            ) not in original:
                out["duplicate local type"][rel].append(short)
        for short in sorted({k.split("::")[-1] for k in keys}):
            cast = re.compile(
                r"\(\s*(?:const\s+)?(?:struct\s+|class\s+)?(?:\w+::)*%s\s*\*+\s*\)"
                r"|\breinterpret_cast\s*<\s*(?:const\s+)?(?:\w+::)*%s\s*\*" % (short, short)
            )
            if cast.search(code) and (rel, short, "local overlay type") not in original:
                out["local overlay type"][rel].append(short)
    return out


def totals(c):
    return {
        k: (sum(len(v) for v in d.values()) if d is not None else None)
        for k, d in c.items()
    }


def gate(c):
    """(ok, message): ok False when a kind's total grew past the baseline, None when there is no baseline."""
    cur = totals(c)
    msg = ", ".join("%s %s" % (k, "?" if v is None else v) for k, v in cur.items())
    if not BASELINE.exists():
        return None, msg + " (no %s)" % BASELINE.relative_to(ROOT).as_posix()
    base = json.loads(BASELINE.read_text(encoding="utf-8"))
    worse = [
        "%s %d > %d" % (k, v, base[k])
        for k, v in cur.items()
        if v is not None and k in base and v > base[k]
    ]
    return (
        (False, msg + ": grew: " + "; ".join(worse))
        if worse
        else (
            True,
            msg
            + " (baseline %s)"
            % ", ".join("%d" % base[k] if k in base else "-" for k in KINDS),
        )
    )


def update(c, force=False):
    """Lower the baseline to the current totals (refused when one grew, unless force). Returns the message."""
    cur = totals(c)
    if any(v is None for v in cur.values()):
        return "not written: a count is unknown (run tools/link/measure_link.py plain first)"
    if BASELINE.exists() and not force:
        base = json.loads(BASELINE.read_text(encoding="utf-8"))
        worse = [k for k, v in cur.items() if k in base and v > base[k]]
        if worse:
            return "not written: grew: %s (--force to accept)" % ", ".join(worse)
    BASELINE.write_text(json.dumps(cur, indent=1) + "\n", encoding="utf-8")
    return "written: %s" % json.dumps(cur)


def write_tsv(c, path):
    """kind, file, count, items (one row a file)."""
    lines = ["kind\tfile\tcount\titems"]
    for k in KINDS:
        for rel, items in sorted((c.get(k) or {}).items()):
            shown = ", ".join(
                "%s x%d" % (i, n) if n > 1 else i
                for i, n in Counter(items).most_common()
            )
            lines.append("%s\t%s\t%d\t%s" % (k, rel, len(items), shown))
    Path(path).write_text("\n".join(lines) + "\n", encoding="utf-8")
    return len(lines) - 1
