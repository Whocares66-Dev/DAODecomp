#!/usr/bin/env python3
"""Adopt verified class headers in matched files: replace a file's stand-in copy of a consolidated class with
`#include` of its header, with clang finding the duplicates, and keep the change only if the file still matches.

usage: python tools/adopt.py <Class> [--limit N] [--dry]      every matched file declaring a stand-in of <Class>
       python tools/adopt.py --all [--min-files 5]             classes with the most stand-in copies first

Per file: add the header's #include at the top and delete the file's own definition of the class; compile with
MSVC (fast, and the compiler that matters); every redefinition error (C2011 ...) names a declaration the header now
provides: delete it; repeat until none (a stand-in of the header's own dependencies, e.g. std::wstring, goes the
same way). (libclang was tried first: 100 s a parse with <windows.h>.) Then
tools/daocheck.py: a MATCH keeps the edit (staged in git), anything else restores the file. One line per file in
build/consolidate/adopt.jsonl.
"""

import argparse
import collections
import datetime
import json
import re
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import daodb  # noqa: E402

REPO = daodb.REPO
LOG = REPO / "build" / "consolidate" / "adopt.jsonl"
LOW = getattr(subprocess, "BELOW_NORMAL_PRIORITY_CLASS", 0)
_STATE = {
    "retry": ""
}  # --retry-before ISO: failed attempts older than this are tried again (after a fix to this tool)


def matches(path):
    r = subprocess.run(
        [sys.executable, str(REPO / "tools" / "daocheck.py"), str(path), "--json"],
        cwd=REPO,
        capture_output=True,
        text=True,
        timeout=600,
        creationflags=LOW,
        check=False,
    )
    try:
        res = json.loads(r.stdout[r.stdout.index("[") :])
    except ValueError:
        return False
    return bool(res) and all(x.get("match") for x in res)


def insert_include(text, header):
    line = '#include "%s"  // verified class header (tools/adopt.py)\n' % header
    if line.strip() in text:
        return text
    lines = text.splitlines(keepends=True)
    at = 0
    for i, ln in enumerate(
        lines
    ):  # after the leading comments, // FLAGS: and existing #includes
        s = ln.strip()
        if s.startswith(("//", "#include", "#pragma")) or not s:
            if s.startswith("#include"):
                at = i + 1
            continue
        break
    if at == 0:
        at = next(
            (
                i
                for i, ln in enumerate(lines)
                if not ln.strip().startswith("//") and ln.strip()
            ),
            0,
        )
    lines.insert(at, line)
    return "".join(lines)


def redefinitions(path):
    """[(start, end)] byte spans in path of declarations clang calls redefinitions (the second, file-local copy)."""
    import rename

    ci, tu = rename.parse(path)
    me = Path(path).resolve()
    spans = []
    for d in tu.diagnostics:
        if d.severity < 3 or "redefinition" not in d.spelling:
            continue
        loc = d.location
        if loc.file is None or Path(loc.file.name).resolve() != me:
            continue
        off = loc.offset
        best = None
        for c in tu.cursor.walk_preorder():
            if c.location.file is None or Path(c.location.file.name).resolve() != me:
                continue
            if (
                c.kind.name
                in (
                    "CLASS_DECL",
                    "STRUCT_DECL",
                    "UNION_DECL",
                    "ENUM_DECL",
                    "TYPEDEF_DECL",
                    "CLASS_TEMPLATE",
                    "FUNCTION_DECL",
                    "CXX_METHOD",
                    "VAR_DECL",
                )
                and c.extent.start.offset <= off <= c.extent.end.offset
            ):
                if best is None or (c.extent.end.offset - c.extent.start.offset) < (
                    best[1] - best[0]
                ):
                    if (
                        c.kind.name not in ("FUNCTION_DECL", "CXX_METHOD")
                        or not c.is_definition()
                    ):
                        best = (c.extent.start.offset, c.extent.end.offset)
        if best:
            spans.append(best)
    return sorted(set(spans))


# ---------- compiler-guided removal (MSVC: fast, and the compiler that matters) ----------

REDEF = re.compile(
    r"\((\d+)\) : error (C2011|C2084|C2086|C2371|C2374|C2953|C2995): \'([^\']+)\'"
)


def _block_end(text, i):
    """Index just past the declaration starting at i: through its matching } and a trailing ;, or through a ;."""
    j = i
    depth = 0
    while j < len(text):
        ch = text[j]
        if ch == "{":
            depth += 1
        elif ch == "}":
            depth -= 1
            if depth == 0:
                j += 1
                while j < len(text) and text[j] in " \t":
                    j += 1
                if j < len(text) and text[j] == ";":
                    j += 1
                return j
        elif ch == ";" and depth == 0:
            return j + 1
        j += 1
    return j


def class_blocks(text, name):
    """(start, end) of every definition of class/struct/union `name` (last component) in text, not forward
    declarations."""
    short = re.escape(name.split("::")[-1])
    out = []
    for m in re.finditer(
        r"(?:template\s*<[^{};]*>\s*)?\b(?:class|struct|union)\s+%s\b[^;{()]*\{"
        % short,
        text,
    ):
        start = text.rfind("\n", 0, m.start()) + 1
        if text[start : m.start()].strip():
            start = m.start()
        out.append((start, _block_end(text, m.start())))
    return out


def decl_at_line(text, line_no, name):
    """(start, end) of the declaration of `name` that the compiler reports at 1-based line line_no: the nearest line
    at or above it (up to 12) that declares `name` (class/struct/union/enum Name, or a typedef ending in Name), with a
    `template<...>` line just above it; None when there is none (a preprocessor line is never removed)."""
    lines = text.split("\n")
    starts, pos = [], 0
    for line in lines:
        starts.append(pos)
        pos += len(line) + 1
    short = re.escape(name.split("::")[-1].split("<")[0])
    decl = re.compile(
        r"^\s*(?:template\s*<[^>]*>\s*)?(?:class|struct|union|enum)\s+%s\b(?!\s*;)|"
        r"^\s*typedef\b.*\b%s\s*;" % (short, short)
    )
    for k in range(min(line_no - 1, len(lines) - 1), max(-1, line_no - 14), -1):
        if lines[k].lstrip().startswith("#"):
            continue
        if decl.search(lines[k]):
            start = starts[k]
            if (
                k > 0
                and re.match(r"^\s*template\s*<", lines[k - 1])
                and not lines[k - 1].rstrip().endswith((";", "}"))
            ):
                start = starts[k - 1]
            return start, _block_end(text, starts[k])
    return None


def compile_errors(path):
    import daocheck

    work = (
        REPO / "build" / "out" / "tmp" / ("adopt-%d" % (abs(hash(str(path))) % 10**8))
    )
    work.mkdir(parents=True, exist_ok=True)
    code, out, _, _ = daocheck.compile_unit(
        Path(path), daocheck.DEFAULT_FLAGS.split(), work
    )
    return code, out


def adopt_file(path, header, cls, dry=False):
    path = Path(path)
    orig = path.read_bytes()
    text = orig.decode("latin-1")
    work = insert_include(text, header)
    removed = 0
    for st, en in sorted(
        class_blocks(work, cls), reverse=True
    ):  # the file's own copy of the class
        work = work[:st] + work[en:]
        removed += 1
    path.write_bytes(work.encode("latin-1"))
    for _ in range(8):  # what the header now provides twice: the compiler names it
        code, out = compile_errors(path)
        hits = [(int(ln), n) for ln, _, n in REDEF.findall(out)]
        if code == 0 or not hits:
            break
        spans = {decl_at_line(work, ln, n) for ln, n in hits}
        spans = sorted({s for s in spans if s}, reverse=True)
        if not spans:
            break
        for st, en in spans:
            work = work[:st] + work[en:]
            removed += 1
        path.write_bytes(work.encode("latin-1"))
    ok = removed > 0 and matches(path)
    if not ok or dry:
        path.write_bytes(orig)
    else:
        subprocess.run(
            ["git", "add", str(path)], cwd=REPO, capture_output=True, check=False
        )
    return dict(
        file=path.relative_to(REPO).as_posix(),
        header=header,
        removed=removed,
        adopted=ok and not dry,
        ok=ok,
    )


def files_with(cls):
    """Files declaring a stand-in of exactly this class (its qualified name: classdb.lookup_class falls back to the
    bare name, and many unrelated classes are called Entry or Node)."""
    import classdb

    idx = classdb.build()
    return [
        rel
        for rel, _ in idx["classes"].get(cls, [])
        if rel.startswith("src/")
        and not rel.endswith("/" + cls.split("::")[-1] + ".cpp")
    ]


def adopt_class(cls, limit=None, dry=False):
    import packet_extras

    heads = packet_extras.verified_headers(daodb)
    if cls not in heads:
        print("%s: no verified header" % cls)
        return collections.Counter()
    header = heads[cls].replace("\\", "/")
    tried = set()
    if LOG.exists():
        for line in LOG.read_text(encoding="utf-8").splitlines():
            try:
                r = json.loads(line)
                if (
                    r.get("ok")
                    or not _STATE["retry"]
                    or r.get("when", "") >= _STATE["retry"]
                ):
                    tried.add((r.get("class"), r.get("file")))
            except ValueError:
                pass
    todo = [f for f in files_with(cls) if (cls, f) not in tried]
    todo = todo[:limit] if limit else todo
    n = collections.Counter()
    LOG.parent.mkdir(parents=True, exist_ok=True)
    for rel in todo:
        p = REPO / rel
        if not p.exists():
            continue
        try:
            from source_jobs import filing_lock

            with filing_lock(REPO):
                if not p.exists():
                    continue
                rec = adopt_file(p, header, cls, dry)
        except Exception as e:  # noqa: BLE001  (the file is restored by adopt_file only on its own path)
            rec = dict(file=rel, header=header, error=repr(e)[:200], ok=False)
        rec.update(
            {
                "class": cls,
                "when": datetime.datetime.now().isoformat(timespec="seconds"),
            }
        )
        with open(LOG, "a", encoding="utf-8") as f:
            f.write(json.dumps(rec) + "\n")
        n["adopted" if rec.get("ok") else "kept as it was"] += 1
    print("%s: %d files: %s" % (cls, len(todo), dict(n)), flush=True)
    return n


def main():
    ap = argparse.ArgumentParser(
        description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter
    )
    ap.add_argument("cls", nargs="?")
    ap.add_argument("--all", action="store_true")
    ap.add_argument("--min-files", type=int, default=5)
    ap.add_argument("--limit", type=int)
    ap.add_argument("--dry", action="store_true")
    ap.add_argument(
        "--retry-before",
        help="retry failed attempts made before this time (after a fix to this tool)",
    )
    a = ap.parse_args()
    _STATE["retry"] = a.retry_before or ""
    # one adoption run at a time: two editing the same file would corrupt it
    lock = REPO / "build" / "consolidate" / "adopt.lock"
    try:
        import os
        import psutil

        if lock.exists() and psutil.pid_exists(int(lock.read_text().strip() or 0)):
            print(
                "another adoption run is active (pid %s): not starting"
                % lock.read_text().strip()
            )
            return 0
        lock.write_text(str(os.getpid()))
    except (ImportError, ValueError):
        pass
    if a.cls:
        adopt_class(a.cls, a.limit, a.dry)
        return 0
    import classdb
    import packet_extras

    idx = classdb.build()
    heads = packet_extras.verified_headers(daodb)
    order = sorted(
        (
            (len([r for r, _ in idx["classes"].get(c, []) if r.startswith("src/")]), c)
            for c in heads
        ),
        reverse=True,
    )
    for n, c in order:
        if n >= a.min_files:
            adopt_class(c, a.limit, a.dry)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
