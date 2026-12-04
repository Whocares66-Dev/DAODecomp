"""A custom DAOrigins.exe built from our source on the user's own machine: our objects, plus whatever the source does not
supply yet taken from the user's own exe at build time (tools/link/exefill.py), linked by link.exe (VC8 SP1, the
game's flags) into a drop-in replacement for the game's executable. BUILD.md section 6.

  extract  checks that the image is the exe the decompilation targets (GOG 1.05.13263.0), then refreshes the
           measurements the build decides by: the plain objects (tools/link/build_objs.py; tools/extract_keys.py writes
           the data the repository only names, where it exists), the measuring link's comparison
           (tools/link/measure_link.py), code_coverage's identical pairs (tools/link/code_coverage.py) and
           data_compare's placed data (tools/link/data_compare.py). Run it again whenever source, headers or the
           recipe change.
  build    the final link's objects (measure_link.prepare, as tools/link/final_link.py: our vftables stay ours, the
           exe's export table) linked with import libraries only: the C runtime and third-party library members with
           a function code_coverage pairs as identical are linked as objects (their data and other functions bound to
           the exe's copies), the rest of those libraries is the exe's, one copy, bound by the addresses our matched
           code proves. exefill decides per exe range who supplies it, patches the renamed objects (aliases,
           redirects) and writes the exe-filled objects; link.exe owns every address, import and relocation (no
           /FORCE); then the resources and the load configuration as the final link does (final_link.post_link), then
           the audits. Only when every audit passes is
           build/custom-exe/DAOrigins.exe written, with DAOrigins.map and DAOrigins.pdb next to it (a crash address is
           looked up in the map).

Everything goes to the ignored build/custom-exe/ and stays there: it holds parts of the user's exe and must never be
committed or shared. Nothing is written into a game folder: the coordinator or the user copies DAOrigins.exe into the
game's bin_ship folder (keep the original), where the game runs it with that folder as its working directory.

Outputs build/custom-exe/{DAOrigins.exe, DAOrigins.map, DAOrigins.pdb, coverage.json, audit.json, build.json,
extract.json, link/ (objects, link.log, the linker's DragonAge.exe), gen/ (the exe-filled objects)}.
usage: python tools/custom_exe.py extract [--image EXE] [--jobs 4]
       python tools/custom_exe.py build [--jobs 4]
"""

import argparse
import hashlib
import json
import os
import shutil
import struct
import subprocess
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
OUT = ROOT / "build" / "custom-exe"
LINKDIR = OUT / "link"
GEN = OUT / "gen"
NAME = "DragonAge"  # the name the exe was linked under (its export directory names it)
RUNNABLE = "DAOrigins.exe"
# the exe the decompilation targets: DAOrigins.exe of the GOG release 1.05.13263.0 (a digest, not the exe)
TARGET_SHA256 = "7e719cac4b6c138ec9114a6089e651c5409c77cffcf0bc58b8ef633c1289859c"
NO_WINDOW_LOW = 0x08000000 | 0x00004000


def check_image(path):
    p = Path(path)
    if not p.is_file():
        raise SystemExit("custom_exe: no exe at %s" % p)
    digest = hashlib.sha256(p.read_bytes()).hexdigest()
    if digest != TARGET_SHA256:
        raise SystemExit(
            "custom_exe: %s is not the exe this decompilation targets (DAOrigins.exe, GOG 1.05.13263.0; "
            "sha256 %s, got %s). Steam and EA builds of 1.05 differ (a DRM wrapper, another link)."
            % (p, TARGET_SHA256, digest)
        )
    return p.resolve(), digest


def run_step(args, log, env):
    t0 = time.time()
    with open(log, "w", encoding="utf-8", errors="replace") as f:
        r = subprocess.run(
            [sys.executable] + args,
            cwd=str(ROOT),
            stdout=f,
            stderr=subprocess.STDOUT,
            env=env,
            creationflags=NO_WINDOW_LOW,
            check=False,
        )
    tail = (
        Path(log)
        .read_text(encoding="utf-8", errors="replace")
        .strip()
        .splitlines()[-3:]
    )
    print(
        "[custom-exe] %s: exit %d (%d s)\n    %s"
        % (" ".join(args[:2]), r.returncode, time.time() - t0, "\n    ".join(tail)),
        flush=True,
    )
    if r.returncode:
        raise SystemExit("custom_exe: %s failed; see %s" % (" ".join(args), log))


def extract(a):
    image, digest = check_image(a.image)
    OUT.mkdir(parents=True, exist_ok=True)
    env = dict(os.environ, DAO_EXE=str(image))
    logs = OUT / "logs"
    logs.mkdir(exist_ok=True)
    jobs = str(a.jobs)
    skip_plain = False
    if getattr(a, "reuse_plain", False):
        sys.path.insert(0, str(ROOT / "tools" / "link"))
        import build_objs

        plain_dir = ROOT / "build" / "link" / "plain"
        if (
            (plain_dir / "compare.json").exists()
            and (plain_dir / "summary.json").exists()
            and not build_objs.stale("plain")
        ):
            skip_plain = True
            print(
                "[custom-exe] reusing current plain objects and measuring link (--reuse-plain)",
                flush=True,
            )
    if not skip_plain:
        run_step(
            ["tools/link/build_objs.py", "--set", "plain", "--jobs", jobs],
            logs / "build_objs.log",
            env,
        )
        run_step(
            ["tools/link/measure_link.py", "plain", "--jobs", jobs],
            logs / "measure_link.log",
            env,
        )
    run_step(
        ["tools/link/code_coverage.py", "--jobs", jobs], logs / "code_coverage.log", env
    )
    run_step(
        ["tools/link/data_compare.py", "--jobs", jobs], logs / "data_compare.log", env
    )
    (OUT / "extract.json").write_text(
        json.dumps(dict(image=str(image), sha256=digest, time=time.ctime()), indent=1),
        encoding="utf-8",
    )
    print("[custom-exe] measurements refreshed; next: python tools/custom_exe.py build")


# ----------------------------------------------------------------------------------------------- build


def import_libraries(L):
    """(the exe-derived import libraries, the system libraries that import from a DLL, the static libraries left
    out): a library without an import descriptor (dxguid's GUIDs) is not linked, so its names bind to the exe's
    copies like the C runtime's."""
    implibs = L.import_libs()
    syslibs, static = [], []
    only = (
        OUT / "implibs"
    )  # import-only copies of libraries that also hold static members (dinput8's data formats)
    only.mkdir(parents=True, exist_ok=True)
    if only not in L.PRIORITY_LIB_DIRS:
        L.PRIORITY_LIB_DIRS.insert(0, only)
    for n in L.SYSLIBS:
        (only / n).unlink(missing_ok=True)
        path = next((d / n for d in L.lib_dirs() if (d / n).exists()), None)
        if path is None:
            continue
        members = L.read_archive(path)
        imports = [
            m
            for m in members
            if m[1][:4] == b"\0\0\xff\xff"
            or any(
                s.startswith(
                    ("__imp_", "__IMPORT_DESCRIPTOR_", "__NULL_IMPORT_DESCRIPTOR")
                )
                or s.endswith("_NULL_THUNK_DATA")
                for s in m[2]
            )
        ]
        if not any(s.startswith("__IMPORT_DESCRIPTOR_") for m in imports for s in m[2]):
            static.append(n)
            continue
        if len(imports) < len(members):
            L.write_archive(only / n, imports)
            static.append("%s (%d static members)" % (n, len(members) - len(imports)))
        syslibs.append(n)
    return implibs, syslibs, static


def crt_absolutes(L, names):
    """{name: value} of the absolute symbols the C runtime libraries define (__fltused and the like), for names."""
    out = {}
    for lib in (L.CRT_LIB / "libcmt.lib", L.CRT_LIB / "libcpmt.lib"):
        for _n, body, syms in L.read_archive(lib):
            if not set(syms) & names or body[:4] == b"\0\0\xff\xff":
                continue
            _m, nsec, _t, symptr, nsym, _o, _c = struct.unpack_from("<HHIIIHH", body, 0)
            strptr = symptr + 18 * nsym
            i = 0
            while i < nsym:
                raw = body[symptr + 18 * i : symptr + 18 * i + 8]
                value, sec, typ, storage, aux = struct.unpack_from(
                    "<IhHBB", body, symptr + 18 * i + 8
                )
                if raw[:4] == b"\0\0\0\0":
                    (o,) = struct.unpack_from("<I", raw, 4)
                    nm = body[strptr + o :].split(b"\0", 1)[0].decode("latin-1")
                else:
                    nm = raw.rstrip(b"\0").decode("latin-1")
                if storage == 2 and sec == -1 and nm in names:
                    out[nm] = value
                i += 1 + aux
    return out


def make_plan(jobs, source_ranges=None):
    """The plan build() links and tools/link/codegate.py measures: the measurements read, exefill's decisions made
    (what our source supplies, what is redirected to the exe's copy, what the exe fills) up to our_references.
    Returns (plan, ctx, exe, facts, libs, implibs, syslibs)."""
    meta = (
        json.loads((OUT / "extract.json").read_text(encoding="utf-8"))
        if (OUT / "extract.json").exists()
        else None
    )
    if not meta:
        raise SystemExit("custom_exe: run `python tools/custom_exe.py extract` first")
    image, _ = check_image(meta["image"])
    os.environ["DAO_EXE"] = str(image)
    sys.path.insert(0, str(ROOT / "tools" / "link"))
    sys.path.insert(0, str(ROOT / "tools"))
    import exefill as X
    import final_link as F
    import linklib as L
    import measure_link as M

    # a unit that failed to compile has no object: its functions would silently be the exe's
    manifest = json.loads(
        (L.LINK / "plain" / "manifest.json").read_text(encoding="utf-8")
    )
    failed = sorted(
        s for s, r in manifest.items() if isinstance(r, dict) and r.get("ok") is False
    )
    if failed:
        raise SystemExit(
            "custom_exe: %d units failed to compile (fix them, then extract again): %s"
            % (len(failed), ", ".join(failed))
        )
    LINKDIR.mkdir(parents=True, exist_ok=True)
    if F.PSDK.is_dir() and F.PSDK not in L.PRIORITY_LIB_DIRS:
        L.PRIORITY_LIB_DIRS.append(F.PSDK)
    implibs, syslibs, static = import_libraries(L)
    print(
        "[custom-exe] import libraries: %d from the exe, %d system; static libraries left out: %s"
        % (len(implibs), len(syslibs), static),
        flush=True,
    )
    facts = F.exe_facts()
    ns = argparse.Namespace(only=None, jobs=jobs)
    ctx = M.prepare(
        ns,
        LINKDIR,
        only_exports=set(facts["exports"]),
        exe_vftables=False,
        libraries=(implibs, syslibs),
    )
    # the names the linked import libraries define (the first library of each name on the path: the import-only copy
    # where there is one; linklib.library_symbols reads every copy)
    ctx["libsyms"] = {
        s
        for p in list(implibs)
        + [next(d / n for d in L.lib_dirs() if (d / n).exists()) for n in syslibs]
        for _m, _b, syms in L.read_archive(p)
        for s in syms
    }
    compare, pairs, items, inferred = X.load_measurements()
    exe = X.Exe(image)
    plan = X.Plan(
        exe,
        ctx,
        compare,
        pairs,
        items,
        inferred,
        jobs=jobs,
        log=lambda s: print(s, flush=True),
    )
    if source_ranges is not None:
        plan.source_ranges = [
            tuple(int(x, 16) for x in r.split("-"))
            for r in source_ranges.split(",")
            if r
        ]
        print(
            "[custom-exe] source limited to %s (bisection: the rest comes from the exe)"
            % source_ranges,
            flush=True,
        )
    plan.library_sources()
    plan.build_source()
    plan.library_fixups()
    plan.build_pieces()
    libs = L.final_library_order(implibs, syslibs)
    plan.import_names(
        [p for p in implibs]
        + [next(d / n for d in L.lib_dirs() if (d / n).exists()) for n in syslibs]
    )
    # names our objects refer to that no object and no import library defines: the exe's C runtime and libraries
    names = (
        {n for r in plan.index.values() for n in r["undef"]}
        - set(plan.ext_def)
        - ctx["libsyms"]
        - plan.lib_defined
    )
    absolute = crt_absolutes(L, names)
    plan.absolutes.update(absolute)
    plan.library_names(skip=absolute)
    plan.thread_variables()
    plan.initializers()
    plan.decode()
    plan.liveness()
    plan.our_references()
    return plan, ctx, exe, facts, libs, implibs, syslibs, F, L, M


def build(a):
    t0 = time.time()
    for stale in (
        OUT / RUNNABLE,
        OUT / "DAOrigins.map",
        OUT / "DAOrigins.pdb",
        OUT / "audit.json",
    ):
        stale.unlink(missing_ok=True)
    for stale in (LINKDIR / (NAME + ".exe"), LINKDIR / (NAME + ".map")):
        stale.unlink(missing_ok=True)
    plan, ctx, exe, facts, libs, implibs, syslibs, F, L, M = make_plan(
        a.jobs, a.source_ranges
    )
    # the exe's exports no object of ours exports: by an alternate name onto the symbol at that address
    export_flags, added = F.added_exports(ctx, facts["exports"])
    fixed = []
    for f in export_flags:
        if f.startswith("/ALTERNATENAME:"):
            n, t = f[len("/ALTERNATENAME:") :].split("=", 1)
            r = plan.resolve(int(t[6:], 16))
            if r[0] == "error" or (r[0] == "bind" and r[2]):
                plan.unbound["an export onto no symbol"].append("%s -> %s" % (n, t))
                continue
            fixed.append("/ALTERNATENAME:%s=%s" % (n, t if r[0] == "label" else r[1]))
        else:
            fixed.append(f)
    export_flags = fixed
    report = dict(
        stats=dict(plan.stats),
        errors={k: v[:50] for k, v in plan.errors.items()},
        unbound={k: v[:50] for k, v in plan.unbound.items()},
        unbound_counts={k: len(v) for k, v in plan.unbound.items()},
        error_counts={k: len(v) for k, v in plan.errors.items()},
        library_members=dict(
            linked=plan.lib_srcs,
            left_out=plan.lib_left,
            data_kept=plan.lib_data_kept,
            alone=[
                (m["library"], m["member"], m["provides"][:4]) for m in plan.members
            ],
        ),
    )
    cov = plan.coverage()
    (OUT / "coverage.json").write_text(json.dumps(cov, indent=1), encoding="utf-8")
    (OUT / "source.json").write_text(
        json.dumps(
            [
                ["0x%08X" % lo, hi - lo, p["what"], str(p["anchor"])]
                for lo, hi, p in plan.source.items
            ],
            indent=0,
        ),
        encoding="utf-8",
    )
    print_coverage(cov)
    if plan.errors or plan.unbound:
        (OUT / "build.json").write_text(json.dumps(report, indent=1), encoding="utf-8")
        for k, v in list(plan.errors.items()) + list(plan.unbound.items()):
            print("  FAIL %5d %s: %s" % (len(v), k, ", ".join(v[:4])))
        raise SystemExit(
            "custom_exe: the plan does not bind (see %s); no exe written"
            % (OUT / "build.json")
        )
    plan.apply_patches()
    extra = {"_WinMainCRTStartup": exe.entry}
    if exe.tls_dir:
        extra["__tls_used"] = exe.tls_dir
    if exe.load_config:
        extra["__load_config_used"] = exe.load_config
    gen = plan.write_objects(GEN, extra)
    absolutes_obj = LINKDIR / "absolutes.obj"
    L.gap_object(plan.absolutes, {}, absolutes_obj)
    objects = (
        [ctx["objs2"] / (s + ".obj") for s in ctx["srcs"] + plan.lib_srcs]
        + gen
        + [m["path"] for m in plan.members]
        + [absolutes_obj]
    )
    keep = [
        "/INCLUDE:" + L.dao("0x%08X" % addr)
        for addr in sorted({f[1] for f in ctx["funcs"]})
        if L.dao("0x%08X" % addr) in ctx["defined_dao"]
    ]
    flags = []
    for f in F.exe_flags(facts, False):
        if f.startswith("/NODEFAULTLIB:"):
            continue
        flags.append(
            "/PDB:" + str(OUT / "DAOrigins.pdb") if f.startswith("/PDB:") else f
        )
    flags += ["/NODEFAULTLIB", "/MERGE:.CRT=.rdata", "/MANIFEST:NO"]
    alt = [
        f[len("/ALTERNATENAME:") :].split("=", 1)
        for f in ctx["alt"] + export_flags
        if f.startswith("/ALTERNATENAME:")
    ]
    flags += (
        keep
        + plan.alternate_flags(alt)
        + [f for f in export_flags if not f.startswith("/ALTERNATENAME:")]
    )
    print(
        "[custom-exe] linking %d objects of ours, %d exe-filled objects; %d libraries"
        % (len(ctx["srcs"]), len(gen), len(libs)),
        flush=True,
    )
    rc, log = L.run_link(LINKDIR, objects, libs, [], flags, name=NAME)
    summary, unres, dups = L.link_summary(log)
    report.update(
        link=dict(exit=rc, **summary),
        unresolved=sorted(unres)[:200],
        duplicates=sorted(dups)[:200],
    )
    img = LINKDIR / (NAME + ".exe")
    if rc or not img.exists():
        (OUT / "build.json").write_text(json.dumps(report, indent=1), encoding="utf-8")
        print("[custom-exe] link exit %d: %s" % (rc, summary))
        for u in sorted(unres)[:20]:
            print("  unresolved", u)
        for d in sorted(dups)[:30]:
            print("  duplicate", d)
        raise SystemExit(
            "custom_exe: the link failed (see %s); no exe written"
            % (LINKDIR / "link.log")
        )
    report["post"] = F.post_link(img)
    import exe_audit as A

    audit = A.audit(
        img,
        LINKDIR / (NAME + ".map"),
        exe,
        plan,
        log,
        absolutes_obj,
        objects,
        flags,
        F,
        ctx,
    )
    (OUT / "addrmap.json").write_text(
        json.dumps(A.address_map(img, LINKDIR / (NAME + ".map"), exe, plan)),
        encoding="utf-8",
    )
    (OUT / "audit.json").write_text(json.dumps(audit, indent=1), encoding="utf-8")
    report["audit"] = {k: v["ok"] for k, v in audit.items()}
    report["seconds"] = round(time.time() - t0)
    (OUT / "build.json").write_text(json.dumps(report, indent=1), encoding="utf-8")
    for k, v in audit.items():
        print(
            "  audit %-18s %s  %s"
            % (k, "ok  " if v["ok"] else "FAIL", v.get("summary", ""))
        )
    if not all(v["ok"] for v in audit.values()):
        raise SystemExit(
            "custom_exe: audits failed (see %s); no %s written"
            % (OUT / "audit.json", RUNNABLE)
        )
    shutil.copyfile(img, OUT / RUNNABLE)
    shutil.copyfile(LINKDIR / (NAME + ".map"), OUT / "DAOrigins.map")
    print(
        "[custom-exe] %s written (%d s); map and pdb next to it"
        % (OUT / RUNNABLE, report["seconds"])
    )


def print_coverage(cov):
    print("[custom-exe] who supplies the exe (bytes):")
    for sname, c in cov["sections"].items():
        print(
            "  %-7s %10d total: source %d, exe-filled %d needed + %d not needed, linker-made %d"
            % (
                sname,
                c["total"],
                c.get("source", 0),
                c.get("exe-filled (needed)", 0),
                c.get("exe-filled (not needed: nothing refers to it)", 0),
                c.get("linker-made", 0),
            )
        )
    print("  functions (address library starts in .text): %s" % cov["functions"])
    print(
        "  %d exe-filled ranges in the image, %d redirected definitions of ours; %d source claims dropped "
        "(overlap)"
        % (
            len(cov["exe_filled"]),
            len(cov["redirected"]),
            cov["source_claims_dropped_count"],
        ),
        flush=True,
    )
    print(
        "  deliberate fallbacks to the exe (source to fix; coverage.json fallbacks_to_exe):"
    )
    for why, v in list(cov["fallbacks_to_exe"].items())[:12]:
        print("    %5d %s" % (v["count"], why))
    for m in cov["fallbacks_library_members"]:
        print(
            "    library member linked alone: %s %s (%s)"
            % (m["library"], m["member"], ", ".join(m["provides"]))
        )


def main():
    ap = argparse.ArgumentParser(
        description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter
    )
    sub = ap.add_subparsers(dest="cmd", required=True)
    e = sub.add_parser("extract", help="check the image and refresh the measurements")
    e.add_argument(
        "--image",
        default=None,
        help="your own DAOrigins.exe (default: tools/daodb.py EXE)",
    )
    e.add_argument("--jobs", type=int, default=4)
    e.add_argument(
        "--reuse-plain",
        action="store_true",
        help="skip build_objs and measure_link when plain objects and compare.json are already current",
    )
    b = sub.add_parser(
        "build", help="generate, link, audit, write build/custom-exe/DAOrigins.exe"
    )
    b.add_argument("--jobs", type=int, default=4)
    b.add_argument(
        "--source-ranges",
        default=None,
        help="bisecting a fault: only these exe address ranges (lo-hi,lo-hi, hex) are supplied by source; "
        'the rest is the exe\'s ("" = none)',
    )
    a = ap.parse_args()
    if a.cmd == "extract":
        if a.image is None:
            sys.path.insert(0, str(ROOT / "tools"))
            import daodb

            a.image = str(daodb.EXE)
        extract(a)
    else:
        build(a)


if __name__ == "__main__":
    main()
