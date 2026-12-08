"""Functions kept in src/ unmatched but logically equivalent to the original, and the marked hack matches: one rule,
shared by tools/daocheck.py, lint.py, link/measure_link.py, worklist.py and next.py (AGENTS.md: a genuine match, else
a marked hack match, else NONMATCHING).

NONMATCHING needs both
  - the marker, the line right above the function's annotation:
        // NONMATCHING: 12 bytes differ; register choice only (esi/edi swapped in the loop)
        // FUNCTION: 0x00401030
  - its row in dev/nonmatching.tsv (DAO_NONMATCHING_TSV names another file, for tests):
        address  function  file  diff_bytes  size_exact  why  equivalence_check
tools/daocheck.py then prints EQUIVALENT for that function instead of failing; a marker without a row still fails.
tools/lint.py fails on a marker without a row, a row without a marker, or the two disagreeing (bytes, file).
drift() compares the current byte-diff count with the row: daocheck prints it, measure_link reports it in compare.json
and exits 1 on REGRESSED (the whole-program gate), IMPROVED suggests the row update.

Marked hack matches: `// HACK(0x<ADDR>)` comments in src/ or include/ (a hack may sit in a header), one row an address
in dev/hack-matches.tsv (DAO_HACK_MATCHES_TSV names another file); tools/lint.py fails on a marked address without a
row and on a row without a marker.
"""

import os
import re
from pathlib import Path

REPO = Path(__file__).resolve().parents[1]
COLUMNS = (
    "address",
    "function",
    "file",
    "diff_bytes",
    "size_exact",
    "why",
    "equivalence_check",
)
MARKER = re.compile(
    r"^[ \t]*//[ \t]*NONMATCHING:[ \t]*(\d+)[ \t]+bytes?[ \t]+differ[ \t]*;[ \t]*(\S[^\r\n]*?)[ \t]*$"
)
ANY_MARKER = re.compile(r"//[ \t]*NONMATCHING\b")
HACK = re.compile(r"\bHACK\((0x[0-9A-Fa-f]+)\)")
CODE_SUFFIXES = (".h", ".hpp", ".cpp", ".c")


def registry_path():
    p = os.environ.get("DAO_NONMATCHING_TSV")
    return Path(p).resolve() if p else REPO / "dev" / "nonmatching.tsv"


def hack_registry_path():
    p = os.environ.get("DAO_HACK_MATCHES_TSV")
    return Path(p).resolve() if p else REPO / "dev" / "hack-matches.tsv"


def _table(path, want=None):
    """({address: row dict}, [problems]) of a TSV keyed by its first column (an address); empty if there is none."""
    if not path.exists():
        return {}, []
    lines = path.read_text(encoding="utf-8", errors="replace").splitlines()
    if not lines:
        return {}, ["%s: empty (the first line is the header)" % path.name]
    head = lines[0].split("\t")
    problems = []
    if want and tuple(head) != want:
        problems.append(
            "%s: header is %r, want %r" % (path.name, "\t".join(head), "\t".join(want))
        )
    rows = {}
    for n, line in enumerate(lines[1:], 2):
        if not line.strip():
            continue
        f = line.split("\t")
        try:
            addr = int(f[0].strip(), 16)
        except ValueError:
            problems.append(
                "%s:%d: first column %r is not an address" % (path.name, n, f[0])
            )
            continue
        if addr in rows:
            problems.append("%s:%d: 0x%08X has a second row" % (path.name, n, addr))
            continue
        rows[addr] = dict(zip(head, (x.strip() for x in f), strict=False), line=n)
    return rows, problems


def registry():
    """({address: row}, [problems]) of dev/nonmatching.tsv (or DAO_NONMATCHING_TSV)."""
    rows, problems = _table(registry_path(), COLUMNS)
    for r in rows.values():
        if not r.get("diff_bytes", "").isdigit():
            problems.append(
                "%s:%d: diff_bytes %r is not a number"
                % (registry_path().name, r["line"], r.get("diff_bytes"))
            )
    return rows, problems


def hack_registry():
    """({address: row}, [problems]) of dev/hack-matches.tsv (or DAO_HACK_MATCHES_TSV)."""
    return _table(hack_registry_path())


def markers(text, annot=None):
    """({address: (line, diff_bytes, what differs)}, [problems]) for the NONMATCHING markers of a source text.
    annot: the annotation pattern (tools/daocheck.py ANNOT, the default)."""
    if "NONMATCHING" not in text:
        return {}, []
    if annot is None:
        import daocheck  # noqa: E402  (here: daocheck imports this module)

        annot = daocheck.ANNOT
    lines = text.splitlines()
    found, problems = {}, []
    for i, line in enumerate(lines):
        if not ANY_MARKER.search(line):
            continue
        m = MARKER.match(line)
        if not m:
            problems.append(
                "line %d: malformed marker (want `// NONMATCHING: <n> bytes differ; <what differs>`)"
                % (i + 1)
            )
            continue
        a = annot.search(lines[i + 1]) if i + 1 < len(lines) else None
        if not a:
            problems.append(
                "line %d: NONMATCHING marker not directly above a // FUNCTION: line"
                % (i + 1)
            )
            continue
        addr = int(a.group(1), 16)
        if addr in found:
            problems.append("line %d: 0x%08X is marked twice" % (i + 1, addr))
            continue
        found[addr] = (i + 1, int(m.group(1)), m.group(2))
    return found, problems


def hack_markers(text):
    """{address: first line} of the `// HACK(0x<ADDR>)` markers in a source text."""
    out = {}
    if "HACK(" in text:
        for m in HACK.finditer(text):
            out.setdefault(int(m.group(1), 16), text.count("\n", 0, m.start()) + 1)
    return out


def scan(roots=("src",)):
    """({address: (repo-relative file, line, diff_bytes, what differs)}, [problems]) for every NONMATCHING marker."""
    found, problems = {}, []
    for root in roots:
        base = REPO / root
        if not base.exists():
            continue
        for p in sorted(base.rglob("*")):
            if p.suffix.lower() not in CODE_SUFFIXES:
                continue
            try:
                text = p.read_text(encoding="utf-8", errors="replace")
            except OSError:
                continue
            marks, probs = markers(text)
            rel = p.relative_to(REPO).as_posix()
            problems += ["%s:%s" % (rel, x[len("line ") :]) for x in probs]
            for addr, (line, n, why) in marks.items():
                if addr in found:
                    problems.append(
                        "%s:%d: 0x%08X is also marked in %s"
                        % (rel, line, addr, found[addr][0])
                    )
                    continue
                found[addr] = (rel, line, n, why)
    return found, problems


def equivalent(roots=("src",)):
    """{address: repo-relative file} of the NONMATCHING functions: marked in src/ and registered."""
    marks, _ = scan(roots)
    rows, _ = registry()
    return {a: m[0] for a, m in marks.items() if a in rows}


def drift(row, current):
    """('REGRESSED' | 'IMPROVED' | None, registered) for a registered NONMATCHING function whose current byte-diff
    count (tools/daocheck.py's, also measure_link's per-file result) is larger / smaller than its row's diff_bytes.
    The one rule behind daocheck's note, measure_link's compare.json and the gate (measure_link exits 1 on REGRESSED)."""
    reg = int(row["diff_bytes"])
    if current is None or current == reg:
        return None, reg
    return ("REGRESSED" if current > reg else "IMPROVED"), reg
