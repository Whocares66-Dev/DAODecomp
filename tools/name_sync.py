"""Follow the address library's renames: rewrite our source to the library's current name where an annotated function
fails tools/daocheck.py only on a name (0 bytes differ, every error a 'names differ' reference).

The failures are daocheck's own (the measuring link's manifest, build/link/plain/manifest.json, holds each function's
errors as tools/link/build_objs.py ran the checker; run build_objs first). daodb.names_agree compares the last two
components of a qualified name, template arguments dropped, so a rename is one identifier: the member's (Owner::old ->
Owner::new) or the owner's (Old::member -> New::member). An identifier is rewritten, as a whole word in src/ and
include/, only when that is safe:
  - every decorated name our objects define or reference with that identifier as the renamed component belongs to the
    same owner and is one declaration, not an overload set (a member), or is that class (an owner), so no other entity
    changes;
  - the new identifier names nothing yet (no word match in src/ or include/), so nothing merges;
  - the library's name is an identifier (no placeholder, no '?', no '<' left after the template arguments are dropped)
    and the other component agrees.
Everything else is listed for a person: both components differ, a field of a global (g.x), an identifier shared by
several entities, a target name already taken, a function template.

usage: python tools/name_sync.py [--apply] [--tsv FILE]
  without --apply: lists the renames it would make and what it cannot do; --apply rewrites the files.
Run before each merge: build_objs, then name_sync --apply, then daocheck on the files it lists (or the measuring link).
"""

import argparse
import json
import re
import sys
from collections import defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import daodb  # noqa: E402

MANIFEST = ROOT / "build" / "link" / "plain" / "manifest.json"
OBJS = ROOT / "build" / "link" / "plain" / "objs"
# daocheck's message for a reference whose name disagrees with the library (tools/daocheck.py Checker.target_of)
NAMES_DIFFER = re.compile(
    r"^(\S+)\+0x[0-9a-f]+: your (.+?) is at the address of '(.*)' \((0x[0-9a-f]+)\); names differ"
)
IDENT = re.compile(r"^[A-Za-z_]\w*$")


def components(name):
    """The last two components of a qualified name as names_agree compares them."""
    return daodb.strip_templates(daodb._norm(name)).split("::")[-2:]


def name_only_failures(manifest=MANIFEST):
    """[(src, function, symbol, ours, library name, address)] for each 'names differ' reference of the annotated
    functions whose only errors are such references (and a size note), with 0 bytes differing."""
    m = json.loads(Path(manifest).read_text(encoding="utf-8"))
    out = []
    for src, row in sorted(m.items()):
        for r in row.get("results") or []:
            if r.get("match") or r.get("byte_diffs"):
                continue
            errs = [e for e in r.get("errors") or [] if not e.startswith("size:")]
            found = [NAMES_DIFFER.match(e) for e in errs]
            if not errs or not all(found):
                continue
            out.extend(
                (
                    src,
                    r.get("name"),
                    f.group(1),
                    f.group(2),
                    f.group(3),
                    int(f.group(4), 16),
                )
                for f in found
            )
    return out


def object_names(tokens):
    """{token: set of (owner, component, decorated name)} for the decorated names our objects hold whose demangled last
    two components contain one of the tokens."""
    from coff import Coff

    out = defaultdict(set)
    pats = {t: re.compile(r"(?:^|[?@$])%s@" % re.escape(t)) for t in tokens}
    seen = set()
    for p in OBJS.rglob("*.obj"):
        try:
            c = Coff(p)
        except (OSError, ValueError):
            continue
        for s in c.symbols.values():
            n = s["name"]
            if n in seen or not n.startswith("?"):
                continue
            seen.add(n)
            hits = [t for t, rx in pats.items() if rx.search(n)]
            if not hits:
                continue
            d = daodb.demangle(n)
            if not d:
                continue
            comp = components(d)
            for t in hits:
                if t in comp:
                    out[t].add(tuple(comp) + (n,))
    return out


def word_exists(word):
    rx = re.compile(r"\b%s\b" % re.escape(word))
    for base in ("src", "include"):
        for p in (ROOT / base).rglob("*"):
            if p.suffix.lower() in (".h", ".hpp", ".cpp", ".c") and rx.search(
                p.read_text(encoding="utf-8", errors="replace")
            ):
                return True
    return False


def plan(failures):
    """(renames {old: (new, why)}, problems [(src, function, ours, library, why)])."""
    want = {}
    problems = []
    for src, fn, _sym, ours, lib, _addr in failures:
        got, exp = components(ours), components(lib)
        if "?" in lib or not all(IDENT.match(x) for x in exp):
            problems.append(
                (
                    src,
                    fn,
                    ours,
                    lib,
                    "the library name is not a plain qualified identifier",
                )
            )
            continue
        if len(got) != len(exp):
            problems.append(
                (
                    src,
                    fn,
                    ours,
                    lib,
                    "the scope differs (a global against a member or namespace "
                    "variable): move the declaration",
                )
            )
            continue
        if len(got) == 2 and got[0] == got[1] and exp[0] == exp[1]:
            got, exp = got[:1], exp[:1]  # a constructor: the class is renamed
        diff = [i for i in range(len(got)) if got[i] != exp[i]]
        if len(diff) != 1:
            problems.append((src, fn, ours, lib, "more than one component differs"))
            continue
        i = diff[0]
        old, new = got[i], exp[i]
        if not IDENT.match(old) or old.startswith(("FUN_", "DAT_")):
            problems.append((src, fn, ours, lib, "our name is not a plain identifier"))
            continue
        key = (old, i == len(got) - 1, tuple(got[:i]) if i else ())
        prev = want.get(old)
        if prev and prev[0] != new:
            problems.append(
                (
                    src,
                    fn,
                    ours,
                    lib,
                    "%s is renamed two ways (%s, %s)" % (old, prev[0], new),
                )
            )
            want[old] = (None, "conflict")
            continue
        want.setdefault(old, (new, key, src))
    tokens = [o for o, v in want.items() if v[0]]
    owners = object_names(tokens)
    renames = {}
    targets = defaultdict(set)
    for old, v in want.items():
        if v[0]:
            targets[v[0]].add(old)
    for old, v in want.items():
        new = v[0]
        if not new:
            continue
        _o, member, owner = v[1]
        uses = owners.get(old, set())
        if member:
            kinds = {c[0] for c in uses if len(c) == 3 and c[1] == old}
            overloads = {
                c[2]
                for c in uses
                if len(c) == 3 and c[1] == old and not c[2].startswith("??_")
            }
            if len(overloads) > 1:
                problems.append(
                    (
                        v[2],
                        "",
                        old,
                        new,
                        "%s is overloaded (%d declarations); the library renamed one"
                        % (old, len(overloads)),
                    )
                )
                continue
            if len(kinds) > 1 or (owner and kinds and kinds != {owner[0]}):
                problems.append(
                    (
                        v[2],
                        "",
                        old,
                        new,
                        "the member name %s belongs to several owners: %s"
                        % (old, ", ".join(sorted(kinds))[:200]),
                    )
                )
                continue
        elif any(len(c) == 3 and c[1] == old and c[0] != old for c in uses):
            problems.append(
                (
                    v[2],
                    "",
                    old,
                    new,
                    "the class name %s is also a member or function name" % old,
                )
            )
            continue
        if len(targets[new]) > 1:
            problems.append(
                (
                    v[2],
                    "",
                    old,
                    new,
                    "several names become %s (%s): the library merged entities"
                    % (new, ", ".join(sorted(targets[new]))),
                )
            )
            continue
        if word_exists(new):
            problems.append(
                (
                    v[2],
                    "",
                    old,
                    new,
                    "the new name %s is already used in the source" % new,
                )
            )
            continue
        renames[old] = (new, "member" if member else "owner")
    return renames, problems


def apply(renames):
    """Rewrite every whole-word use of each old identifier in src/ and include/. Returns the files changed."""
    rx = (
        re.compile(r"\b(%s)\b" % "|".join(re.escape(o) for o in renames))
        if renames
        else None
    )
    changed = []
    for base in ("src", "include"):
        for p in sorted((ROOT / base).rglob("*")):
            if not rx or p.suffix.lower() not in (".h", ".hpp", ".cpp", ".c"):
                continue
            raw = p.read_bytes()
            text = raw.decode("utf-8", errors="surrogateescape")
            new = rx.sub(lambda m: renames[m.group(1)][0], text)
            if new != text:
                p.write_bytes(new.encode("utf-8", errors="surrogateescape"))
                changed.append(p.relative_to(ROOT).as_posix())
    return changed


def main():
    ap = argparse.ArgumentParser(
        description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter
    )
    ap.add_argument("--apply", action="store_true", help="rewrite the source")
    ap.add_argument("--tsv", help="write what cannot be done mechanically to this file")
    a = ap.parse_args()
    failures = name_only_failures()
    funcs = {(f[0], f[1]) for f in failures}
    print(
        "%d annotated functions fail daocheck only on names (%d references)"
        % (len(funcs), len(failures))
    )
    renames, problems = plan(failures)
    for old, (new, kind) in sorted(renames.items()):
        print("  rename %-6s %s -> %s" % (kind, old, new))
    print("%d renames; %d references left for a person" % (len(renames), len(problems)))
    for p in problems[:40]:
        print("  left: %s %s: %s -> %s (%s)" % p)
    if a.tsv:
        Path(a.tsv).write_text(
            "file\tfunction\tours\tlibrary\twhy\n"
            + "".join("%s\t%s\t%s\t%s\t%s\n" % p for p in problems),
            encoding="utf-8",
        )
    if a.apply and renames:
        changed = apply(renames)
        print("%d files rewritten:" % len(changed))
        for c in changed:
            print("  " + c)


if __name__ == "__main__":
    main()
