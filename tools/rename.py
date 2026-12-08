"""Semantic rename inside one of our files (like clangd / rust-analyzer rename), so a name-only fix needs no agent.

usage:
  python tools/rename.py <file> --from CCArea::DeleteObjectById --to CCArea::RemoveObjectById [--dry]
  python tools/rename.py <file> --auto            # apply daocheck's "rename your declaration to X" hints
  python tools/rename.py --survey [N] [--glob 'src/World/*.cpp']   # how many files clang parses cleanly

How: libclang (the `libclang` pip package's cindex.py, pointed at C:\\Program Files\\LLVM\\bin\\libclang.dll) parses the file
like MSVC 2005 (-fms-compatibility ...). Every cursor whose referenced declaration has the qualified name --from, and
every declaration with it, is a reference; the identifier token at the cursor's location is rewritten. Renaming a class
also renames its constructors, destructors and constructor calls. Qualified names of the same depth may differ in
several components (namespace Foo -> Bar, class A -> B, method f -> g): each differing component is renamed as the
symbol it names. A different depth, or a rename that would move a symbol (member -> free function, other class), is
structural: refused. A file whose error diagnostics touch the symbol is refused rather than guessed at.
`// FUNCTION: 0x... Name` annotation names are renamed too. Afterwards daocheck runs; a file that matched before and
does not now is restored. Exit code 0 on MATCH, 1 otherwise.

Limits: a template member whose body is only parsed on instantiation (-fdelayed-template-parsing) may be missed;
leftover identifiers equal to the old name are listed as warnings. Overloads share a name and are renamed together.
"""

import argparse
import glob as globmod
import json
import re
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import daocheck  # noqa: E402
import daodb  # noqa: E402

LIBCLANG = r"C:\Program Files\LLVM\bin\libclang.dll"
IDENT = re.compile(rb"[A-Za-z_]\w*")


class Refuse(Exception):
    pass


def cindex():
    try:
        from clang import cindex as ci
    except ImportError as exc:
        raise SystemExit(
            "needs the libclang python bindings: pip install libclang  (cindex.py; the DLL is LLVM's)"
        ) from exc
    if not ci.Config.loaded:
        ci.Config.set_library_file(LIBCLANG)
    return ci


def clang_args():
    inc = (
        [
            daodb.REPO / "include",
            daocheck.MSVC / "VC" / "INCLUDE",
            daocheck.MSVC / "SDK" / "Include",
        ]
        + daocheck.PHYSX_INCLUDE
        + daocheck.THIRD_PARTY_INCLUDE
    )
    args = [
        "--target=i686-pc-windows-msvc",
        "-fms-compatibility",
        "-fms-extensions",
        "-fms-compatibility-version=14.00",
        "-fdelayed-template-parsing",
        "-x",
        "c++",
        "-w",
        "-ferror-limit=0",
        "-fno-spell-checking",
    ]
    for p in inc:
        args += ["-isystem", str(p)]
    return args


def parse(path):
    ci = cindex()
    tu = ci.Index.create().parse(str(path), args=clang_args())
    return ci, tu


def diagnostics(ci, tu, path):
    """[(line, severity, text)] for errors; each carries the line in `path` (or 0 for another file)."""
    out = []
    me = Path(path).resolve()
    for d in tu.diagnostics:
        if d.severity < ci.Diagnostic.Error:
            continue
        f = d.location.file
        mine = f is not None and Path(f.name).resolve() == me
        out.append(
            (
                d.location.line if mine else 0,
                d.severity,
                d.spelling,
                None if mine else (f.name if f else None),
            )
        )
    return out


def qualified(ci, c):
    parts = []
    while c is not None and c.kind != ci.CursorKind.TRANSLATION_UNIT:
        k = c.kind
        if k in (ci.CursorKind.LINKAGE_SPEC,):
            c = c.semantic_parent
            continue
        parts.append(c.spelling)
        c = c.semantic_parent
    return "::".join(reversed(parts))


def split_q(q):
    """'A::B<int>::c' -> ['A', 'B<int>', 'c'] (top-level '::' only)."""
    out, depth, cur, i = [], 0, "", 0
    q = q.replace(" ", "")
    while i < len(q):
        ch = q[i]
        if ch in "<(":
            depth += 1
        elif ch in ">)":
            depth -= 1
        if depth == 0 and q.startswith("::", i):
            out.append(cur)
            cur, i = "", i + 2
            continue
        cur += ch
        i += 1
    out.append(cur)
    return out


def plan_targets(old, new):
    """[(qualified old prefix, old simple, new simple)] - the symbols whose names change."""
    a, b = split_q(old), split_q(new)
    if a == b:
        raise Refuse("--from and --to are the same")
    if len(a) != len(b):
        raise Refuse(
            "structural change: %s has %d components, %s has %d (moving a symbol between scopes is not a rename)"
            % (old, len(a), new, len(b))
        )
    for x in b:
        if not re.match(r"^~?[A-Za-z_]\w*$", x):
            raise Refuse(
                "the new name %r is not a C++ identifier (compiler-made or template names cannot be declared by rename)"
                % x
            )
    for x in a + b:
        if "<" in x or "(" in x or "operator" in x:
            raise Refuse(
                "template arguments / operators in the name are not renameable here (%s)"
                % x
            )
    out = []
    for k in range(len(a)):
        if a[k] == b[k]:
            continue
        last = k == len(a) - 1
        if last and k > 0:
            # a constructor / destructor follows its class
            if a[k] == a[k - 1] and b[k] == b[k - 1]:
                continue
            if a[k] == "~" + a[k - 1] and b[k] == "~" + b[k - 1]:
                continue
            if (
                a[k].startswith("~")
                or b[k].startswith("~")
                or a[k] == a[k - 1]
                or b[k] == b[k - 1]
            ):
                raise Refuse(
                    "structural change: constructor/destructor cannot be renamed on its own (%s -> %s)"
                    % (a[k], b[k])
                )
        out.append(("::".join(a[: k + 1]), a[k], b[k], "::".join(b[: k + 1])))
    if not out:
        raise Refuse("nothing to rename")
    return out


def word_at(src, off, name):
    """Offset of `name` as the identifier at `off` (after an optional '~'), else None."""
    i = off
    if src[i : i + 1] == b"~":
        i += 1
        while src[i : i + 1] in (b" ", b"\t"):
            i += 1
    n = name.encode()
    if src[i : i + len(n)] == n and not re.match(
        rb"\w", src[i + len(n) : i + len(n) + 1] or b" "
    ):
        return i
    return None


def collect(ci, tu, path, src, targets):
    """-> (edits {offset: (old, new)}, decls_seen {qualified old: count}, collisions)"""
    me = Path(path).resolve()
    K = ci.CursorKind
    edits, seen = {}, {}
    byq = {q: (o, n) for q, o, n, _ in targets}
    # the new qualified names that already exist as declarations
    newq = {nq: q for q, _o, _n, nq in targets}
    collisions = set()
    is_me = {}
    ctor_kinds = (K.CONSTRUCTOR, K.DESTRUCTOR)
    for c in tu.cursor.walk_preorder():
        loc = c.location
        if loc.file is None:
            continue
        fn = loc.file.name
        mine = is_me.get(fn)
        if mine is None:
            mine = is_me[fn] = Path(fn).resolve() == me
        if not mine:
            continue
        try:
            r = c.referenced if not c.kind.is_declaration() else c
        except Exception:
            continue
        if r is None:
            continue
        if c.kind.is_declaration() and c.kind not in ctor_kinds:
            qq = qualified(ci, c)
            if qq in newq:
                collisions.add(qq)
        hits = []
        if r.kind in ctor_kinds:
            p = r.semantic_parent
            if p is not None:
                hits.append(qualified(ci, p))
        else:
            hits.append(qualified(ci, r))
        for q in hits:
            if q in byq:
                old, new = byq[q]
                off = word_at(src, loc.offset, old)
                if off is None:
                    continue
                edits[off] = (old, new)
                if c.kind.is_declaration():
                    seen[q] = seen.get(q, 0) + 1
    return edits, seen, collisions


def apply_edits(src, edits):
    out, pos = bytearray(), 0
    for off in sorted(edits):
        old, new = edits[off]
        out += src[pos:off] + new.encode()
        pos = off + len(old)
    out += src[pos:]
    return bytes(out)


def rename_annotations(text, pairs):
    """Rename qualified names in `// FUNCTION: 0x... Name` comment lines."""

    def line_fix(m):
        s = m.group(0)
        for old_q, new_q in pairs:
            pat = (
                r"(?<![\w:])"
                + r"\s*::\s*".join(re.escape(x) for x in split_q(old_q))
                + r"(?!\w)"
            )
            s = re.sub(pat, new_q.replace("\\", r"\\"), s)
        return s

    return re.sub(r"(?m)^[ \t]*//[ \t]*FUNCTION:[^\r\n]*", line_fix, text)


def check(path):
    """-> (matched, results|None, text). Runs daocheck --json."""
    p = subprocess.run(
        [
            sys.executable,
            str(Path(__file__).resolve().parent / "daocheck.py"),
            str(path),
            "--json",
        ],
        capture_output=True,
        text=True,
        errors="replace",
        stdin=subprocess.DEVNULL,
        check=False,
    )
    try:
        res = json.loads(p.stdout)
    except ValueError:
        return False, None, (p.stdout + p.stderr).strip()
    return bool(res) and all(r["match"] for r in res), res, ""


def rename_text(path, src_bytes, old, new, ignore_errors=False):
    """-> (new bytes, report lines). Raises Refuse."""
    targets = plan_targets(old, new)
    ci, tu = parse(path)
    diags = diagnostics(ci, tu, path)
    edits, seen, collisions = collect(ci, tu, path, src_bytes, targets)
    for q, _o, _n, _ in targets:
        if not seen.get(q):
            raise Refuse(
                "no declaration named %s in %s was found by clang (misspelled, or the declaring part did not parse)%s"
                % (
                    q,
                    Path(path).name,
                    (
                        "; first parse errors: "
                        + "; ".join(
                            "line %d: %s" % (ln, t) for ln, _, t, _ in diags[:3]
                        )
                    )
                    if diags
                    else "",
                )
            )
    if collisions:
        raise Refuse(
            "the new name already exists as a declaration: "
            + ", ".join(sorted(collisions))
        )
    # parse errors that touch the symbol: refuse. An error on a line that mentions an old name, or an include that failed
    # (fatal: everything after it is unreliable).
    lines = src_bytes.split(b"\n")
    olds = {o.encode() for _, o, _, _ in targets}
    bad = []
    for ln, sev, txt, other in diags:
        if other is not None and sev >= ci.Diagnostic.Fatal:
            bad.append("fatal error in %s: %s" % (other, txt))
        elif (
            ln
            and ln <= len(lines)
            and any(
                re.search(rb"\b" + re.escape(o) + rb"\b", lines[ln - 1]) for o in olds
            )
        ):
            bad.append("line %d: %s" % (ln, txt))
        elif ln and sev >= ci.Diagnostic.Fatal:
            bad.append("fatal error at line %d: %s" % (ln, txt))
    if bad and not ignore_errors:
        raise Refuse(
            "clang could not parse parts that mention the symbol: " + "; ".join(bad[:4])
        )
    new_bytes = apply_edits(src_bytes, edits)
    rep = []
    for off in sorted(edits):
        ln = src_bytes.count(b"\n", 0, off) + 1
        rep.append("  line %d: %s -> %s" % (ln, edits[off][0], edits[off][1]))
    # leftovers: the old identifier still present as code
    left = []
    stripped = re.sub(
        rb'//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\\n])*"',
        lambda m: b" " * len(m.group(0)),
        new_bytes,
        flags=re.S,
    )
    for o in olds:
        left.extend(
            (new_bytes.count(b"\n", 0, m.start()) + 1, o.decode())
            for m in re.finditer(rb"\b" + re.escape(o) + rb"\b", stripped)
        )
    text = new_bytes.decode("latin-1")
    # annotations carry full qualified names: rename every component pair that applies to the whole path
    a, b = split_q(old), split_q(new)
    pairs = [
        ("::".join(a[: k + 1]), "::".join(b[: k + 1]))
        for k in range(len(a))
        if a[k] != b[k]
    ]
    # innermost first would double-rename; apply the longest only (it contains the prefixes' renames)
    if pairs:
        text = rename_annotations(text, [pairs[-1]] if len(pairs) == 1 else pairs[::-1])
    if left:
        rep.append(
            "  warning: old name still appears as code at line(s) %s (other symbols of that name, or references clang did not see)"
            % ", ".join(sorted({str(ln) for ln, _ in left}, key=int)[:12])
        )
    return text.encode("latin-1"), rep


def read(path):
    return Path(path).read_bytes()


def do_rename(path, old, new, dry, quiet=False):
    """Returns 0 on MATCH-after (or, with --dry, on a successful plan)."""
    path = Path(path).resolve()
    orig = read(path)
    try:
        new_bytes, rep = rename_text(path, orig, old, new)
    except Refuse as e:
        print("REFUSED: %s" % e)
        return 1
    print(
        "%s -> %s: %d edit(s)"
        % (old, new, sum(1 for line in rep if not line.lstrip().startswith("warning")))
    )
    for line in rep:
        print(line)
    if dry:
        return 0
    before, _, _ = check(path)
    path.write_bytes(new_bytes)
    ok, res, err = check(path)
    if ok:
        print("MATCH")
        return 0
    path.write_bytes(orig)
    if res is None:
        print("RESTORED: the renamed file does not compile:\n" + err[:1500])
    else:
        print(
            "RESTORED: %s after the rename: %s"
            % (
                "matched before but not" if before else "no MATCH",
                "; ".join(e for r in res for e in r["errors"])[:800]
                or "byte differences",
            )
        )
    return 1


HINT = re.compile(
    r"your (?P<got>.+?) is at the address of (?P<q>['\"])(?P<want>.*?)(?P=q) \(0x[0-9a-fA-F]+\); names differ"
)


def hints(res):
    out = []
    for r in res or []:
        for e in r["errors"]:
            m = HINT.search(e)
            if m and "rename your declaration to" in e:
                out.append((m.group("got").strip(), m.group("want").strip(), e))
            elif m:
                out.append((m.group("got").strip(), m.group("want").strip(), e))
    return out


def do_auto(path, dry):
    path = Path(path).resolve()
    orig = read(path)
    applied, failed = [], []
    for _it in range(3):
        ok, res, err = check(path)
        if ok:
            break
        if res is None:
            print("does not compile:\n" + err[:800])
            break
        hs = hints(res)
        todo = []
        for got, raw_want, _e in hs:
            want = re.sub(
                r"\([^()]*\)$", "", raw_want
            ).strip()  # a library name may carry its parameter list
            if (got, want) in applied or (got, want) in failed:
                continue
            if (want, got) in applied:
                failed.append((got, want))
                print("skip (would undo an earlier rename): %s -> %s" % (got, want))
                continue
            if "<" in want or "<" in got:
                failed.append((got, want))
                print("skip (template): %s -> %s" % (got, want))
                continue
            if got == want:
                continue
            todo.append((got, want))
        todo = list(dict.fromkeys(todo))
        if not todo:
            break
        progress = False
        for got, want in todo:
            try:
                nb, rep = rename_text(path, read(path), got, want)
            except Refuse as e:
                failed.append((got, want))
                print("skip: %s -> %s: %s" % (got, want, e))
                continue
            print("%s -> %s" % (got, want))
            for line in rep:
                print(line)
            applied.append((got, want))
            if not dry:
                path.write_bytes(nb)
            progress = True
            if dry:
                break
        if dry or not progress:
            break
    if dry:
        print("(dry: nothing written)")
        return 0 if applied else 1
    ok, res, err = check(path)
    if ok:
        print("MATCH" + ("" if applied else " (nothing to rename)"))
        return 0
    path.write_bytes(orig)
    print(
        "RESTORED (no MATCH after %d rename(s)): %s"
        % (
            len(applied),
            "; ".join(e for r in (res or []) for e in r["errors"])[:800] or err[:400],
        )
    )
    return 1


def survey(pattern, limit):
    ci = cindex()
    files = sorted(
        globmod.glob(str(daodb.REPO / (pattern or "src/**/*.cpp")), recursive=True)
    )
    step = max(1, len(files) // limit) if limit else 1
    files = files[::step]
    n = clean = errs = fatal = 0
    cats = {}
    bad = []
    for f in files:
        n += 1
        _, tu = parse(f)
        d = diagnostics(ci, tu, f)
        if not d:
            clean += 1
        else:
            if any(s >= ci.Diagnostic.Fatal for _, s, _, _ in d):
                fatal += 1
            else:
                errs += 1
            key = re.sub(r"'[^']*'", "'_'", d[0][2])[:70]
            cats[key] = cats.get(key, 0) + 1
            bad.append(f)
    print(
        "files %d: clean %d (%.1f%%), with errors %d, with fatal errors %d"
        % (n, clean, 100.0 * clean / max(n, 1), errs, fatal)
    )
    for k, v in sorted(cats.items(), key=lambda kv: -kv[1])[:12]:
        print("  %4d  %s" % (v, k))
    return 0


def main():
    ap = argparse.ArgumentParser(
        description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter
    )
    ap.add_argument("file", nargs="?")
    ap.add_argument("--from", dest="old")
    ap.add_argument("--to", dest="new")
    ap.add_argument(
        "--dry", action="store_true", help="show the edits; write nothing, run no check"
    )
    ap.add_argument(
        "--auto",
        action="store_true",
        help="apply the rename hints of daocheck --json (up to 3 rounds)",
    )
    ap.add_argument(
        "--survey",
        nargs="?",
        const=0,
        type=int,
        metavar="N",
        help="parse-rate over src/ (every k-th file so N are tried)",
    )
    ap.add_argument("--glob")
    args = ap.parse_args()
    if args.survey is not None:
        return survey(args.glob, args.survey)
    if not args.file:
        ap.error("a file is required")
    if args.auto:
        return do_auto(args.file, args.dry)
    if not (args.old and args.new):
        ap.error("--from and --to (or --auto) are required")
    return do_rename(args.file, args.old, args.new, args.dry)


if __name__ == "__main__":
    sys.exit(main())
