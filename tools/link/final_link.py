"""The final link: the game's own recipe, next to the measuring link (tools/link/measure_link.py), producing
build/final/DragonAge.exe from the same plain objects (build/link/plain/objs, the same renaming and binding as the
measuring link: measure_link.prepare).

What is the game's, read off the exe (BUILD.md section 5; dev/linking.md section 3):
  flags      /OPT:REF /OPT:ICF /LARGEADDRESSAWARE /FIXED:NO /SAFESEH:NO /INCREMENTAL:NO /DEBUG /PDB:DragonAge.pdb
             /OUT:DragonAge.exe, the exe's subsystem, subsystem version, stack and heap sizes, its entry point
             (WinMainCRTStartup); no /FORCE (a failing link reports what fails and writes no image; --force adds
             /FORCE:MULTIPLE /FORCE:UNRESOLVED to get an image anyway);
  libraries  in the exe's import-descriptor order (the original link line's), then the C runtime and the third-party
             libraries (linklib.final_library_order);
  bindings   a reference to an exe import thunk is left to the import library (measure_link.prepare);
  exports    exactly the exe's export table: our objects' /EXPORT directives for names the exe does not export are
             dropped (the Graphics::GraphicsCapabilitiesDriver constructor), and the exe's names no object exports
             are added as /EXPORT:<name>=__dao_<address> (the GFx exports the sources do not make);
  after      the resources written with UpdateResource (tools/rsrc_extract.py), then ProcessAffinityMask 3 in the load
             configuration (not something link.exe writes: a post-link setting, as by `imagecfg -a`).

  readiness  every link writes build/final/gaps.json (and gaps_code.tsv, gaps_data.tsv): each absolute symbol of the
             gap object bound to an exe address (a reference no object of ours satisfies), code (in the exe's .text) or
             data (any other section; a DIR32 to one links silently and is just as fatal at run time), with its exe
             name and the linked objects whose relocations refer to it (or the /EXPORT naming it). --strict: no
             /FORCE and no such symbol at all; a strict success runs the post-link steps and writes
             build/final/DAOrigins.exe, ready to run; otherwise it fails and lists them.

  order      --order tu_map links our objects in the exe's object order (tools/link/layout.py: by each object's lowest
             annotated address); tu_map+comdat adds an /ORDER file that puts every external function COMDAT in exe
             order (at the address an annotated function, our matched code or code_coverage's identical pairs prove) (files that share one original object interleave as the exe does). After the link layout.py
             measures where annotated functions and data landed (build/final/layout.json).

Outputs build/final/{DragonAge.exe, DragonAge.map, DragonAge.pdb, link.log, summary.json, layout.json, gaps.json,
gaps_code.tsv, gaps_data.tsv} (DAOrigins.exe after a --strict success).
usage: python tools/link/final_link.py [--jobs 12] [--force | --strict] [--only REGEX] [--no-post] [--order {none,tu_map,tu_map+comdat}]
"""

import argparse
import json
import os
import re
import shutil
import struct
import sys
import time
from collections import Counter
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import coff  # noqa: E402
import layout as LY  # noqa: E402
import linklib as L  # noqa: E402
import measure_link as M  # noqa: E402

OUT = L.ROOT / "build" / "final"
NAME = "DragonAge"
RUNNABLE = (
    L.daodb.EXE.name
)  # a strict link's image, under the game's file name (DAOrigins.exe)
AFFINITY_MASK = 3
# the Windows Server 2003 SP1 Platform SDK: its import libraries give the exe's hints (BUILD.md)
PSDK = Path(os.environ.get("DAO_PSDK_LIB", "C:/toolchains/psdk-2003sp1/Lib"))


def exe_facts():
    """The exe's own header values the link flags repeat, and its export table: {name: address}."""
    import pefile

    pe = pefile.PE(str(L.daodb.EXE))
    o = pe.OPTIONAL_HEADER
    exports = {}
    for e in pe.DIRECTORY_ENTRY_EXPORT.symbols:
        if e.name:
            exports[e.name.decode()] = o.ImageBase + e.address
    return dict(
        subsystem={2: "WINDOWS", 3: "CONSOLE"}[o.Subsystem],
        subsystem_version="%d.%02d"
        % (o.MajorSubsystemVersion, o.MinorSubsystemVersion),
        stack=(o.SizeOfStackReserve, o.SizeOfStackCommit),
        heap=(o.SizeOfHeapReserve, o.SizeOfHeapCommit),
        exports=exports,
    )


def exe_flags(f, force):
    flags = [
        "/SUBSYSTEM:%s,%s" % (f["subsystem"], f["subsystem_version"]),
        "/MACHINE:X86",
        "/STACK:%d,%d" % f["stack"],
        "/HEAP:%d,%d" % f["heap"],
        "/ENTRY:WinMainCRTStartup",
        "/NODEFAULTLIB:libc",
        "/NODEFAULTLIB:msvcrt",
        "/NODEFAULTLIB:lgLcd.lib",
        "/OPT:REF",
        "/OPT:ICF",
        "/LARGEADDRESSAWARE",
        "/FIXED:NO",
        "/SAFESEH:NO",
        "/INCREMENTAL:NO",
        "/DEBUG",
        "/PDB:" + str(OUT / (NAME + ".pdb")),
        "/INCLUDE:__load_config_used",
    ]
    if force:
        flags += ["/FORCE:MULTIPLE", "/FORCE:UNRESOLVED", "/IGNORE:4088"]
    return flags


def added_exports(ctx, exe_exports):
    """/EXPORT directives for the exe's export names no linked object exports: name=__dao_<address>. The address
    symbol is the annotated function's rename; an address no object defines gets an absolute symbol in the gap
    object. Returns (flags, [(name, address, how)])."""
    kept = {e for s, obj in ctx["syms"].items() for e in obj.exports}
    defined = ctx["defined_dao"]
    flags, rows, new_gaps = [], [], {}
    for name, addr in sorted(exe_exports.items()):
        if name in kept:
            continue
        sym = L.dao("0x%08X" % addr)
        how = (
            "defined by an annotated function"
            if sym in defined
            else "absolute symbol at the exe address"
        )
        if sym not in defined:
            new_gaps[sym] = addr
        flags += ["/ALTERNATENAME:%s=%s" % (name, sym), "/EXPORT:" + name]
        rows.append((name, "0x%08X" % addr, how))
    if new_gaps:
        for addr in new_gaps.values():
            ctx["kinds"][addr] = "code"
        ctx["gap_names"].update(
            {s: a for s, a in new_gaps.items() if s not in ctx["gap_names"]}
        )
        L.gap_object(ctx["gap_names"], ctx["kinds"], ctx["gap_path"])
    return flags, rows


def post_link(image):
    """Resources by UpdateResource, then ProcessAffinityMask in the load configuration."""
    import pefile

    sys.path.insert(0, str(L.ROOT / "tools"))
    import rsrc_extract as R

    if not (R.OUT / "DAOrigins.res").exists():
        R.extract()
        R.build()
    R.write_resources(image)
    pe = pefile.PE(str(image))
    lc = pe.DIRECTORY_ENTRY_LOAD_CONFIG.struct
    off = lc.get_field_absolute_offset("ProcessAffinityMask")
    pe.close()
    data = bytearray(Path(image).read_bytes())
    struct.pack_into("<I", data, off, AFFINITY_MASK)
    Path(image).write_bytes(bytes(data))
    return dict(
        resources="UpdateResource from %s" % (R.OUT / "DAOrigins.res"),
        process_affinity_mask=AFFINITY_MASK,
    )


_SCAN_STATE = {"names": frozenset()}


def _scan_init(names):
    _SCAN_STATE["names"] = names


def _relocation_refs(path):
    """The names (of _SCAN_STATE['names']) one linked object's relocations refer to."""
    try:
        c = coff.Coff(path)
    except Exception:  # noqa: BLE001  (not a plain COFF object: it refers to nothing we track)
        return set()
    wanted = _SCAN_STATE["names"]
    return {
        c.symbols[i]["name"]
        for sec in c.sections[1:]
        for _va, i, _t in sec["relocs"]
        if i in c.symbols and c.symbols[i]["name"] in wanted
    }


def gap_report(gap_path, objects, labels, flags, jobs):
    """The readiness report: every absolute symbol of the gap object as linked. Those at an exe address are the
    references our image still sends into the exe: by the exe section holding the address, code (.text) or data.
    Each row: the address, the exe's name for it, the gap symbols bound there and the linked objects whose
    relocations refer to them (or to a name /ALTERNATENAME points at them; an /EXPORT of such a name counts as a
    reference). An address symbol (__dao_<address>) outside every exe section is listed too (as data, section '?':
    a reference bound to no real address). The rest (constants such as the SafeSEH count) are listed apart. Returns
    the report dict."""
    absolute = {
        s["name"]: s["value"]
        for s in coff.Coff(gap_path).symbols.values()
        if s["section"] == -1
    }
    section_of = M.exe_sections()
    at_exe = {
        n: v
        for n, v in absolute.items()
        if section_of(v) != "?" or re.fullmatch(r"__dao_[0-9A-F]{8}", n)
    }
    alias_of = {}  # a name -> the gap symbol /ALTERNATENAME resolves it to
    for f in flags:
        m = re.match(r"/ALTERNATENAME:([^=]+)=(\S+)$", f)
        if m and m.group(2) in at_exe:
            alias_of[m.group(1)] = m.group(2)
    names = frozenset(at_exe) | frozenset(alias_of)
    referrers = {}
    with ProcessPoolExecutor(jobs, initializer=_scan_init, initargs=(names,)) as ex:
        for p, refs in zip(
            objects,
            ex.map(_relocation_refs, [str(o) for o in objects], chunksize=32),
            strict=True,
        ):
            for n in refs:
                referrers.setdefault(alias_of.get(n, n), set()).add(
                    labels.get(str(p), Path(p).name)
                )
    for f in flags:
        if f.startswith("/EXPORT:") and f[8:] in alias_of:
            referrers.setdefault(alias_of[f[8:]], set()).add(f)
    table = L.daodb.table()
    rows = {}
    for n, addr in at_exe.items():
        sec = section_of(addr)
        r = rows.setdefault(
            addr,
            dict(
                address="0x%08X" % addr,
                exe_name=table.get(addr, {}).get("name") or "",
                kind="code" if sec == ".text" else "data",
                section=sec,
                symbols=[],
                objects=set(),
            ),
        )
        r["symbols"].append(n)
        r["objects"] |= referrers.get(n, set())
    report = dict(
        code=[],
        data=[],
        constants={n: v for n, v in sorted(absolute.items()) if n not in at_exe},
    )
    for addr in sorted(rows):
        r = rows[addr]
        r["symbols"].sort()
        r["objects"] = sorted(r["objects"])
        report[r["kind"]].append(r)
    report["counts"] = dict(
        code=len(report["code"]),
        data=len(report["data"]),
        unreferenced=sum(1 for r in rows.values() if not r["objects"]),
        referencing_objects=len({o for r in rows.values() for o in r["objects"]}),
    )
    return report


def write_gap_report(report):
    """build/final/gaps.json, gaps_code.tsv, gaps_data.tsv; prints the summary."""
    (OUT / "gaps.json").write_text(json.dumps(report, indent=1), encoding="utf-8")
    for kind in ("code", "data"):
        lines = ["address\texe_name\tkind\treferencing_objects\tsection\tsymbols"]
        lines += [
            "\t".join(
                (
                    r["address"],
                    r["exe_name"],
                    r["kind"],
                    ",".join(r["objects"]),
                    r["section"],
                    ",".join(r["symbols"]),
                )
            )
            for r in report[kind]
        ]
        (OUT / ("gaps_%s.tsv" % kind)).write_text(
            "\n".join(lines) + "\n", encoding="utf-8"
        )
    c = report["counts"]
    print(
        "[final] gaps bound to exe addresses: %d code, %d data (%d with no referencing object), referenced by %d "
        "objects; %d constants; see %s"
        % (
            c["code"],
            c["data"],
            c["unreferenced"],
            c["referencing_objects"],
            len(report["constants"]),
            OUT / "gaps.json",
        ),
        flush=True,
    )


def main():
    ap = argparse.ArgumentParser(
        description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter
    )
    ap.add_argument("--jobs", type=int, default=8)
    ap.add_argument(
        "--only", help="a regex on src paths: link only those objects (for trials)"
    )
    ap.add_argument(
        "--force",
        action="store_true",
        help="/FORCE:MULTIPLE /FORCE:UNRESOLVED: an image anyway",
    )
    ap.add_argument(
        "--no-post",
        action="store_true",
        help="skip the resources and the load configuration step",
    )
    ap.add_argument(
        "--order",
        choices=["none", "tu_map", "tu_map+comdat"],
        default="none",
        help="object order: the link's own (none), the exe's object order (tu_map), plus /ORDER (tu_map+comdat)",
    )
    ap.add_argument(
        "--no-members",
        action="store_true",
        help="keep the library members in their libraries (pulled after all our objects)",
    )
    ap.add_argument(
        "--no-include",
        action="store_true",
        help="no /INCLUDE for the annotated functions (/OPT:REF drops those nothing refers to)",
    )
    ap.add_argument(
        "--strict",
        action="store_true",
        help="a runnable image or nothing: no /FORCE, no absolute symbol at an exe address; on success the "
        "post-link steps and build/final/%s" % RUNNABLE,
    )
    a = ap.parse_args()
    if a.strict and (a.force or a.no_post):
        ap.error("--strict links without /FORCE and always runs the post-link steps")
    t0 = time.time()
    OUT.mkdir(parents=True, exist_ok=True)
    stale_files = (
        OUT / (NAME + ".exe"),
        OUT / (NAME + ".map"),
        OUT / "layout.json",
    ) + ((OUT / RUNNABLE,) if a.strict else ())
    for stale in stale_files:
        stale.unlink(missing_ok=True)
    if PSDK.is_dir():
        L.PRIORITY_LIB_DIRS.append(PSDK)
    facts = exe_facts()
    ctx = M.prepare(a, OUT, only_exports=set(facts["exports"]), exe_vftables=False)
    export_flags, added = added_exports(ctx, facts["exports"])
    # loadcfg.obj (pulled by /INCLUDE:__load_config_used) refers to two absolute symbols; the exe's load configuration
    # holds SEHandlerTable 0 and SEHandlerCount 4, so define them with those values (no SafeSEH table in the exe)
    # a reference bound to an exe address that no annotated function defines, but an object of ours defines by the
    # original name: resolve it to our definition (our image calls our code), not to an absolute exe address
    own_gaps = M.own_gap_definitions(ctx)
    for g in own_gaps:
        ctx["gap_names"].pop(g, None)
    ctx["alt"] = ctx["alt"] + [
        "/ALTERNATENAME:%s=%s" % item for item in sorted(own_gaps.items())
    ]
    print(
        "[final] %d address-only references resolved to our own definitions"
        % len(own_gaps),
        flush=True,
    )
    ctx["gap_names"].update(
        {"___safe_se_handler_table": 0, "___safe_se_handler_count": 4}
    )
    L.gap_object(ctx["gap_names"], ctx["kinds"], ctx["gap_path"])
    libs = L.final_library_order(ctx["libs"], ctx["syslibs"])
    keep = []
    if not a.no_include:
        # the annotated functions /OPT:REF would drop: nothing of ours refers to them (the exe reaches them from
        # vftables and data defined nowhere in our objects, or from callers not decompiled): keep them by name
        keep = [
            "/INCLUDE:" + L.dao("0x%08X" % addr)
            for addr in sorted({f[1] for f in ctx["funcs"]})
            if L.dao("0x%08X" % addr) in ctx["defined_dao"]
        ]
    layout = LY.plan(ctx, a.order, a.jobs, OUT, None if a.no_members else libs)
    ctx["objects"] = layout["objects"]
    ctx["alias_renamed"] = True
    flags = (
        exe_flags(facts, a.force) + keep + ctx["alt"] + export_flags + layout["flags"]
    )
    rc, log, dropped, absolute, alternates = M.link_with_gaps(
        ctx, flags, libs, [], name=NAME
    )
    summary, unres, dups = L.link_summary(log)
    # an own definition the link did not keep (its object's copy given up, or the object left out): back to the
    # exe's address for that one, and link again
    lost = {g for g in own_gaps if g in unres}
    if lost:
        for g in lost:
            ctx["gap_names"][g] = ctx["gaps"][g]
        L.gap_object(ctx["gap_names"], ctx["kinds"], ctx["gap_path"])
        drop = {"/ALTERNATENAME:%s=%s" % (g, own_gaps[g]) for g in lost}
        flags = [f for f in flags if f not in drop]
        print(
            "[final] %d own definitions not kept by the link: their references stay at the exe address"
            % len(lost),
            flush=True,
        )
        rc, log, dropped, absolute, alternates = M.link_with_gaps(
            ctx, flags, libs, [], name=NAME
        )
        summary, unres, dups = L.link_summary(log)
    image = OUT / (NAME + ".exe")
    # the readiness report: what the image still sends to the exe's addresses, on the objects and flags as linked
    left_out = {str(Path(row["object"])) for row in dropped}
    linked = [
        p
        for p in ctx["objects"]
        if Path(p) != ctx["gap_path"] and str(p) not in left_out
    ]
    labels = {
        str(p): Path(s).relative_to(L.ROOT).as_posix()
        if Path(s).is_absolute() and Path(s).is_relative_to(L.ROOT)
        else s
        for p, s in zip(layout["objects"], layout["order"], strict=False)
    }
    gaps = gap_report(ctx["gap_path"], linked, labels, flags, a.jobs)
    write_gap_report(gaps)
    ready = (
        rc == 0
        and image.exists()
        and image.stat().st_size > 0
        and not gaps["code"]
        and not gaps["data"]
    )
    causes = Counter()
    for u in unres:
        if u.startswith("__imp_"):
            causes["a DLL import no import library provides"] += 1
        elif u in ctx["aliases"]:
            causes["no address: alias %s" % ctx["aliases"][u]["how"]] += 1
        elif u in ctx["libsyms"]:
            causes["a library name that did not resolve"] += 1
        else:
            causes["other"] += 1
    summary.update(
        exit=rc,
        force=a.force,
        strict=a.strict,
        gaps=gaps["counts"],
        objects=len(ctx["srcs"]),
        image=image.exists() and image.stat().st_size > 0,
        left_out_corrupt=dropped,
        bindings=dict(ctx["bind_how"]),
        added_exports=added,
        unresolved_by_cause=dict(causes.most_common()),
        unresolved=sorted(unres)[:200],
        duplicates=sorted(dups)[:200],
        libraries=[str(p) for p in libs],
        order=dict(mode=a.order, **layout["info"]),
        flags=[f for f in flags if not f.startswith(("/ALTERNATENAME", "/EXPORT"))],
    )
    print(
        "[final] link exit %d, image %s: %s"
        % (
            rc,
            image.exists(),
            json.dumps(
                {
                    k: summary[k]
                    for k in ("codes", "unresolved_symbols", "duplicate_symbols")
                }
            ),
        ),
        flush=True,
    )
    if (OUT / (NAME + ".map")).exists():
        ex = LY.exe_text()
        res = LY.measure(
            OUT / (NAME + ".map"), ctx["funcs"], ex, learned=ctx["learned"]
        )
        res.update(
            order=summary["order"],
            exe_modules=LY.exe_modules(ex),
            exe_data_order=LY.exe_data_order(ex),
        )
        (OUT / "layout.json").write_text(json.dumps(res, indent=1), encoding="utf-8")
        t = res["text"]
        summary["layout"] = {
            k: t[k]
            for k in (
                "annotated",
                "linked",
                "exact",
                "in_runs_of_16_or_more",
                "in_order",
            )
        }
        print(
            "[final] layout: %s; first divergence %s"
            % (summary["layout"], (t["first_divergence"] or {}).get("function"))
        )
    if (
        image.exists()
        and image.stat().st_size
        and not a.no_post
        and (ready or not a.strict)
    ):
        summary["post"] = post_link(image)
        print("[final] post-link: %s" % summary["post"])
    if a.strict and ready:
        shutil.copyfile(image, OUT / RUNNABLE)
        summary["runnable"] = str(OUT / RUNNABLE)
        print("[final] strict link: no gaps, %s written" % (OUT / RUNNABLE))
    summary["seconds"] = round(time.time() - t0)
    (OUT / ("summary-force.json" if a.force else "summary.json")).write_text(
        json.dumps(summary, indent=1), encoding="utf-8"
    )
    if a.strict and not ready:
        print(
            "[final] strict link failed: %d code and %d data references still bound to exe addresses (%s, "
            "gaps_code.tsv, gaps_data.tsv); link exit %d; no %s written"
            % (len(gaps["code"]), len(gaps["data"]), OUT / "gaps.json", rc, RUNNABLE)
        )
        for r in (gaps["code"] + gaps["data"])[:20]:
            print(
                "  %s %-4s %s  <- %s"
                % (
                    r["address"],
                    r["kind"],
                    r["exe_name"] or r["symbols"][0],
                    ", ".join(r["objects"][:3])
                    + (" ..." if len(r["objects"]) > 3 else ""),
                )
            )
        for cause, n in causes.most_common():
            print("  %5d unresolved: %s" % (n, cause))
        if dups:
            print("  %5d duplicate symbols (LNK2005; see link.log)" % len(dups))
        sys.exit(1)
    if not (image.exists() and image.stat().st_size):
        print(
            "[final] no image written: see %s (re-run with --force for one anyway)"
            % (OUT / "link.log")
        )
        for cause, n in causes.most_common():
            print("  %5d %s" % (n, cause))
        sys.exit(1)


if __name__ == "__main__":
    main()
