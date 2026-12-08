#!/usr/bin/env python3
"""DAODecomp code-quality, hygiene, and byte-safe format/lint tool.

Checks:
  1. Secrets & copyright hygiene: no built-in DLC Blowfish passwords, no external proprietary refs.
  2. Crutches & hacks: no #include "../src/...", no __declspec(naked), no hardcoded exe address casts.
  3. Stand-in hygiene: consolidated class/module .cpp files and include/ headers must stay clean;
     tracks legacy stand-in count in unconsolidated 0x*.cpp files.
  3b. Marker registries (tools/nonmatching.py), hard violations: every `// NONMATCHING:` marker has its row in
     dev/nonmatching.tsv (same diff_bytes, its file in the row's file column) and every row a marker; every
     `// HACK(0x<ADDR>)` address in src/ or include/ has its row in dev/hack-matches.tsv and every row a marker.
  3c. Name splits (--strict): the measuring link's counts of exe addresses with several names, unproven references
      and type mismatches (build/link/plain/name_splits.json, tools/link/name_splits.py) must not exceed
      dev/name-splits-baseline.json.
  3d. Stand-in kinds the check of 3 does not see (--strict; tools/standin_kinds.py): fake overloads, placeholders used
      as if real, class copies in any src/ file (the legacy and leftover ones too), Fesl stand-in classes, functions a
      warning pragma (4716/4715/4033) lets fall off their end without a HACK marker and row; each kind's
      total must not exceed dev/stand-in-baseline.json. --standin-tsv FILE lists them per file; --standin-update lowers
      the baseline to the current totals.
  4. Byte-safe formatting (--format FILE): runs clang-format only if tools/daocheck.py remains MATCH.
  5. Project status (--status): unit counts, worklist progress, and latest plain link metrics.

Usage:
  python tools/lint.py                   # run all lint checks
  python tools/lint.py --strict          # also fail on any stand-ins in consolidated .cpp files
  python tools/lint.py --status          # print build/link/worklist progress summary
  python tools/lint.py --format FILE     # byte-safe clang-format on FILE (verifies daocheck MATCH)
"""

import argparse
import json
import os
import re
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import workgraph  # noqa: E402
import nonmatching  # noqa: E402

sys.path.insert(0, str(ROOT / "tools" / "link"))
import name_splits  # noqa: E402
import standin_kinds  # noqa: E402

_HOME_USER = os.path.basename(os.path.expanduser("~"))

FORBIDDEN_PATTERNS = [
    (
        "Local user home path (PII)",
        re.compile(
            r"(?i)(?:(?:[a-z]:|/[a-z])[/\\]+users[/\\]+|/home/|/Users/)[A-Za-z0-9._-]+"
        ),
    ),
    ("Raw __declspec(naked)", re.compile(r"__declspec\s*\(\s*naked\s*\)")),
    ("Cross-src #include hack", re.compile(r'#\s*include\s*[<"](?:\.\./)+src/')),
    (
        "Hardcoded exe address deref",
        re.compile(r"\*\s*\([^)]*\*\s*\)\s*0x00[4-9A-Fa-f][0-9A-Fa-f]{5}\b"),
    ),
]


def _dlc_password_pattern():
    """The DLC archives' built-in passwords, read from the exe through the `// KEYDATA` declarations
    (tools/extract_keys.py): a source that spells one out is rejected. None when the exe cannot be read."""
    try:
        import extract_keys

        words = [w for w in extract_keys.texts() if w]
    except (Exception, SystemExit):
        return None
    return (
        re.compile(r"\b(?:" + "|".join(map(re.escape, words)) + r")\b")
        if words
        else None
    )


_DLC_RX = _dlc_password_pattern()
if _DLC_RX is not None:
    FORBIDDEN_PATTERNS.append(("DLC password literal", _DLC_RX))
WITHHELD = {"DLC password literal"}  # reported without the matched text

if _HOME_USER and len(_HOME_USER) >= 3:
    FORBIDDEN_PATTERNS.append(
        ("Local username (PII)", re.compile(r"(?i)\b" + re.escape(_HOME_USER) + r"\b"))
    )

RAW_ASM_RX = re.compile(r"\b__asm\b")
RAW_ASM_ALLOWLIST = {
    "include/dao_x87.h",
    "src/Core/CpuFeatures.cpp",
}

INCLUDE_LINE_RX = re.compile(r"^\s*#\s*include\s+([<\"][^>\"]+[>\"])")
MID_INCLUDE_ALLOWLIST = {
    "src/Core/Map.cpp",
    "src/Data/SmartObject.cpp",
    "src/Input/GroupedInputMappings.cpp",
    "src/Online/Offer_Rest.cpp",
    "src/Physics/PhysicsTrigger.cpp",
    "src/Rendering/Morph.cpp",
    "src/Rendering/ValueRef.cpp",
    "src/ThirdParty_Scaleform/GFxASCharacter.cpp",
}


def _check_include_hygiene(rel, text, is_cpp):
    """Flag mid-file #includes (after the first // FUNCTION:) and duplicate top-level #includes."""
    errs = []
    seen = set()
    seen_fn = False
    if_depth = 0
    for line_no, line in enumerate(text.splitlines(), 1):
        s = line.strip()
        if re.match(r"^#\s*if", s):
            if_depth += 1
            continue
        if re.match(r"^#\s*endif", s):
            if_depth = max(0, if_depth - 1)
            continue
        if is_cpp and s.startswith("// FUNCTION:"):
            seen_fn = True
            continue
        m = INCLUDE_LINE_RX.match(line)
        if not m:
            continue
        hdr = m.group(1)
        if is_cpp and seen_fn and rel not in MID_INCLUDE_ALLOWLIST:
            errs.append(
                f"{rel}:{line_no}: Mid-file #include after function body: {hdr}"
            )
        if if_depth == 0 and "NoWinClassMacros" not in hdr:
            if hdr in seen:
                errs.append(f"{rel}:{line_no}: Duplicate #include: {hdr}")
            else:
                seen.add(hdr)
    return errs


def iter_code_files():
    for base in (ROOT / "include", ROOT / "src"):
        if not base.exists():
            continue
        for p in sorted(base.rglob("*")):
            if p.suffix.lower() in (".h", ".hpp", ".cpp", ".c"):
                yield p


FUNC_ANNOT_RX = re.compile(
    r"//\s*FUNCTION:\s*(?:DAO\s+)?(0x[0-9a-fA-F]+)[ \t]*([^\r\n]*)"
)


def _is_comdat_annotation(named, head):
    """True when a // FUNCTION: annotation emits a COMDAT (SELECT_ANY) that link.exe merges across TUs:
    a named annotation (header template/inline/explicit instantiation), an inline/__forceinline definition,
    or a template/explicit instantiation (not a non-inline full specialization `template <>`)."""
    if named:
        return True
    if re.search(r"\b(?:inline|__forceinline)\b", head):
        return True
    if re.search(r"\btemplate\b", head) and not re.search(r"\btemplate\s*<\s*>", head):
        return True
    return False


def _scan_function_annotations(rel, text, by_addr):
    if "FUNCTION:" not in text:
        return
    code = standin_kinds.classdb.strip(text)
    for m in FUNC_ANNOT_RX.finditer(text):
        addr = int(m.group(1), 16)
        named = m.group(2).strip()
        line_no = text.count("\n", 0, m.start()) + 1
        # Collect the declaration/definition header up to its '{' or ';' (blanked of comments/strings)
        rest = code[m.end() :]
        end = len(rest)
        for ch in ("{", ";"):
            idx = rest.find(ch)
            if 0 <= idx < end:
                end = idx
        head = rest[: min(end, 400)]
        by_addr.setdefault(addr, []).append(
            (rel, line_no, named, _is_comdat_annotation(named, head))
        )


def duplicate_function_violations(by_addr):
    """Flag duplicate // FUNCTION: annotations that cause LNK4006/LNK2005 duplicate definitions
    (non-COMDAT duplicates across files, or duplicate addresses within one file unless distinct named folds)."""
    out = []
    for addr, entries in sorted(by_addr.items()):
        if len(entries) < 2:
            continue
        by_file = {}
        for e in entries:
            by_file.setdefault(e[0], []).append(e)
        for rel, fent in by_file.items():
            if len(fent) > 1:
                names = [x[2] for x in fent]
                if not (all(names) and len(set(names)) == len(names)):
                    lines = ", ".join(str(x[1]) for x in fent)
                    out.append(
                        f"{rel}:{fent[0][1]}: Duplicate // FUNCTION: 0x{addr:08X} in same file (lines {lines})"
                    )
        if len(by_file) > 1 and not all(e[3] for e in entries):
            first = entries[0]
            for rel, line_no, _named, _comdat in entries[1:]:
                out.append(
                    f"{rel}:{line_no}: Duplicate non-COMDAT // FUNCTION: 0x{addr:08X} "
                    f"(also in {first[0]}:{first[1]}; use inline __declspec(noinline) or remove duplicate)"
                )
    return out


def run_lint(strict=False, standin_tsv=None, standin_update=False):
    hard_errors = []
    consolidated_standins = []
    header_standins = []
    legacy_ox_standins = 0
    total_cpp = 0
    total_ox = 0
    nm_marks = {}  # address -> (file, line, diff_bytes)
    hack_marks = {}  # address -> first file:line
    func_annots = {}  # address -> [(file, line, named, is_comdat)]

    for p in iter_code_files():
        rel = p.relative_to(ROOT).as_posix()
        text = p.read_text(encoding="utf-8", errors="replace")

        for label, rx in FORBIDDEN_PATTERNS:
            m = rx.search(text)
            if m:
                line_no = text.count("\n", 0, m.start()) + 1
                shown = "(withheld)" if label in WITHHELD else m.group(0)
                hard_errors.append(f"{rel}:{line_no}: {label}: {shown}")

        marks, probs = nonmatching.markers(text)
        hard_errors += [f"{rel}:{x[len('line ') :]}" for x in probs]
        for addr, (line_no, n, _why) in marks.items():
            if addr in nm_marks:
                hard_errors.append(
                    f"{rel}:{line_no}: NONMATCHING 0x{addr:08X} is also marked in {nm_marks[addr][0]}"
                )
            else:
                nm_marks[addr] = (rel, line_no, n)
        for addr, line_no in nonmatching.hack_markers(text).items():
            hack_marks.setdefault(addr, f"{rel}:{line_no}")

        is_upstream_sdk = rel.startswith(("include/EASTL/", "include/EABase/"))

        if rel not in RAW_ASM_ALLOWLIST and not is_upstream_sdk:
            m = RAW_ASM_RX.search(text)
            if m:
                line_no = text.count("\n", 0, m.start()) + 1
                hard_errors.append(f"{rel}:{line_no}: Raw inline __asm: {m.group(0)}")

        if not is_upstream_sdk:
            hard_errors += _check_include_hygiene(
                rel, text, p.suffix.lower() in (".cpp", ".c")
            )

        if p.suffix.lower() in (".cpp", ".c"):
            total_cpp += 1
            _scan_function_annotations(rel, text, func_annots)
            is_ox = p.name.startswith("0x")
            if is_ox:
                total_ox += 1
            dirty = bool(workgraph.DIRTY.search(workgraph._strip_decl_only_std(text)))
            if dirty:
                if is_ox:
                    legacy_ox_standins += 1
                else:
                    consolidated_standins.append(rel)
        elif p.suffix.lower() in (".h", ".hpp"):
            # Exclude VC8 explicit-specialization helper headers and upstream open-source EA SDK headers
            if p.name != "VC8StringOperations.h" and not is_upstream_sdk:
                if workgraph.DIRTY.search(workgraph._strip_decl_only_std(text)):
                    header_standins.append(rel)

    hard_errors += duplicate_function_violations(func_annots)
    hard_errors += registry_violations(nm_marks, hack_marks)

    print(
        f"Scanned {total_cpp:,} .cpp ({total_cpp - total_ox:,} consolidated, {total_ox:,} 0x*.cpp)"
    )
    print(f"  Hard violations (secrets/hacks/naked/cross-src): {len(hard_errors)}")
    for e in hard_errors[:30]:
        print(f"    ERROR: {e}")
    print(f"  Consolidated .cpp with stand-ins: {len(consolidated_standins)}")
    for c in consolidated_standins[:15]:
        print(f"    WARN:  {c}")
    if len(consolidated_standins) > 15:
        print(f"    ... +{len(consolidated_standins) - 15} more")
    print(f"  Headers with stand-ins:           {len(header_standins)}")
    print(f"  Legacy 0x*.cpp with stand-ins:    {legacy_ox_standins}")
    print(
        f"  NONMATCHING: {len(nm_marks)} marked, {len(nonmatching.registry()[0])} registered | "
        f"HACK: {len(hack_marks)} addresses marked, {len(nonmatching.hack_registry()[0])} registered"
    )
    splits_ok, splits_msg = name_splits.gate()
    print(f"  Name splits (measuring link):     {splits_msg}")
    kinds = standin_kinds.census()
    kinds_ok, kinds_msg = standin_kinds.gate(kinds)
    print(f"  Stand-in kinds:                   {kinds_msg}")
    if standin_tsv:
        print(
            f"    {standin_kinds.write_tsv(kinds, standin_tsv)} rows written to {standin_tsv}"
        )
    if standin_update:
        print(
            f"    {standin_kinds.BASELINE.relative_to(ROOT).as_posix()} {standin_kinds.update(kinds)}"
        )

    if hard_errors:
        return 1
    if strict and (
        consolidated_standins
        or header_standins
        or splits_ok is False
        or kinds_ok is False
    ):
        return 1
    return 0


def registry_violations(nm_marks, hack_marks):
    """NONMATCHING markers vs dev/nonmatching.tsv and HACK markers vs dev/hack-matches.tsv, both ways."""
    out = []
    rows, probs = nonmatching.registry()
    reg = nonmatching.registry_path()
    reg_name = reg.relative_to(ROOT).as_posix() if ROOT in reg.parents else str(reg)
    out += probs
    for addr, (rel, line_no, n) in sorted(nm_marks.items()):
        r = rows.get(addr)
        if r is None:
            out.append(
                f"{rel}:{line_no}: NONMATCHING 0x{addr:08X} has no row in {reg_name}"
            )
            continue
        if r.get("diff_bytes") != str(n):
            out.append(
                f"{rel}:{line_no}: NONMATCHING 0x{addr:08X} says {n} bytes differ, {reg_name} says "
                f"{r.get('diff_bytes')}"
            )
        if rel not in [f.strip() for f in r.get("file", "").split(",")]:
            out.append(
                f"{reg_name}:{r['line']}: 0x{addr:08X} names file {r.get('file')!r}, its marker is in {rel}"
            )
    for addr, r in sorted(rows.items()):
        if addr not in nm_marks:
            out.append(
                f"{reg_name}:{r['line']}: 0x{addr:08X} has no NONMATCHING marker in src/"
            )
    hrows, hprobs = nonmatching.hack_registry()
    hreg = nonmatching.hack_registry_path()
    hreg_name = hreg.relative_to(ROOT).as_posix() if ROOT in hreg.parents else str(hreg)
    out += hprobs
    for addr, where in sorted(hack_marks.items()):
        if addr not in hrows:
            out.append(f"{where}: HACK(0x{addr:08X}) has no row in {hreg_name}")
    for addr, r in sorted(hrows.items()):
        if addr not in hack_marks:
            out.append(
                f"{hreg_name}:{r['line']}: 0x{addr:08X} has no HACK(0x{addr:08X}) marker in src/ or include/"
            )
    return out


def run_status():
    all_cpp = list((ROOT / "src").rglob("*.cpp"))
    ox = [p for p in all_cpp if p.name.startswith("0x")]
    print(
        f"src/ units: {len(all_cpp):,} total ({len(all_cpp) - len(ox):,} consolidated, {len(ox):,} 0x*.cpp)"
    )
    wl = ROOT / "dev" / "worklist.tsv"
    if wl.exists():
        rows = [
            line.split("\t")
            for line in wl.read_text(encoding="utf-8").splitlines()[1:]
            if line.strip()
        ]
        # Count live matches in src/
        matched = set()
        for p in all_cpp:
            t = p.read_text(encoding="utf-8", errors="replace")
            for m in re.finditer(r"//\s*FUNCTION:\s*(0x[0-9A-Fa-f]+)", t):
                matched.add(int(m.group(1), 16))
        wl_addrs = {int(r[0], 16) for r in rows}
        done = len(wl_addrs & matched)
        print(
            f"worklist:   {done:,} / {len(wl_addrs):,} matched ({100.0 * done / max(len(wl_addrs), 1):.2f}%)"
        )
    summ = ROOT / "build" / "link" / "plain" / "summary.json"
    if summ.exists():
        s = json.loads(summ.read_text(encoding="utf-8"))
        c = s.get("compare") or {}
        ident = c.get("identical", 0)
        equiv = c.get("equivalent", 0)  # NONMATCHING functions (tools/nonmatching.py)
        diff = c.get("differs", 0)
        tot = ident + equiv + diff
        pct = (100.0 * ident / tot) if tot else 0.0
        print(
            f"plain link: {s.get('objects', 0):,} objs | {ident:,}/{tot:,} byte-identical ({pct:.2f}%), "
            f"{equiv:,} NONMATCHING | "
            f"unresolved={s.get('unresolved_symbols', '?')} | dups={s.get('duplicate_symbols', '?')}"
        )
    return 0


def find_llvm_tool(name):
    t = shutil.which(name)
    if t:
        return t
    for cand in (
        Path(r"C:\Program Files\LLVM\bin") / (name + ".exe"),
        Path(r"C:\Program Files (x86)\LLVM\bin") / (name + ".exe"),
    ):
        if cand.is_file():
            return str(cand)
    return None


def find_clang_format():
    return find_llvm_tool("clang-format")


def clang_vc8_args():
    import daocheck  # noqa: E402

    dxsdk = (
        Path(os.environ.get("DAO_DXSDK_ROOT", r"C:\toolchains\dxsdk-nov2007\x"))
        / "Include"
    )
    inc_dirs = [
        daocheck.MSVC / "VC" / "include",
        daocheck.MSVC / "SDK" / "Include",
        dxsdk,
        daocheck.PHYSX / "SDKs" / "Physics" / "include",
        daocheck.PHYSX / "SDKs" / "Foundation" / "include",
        daocheck.PHYSX / "SDKs" / "PhysXLoader" / "include",
        daocheck.PHYSX / "SDKs" / "Cooking" / "include",
        daocheck.PHYSX / "SDKs" / "NxCharacter" / "include",
    ] + [
        d
        for d in (list(daocheck.FMOD_INCLUDE) + list(daocheck.THIRD_PARTY_INCLUDE))
        if d.exists()
    ]
    args = [
        "--driver-mode=cl",
        "-m32",
        "/X",
        "/clang:-nobuiltininc",
        "/GR",
        "/EHsc",
        "/DWIN32",
        "/D_WINDOWS",
        "/DNDEBUG",
        "/D_CRT_SECURE_NO_WARNINGS",
        "/D_CRT_NONSTDC_NO_DEPRECATE",
        "/D_Complex=_Complex_vc8",
        "/clang:-fms-compatibility-version=14.00",
        "-Wno-microsoft",
        "-Wno-ignored-attributes",
        "-Wno-invalid-offsetof",
        "-Wno-pragma-pack",
        "-Wno-vla-extension-static-assert",
        "-Wno-gnu-folding-constant",
        "-I",
        str(ROOT / "include"),
        "-I",
        str(ROOT / "include" / "gfx"),
    ]
    for d in inc_dirs:
        args += ["/imsvc", str(d)]
    return args


def run_tidy(targets):
    ct = find_llvm_tool("clang-tidy")
    if not ct:
        print(
            "clang-tidy not found on PATH or in C:\\Program Files\\LLVM\\bin.",
            file=sys.stderr,
        )
        return 1
    cmd = (
        [ct, "--config-file=" + str(ROOT / ".clang-tidy")]
        + targets
        + ["--"]
        + clang_vc8_args()
    )
    r = subprocess.run(
        cmd,
        cwd=str(ROOT),
        capture_output=True,
        text=True,
        errors="replace",
        check=False,
    )
    if r.stdout:
        print(r.stdout, end="")
    if r.stderr:
        print(r.stderr, end="", file=sys.stderr)
    return r.returncode


def run_format(target_str, check_only=False):
    cf = find_clang_format()
    if not cf:
        print(
            "clang-format not found on PATH or in C:\\Program Files\\LLVM\\bin.",
            file=sys.stderr,
        )
        return 1
    p = Path(target_str)
    if not p.is_absolute():
        p = ROOT / p
    if not p.is_file():
        print(f"Not a file: {p}", file=sys.stderr)
        return 1
    orig = p.read_text(encoding="utf-8", errors="replace")
    r = subprocess.run(
        [cf, "-style=file", str(p)],
        capture_output=True,
        text=True,
        cwd=str(ROOT),
        check=False,
    )
    if r.returncode != 0:
        print(r.stderr, file=sys.stderr)
        return r.returncode
    formatted = r.stdout
    if formatted == orig:
        print(f"OK (already formatted): {p.relative_to(ROOT).as_posix()}")
        return 0
    if check_only:
        print(f"NEEDS FORMAT: {p.relative_to(ROOT).as_posix()}")
        return 1
    # Byte-safety check before touching the file: run daocheck on formatted copy
    with tempfile.TemporaryDirectory() as td:
        tmp = Path(td) / p.name
        tmp.write_text(formatted, encoding="utf-8")
        pr = subprocess.run(
            [sys.executable, str(ROOT / "tools" / "daocheck.py"), "--json", str(tmp)],
            capture_output=True,
            text=True,
            cwd=str(ROOT),
            check=False,
        )
        if pr.returncode != 0:
            print(
                f"ABORTED format on {p.name}: formatted copy failed daocheck (rc={pr.returncode})",
                file=sys.stderr,
            )
            return 1
        try:
            res = json.loads(pr.stdout[pr.stdout.index("[") :])
        except Exception:
            print(
                f"ABORTED format on {p.name}: formatted copy failed to compile",
                file=sys.stderr,
            )
            return 1
        rows = res if isinstance(res, list) else res.get("results", [])
        # a NONMATCHING function keeps exactly the byte count its marker records
        marks = nonmatching.markers(formatted)[0]

        def want(x):
            return (
                marks.get(int(x["address"], 16), (0, -1))[1]
                if x.get("nonmatching")
                else 0
            )

        if not rows or not all(
            x.get("byte_diffs", 1) == want(x)
            and (x.get("nonmatching") or x.get("match"))
            for x in rows
        ):
            print(
                f"ABORTED format on {p.name}: byte diff detected after formatting!",
                file=sys.stderr,
            )
            return 1
    p.write_text(formatted, encoding="utf-8")
    print(f"FORMATTED (byte-verified 0 diffs): {p.relative_to(ROOT).as_posix()}")
    return 0


def main():
    ap = argparse.ArgumentParser(
        description="DAODecomp lint, status, and byte-safe formatter."
    )
    ap.add_argument(
        "--strict",
        action="store_true",
        help="Fail on stand-ins in consolidated .cpp or include/ headers",
    )
    ap.add_argument(
        "--status", action="store_true", help="Show project unit/worklist/link metrics"
    )
    ap.add_argument(
        "--format",
        metavar="FILE",
        help="Format FILE with clang-format only if byte-identical",
    )
    ap.add_argument(
        "--format-check", metavar="FILE", help="Check if FILE matches .clang-format"
    )
    ap.add_argument(
        "--tidy",
        nargs="+",
        metavar="FILE",
        help="Run clang-tidy (.clang-tidy) against VC8 SDK headers",
    )
    ap.add_argument(
        "--standin-tsv",
        metavar="FILE",
        help="List the stand-in kinds per file (kind, file, count, items)",
    )
    ap.add_argument(
        "--standin-update",
        action="store_true",
        help="Lower dev/stand-in-baseline.json to the current totals (refused when one grew)",
    )
    args = ap.parse_args()

    if args.tidy:
        return run_tidy(args.tidy)
    if args.format:
        return run_format(args.format, check_only=False)
    if args.format_check:
        return run_format(args.format_check, check_only=True)
    if args.status:
        return run_status()
    return run_lint(
        strict=args.strict,
        standin_tsv=args.standin_tsv,
        standin_update=args.standin_update,
    )


if __name__ == "__main__":
    raise SystemExit(main())
