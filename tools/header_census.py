#!/usr/bin/env python3
"""Full census of DAOrigins.exe classes vs include/ headers + parallel standalone compile audit.

Usage:
    python tools/header_census.py                   # full missing-class & compile audit
    python tools/header_census.py --no-compile      # skip cl /Zs sweep across include/
    python tools/header_census.py --json out.json   # save full census report
"""

import argparse
import collections
import json
import re
import subprocess
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import alloc_index  # noqa: E402
import daocheck  # noqa: E402
import daodb  # noqa: E402
import header_gen  # noqa: E402
import header_spans  # noqa: E402

SKIP_PREFIXES = (
    "std::",
    "stdext::",
    "boost::",
    "FMOD::",
    "IDirect3D",
    "D3DX",
    "ATL::",
    "__",
    "Stub",
    "FUN_",
    "thunk_",
    "?",
    "`",
    ".",
)
SDK_EXACT = {"std", "stdext", "boost", "FMOD", "D3D"}


def is_skip_owner(name):
    if not name or name in SDK_EXACT:
        return True
    if any(name.startswith(p) for p in SKIP_PREFIXES):
        return True
    if "<" in name or "`" in name or "$" in name or " " in name or "@" in name:
        return True
    return False


def main():
    ap = argparse.ArgumentParser(
        description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter
    )
    ap.add_argument("--repo", default=".")
    ap.add_argument("--no-compile", action="store_true")
    ap.add_argument("--jobs", type=int, default=16)
    ap.add_argument("--json", default=None)
    args = ap.parse_args()

    repo = Path(args.repo).resolve()
    inc = repo / "include"

    # 1. All classes defined in include/
    defined = collections.defaultdict(list)
    headers = sorted(inc.rglob("*.h"))
    for p in headers:
        rel = p.relative_to(inc).as_posix()
        t = p.read_text(encoding="utf-8", errors="replace")
        for name, _, _ in header_spans.class_spans(t):
            defined[name].append(rel)

    # 2. All RTTI classes from exe
    ev = header_gen.exe_evidence()
    rtti_all = set(ev.records.keys())
    rtti_spellable = {c for c in rtti_all if not is_skip_owner(c)}

    # 3. All class owners from DAOAddressLibrary (functions with Class::Method)
    lib_owners = collections.defaultdict(list)
    for va, row in daodb.table().items():
        if row.get("kind") != "function":
            continue
        n = row.get("name") or ""
        if "::" not in n:
            continue
        base = re.sub(r"\(.*$", "", n)
        if "<" in base or "`" in base or "$" in base:
            continue
        owner = base.rsplit("::", 1)[0]
        if is_skip_owner(owner):
            continue
        lib_owners[owner].append(va)

    # Distinguish true classes vs pure namespaces using:
    # (a) in RTTI, (b) has ctor/dtor (Owner::Short or Owner::~Short), (c) in structs.csv, (d) any __thiscall method (reads_ecx_first)
    import exe_functions as F

    structs_set = set(daodb.structs().keys())

    def classify_owner(owner):
        if owner in rtti_spellable:
            return "rtti"
        short = owner.split("::")[-1]
        vas = lib_owners[owner]
        names = [(daodb.table().get(v, {}).get("name") or "") for v in vas]
        has_lifecycle = any(
            re.sub(r"\(.*$", "", nm).rsplit("::", 1)[-1] in (short, "~" + short)
            for nm in names
        )
        if has_lifecycle:
            return "ctor_dtor_class"
        if owner in structs_set:
            return "structs_class"
        if any(F.reads_ecx_first(v) for v in vas[:8]):
            return "thiscall_class"
        return "namespace_or_static"

    missing_rtti = sorted(c for c in rtti_spellable if c not in defined)
    missing_lib_owners = sorted(
        c for c in (set(lib_owners) - rtti_spellable) if c not in defined
    )

    missing_non_rtti_classes = []
    missing_namespaces = []
    for owner in missing_lib_owners:
        kind = classify_owner(owner)
        if kind == "namespace_or_static":
            missing_namespaces.append((owner, len(lib_owners[owner])))
        else:
            missing_non_rtti_classes.append((owner, kind, len(lib_owners[owner])))

    # Also check structs.csv entries missing from include/
    missing_structs = sorted(
        s
        for s in structs_set
        if not is_skip_owner(s)
        and s not in defined
        and s not in rtti_spellable
        and s not in lib_owners
    )

    print("=== INCLUDE/ CLASS COVERAGE ===")
    print(
        "Headers in include/: %d; distinct defined classes: %d"
        % (len(headers), len(defined))
    )
    print(
        "RTTI classes (spellable, non-template): %d -> in include/: %d, MISSING: %d"
        % (
            len(rtti_spellable),
            len(rtti_spellable) - len(missing_rtti),
            len(missing_rtti),
        )
    )
    for c in missing_rtti:
        vtab = ev.vftable(c)
        alloc = alloc_index.allocations(
            int(vtab["address"], 16) if vtab else None, ev.constructors(c)
        )
        sz = collections.Counter(n for _, n, _ in alloc).most_common(1)
        print(
            "  MISS_RTTI  %-50s slots=%2d funcs=%2d alloc=%s"
            % (
                c,
                len(vtab["slots"]) if vtab else 0,
                len(lib_owners.get(c, [])),
                hex(sz[0][0]) if sz else "?",
            )
        )

    print(
        "Non-RTTI address-library class owners: %d -> MISSING: %d (plus %d pure namespaces/static buckets)"
        % (
            len(set(lib_owners) - rtti_spellable),
            len(missing_non_rtti_classes),
            len(missing_namespaces),
        )
    )
    by_kind = collections.Counter(k for _, k, _ in missing_non_rtti_classes)
    print("  missing non-RTTI by kind:", dict(by_kind))
    for owner, kind, nf in sorted(
        missing_non_rtti_classes, key=lambda x: (-x[2], x[0])
    )[:40]:
        sub = daodb.subsystem(lib_owners[owner][0]) if lib_owners[owner] else "?"
        print("  MISS_CLS   %-50s kind=%-15s funcs=%3d sub=%s" % (owner, kind, nf, sub))
    if len(missing_non_rtti_classes) > 40:
        print("  ... and %d more" % (len(missing_non_rtti_classes) - 40))

    print("structs.csv-only entries missing from include/: %d" % len(missing_structs))
    for s in missing_structs[:20]:
        print("  MISS_STR   %s" % s)

    compile_fails = []
    if not args.no_compile:
        print(
            "\n=== FULL INCLUDE/ STANDALONE COMPILE SWEEP (%d headers, %d jobs) ==="
            % (len(headers), args.jobs)
        )
        CL = str(daocheck.MSVC / "VC" / "Bin" / "cl.exe")
        FLAGS = 0x08000000 | 0x00004000
        with tempfile.TemporaryDirectory(
            prefix="census_", dir=str((repo / "build").resolve())
        ) as tmp:
            w = Path(tmp)
            env = daocheck.compiler_environment(w, repo)
            rels = [p.relative_to(inc).as_posix() for p in headers]

            def ck(ih):
                i, rel = ih
                cpp = w / ("h_%d.cpp" % i)
                cpp.write_text('#include "%s"\n' % rel, encoding="utf-8")
                p = subprocess.run(
                    [CL, "/nologo", "/Zs", "/EHsc", "/GR", "/W0", str(cpp)],
                    cwd=w,
                    env=env,
                    capture_output=True,
                    text=True,
                    errors="replace",
                    creationflags=FLAGS,
                    check=False,
                )
                if p.returncode:
                    err = next(
                        (
                            line
                            for line in (p.stdout + p.stderr).splitlines()
                            if "error " in line
                        ),
                        (p.stdout + p.stderr).strip()[:160],
                    )
                    return rel, err
                return rel, None

            with ThreadPoolExecutor(args.jobs) as ex:
                for rel, err in ex.map(ck, enumerate(rels)):
                    if err:
                        compile_fails.append((rel, err))
        print(
            "Standalone compile: %d/%d PASS, %d FAIL"
            % (len(headers) - len(compile_fails), len(headers), len(compile_fails))
        )
        for rel, err in compile_fails[:40]:
            print("  COMPILE_FAIL %-50s %s" % (rel, err[-140:]))
        if len(compile_fails) > 40:
            print("  ... and %d more" % (len(compile_fails) - 40))

    if args.json:
        out = dict(
            total_headers=len(headers),
            defined_classes=len(defined),
            missing_rtti=missing_rtti,
            missing_non_rtti_classes=[
                dict(name=o, kind=k, funcs=n) for o, k, n in missing_non_rtti_classes
            ],
            missing_namespaces=[dict(name=o, funcs=n) for o, n in missing_namespaces],
            missing_structs=missing_structs,
            compile_fails=[dict(header=h, error=e) for h, e in compile_fails],
        )
        Path(args.json).write_text(json.dumps(out, indent=2), encoding="utf-8")
        print("wrote", args.json)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
