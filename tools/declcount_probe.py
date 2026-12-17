"""Measure a declaration-count tie: which numbers of extra declarations before a function make it match.

VC8 breaks some register-allocator ties by the index of the symbols involved (dev/compiler_tips.md: a named symbol
hashes as index*32 mod 2048, so the index mod 64 counts). Such a function matches or not depending on how many
declarations precede it in its unit (dev/decl-count-flaky.txt). This tool turns that into numbers:

    python tools/declcount_probe.py src/Game/Store.cpp 0x007ED830
    python tools/declcount_probe.py src/Game/Store.cpp 0x007ED830 --at top --at includes --at before --range 0 128
    python tools/declcount_probe.py src/Game/Store.cpp 0x007ED830 --at all-includes --range 0 64
    python tools/declcount_probe.py src/Game/Store.cpp 0x007ED830 --expand 5 --list
    python tools/declcount_probe.py src/Game/Store.cpp 0x007ED830 --at include/Store.h:26 --range 0 64
    python tools/declcount_probe.py src/Game/Store.cpp 0x007ED830 --remove include/Stub.h:57 --range 0 12

For each insertion point (--at) and each k in --range, k declarations `void ZzDeclProbeN();` are inserted there and the
unit is checked with tools/daocheck.py (unit copies in build/d, at the unit's own path length; its folder on the include path).
Insertion points:
    top          before the first line (before every header); in a unit that opens with its project PCH
                 (#include "PCH/<Name>PCH.h" first), right after that line instead: text in front of it turns the
                 PCH off, and the unit then compiles like one with a different count (measured: the same text
                 without the PCH behaves like 6 to 28 fewer declarations, a constant per PCH), so those results
                 would not describe the unit as daocheck and the build compile it
    includes     after the unit's last top-level #include
    include:N    after its N-th top-level #include (1-based; include:0 = top)
    all-includes every include:N, 0..count
    before       right above the function's annotation (and its NONMATCHING marker)
    line:L       before line L of the unit
    FILE.h:L     before line L of a header (edited in place one k at a time, restored at the end)

--expand N hoists the project headers that the unit's N-th #include opens, children before parents, in front of it:
each becomes an include:N point of its own while the declarations keep (nearly) their order, so all-includes can tell
which header holds the symbols the tie depends on (--list prints the numbering). Declarations added after those
symbols change nothing; declarations added anywhere before them shift the count.

--remove FILE:LINE (repeatable) blanks those lines for the whole run (headers in place, restored at the end): with
--range 0 N it measures what a removal weighs (the matching k move up by the number of declarations removed).
Header edits are in place: do not run two probes that touch the same headers at once.

Output per point: the k that match, the period (the smallest p of 32/64/128 with result(k) == result(k+p) wherever
both were measured), the residues mod p that match, and the offset of the nearest matching count from k = 0
(+n: n more declarations; -n: n fewer). NONMATCHING markers in the copy are dropped so the result is the raw match.
"""

import argparse
import concurrent.futures
import json
import os
import re
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import daocheck  # noqa: E402
import daodb  # noqa: E402
import pch_build  # noqa: E402

INCLUDE = re.compile(r"^[ \t]*#[ \t]*include\b")
NONMATCH = re.compile(r"^[ \t]*//[ \t]*NONMATCHING\b")
HEADER_POINT = re.compile(r"^.+\.(?:h|hpp|inl):\d+$", re.I)
PERIODS = (32, 64, 128)
QUIET = getattr(subprocess, "BELOW_NORMAL_PRIORITY_CLASS", 0) | getattr(
    subprocess, "CREATE_NO_WINDOW", 0
)


def top_level_includes(lines):
    """Indices of the unit's own #include lines outside any #if block (the order the closure is built in)."""
    out, depth = [], 0
    for i, line in enumerate(lines):
        s = line.strip()
        if re.match(r"#\s*if", s):
            depth += 1
        elif re.match(r"#\s*endif", s):
            depth -= 1
        elif depth == 0 and INCLUDE.match(line):
            out.append(i)
    return out


def opened_headers(unit, text):
    """[(depth, path)] for every #include cl opens while compiling text as the unit (depth 1 = the unit's own)."""
    toolchain = daocheck.unit_toolchain(text)
    work = daodb.REPO / "build" / "tmp" / "declprobe"
    work.mkdir(parents=True, exist_ok=True)
    stub = work / ("_tree_%d.cpp" % os.getpid())
    stub.write_bytes(text.encode("utf-8"))
    env = daocheck.compiler_environment(work)
    env["PATH"] = str(toolchain / "VC" / "Bin") + os.pathsep + env["PATH"]
    try:
        p = subprocess.run(
            [
                str(toolchain / "VC" / "Bin" / "cl.exe"),
                "/nologo",
                "/c",
                "/Zs",
                "/showIncludes",
                "/EHsc",
                "/GR",
                "/I" + str(unit.parent),
                str(stub),
            ],
            env=env,
            capture_output=True,
            text=True,
            errors="replace",
            stdin=subprocess.DEVNULL,
            creationflags=QUIET,
            check=False,
        )
    finally:
        stub.unlink()
    out = []
    for line in p.stdout.splitlines():
        m = re.match(r"Note: including file:( +)(\S.*)$", line)
        if m:
            out.append((len(m.group(1)), m.group(2).strip()))
    return out


def expand_include(unit, lines, n):
    """The unit's lines with its n-th top-level #include preceded by every project header that include opens first,
    in the order they finish (children before parents). System headers stay nested in the project header that first
    includes them."""
    idx = top_level_includes(lines)[n - 1]
    root = (daodb.REPO / "include").resolve()

    def key(f):
        return os.path.normcase(os.path.abspath(f))

    seen = {key(f) for _, f in opened_headers(unit, "\n".join(lines[:idx]) + "\n")}
    stack, post = [], []
    for depth, f in opened_headers(unit, "\n".join(lines[: idx + 1]) + "\n"):
        while stack and stack[-1][0] >= depth:
            post.append(stack.pop()[1])
        if key(f) in seen:
            continue  # an include guard or #pragma once makes it empty here
        seen.add(key(f))
        stack.append((depth, f))
    while stack:
        post.append(stack.pop()[1])
    eol = "\r" if lines[idx].endswith("\r") else ""
    hoisted = []
    for f in post[:-1]:  # the last one is the include itself
        try:
            rel = Path(f).resolve().relative_to(root)
        except ValueError:
            continue
        hoisted.append('#include "%s"%s' % (rel.as_posix(), eol))
    return lines[:idx] + hoisted + lines[idx:], len(hoisted)


def annotation_line(lines, addr):
    for i, line in enumerate(lines):
        m = daocheck.ANNOT.search(line)
        if m and int(m.group(1), 16) == addr:
            idx = i
            while idx > 0 and NONMATCH.match(lines[idx - 1]):
                idx -= 1
            return idx
    raise SystemExit("no // FUNCTION: 0x%08X in the unit" % addr)


def pch_floor(lines):
    """The first line index where text may be inserted without turning the unit's project PCH off: the line
    after its PCH #include, or 0 for a unit without one."""
    if pch_build.detect_pch(Path("unit.cpp"), text="\n".join(lines)) is None:
        return 0
    for i, line in enumerate(lines):
        if INCLUDE.match(line):
            return i + 1
    return 0


def insertion_index(lines, at, addr):
    inc = top_level_includes(lines)
    if at == "top":
        return pch_floor(lines)
    if at == "includes":
        return inc[-1] + 1 if inc else 0
    if at == "before":
        return annotation_line(lines, addr)
    if at.startswith("include:"):
        n = int(at.split(":", 1)[1])
        if not 0 <= n <= len(inc):
            raise SystemExit("%s: the unit has %d top-level includes" % (at, len(inc)))
        return pch_floor(lines) if n == 0 else inc[n - 1] + 1
    if at.startswith("line:"):
        return max(int(at.split(":", 1)[1]) - 1, pch_floor(lines))
    raise SystemExit("unknown --at %s" % at)


def check(copy, flags, addr):
    """(match, score) of the function in a unit copy; (None, message) when it does not compile."""
    p = subprocess.run(
        [
            sys.executable,
            str(Path(daocheck.__file__)),
            str(copy),
            "--json",
            "--flags",
            flags,
        ],
        capture_output=True,
        text=True,
        errors="replace",
        stdin=subprocess.DEVNULL,
        creationflags=QUIET,
        check=False,
    )
    try:
        # daocheck may print extra lines around the JSON array
        first, last = p.stdout.index("["), p.stdout.rindex("]")
        rows = json.loads(p.stdout[first : last + 1])
    except ValueError:
        return None, (p.stdout + p.stderr).strip().splitlines()[-1:] or ["no output"]
    for r in rows:
        if int(str(r["address"]), 16) == addr:
            return bool(r["match"]), r["score"]
    return None, ["function not found"]


def period_of(results):
    for p in PERIODS:
        pairs = [(k, k + p) for k in results if k + p in results]
        if pairs and all(results[a] == results[b] for a, b in pairs):
            return p, len(pairs)
    return None, 0


def compress(ks):
    out, i = [], 0
    while i < len(ks):
        j = i
        while j + 1 < len(ks) and ks[j + 1] == ks[j] + 1:
            j += 1
        out.append(str(ks[i]) if i == j else "%d-%d" % (ks[i], ks[j]))
        i = j + 1
    return " ".join(out)


def summarize(at, results):
    ok = sorted(k for k, v in results.items() if v)
    line = "%-14s match at k = %s" % (at, compress(ok) or "none")
    if not ok or len(ok) == len(results):
        return line + ("" if ok else " (declarations added here never make it match)")
    p, npairs = period_of(results)
    if p:
        res = sorted({k % p for k in ok})
        line += (
            "\n%-14s period %d (checked on %d pairs); matching residues mod %d: %s (of %d measured)"
            % ("", p, npairs, p, compress(res), len({k % p for k in results}))
        )
        if 0 in res:
            line += "; matches now (offset 0)"
        else:
            line += "; nearest match: +%d or -%d declarations" % (
                min(res),
                p - max(res),
            )
    else:
        line += "\n%-14s (no period found in the measured range)" % ""
    return line


def edit_lines(path, edit):
    """Apply edit(list of lines) to a file in place, keeping its line ends."""
    text = path.read_bytes().decode("utf-8").split("\n")
    path.write_bytes("\n".join(edit(text)).encode("utf-8"))


def main():
    ap = argparse.ArgumentParser(
        description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter
    )
    ap.add_argument("unit")
    ap.add_argument("address")
    ap.add_argument(
        "--at", action="append", help="insertion point (repeatable; default top)"
    )
    ap.add_argument(
        "--range",
        nargs=2,
        type=int,
        default=[0, 128],
        metavar=("FROM", "TO"),
        help="k from FROM to TO-1 (default 0 128)",
    )
    ap.add_argument(
        "--remove",
        action="append",
        default=[],
        metavar="FILE:LINE",
        help="blank this line for the whole run (repeatable)",
    )
    ap.add_argument(
        "--expand",
        type=int,
        action="append",
        default=[],
        metavar="N",
        help="hoist the project headers the unit's N-th top-level #include opens (applied before --at; "
        "repeatable, highest first)",
    )
    ap.add_argument(
        "--list",
        action="store_true",
        help="print the (expanded) top-level includes and stop",
    )
    ap.add_argument("--jobs", type=int, default=3)
    ap.add_argument("--json", help="write {point: {k: [match, score]}} here")
    args = ap.parse_args()

    unit = Path(args.unit).resolve()
    addr = int(args.address, 16)
    flags = daocheck.source_flags(unit) + " /I" + str(unit.parent)
    lines = unit.read_bytes().decode("utf-8").split("\n")
    eol = "\r" if lines and lines[0].endswith("\r") else ""

    # removals: headers in place (restored at the end), the unit's own lines in the copies
    saved = {}

    def blank(line):
        return "\r" if line.endswith("\r") else ""

    try:
        for spec in args.remove:
            f, ln = spec.rsplit(":", 1)
            path = Path(f) if Path(f).is_absolute() else (daodb.REPO / f)
            i = int(ln) - 1
            if path.resolve() == unit:
                lines[i] = blank(lines[i])
                continue
            saved.setdefault(path, path.read_bytes())
            edit_lines(path, lambda t, i=i: t[:i] + [blank(t[i])] + t[i + 1 :])
        lines = [line for line in lines if not NONMATCH.match(line)]
        for n in sorted(args.expand, reverse=True):
            lines, added = expand_include(unit, lines, n)
            print("include %d expanded: %d headers hoisted in front of it" % (n, added))
        if args.list:
            for n, i in enumerate(top_level_includes(lines), 1):
                print("%3d  %s" % (n, lines[i].strip()))
            return 0
        points = []
        for at in args.at or ["top"]:
            if at == "all-includes":
                points += [
                    "include:%d" % n for n in range(len(top_level_includes(lines)) + 1)
                ]
            else:
                points.append(at)
        results = run(
            unit, addr, flags, lines, eol, points, range(*args.range), args.jobs, saved
        )
    finally:
        for path, data in saved.items():
            path.write_bytes(data)

    for at in points:
        r = results[at]
        print(summarize(at, {k: v[0] for k, v in r.items()}))
        scores = sorted({v[1] for v in r.values() if not v[0]})
        if scores:
            print(
                "%-14s non-matching scores seen: %s"
                % ("", " ".join(map(str, scores[:8])))
            )
    if args.json:
        Path(args.json).write_text(
            json.dumps(
                {
                    at: {str(k): list(v) for k, v in sorted(r.items())}
                    for at, r in results.items()
                },
                indent=1,
            )
        )
    return 0


def copy_namer(unit):
    """(folder, name(n)) for the unit copies. VC8's output for some functions depends on the length of the source
    file's path, so a copy must sit at a path exactly as long as the unit's own, or the probe reports windows the
    real unit does not have. The folder is build/d/<two characters>; the name is padded to the unit's length."""
    tag = "%02x" % (os.getpid() % 256)
    work = daodb.REPO / "build" / "d" / tag
    room = len(str(unit)) - len(str(work)) - 1 - len(".cpp")
    if room < 4:  # a unit path too short to imitate: copies keep their own length (results may differ)
        print("note: %s is too short a path to imitate; windows may differ from the real unit" % unit, file=sys.stderr)
        room = 12
    return work, lambda n: "%04d%s.cpp" % (n, "x" * (room - 4))


def run(unit, addr, flags, lines, eol, points, ks, jobs, saved):
    work, name = copy_namer(unit)
    work.mkdir(parents=True, exist_ok=True)
    results = {at: {} for at in points}

    def probe(k, end):
        return ["void ZzDeclProbe%d();%s" % (j, end) for j in range(k)]

    def record(at, k, m, sc):
        if m is None:
            print("%s k=%d: not checked: %s" % (at, k, sc), file=sys.stderr)
        else:
            results[at][k] = (m, sc)

    try:
        # points in the unit: one copy per k, checked in parallel
        todo = []
        for at in (a for a in points if not HEADER_POINT.match(a)):
            idx = insertion_index(lines, at, addr)
            for k in ks:
                copy = work / name(len(todo))
                copy.write_bytes(
                    "\n".join(lines[:idx] + probe(k, eol) + lines[idx:]).encode("utf-8")
                )
                todo.append((at, k, copy))
        with concurrent.futures.ThreadPoolExecutor(max_workers=jobs) as pool:
            futs = {pool.submit(check, c, flags, addr): (at, k, c) for at, k, c in todo}
            for fut in concurrent.futures.as_completed(futs):
                at, k, c = futs[fut]
                record(at, k, *fut.result())
                c.unlink()
        # points in a header: the header itself changes, one k at a time
        heads = [a for a in points if HEADER_POINT.match(a)]
        if heads:
            copy = work / name(9999)
            copy.write_bytes("\n".join(lines).encode("utf-8"))
            for at in heads:
                f, ln = at.rsplit(":", 1)
                path = Path(f) if Path(f).is_absolute() else (daodb.REPO / f)
                saved.setdefault(path, path.read_bytes())
                current = path.read_bytes()
                base = current.decode("utf-8").split("\n")
                hend = "\r" if base and base[0].endswith("\r") else ""
                i = int(ln) - 1
                try:
                    for k in ks:
                        path.write_bytes(
                            "\n".join(base[:i] + probe(k, hend) + base[i:]).encode(
                                "utf-8"
                            )
                        )
                        record(at, k, *check(copy, flags, addr))
                finally:
                    path.write_bytes(current)
            copy.unlink()
    finally:
        for c in work.glob("*"):
            c.unlink()
        work.rmdir()
    return results


if __name__ == "__main__":
    sys.exit(main())
