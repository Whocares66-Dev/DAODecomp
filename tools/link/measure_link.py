"""The measuring link: how far the source is from linking, and which functions come out byte-identical once linked.

  plain  the per-file objects (tools/link/build_objs.py --set plain), symbols renamed by address so a reference reaches
         the function the exe proves it means: an annotated function becomes __dao_<address>; a reference becomes the
         __dao_ address its object's matched code proves (the checker's learned bindings), else the address library's
         by name (the alias table). Our copies of vftables the exe has are replaced by the exe's tables. Addresses no
         object defines come from the gap object (absolute symbols at the exe's addresses). Linked /OPT:NOREF,NOICF.
The link runs with /FORCE:MULTIPLE /FORCE:UNRESOLVED (measurement: a missing callee stays opaque to the code
generator, as a DLL import is). Then every annotated function is found in the map and compared with the exe
instruction by instruction, absolute addresses and outside call targets masked (tools/link/linklib.py Comparer).
Status counts are {'identical', 'equivalent', 'differs', ...}: 'equivalent' is a NONMATCHING function (marked in its
source and registered in dev/nonmatching.tsv, tools/nonmatching.py) whose bytes differ, so 'differs' counts only
unexpected differences.

Before the link, tools/link/name_splits.py checks that each exe address has one name across all objects (the
renaming above would hide two declarations of one thing): build/link/plain/name_splits.json, `name_splits N` in the
summary line, gated against dev/name-splits-baseline.json (`python tools/link/name_splits.py --check`, lint.py).

Before anything else the objects are checked against the sources and headers (build_objs.plan's content hash):
stale units are rebuilt first, and the link refuses when one stays stale; --allow-stale skips that, loudly.

Outputs build/link/plain/{measure.exe, measure.map, link.log, summary.json, compare.json, name_splits.json}.
usage: python tools/link/measure_link.py plain [--only REGEX] [--jobs 8]
"""

import argparse
import json
import re
import sys
import time
from collections import Counter, defaultdict
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import linklib as L  # noqa: E402
import name_splits  # noqa: E402
import nonmatching  # noqa: E402  (tools/, on the path through linklib)

BASE_FLAGS = [
    "/SUBSYSTEM:WINDOWS",
    "/MACHINE:X86",
    "/FORCE:MULTIPLE",
    "/FORCE:UNRESOLVED",
    "/NODEFAULTLIB:libc",
    "/NODEFAULTLIB:msvcrt",
    "/NODEFAULTLIB:lgLcd.lib",
    "/IGNORE:4088",
]


def load_manifest(kind):
    p = L.LINK / kind / "manifest.json"
    if not p.exists():
        raise SystemExit(
            "no %s objects: run tools/link/build_objs.py --set %s" % (kind, kind)
        )
    return json.loads(p.read_text(encoding="utf-8"))


def annotated_functions(plain):
    """[(src, address, symbol, per-file result)] for every annotated function the checker mapped to a symbol."""
    return [
        (src, int(r["address"], 16), r["symbol"], r)
        for src, row in plain.items()
        for r in row.get("results") or []
        if r.get("symbol") and r.get("address", "?") != "?"
    ]


def _symbols_job(path):
    try:
        return L.object_symbols(path)
    except Exception:  # noqa: BLE001  (an object that is not plain COFF: nothing to rename)
        return L.ObjectSymbols(set(), set(), set(), set())


def _rewrite_job(args):
    src, dst, binds, annotated, libsyms, vft, skip_exports, keep_alias, drop_comdats = (
        args
    )
    stats = Counter()
    d, r = L.rewrite(
        Path(src),
        Path(dst),
        binds,
        annotated,
        libsyms,
        stats,
        vft,
        skip_exports,
        keep_alias,
        drop_comdats,
    )
    return d, r, stats


def shadowed_library_symbols(libs, own_code, all_def, libsyms, syms):
    """Returns (shadow, drop_comdats):
    - shadow: uniquely-annotated functions whose original name is also in a static library member that defines no
      other strong symbol outside own_code (e.g. libcmt:new.obj's operator new and libcmt:delete.obj's operator
      delete). Keeping the original name as a second external symbol on the renamed COMDAT prevents link.exe from
      pulling that library member for archive-internal callers (new2.obj, delete2.obj, STL/third-party libs) without
      risking LNK4006 against partially-decompiled library members.
    - drop_comdats: symbols defined by our objects that a static library member defines strongly (e.g. an inline
      destructor such as CLCDBitmap::~CLCDBitmap or CLCDGfx::~CLCDGfx that the exe inlined but the stand-in
      third-party library defines out-of-line); renaming unannotated SELECT_ANY COMDAT copies private avoids
      LNK4006 when that library member is pulled (annotated definitions are still renamed to __dao_<addr> first)."""
    want_shadow = own_code & libsyms
    want_drop = all_def & libsyms
    if not want_shadow and not want_drop:
        return set(), set()
    owners = (
        Counter(n for obj in syms.values() for n in obj.defined)
        if want_shadow
        else Counter()
    )
    shadow, blocked, drop_comdats = set(), set(), set()
    for lib in libs:
        for _mn, body, msyms in L.read_archive(lib):
            mset = set(msyms)
            hits = want_shadow & mset
            dhits = want_drop & mset
            if not hits and not dhits:
                continue
            strong = L.member_strong_defs(body)
            if dhits:
                drop_comdats |= dhits & strong
            hit_strong = hits & strong
            if not hit_strong:
                continue
            if strong <= own_code and all(owners[s] == 1 for s in hit_strong):
                shadow |= hit_strong
            else:
                blocked |= hit_strong
    return shadow - blocked, drop_comdats


def exact_addresses(symbols, data_only=False):
    """Unique qualified names in the address table, preserving namespace and template arguments."""
    table = L.daodb.table()
    by_name = defaultdict(list)
    for addr, row in table.items():
        if row["kind"] == "data" and row["name"]:
            by_name[row["name"]].append(addr)
        elif not data_only and row["kind"] == "function" and row["name"]:
            # A row can spell out its parameters. Count all overloads before accepting a name-only match.
            name = re.sub(r"(?<!operator)\([^()]*\)(?:\s*const)?$", "", row["name"])
            by_name[name].append(addr)
    out = {}
    for sym in symbols:
        name = L.undecorate(sym) if sym.startswith("?") else L.daodb.demangle(sym)
        hits = by_name.get(name, [])
        if not hits and data_only and re.fullmatch(r"DAT_[0-9a-fA-F]{8}", name or ""):
            addr = int(name[4:], 16)
            if table.get(addr, {}).get("kind") == "data":
                hits = [addr]
        if len(hits) == 1:
            out[sym] = hits[0]
    return out


def bind_data(syms, annotated, libsyms, code_addrs):
    """Require one defining object for the symbol and one eligible symbol for its address before renaming it."""
    owners = Counter(n for obj in syms.values() for n in obj.defined)
    candidates = {n for obj in syms.values() for n in obj.data}
    mapped = exact_addresses(candidates, data_only=True)
    per_address = Counter(mapped.values())
    bound = {}
    for src, obj in syms.items():
        for sym in obj.data & mapped.keys():
            addr = mapped[sym]
            if (
                owners[sym] == per_address[addr] == 1
                and sym not in libsyms
                and addr not in code_addrs
            ):
                bound[sym] = "0x%08X" % addr
                annotated.setdefault(src, {})[sym] = bound[sym]
    return bound


def duplicate_exports(syms, annotated):
    """Keep exactly one emitting object per export, preferring its annotated definition."""
    emitters = defaultdict(list)
    for src, obj in syms.items():
        for sym in obj.exports:
            emitters[sym].append(src)
    skip = defaultdict(set)
    for sym, sources in emitters.items():
        if len(sources) > 1:
            owner = min(
                sources,
                key=lambda s: (
                    sym not in annotated.get(s, {}),
                    sym not in syms[s].defined,
                    s,
                ),
            )
            for src in sources:
                if src != owner:
                    skip[src].add(sym)
    return skip


def library_gaps(
    log, all_def, libsyms, own_addr, linked_defs, members=(), everything=False
):
    """Supply only actual unresolved archive-member references. Prefer measured definitions at the same address.
    members: file names of library members linked as objects of their own (the final link's libobjs).
    everything: every unresolved reference counts (the final link: an object of ours can name a definition that
    rewrite() renamed too, e.g. a vftable emitted in another unit than the method)."""
    lines = [
        line
        for line in log.splitlines()
        if everything
        or re.match(r"^.*\.lib\([^)]+\)\s*:", line, re.I)
        or line.split(" : ", 1)[0] in members
    ]
    _, unresolved, _ = L.link_summary("\n".join(lines))
    missing = {n for n in unresolved - libsyms if not n.startswith("__imp_")}
    absolute, alternates = {}, {}
    mapped = exact_addresses(missing - own_addr.keys())
    # Archives can also reference the original decorated name of a definition that rewrite() renamed.
    mapped.update({n: int(own_addr[n], 16) for n in missing & own_addr.keys()})
    for name, addr in mapped.items():
        target = "__dao_%08X" % addr
        if target in linked_defs:
            alternates[name] = target
        elif name not in all_def and name not in own_addr:
            absolute[name] = addr
    return absolute, alternates


def tally(rows):
    """Status counts; identical, equivalent (NONMATCHING) and differs always present."""
    c = Counter(v["status"] for v in rows)
    return dict({k: c.pop(k, 0) for k in ("identical", "equivalent", "differs")}, **c)


def compared_size(r):
    """The size an annotated function is compared at: a per-file MATCH proved its own size (Ghidra's extent can stop
    short); otherwise the exe's extent."""
    own = r.get("match") or (
        r.get("byte_diffs") == 0
        and not any(e.startswith("size") for e in r.get("errors") or [])
    )
    return r.get("size") if own else (r.get("original_size") or r.get("size"))


def compare_all(mode_dir, funcs, name_of):
    image, mapfile = mode_dir / "measure.exe", mode_dir / "measure.map"
    if not image.exists():
        raise SystemExit("the link wrote no image: see %s" % (mode_dir / "link.log"))
    cmp = L.Comparer(image, mapfile)
    equivalent = (
        nonmatching.equivalent()
    )  # address -> the src file marking it NONMATCHING
    out = {}
    for src, addr, sym, r in funcs:
        size = compared_size(r)
        if not size:
            status, detail = "absent", "no size"
        else:
            status, detail = cmp.compare(name_of(sym, addr), addr, size)
            if status == "differs" and equivalent.get(addr) == src:
                status = (
                    "equivalent"  # a known, registered difference (detail keeps where)
                )
        out["0x%08X" % addr] = dict(
            file=src,
            symbol=sym,
            status=status,
            detail=detail,
            per_file=(
                "MATCH"
                if r.get("match")
                else "bytes"
                if r.get("byte_diffs")
                else "name"
            ),
        )
    (mode_dir / "compare.json").write_text(json.dumps(out, indent=0), encoding="utf-8")
    return out


def link_dropping_corrupt(
    outdir, objects, libs, syslibs, flags, tries=20, name="measure"
):
    """run_link, leaving out any object the linker rejects as corrupt (LNK1179 duplicate COMDAT: a unit that defines
    one function twice), one at a time. Returns (exit, log, dropped)."""
    objects, dropped = list(objects), []
    for _ in range(tries):
        rc, log = L.run_link(outdir, objects, libs, syslibs, flags, name)
        m = re.search(
            r"^(\S+?) : fatal error LNK1179: invalid or corrupt file: duplicate COMDAT \'([^\']+)\'",
            log,
            re.M,
        )
        if not m:
            return rc, log, dropped
        hit = [o for o in objects if Path(o).name == m.group(1)]
        if not hit:
            return rc, log, dropped
        objects.remove(hit[0])
        dropped.append(dict(object=str(hit[0]), comdat=m.group(2)))
        print(
            "  left out %s (LNK1179 duplicate COMDAT %s)" % (m.group(1), m.group(2)),
            flush=True,
        )
    return rc, log, dropped


def thunk_addresses():
    """The exe's import thunks (Linker:ImportThunk): a reference must not be bound to one, or the link never pulls
    the import and the exe's thunk is a hole; the import library produces both."""
    subs = L.daodb.subsystems()
    return {
        addr
        for addr, row in L.daodb.table().items()
        if subs.get(row["id"], ("",))[0] == "Linker:ImportThunk"
    }


def exe_sections():
    """An exe address -> the name of the exe section holding it ('?' outside every section; a section spans the
    larger of its virtual and raw size). A gap's kind is read off it: code in .text, data elsewhere."""
    import pefile

    pe = pefile.PE(str(L.daodb.EXE), fast_load=True)
    base = pe.OPTIONAL_HEADER.ImageBase
    spans = [
        (
            x.Name.rstrip(b"\0").decode(),
            base + x.VirtualAddress,
            base + x.VirtualAddress + max(x.Misc_VirtualSize, x.SizeOfRawData),
        )
        for x in pe.sections
    ]
    return lambda addr: next((name for name, lo, hi in spans if lo <= addr < hi), "?")


def prepare(
    a, outdir, only_exports=None, exe_vftables=True, libraries=None, own_names=False
):
    """The part of the plain link that both the measuring and the final link share: the objects with symbols renamed
    by address (outdir/objs2), the gap object, the libraries. only_exports: when given, an /EXPORT directive for a
    name outside it is dropped from every object (the final link: the exe's export table). exe_vftables False: our
    vftables stay ours (the final link; the measuring link points them at the exe's tables). libraries: (libs,
    syslibs) to link instead of linklib.libraries() (the custom exe: import libraries only, so a reference to a C
    runtime or third-party library name is bound to its exe address like any other). own_names: a reference to a name
    one of our objects defines keeps that name and so reaches our own body (an annotated function or bound global:
    its own address); only names no object of ours defines are bound to the exe addresses matched code proves (the
    custom exe: two of our functions the checker binds to one address, such as two instances of one template whose
    node layouts differ, stay two functions). Returns a dict."""
    t0 = time.time()
    outdir.mkdir(parents=True, exist_ok=True)
    plain = load_manifest("plain")
    srcs = sorted(
        s
        for s, r in plain.items()
        if r.get("ok") and (not a.only or re.search(a.only, s))
    )
    objdir = L.LINK / "plain" / "objs"
    objs2 = outdir / "objs2"
    funcs = [f for f in annotated_functions(plain) if f[0] in set(srcs)]
    annotated_by_src = {}
    for src, addr, sym, _r in funcs:
        annotated_by_src.setdefault(src, {})[sym] = "0x%08X" % addr
    at_addr = {}
    for _src, addr, sym, _r in funcs:
        at_addr.setdefault(addr, sym)
    libs, syslibs, missing = libraries + ([],) if libraries else L.libraries()
    libsyms = L.library_symbols(libs, syslibs)
    print(
        "[plain] %d objects, %d annotated functions; %d libraries + %d system (missing: %s); %d library symbols"
        % (len(srcs), len(funcs), len(libs), len(syslibs), missing, len(libsyms)),
        flush=True,
    )
    paths = [objdir / (s + ".obj") for s in srcs]
    with ProcessPoolExecutor(a.jobs) as ex:
        syms = dict(zip(srcs, ex.map(_symbols_job, paths, chunksize=64), strict=True))
    all_def = {n for obj in syms.values() for n in obj.defined}
    unresolved = {r for obj in syms.values() for r in obj.refs} - all_def - libsyms
    unresolved = {s for s in unresolved if not s.startswith("__imp_")}
    aliases, how = L.alias_table(unresolved, at_addr)
    print(
        "[plain] %d names referenced and defined by no object: %s"
        % (len(unresolved), dict(how)),
        flush=True,
    )
    learned = {}
    for s in srcs:
        b = {}
        for r in plain[s].get("results") or []:
            b.update(r.get("learned") or {})
        learned[s] = b
    vft, vkinds = (
        L.vftable_map({n for n in all_def if n.startswith("??_7")})
        if exe_vftables
        else ({}, {})
    )
    # a reference to one of our own annotated functions by its name: that function's address (its definition is
    # renamed to __dao_<address>, so the name alone would no longer resolve)
    sym_addrs = {}
    for _src, addr, sym, _r in funcs:
        sym_addrs.setdefault(sym, set()).add(addr)
    own_addr = {
        sym: "0x%08X" % next(iter(v)) for sym, v in sym_addrs.items() if len(v) == 1
    }
    own_code = set(own_addr)
    data_addrs = bind_data(syms, annotated_by_src, libsyms, at_addr)
    own_addr.update(data_addrs)
    # Undefined references to our uniquely-annotated functions (e.g. operator new/delete, overriding libcmt) must
    # resolve to __dao_<addr> rather than being left to a static library. Where an archive member defines no other
    # strong symbols outside own_code, keep a strong alias on the renamed COMDAT so archive-internal callers bind
    # to our definition before link.exe pulls that library member.
    rewrite_libsyms = libsyms - own_code
    shadow_libsyms, drop_comdats = shadowed_library_symbols(
        libs, own_code, all_def, libsyms, syms
    )
    skip_exports = duplicate_exports(syms, annotated_by_src)
    thunks = thunk_addresses()
    bind_how = Counter()
    jobs, sources = [], {}
    for s, p in zip(srcs, paths, strict=True):
        obj = syms[s]
        mine, binds = learned.get(s, {}), {}
        source = sources[
            s
        ] = {}  # how each reference was bound (name_splits: proven or not)
        for r in obj.refs:
            if not exe_vftables and r.startswith("??_7"):
                continue
            if own_names and r in own_addr:
                addr, how_ = (
                    own_addr[r],
                    "a global of ours"
                    if r in data_addrs
                    else "an annotated function of ours",
                )
            elif own_names and r in all_def and r not in sym_addrs:
                bind_how["kept: a name our objects define"] += 1
                continue
            elif r in mine:
                addr, how_ = mine[r], "proven by the object's matched code"
            elif r in own_addr:
                addr, how_ = (
                    own_addr[r],
                    "a global of ours"
                    if r in data_addrs
                    else "an annotated function of ours",
                )
            elif r in aliases and aliases[r]["address"]:
                addr, how_ = aliases[r]["address"], "alias table"
            else:
                bind_how["unbound"] += 1
                source[r] = "unbound"
                continue
            source[r] = (
                "learned"
                if r in mine
                else "own"
                if r in own_addr
                else "alias: " + aliases[r]["how"]
            )
            if int(addr, 16) in thunks:
                bind_how["left to the import library (an exe import thunk)"] += 1
                continue
            binds[r] = addr
            bind_how[how_] += 1
        for n in obj.defined:
            if exe_vftables and n.startswith("??_7") and mine.get(n):
                binds[n] = mine[n]
        skip = set(skip_exports.get(s, ())) | {
            e for e in obj.exports if only_exports is not None and e not in only_exports
        }
        jobs.append(
            (
                str(p),
                str(objs2 / (s + ".obj")),
                binds,
                annotated_by_src.get(s, {}),
                rewrite_libsyms,
                vft,
                skip,
                shadow_libsyms,
                drop_comdats & obj.defined,
            )
        )
    # every original name each address was bound from (a gap's own definitions, see own_gap_definitions)
    bound_names = {}
    for job in jobs:
        for r, addr in job[2].items():
            bound_names.setdefault(int(addr, 16), set()).add(r)
    stats, defined_dao, referenced_dao = Counter(), set(), set()
    with ProcessPoolExecutor(a.jobs) as ex:
        for d, r, st in ex.map(_rewrite_job, jobs, chunksize=32):
            defined_dao |= d
            referenced_dao |= r
            stats.update(st)
    section_of = exe_sections()
    gaps = {n: int(n[6:], 16) for n in referenced_dao - defined_dao}
    kinds = {}
    for addr in gaps.values():
        kinds[addr] = "code" if section_of(addr) == ".text" else "data"
    gap_path = outdir / "gaps.obj"
    gap_names = dict(gaps, __dao_unreferenced=0)
    L.gap_object(gap_names, kinds, gap_path)
    objects = [objs2 / (s + ".obj") for s in srcs] + [gap_path]
    # VC8 roots some dynamically initialized COMDAT globals with /INCLUDE:<original name>.
    # Like a library reference, that directive has no COFF relocation for rewrite() to rename.
    alt = [
        "/ALTERNATENAME:%s=%s" % (sym, L.dao(addr))
        for sym, addr in sorted(data_addrs.items())
    ]
    return dict(
        t0=t0,
        srcs=srcs,
        funcs=funcs,
        objs2=objs2,
        libs=libs,
        syslibs=syslibs,
        libsyms=libsyms,
        syms=syms,
        all_def=all_def,
        aliases=aliases,
        own_addr=own_addr,
        annotated_by_src=annotated_by_src,
        data_addrs=data_addrs,
        gaps=gaps,
        gap_names=gap_names,
        kinds=kinds,
        gap_path=gap_path,
        bound_names=bound_names,
        objects=objects,
        alt=alt,
        stats=stats,
        defined_dao=defined_dao,
        bind_how=bind_how,
        vkinds=vkinds,
        outdir=outdir,
        learned=learned,
        binds_by_src={s: job[2] for s, job in zip(srcs, jobs, strict=True)},
        objdir=objdir,
        bind_sources=sources,
    )


def own_gap_definitions(ctx):
    """The gaps (__dao_<address> referenced, no annotated definition) that an object of ours defines under the original
    name a reference was bound from: {gap symbol: that name}. The final link resolves such a gap to our own definition
    (/ALTERNATENAME) instead of an absolute symbol at the exe's address, so our image calls our own code. When several
    names were bound to one address (an ICF fold in the exe), the first by name is taken."""
    out = {}
    for g, addr in ctx["gaps"].items():
        names = sorted(
            n for n in ctx["bound_names"].get(addr, ()) if n in ctx["all_def"]
        )
        if names:
            out[g] = names[0]
    return out


def link_with_gaps(ctx, flags, libs, syslibs, name="measure"):
    """Link, then supply the library externals that no object defines (library_gaps) and link again. Returns
    (exit code, log, dropped corrupt objects, absolute library aliases, linked library aliases)."""
    outdir, objects, objs2 = ctx["outdir"], ctx["objects"], ctx["objs2"]

    def run(objs, fl):
        return link_dropping_corrupt(outdir, objs, libs, syslibs, fl, name=name)

    rc, log, dropped = run(objects, flags)
    left_out = {Path(row["object"]) for row in dropped}
    linked_defs = {
        L.dao(addr)
        for s, defs in ctx["annotated_by_src"].items()
        if objs2 / (s + ".obj") not in left_out
        for sym, addr in defs.items()
        if sym in ctx["syms"][s].defined
    }
    members = {Path(p).name for p in objects if "libobjs" in Path(p).parts}
    absolute, alternates = library_gaps(
        log,
        ctx["all_def"],
        ctx["libsyms"],
        ctx["own_addr"],
        linked_defs,
        members,
        everything=ctx.get("alias_renamed", False),
    )
    if absolute or alternates:
        if absolute:
            kinds = ctx["kinds"]
            for addr in absolute.values():
                kinds[addr] = (
                    "code" if L.daodb.table()[addr]["kind"] == "function" else "data"
                )
            L.gap_object({**ctx["gap_names"], **absolute}, kinds, ctx["gap_path"])
        flags = flags + [
            "/ALTERNATENAME:%s=%s" % item for item in sorted(alternates.items())
        ]
        rc, log, extra_drops = run([p for p in objects if p not in left_out], flags)
        dropped += extra_drops
    return rc, log, dropped, absolute, alternates


def ensure_current(a):
    """The objects must match the sources and headers (build_objs.plan's content hash, the rule the build and the
    shared cache use): the stale ones are rebuilt first; any still stale (a failed compile) stop the link. With
    --allow-stale nothing is checked and the summary says so. Returns the stale units left (only with --allow-stale)."""
    import build_objs

    if a.allow_stale:
        left = build_objs.stale("plain", a.only)
        print(
            "[plain] *** --allow-stale: %d units are not current; the numbers below may not be this tree's ***"
            % len(left),
            flush=True,
        )
        return left
    left = build_objs.stale("plain", a.only)
    if left:
        print(
            "[plain] %d units are not current (%s%s): rebuilding them first"
            % (len(left), ", ".join(left[:5]), " ..." if len(left) > 5 else ""),
            flush=True,
        )
        build_objs.build("plain", a.jobs, a.only, False)
        left = build_objs.stale("plain", a.only)
    if left:
        raise SystemExit(
            "[plain] refused: %d units have no current object (compile failed or the source is gone):\n"
            "  %s\nfix them, or run with --allow-stale to measure the old objects deliberately"
            % (len(left), "\n  ".join(left))
        )
    return []


def plain_mode(a):
    outdir = L.LINK / "plain"
    stale_units = ensure_current(a)
    ctx = prepare(a, outdir)
    splits = name_splits.run(ctx, exe_sections(), outdir, partial=bool(a.only))
    print(
        "[plain] %s: %s; unproven %s; types %s"
        % (
            name_splits.line(splits),
            json.dumps(splits["by_kind"]),
            json.dumps(splits["unproven_refs"]["by_how"]),
            json.dumps(splits["type_mismatches"]["by_kind"]),
        ),
        flush=True,
    )
    flags = BASE_FLAGS + ["/OPT:NOREF", "/OPT:NOICF"] + ctx["alt"]
    rc, log, dropped, absolute, alternates = link_with_gaps(
        ctx, flags, ctx["libs"], ctx["syslibs"]
    )
    summary, unres, dups = L.link_summary(log)
    summary["left_out_corrupt"] = dropped
    aliases, libsyms = ctx["aliases"], ctx["libsyms"]
    causes = Counter()
    for u in unres:
        if u.startswith("__imp_"):
            causes["a DLL import no import library provides"] += 1
        elif u in aliases:
            causes["no address: alias %s" % aliases[u]["how"]] += 1
        elif u in libsyms:
            causes["a library name that did not resolve"] += 1
        else:
            causes["other"] += 1
    summary.update(
        mode="plain",
        exit=rc,
        objects=len(ctx["srcs"]),
        stale_units=stale_units,
        rename=dict(ctx["stats"]),
        bindings=dict(ctx["bind_how"]),
        vftables=dict(ctx["vkinds"]),
        gaps=len(ctx["gaps"]),
        data_definitions=len(ctx["data_addrs"]),
        absolute_library_aliases=absolute,
        linked_library_aliases=alternates,
        unresolved_by_cause=dict(causes.most_common()),
        name_splits=dict(
            count=splits["count"],
            by_kind=splits["by_kind"],
            unproven_refs=splits["unproven_refs"]["count"],
            unproven_by_how=splits["unproven_refs"]["by_how"],
            type_mismatches=splits["type_mismatches"]["count"],
            type_mismatches_by_kind=splits["type_mismatches"]["by_kind"],
        ),
        seconds_link=round(time.time() - ctx["t0"]),
    )
    print(
        "[plain] link exit %d: %s"
        % (
            rc,
            json.dumps(
                {
                    k: summary[k]
                    for k in ("codes", "unresolved_symbols", "duplicate_symbols")
                }
            ),
        ),
        flush=True,
    )
    res = compare_all(
        outdir, ctx["funcs"], lambda sym, addr: ("__dao_%08X" % addr, sym)
    )
    summary["compare"] = tally(res.values())
    summary["seconds"] = round(time.time() - ctx["t0"])
    (outdir / "summary.json").write_text(
        json.dumps(summary, indent=1), encoding="utf-8"
    )
    print(
        "[plain] compared: %s, %s (%d s)%s"
        % (
            summary["compare"],
            name_splits.line(splits),
            summary["seconds"],
            " *** STALE: %d units not current (--allow-stale) ***" % len(stale_units)
            if a.allow_stale
            else "",
        )
    )
    if a.strict:
        cmp_ = summary["compare"]
        problems = [
            "%s=%d" % (k, cmp_[k])
            for k in ("differs", "absent", "duplicate")
            if cmp_.get(k, 0)
        ]
        if summary.get("duplicate_symbols", 0):
            problems.append("duplicate_symbols=%d" % summary["duplicate_symbols"])
        if summary.get("left_out_corrupt"):
            problems.append("left_out_corrupt=%d" % len(summary["left_out_corrupt"]))
        if problems:
            print(
                "[plain] STRICT FAIL: %s" % ", ".join(problems),
                file=sys.stderr,
                flush=True,
            )
            sys.exit(1)


def main():
    ap = argparse.ArgumentParser(
        description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter
    )
    ap.add_argument("mode", choices=["plain"])
    ap.add_argument(
        "--only", help="a regex on src paths: link only those objects (for trials)"
    )
    ap.add_argument("--jobs", type=int, default=8)
    ap.add_argument(
        "--allow-stale",
        action="store_true",
        help="link the objects as they are, even those older than their sources or headers (the summary "
        "line and summary.json say so)",
    )
    ap.add_argument(
        "--strict",
        action="store_true",
        help="exit 1 if any annotated function differs/is absent/duplicate, or if duplicate_symbols or "
        "corrupt objects occurred",
    )
    a = ap.parse_args()
    plain_mode(a)


if __name__ == "__main__":
    main()
