"""The final link: the game's own recipe, next to the measuring link (tools/link/measure_link.py), producing
build/final/DragonAge.exe from the same plain objects (build/link/plain/objs, the same renaming and binding as the
measuring link: measure_link.prepare).

What is the game's, read off the exe (docs/toolchain.md section 5; dev/2026-12-02-final-link.md):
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

  order      --order tu_map links our objects in the exe's object order (tools/link/layout.py: by each object's lowest
             annotated address); tu_map+comdat adds an /ORDER file that puts every external function COMDAT in exe
             order (at the address an annotated function, our matched code or code_coverage's identical pairs prove) (files that share one original object interleave as the exe does). After the link layout.py
             measures where annotated functions and data landed (build/final/layout.json).

Outputs build/final/{DragonAge.exe, DragonAge.map, DragonAge.pdb, link.log, summary.json, layout.json}.
usage: python tools/link/final_link.py [--jobs 12] [--force] [--only REGEX] [--no-post] [--order {none,tu_map,tu_map+comdat}]
"""
import argparse
import json
import os
import re
import struct
import sys
import time
from collections import Counter
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import layout as LY  # noqa: E402
import linklib as L  # noqa: E402
import measure_link as M  # noqa: E402

OUT = L.ROOT / 'build' / 'final'
NAME = 'DragonAge'
AFFINITY_MASK = 3
# the Windows Server 2003 SP1 Platform SDK: its import libraries give the exe's hints (docs/toolchain.md)
PSDK = Path(os.environ.get('DAO_PSDK_LIB', 'C:/toolchains/psdk-2003sp1/Lib'))


def exe_facts():
    """The exe's own header values the link flags repeat, and its export table: {name: address}."""
    import pefile
    pe = pefile.PE(str(L.daodb.EXE))
    o = pe.OPTIONAL_HEADER
    exports = {}
    for e in pe.DIRECTORY_ENTRY_EXPORT.symbols:
        if e.name:
            exports[e.name.decode()] = o.ImageBase + e.address
    return dict(subsystem={2: 'WINDOWS', 3: 'CONSOLE'}[o.Subsystem],
                subsystem_version='%d.%02d' % (o.MajorSubsystemVersion, o.MinorSubsystemVersion),
                stack=(o.SizeOfStackReserve, o.SizeOfStackCommit), heap=(o.SizeOfHeapReserve, o.SizeOfHeapCommit),
                exports=exports)


def exe_flags(f, force):
    flags = ['/SUBSYSTEM:%s,%s' % (f['subsystem'], f['subsystem_version']), '/MACHINE:X86',
             '/STACK:%d,%d' % f['stack'], '/HEAP:%d,%d' % f['heap'], '/ENTRY:WinMainCRTStartup',
             '/NODEFAULTLIB:libc', '/NODEFAULTLIB:msvcrt', '/NODEFAULTLIB:lgLcd.lib',
             '/OPT:REF', '/OPT:ICF', '/LARGEADDRESSAWARE', '/FIXED:NO', '/SAFESEH:NO', '/INCREMENTAL:NO',
             '/DEBUG', '/PDB:' + str(OUT / (NAME + '.pdb')), '/INCLUDE:__load_config_used']
    if force:
        flags += ['/FORCE:MULTIPLE', '/FORCE:UNRESOLVED', '/IGNORE:4088']
    return flags


def added_exports(ctx, exe_exports):
    """/EXPORT directives for the exe's export names no linked object exports: name=__dao_<address>. The address
    symbol is the annotated function's rename; an address no object defines gets an absolute symbol in the gap
    object. Returns (flags, [(name, address, how)])."""
    kept = {e for s, obj in ctx['syms'].items() for e in obj.exports}
    defined = ctx['defined_dao']
    flags, rows, new_gaps = [], [], {}
    for name, addr in sorted(exe_exports.items()):
        if name in kept:
            continue
        sym = L.dao("0x%08X" % addr)
        how = 'defined by an annotated function' if sym in defined else 'absolute symbol at the exe address'
        if sym not in defined:
            new_gaps[sym] = addr
        flags += ['/ALTERNATENAME:%s=%s' % (name, sym), '/EXPORT:' + name]
        rows.append((name, '0x%08X' % addr, how))
    if new_gaps:
        for sym, addr in new_gaps.items():
            ctx['kinds'][addr] = 'code'
        ctx['gap_names'].update({s: a for s, a in new_gaps.items() if s not in ctx['gap_names']})
        L.gap_object(ctx['gap_names'], ctx['kinds'], ctx['gap_path'])
    return flags, rows


def post_link(image):
    """Resources by UpdateResource, then ProcessAffinityMask in the load configuration."""
    import pefile
    sys.path.insert(0, str(L.ROOT / 'tools'))
    import rsrc_extract as R
    if not (R.OUT / 'DAOrigins.res').exists():
        R.extract()
        R.build()
    R.write_resources(image)
    pe = pefile.PE(str(image))
    lc = pe.DIRECTORY_ENTRY_LOAD_CONFIG.struct
    off = lc.get_field_absolute_offset('ProcessAffinityMask')
    pe.close()
    data = bytearray(Path(image).read_bytes())
    struct.pack_into('<I', data, off, AFFINITY_MASK)
    Path(image).write_bytes(bytes(data))
    return dict(resources='UpdateResource from %s' % (R.OUT / 'DAOrigins.res'), process_affinity_mask=AFFINITY_MASK)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--jobs', type=int, default=8)
    ap.add_argument('--only', help='a regex on src paths: link only those objects (for trials)')
    ap.add_argument('--force', action='store_true', help='/FORCE:MULTIPLE /FORCE:UNRESOLVED: an image anyway')
    ap.add_argument('--no-post', action='store_true', help='skip the resources and the load configuration step')
    ap.add_argument('--order', choices=['none', 'tu_map', 'tu_map+comdat'], default='none',
                    help="object order: the link's own (none), the exe's object order (tu_map), plus /ORDER (tu_map+comdat)")
    ap.add_argument('--no-members', action='store_true',
                    help='keep the library members in their libraries (pulled after all our objects)')
    ap.add_argument('--no-include', action='store_true',
                    help='no /INCLUDE for the annotated functions (/OPT:REF drops those nothing refers to)')
    a = ap.parse_args()
    t0 = time.time()
    OUT.mkdir(parents=True, exist_ok=True)
    for stale in (OUT / (NAME + '.exe'), OUT / (NAME + '.map'), OUT / 'layout.json'):
        stale.unlink(missing_ok=True)
    if PSDK.is_dir():
        L.PRIORITY_LIB_DIRS.append(PSDK)
    facts = exe_facts()
    ctx = M.prepare(a, OUT, only_exports=set(facts['exports']), exe_vftables=False)
    export_flags, added = added_exports(ctx, facts['exports'])
    # loadcfg.obj (pulled by /INCLUDE:__load_config_used) refers to two absolute symbols; the exe's load configuration
    # holds SEHandlerTable 0 and SEHandlerCount 4, so define them with those values (no SafeSEH table in the exe)
    # a reference bound to an exe address that no annotated function defines, but an object of ours defines by the
    # original name: resolve it to our definition (our image calls our code), not to an absolute exe address
    own_gaps = M.own_gap_definitions(ctx)
    for g in own_gaps:
        ctx['gap_names'].pop(g, None)
    ctx['alt'] = ctx['alt'] + ['/ALTERNATENAME:%s=%s' % item for item in sorted(own_gaps.items())]
    print('[final] %d address-only references resolved to our own definitions' % len(own_gaps), flush=True)
    ctx['gap_names'].update({'___safe_se_handler_table': 0, '___safe_se_handler_count': 4})
    L.gap_object(ctx['gap_names'], ctx['kinds'], ctx['gap_path'])
    libs = L.final_library_order(ctx['libs'], ctx['syslibs'])
    keep = []
    if not a.no_include:
        # the annotated functions /OPT:REF would drop: nothing of ours refers to them (the exe reaches them from
        # vftables and data defined nowhere in our objects, or from callers not decompiled): keep them by name
        keep = ['/INCLUDE:' + L.dao('0x%08X' % addr) for addr in sorted({f[1] for f in ctx['funcs']})
                if L.dao('0x%08X' % addr) in ctx['defined_dao']]
    layout = LY.plan(ctx, a.order, a.jobs, OUT, None if a.no_members else libs)
    ctx['objects'] = layout['objects']
    ctx['alias_renamed'] = True
    flags = exe_flags(facts, a.force) + keep + ctx['alt'] + export_flags + layout['flags']
    rc, log, dropped, absolute, alternates = M.link_with_gaps(ctx, flags, libs, [], name=NAME)
    summary, unres, dups = L.link_summary(log)
    # an own definition the link did not keep (its object's copy given up, or the object left out): back to the
    # exe's address for that one, and link again
    lost = {g for g in own_gaps if g in unres}
    if lost:
        for g in lost:
            ctx['gap_names'][g] = ctx['gaps'][g]
        L.gap_object(ctx['gap_names'], ctx['kinds'], ctx['gap_path'])
        drop = {'/ALTERNATENAME:%s=%s' % (g, own_gaps[g]) for g in lost}
        flags = [f for f in flags if f not in drop]
        print('[final] %d own definitions not kept by the link: their references stay at the exe address' % len(lost), flush=True)
        rc, log, dropped, absolute, alternates = M.link_with_gaps(ctx, flags, libs, [], name=NAME)
        summary, unres, dups = L.link_summary(log)
    image = OUT / (NAME + '.exe')
    causes = Counter()
    for u in unres:
        if u.startswith('__imp_'):
            causes['a DLL import no import library provides'] += 1
        elif u in ctx['aliases']:
            causes['no address: alias %s' % ctx['aliases'][u]['how']] += 1
        elif u in ctx['libsyms']:
            causes['a library name that did not resolve'] += 1
        else:
            causes['other'] += 1
    summary.update(exit=rc, force=a.force, objects=len(ctx['srcs']), image=image.exists() and image.stat().st_size > 0,
                   left_out_corrupt=dropped, bindings=dict(ctx['bind_how']), added_exports=added,
                   unresolved_by_cause=dict(causes.most_common()), unresolved=sorted(unres)[:200],
                   duplicates=sorted(dups)[:200], libraries=[str(p) for p in libs],
                   order=dict(mode=a.order, **layout['info']),
                   flags=[f for f in flags if not f.startswith(('/ALTERNATENAME', '/EXPORT'))])
    print('[final] link exit %d, image %s: %s' % (rc, image.exists(), json.dumps(
        {k: summary[k] for k in ('codes', 'unresolved_symbols', 'duplicate_symbols')})), flush=True)
    if (OUT / (NAME + '.map')).exists():
        ex = LY.exe_text()
        res = LY.measure(OUT / (NAME + '.map'), ctx['funcs'], ex, learned=ctx['learned'])
        res.update(order=summary['order'], exe_modules=LY.exe_modules(ex), exe_data_order=LY.exe_data_order(ex))
        (OUT / 'layout.json').write_text(json.dumps(res, indent=1), encoding='utf-8')
        t = res['text']
        summary['layout'] = {k: t[k] for k in ('annotated', 'linked', 'exact', 'in_runs_of_16_or_more', 'in_order')}
        print('[final] layout: %s; first divergence %s' % (summary['layout'], (t['first_divergence'] or {}).get('function')))
    if image.exists() and image.stat().st_size and not a.no_post:
        summary['post'] = post_link(image)
        print('[final] post-link: %s' % summary['post'])
    summary['seconds'] = round(time.time() - t0)
    (OUT / ('summary-force.json' if a.force else 'summary.json')).write_text(json.dumps(summary, indent=1), encoding='utf-8')
    if not (image.exists() and image.stat().st_size):
        print('[final] no image written: see %s (re-run with --force for one anyway)' % (OUT / 'link.log'))
        for cause, n in causes.most_common():
            print('  %5d %s' % (n, cause))
        sys.exit(1)


if __name__ == '__main__':
    main()
