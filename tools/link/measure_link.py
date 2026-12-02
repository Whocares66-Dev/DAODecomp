"""The measuring link: how far the source is from linking, and which functions come out byte-identical once linked.

  plain  the per-file objects (tools/link/build_objs.py --set plain), symbols renamed by address so a reference reaches
         the function the exe proves it means: an annotated function becomes __dao_<address>; a reference becomes the
         __dao_ address its object's matched code proves (the checker's learned bindings), else the address library's
         by name (the alias table). Our copies of vftables the exe has are replaced by the exe's tables. Addresses no
         object defines come from the gap object (absolute symbols at the exe's addresses). Linked /OPT:NOREF,NOICF.
  ltcg   the /GL objects (--set gl), linked /LTCG /OPT:REF,ICF as the game was. /GL objects hold intermediate language,
         so nothing can be renamed: references bind by name. Each annotated function is kept as visible to the rest of
         the program as it is in the exe: /INCLUDEd (an outside root) when any of the exe's callers is code we don't
         have, or it has no direct caller (reached through a vftable or a pointer); left to the code generator when
         every caller is one of ours (then LTCG may give it a custom convention, or inline it, as it did the game's).
         --include-all /INCLUDEs every annotated function instead.

Both links run with /FORCE:MULTIPLE /FORCE:UNRESOLVED (measurement: a missing callee stays opaque to the code
generator, as a DLL import is). Then every annotated function is found in the map and compared with the exe
instruction by instruction, absolute addresses and outside call targets masked (tools/link/linklib.py Comparer).
Status counts are {'identical', 'equivalent', 'differs', ...}: 'equivalent' is a NONMATCHING function (marked in its
source and registered in dev/nonmatching.tsv, tools/nonmatching.py) whose bytes differ, so 'differs' counts only
unexpected differences.

  report  both modes side by side: identical in plain, in ltcg, both, neither; the functions the per-file check sets
          aside (bytes differ) that the whole-program build makes identical.

Outputs build/link/<mode>/{measure.exe, measure.map, link.log, summary.json, compare.json}, build/link/report.json.
usage: python tools/link/measure_link.py plain|ltcg|report [--include-all] [--only REGEX] [--jobs 8]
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
import nonmatching  # noqa: E402  (tools/, on the path through linklib)

BASE_FLAGS = ['/SUBSYSTEM:WINDOWS', '/MACHINE:X86', '/FORCE:MULTIPLE', '/FORCE:UNRESOLVED', '/NODEFAULTLIB:libc',
              '/NODEFAULTLIB:msvcrt', '/NODEFAULTLIB:lgLcd.lib', '/IGNORE:4088']


def load_manifest(kind):
    p = L.LINK / kind / 'manifest.json'
    if not p.exists():
        raise SystemExit('no %s objects: run tools/link/build_objs.py --set %s' % (kind, kind))
    return json.loads(p.read_text(encoding='utf-8'))


def annotated_functions(plain):
    """[(src, address, symbol, per-file result)] for every annotated function the checker mapped to a symbol."""
    out = []
    for src, row in plain.items():
        for r in row.get('results') or []:
            if r.get('symbol') and r.get('address', '?') != '?':
                out.append((src, int(r['address'], 16), r['symbol'], r))
    return out


def _symbols_job(path):
    try:
        return L.object_symbols(path)
    except Exception:  # noqa: BLE001  (an object that is not plain COFF: nothing to rename)
        return L.ObjectSymbols(set(), set(), set(), set())


def _rewrite_job(args):
    src, dst, binds, annotated, libsyms, vft, skip_exports = args
    stats = Counter()
    d, r = L.rewrite(Path(src), Path(dst), binds, annotated, libsyms, stats, vft, skip_exports)
    return d, r, stats


def exact_addresses(symbols, data_only=False):
    """Unique qualified names in the address table, preserving namespace and template arguments."""
    table = L.daodb.table()
    by_name = defaultdict(list)
    for addr, row in table.items():
        if row['kind'] == 'data' and row['name']:
            by_name[row['name']].append(addr)
        elif not data_only and row['kind'] == 'function' and row['name']:
            # A row can spell out its parameters. Count all overloads before accepting a name-only match.
            name = re.sub(r'(?<!operator)\([^()]*\)(?:\s*const)?$', '', row['name'])
            by_name[name].append(addr)
    out = {}
    for sym in symbols:
        name = L.undecorate(sym) if sym.startswith('?') else L.daodb.demangle(sym)
        hits = by_name.get(name, [])
        if not hits and data_only and re.fullmatch(r'DAT_[0-9a-fA-F]{8}', name or ''):
            addr = int(name[4:], 16)
            if table.get(addr, {}).get('kind') == 'data':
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
            if owners[sym] == per_address[addr] == 1 and sym not in libsyms and addr not in code_addrs:
                bound[sym] = '0x%08X' % addr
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
            owner = min(sources, key=lambda s: (sym not in annotated.get(s, {}), sym not in syms[s].defined, s))
            for src in sources:
                if src != owner:
                    skip[src].add(sym)
    return skip


def library_gaps(log, all_def, libsyms, own_addr, linked_defs):
    """Supply only actual unresolved archive-member references. Prefer measured definitions at the same address."""
    lines = [line for line in log.splitlines() if re.match(r'^.*\.lib\([^)]+\)\s*:', line, re.I)]
    _, unresolved, _ = L.link_summary('\n'.join(lines))
    missing = {n for n in unresolved - libsyms if not n.startswith('__imp_')}
    absolute, alternates = {}, {}
    mapped = exact_addresses(missing - own_addr.keys())
    # Archives can also reference the original decorated name of a definition that rewrite() renamed.
    mapped.update({n: int(own_addr[n], 16) for n in missing & own_addr.keys()})
    for name, addr in mapped.items():
        target = '__dao_%08X' % addr
        if target in linked_defs:
            alternates[name] = target
        elif name not in all_def and name not in own_addr:
            absolute[name] = addr
    return absolute, alternates


def tally(rows):
    """Status counts; identical, equivalent (NONMATCHING) and differs always present."""
    c = Counter(v['status'] for v in rows)
    return dict({k: c.pop(k, 0) for k in ('identical', 'equivalent', 'differs')}, **c)


def compare_all(mode_dir, funcs, name_of):
    image, mapfile = mode_dir / 'measure.exe', mode_dir / 'measure.map'
    if not image.exists():
        raise SystemExit('the link wrote no image: see %s' % (mode_dir / 'link.log'))
    cmp = L.Comparer(image, mapfile)
    equivalent = nonmatching.equivalent()  # address -> the src file marking it NONMATCHING
    out = {}
    for src, addr, sym, r in funcs:
        # a per-file MATCH proved its own size (Ghidra's extent can stop short); otherwise the exe's extent
        own = r.get('match') or (r.get('byte_diffs') == 0 and not any(e.startswith('size') for e in r.get('errors') or []))
        size = r.get('size') if own else (r.get('original_size') or r.get('size'))
        if not size:
            status, detail = 'absent', 'no size'
        else:
            status, detail = cmp.compare(name_of(sym, addr), addr, size)
            if status == 'differs' and equivalent.get(addr) == src:
                status = 'equivalent'  # a known, registered difference (detail keeps where)
        out['0x%08X' % addr] = dict(file=src, symbol=sym, status=status, detail=detail,
                                    per_file=('MATCH' if r.get('match') else 'bytes' if r.get('byte_diffs') else 'name'))
    (mode_dir / 'compare.json').write_text(json.dumps(out, indent=0), encoding='utf-8')
    return out


def link_dropping_corrupt(outdir, objects, libs, syslibs, flags, tries=20):
    """run_link, leaving out any object the linker rejects as corrupt (LNK1179 duplicate COMDAT: a unit that defines
    one function twice, or, under /LTCG, two units defining one), one at a time. Returns (exit, log, dropped)."""
    objects, dropped = list(objects), []
    for _ in range(tries):
        rc, log = L.run_link(outdir, objects, libs, syslibs, flags)
        m = re.search(r'^(\S+?) : fatal error LNK1179: invalid or corrupt file: duplicate COMDAT \'([^\']+)\'', log, re.M)
        if not m:
            return rc, log, dropped
        hit = [o for o in objects if Path(o).name == m.group(1)]
        if not hit:
            return rc, log, dropped
        objects.remove(hit[0])
        dropped.append(dict(object=str(hit[0]), comdat=m.group(2)))
        print('  left out %s (LNK1179 duplicate COMDAT %s)' % (m.group(1), m.group(2)), flush=True)
    return rc, log, dropped


def plain_mode(a):
    t0 = time.time()
    plain = load_manifest('plain')
    srcs = sorted(s for s, r in plain.items() if r.get('ok') and (not a.only or re.search(a.only, s)))
    objdir, outdir = L.LINK / 'plain' / 'objs', L.LINK / 'plain'
    objs2 = outdir / 'objs2'
    funcs = [f for f in annotated_functions(plain) if f[0] in set(srcs)]
    annotated_by_src = {}
    for src, addr, sym, r in funcs:
        annotated_by_src.setdefault(src, {})[sym] = '0x%08X' % addr
    at_addr = {}
    for src, addr, sym, r in funcs:
        at_addr.setdefault(addr, sym)
    libs, syslibs, missing = L.libraries()
    libsyms = L.library_symbols(libs, syslibs)
    print('[plain] %d objects, %d annotated functions; %d libraries + %d system (missing: %s); %d library symbols' % (
        len(srcs), len(funcs), len(libs), len(syslibs), missing, len(libsyms)), flush=True)
    paths = [objdir / (s + '.obj') for s in srcs]
    with ProcessPoolExecutor(a.jobs) as ex:
        syms = dict(zip(srcs, ex.map(_symbols_job, paths, chunksize=64)))
    all_def = {n for obj in syms.values() for n in obj.defined}
    unresolved = {r for obj in syms.values() for r in obj.refs} - all_def - libsyms
    unresolved = {s for s in unresolved if not s.startswith('__imp_')}
    aliases, how = L.alias_table(unresolved, at_addr)
    print('[plain] %d names referenced and defined by no object: %s' % (len(unresolved), dict(how)), flush=True)
    learned = {}
    for s in srcs:
        b = {}
        for r in plain[s].get('results') or []:
            b.update(r.get('learned') or {})
        learned[s] = b
    vft, vkinds = L.vftable_map({n for n in all_def if n.startswith('??_7')})
    # a reference to one of our own annotated functions by its name: that function's address (its definition is
    # renamed to __dao_<address>, so the name alone would no longer resolve)
    sym_addrs = {}
    for src, addr, sym, r in funcs:
        sym_addrs.setdefault(sym, set()).add(addr)
    own_addr = {sym: '0x%08X' % next(iter(v)) for sym, v in sym_addrs.items() if len(v) == 1}
    data_addrs = bind_data(syms, annotated_by_src, libsyms, at_addr)
    own_addr.update(data_addrs)
    skip_exports = duplicate_exports(syms, annotated_by_src)
    bind_how = Counter()
    jobs = []
    for s, p in zip(srcs, paths):
        obj = syms[s]
        mine, binds = learned.get(s, {}), {}
        for r in obj.refs:
            if r in mine:
                binds[r] = mine[r]
                bind_how['proven by the object\'s matched code'] += 1
            elif r in own_addr:
                binds[r] = own_addr[r]
                bind_how['a global of ours' if r in data_addrs else 'an annotated function of ours'] += 1
            elif r in aliases and aliases[r]['address']:
                binds[r] = aliases[r]['address']
                bind_how['alias table'] += 1
            else:
                bind_how['unbound'] += 1
        for n in obj.defined:
            if n.startswith('??_7') and mine.get(n):
                binds[n] = mine[n]
        jobs.append((str(p), str(objs2 / (s + '.obj')), binds, annotated_by_src.get(s, {}), libsyms, vft,
                     skip_exports.get(s, ())))
    stats, defined_dao, referenced_dao = Counter(), set(), set()
    with ProcessPoolExecutor(a.jobs) as ex:
        for d, r, st in ex.map(_rewrite_job, jobs, chunksize=32):
            defined_dao |= d
            referenced_dao |= r
            stats.update(st)
    import pefile
    pe = pefile.PE(str(L.daodb.EXE), fast_load=True)
    base = pe.OPTIONAL_HEADER.ImageBase
    gaps = {n: int(n[6:], 16) for n in referenced_dao - defined_dao}
    kinds = {}
    for n, addr in gaps.items():
        sec = next((x.Name.rstrip(b'\0').decode() for x in pe.sections
                    if x.VirtualAddress <= addr - base < x.VirtualAddress + max(x.Misc_VirtualSize, x.SizeOfRawData)), '?')
        kinds[addr] = 'code' if sec == '.text' else 'data'
    gap_path = outdir / 'gaps.obj'
    gap_names = dict(gaps, __dao_unreferenced=0)
    L.gap_object(gap_names, kinds, gap_path)
    objects = [objs2 / (s + '.obj') for s in srcs] + [gap_path]
    flags = BASE_FLAGS + ['/OPT:NOREF', '/OPT:NOICF']
    # VC8 roots some dynamically initialized COMDAT globals with /INCLUDE:<original name>.
    # Like a library reference, that directive has no COFF relocation for rewrite() to rename.
    flags += ['/ALTERNATENAME:%s=%s' % (sym, L.dao(addr)) for sym, addr in sorted(data_addrs.items())]
    rc, log, dropped = link_dropping_corrupt(outdir, objects, libs, syslibs, flags)
    left_out = {Path(row['object']) for row in dropped}
    linked_defs = {L.dao(addr) for s, defs in annotated_by_src.items() if objs2 / (s + '.obj') not in left_out
                   for sym, addr in defs.items() if sym in syms[s].defined}
    absolute, alternates = library_gaps(log, all_def, libsyms, own_addr, linked_defs)
    if absolute or alternates:
        if absolute:
            for addr in absolute.values():
                kinds[addr] = 'code' if L.daodb.table()[addr]['kind'] == 'function' else 'data'
            L.gap_object({**gap_names, **absolute}, kinds, gap_path)
        flags += ['/ALTERNATENAME:%s=%s' % item for item in sorted(alternates.items())]
        rc, log, extra_drops = link_dropping_corrupt(outdir, [p for p in objects if p not in left_out],
                                                    libs, syslibs, flags)
        dropped += extra_drops
    summary, unres, dups = L.link_summary(log)
    summary['left_out_corrupt'] = dropped
    causes = Counter()
    for u in unres:
        if u.startswith('__imp_'):
            causes['a DLL import no import library provides'] += 1
        elif u in aliases:
            causes['no address: alias %s' % aliases[u]['how']] += 1
        elif u in libsyms:
            causes['a library name that did not resolve'] += 1
        else:
            causes['other'] += 1
    summary.update(mode='plain', exit=rc, objects=len(srcs), rename=dict(stats), bindings=dict(bind_how),
                   vftables=dict(vkinds), gaps=len(gaps), data_definitions=len(data_addrs),
                   absolute_library_aliases=absolute, linked_library_aliases=alternates,
                   unresolved_by_cause=dict(causes.most_common()),
                   seconds_link=round(time.time() - t0))
    print('[plain] link exit %d: %s' % (rc, json.dumps({k: summary[k] for k in ('codes', 'unresolved_symbols', 'duplicate_symbols')})), flush=True)
    res = compare_all(outdir, funcs, lambda sym, addr: ('__dao_%08X' % addr, sym))
    summary['compare'] = tally(res.values())
    summary['seconds'] = round(time.time() - t0)
    (outdir / 'summary.json').write_text(json.dumps(summary, indent=1), encoding='utf-8')
    print('[plain] compared: %s (%d s)' % (summary['compare'], summary['seconds']))


def exe_visible(addrs):
    """The annotated addresses the rest of the program can reach from outside our code: some caller in the exe is not
    an annotated function of ours, or there is no direct caller at all (a vftable slot, a pointer, an export)."""
    out = set()
    for a in addrs:
        f = L.daodb.facts(a)
        callers = [int(c['address'], 16) for c in (f or {}).get('callers') or [] if c.get('address')]
        if not callers or any(c not in addrs for c in callers):
            out.add(a)
    return out


def _defs_job(path):
    try:
        return path, L.code_definitions(path)
    except Exception:  # noqa: BLE001
        return path, (set(), set())


def duplicate_definitions(srcs, funcs, jobs):
    """Units to leave out of the /LTCG link so that no function has a strong (out-of-line) definition beside another
    definition (fatal there: LNK1179 duplicate COMDAT). For each such name the link keeps either one strong definer
    (preferably the unit annotating it) or all the shared (inline) definers, whichever leaves out fewer units.
    Returns (excluded units, [{symbol, strong, shared, kept}], {unit: the functions it defines})."""
    from collections import defaultdict
    paths = {L.LINK / 'plain' / 'objs' / (s + '.obj'): s for s in srcs}
    strong, shared = defaultdict(set), defaultdict(set)
    with ProcessPoolExecutor(jobs) as ex:
        for p, (st, sh) in ex.map(_defs_job, [p for p in paths if p.exists()], chunksize=64):
            for n in st:
                strong[n].add(paths[p])
            for n in sh:
                shared[n].add(paths[p])
    owners = defaultdict(set)
    for src, _, sym, _ in funcs:
        owners[sym].add(src)
    clash = sorted(n for n, ds in strong.items() if len(ds | shared.get(n, set())) > 1)
    excluded = set()
    for n in clash:
        st, sh = strong[n] - excluded, shared.get(n, set()) - excluded
        if len(st) + len(sh) < 2 or not st:
            continue
        keep_strong = next(iter(sorted(st & owners.get(n, set()))), sorted(st)[0])
        drop_a = (st - {keep_strong}) | sh            # keep one strong definition
        drop_b = st                                   # keep the shared ones
        if len(drop_b) < len(drop_a) or (len(drop_b) == len(drop_a) and not (st & owners.get(n, set()))):
            excluded |= drop_b
        else:
            excluded |= drop_a
    rows = [dict(symbol=n, strong=sorted(strong[n]), shared=sorted(shared.get(n, ())),
                 kept=sorted((strong[n] | shared.get(n, set())) - excluded)) for n in clash]
    helpers = {}
    for n, ds in list(strong.items()) + list(shared.items()):
        for d in ds:
            helpers.setdefault(d, set()).add(n)
    return excluded, rows, helpers


# Middleware the game links as prebuilt libraries: compiled without /GL, so outside link-time code generation (its
# functions keep per-file code; measured 2026-11-23: Scaleform's double-using functions realign their frames under
# /LTCG, which the exe never does). STL and ATL are header templates instantiated in the engine's own units.
PREBUILT = re.compile(r'^src/ThirdParty_(?!STL/|ATL/)')


def prebuilt(src):
    return bool(PREBUILT.match(src))


def gl_selection(path, srcs):
    """The units compiled /GL, from a list file: one src path or regular expression per line (# comments). Every other
    unit goes into the /LTCG link as a plain, per-file object."""
    pats = [ln.split('#', 1)[0].strip() for ln in Path(path).read_text(encoding='utf-8').splitlines()]
    pats = [p for p in pats if p]
    exact = {p for p in pats if p in set(srcs)}
    regs = [re.compile(p) for p in pats if p not in exact]
    return {s for s in srcs if s in exact or any(r.search(s) for r in regs)}


def ltcg_mode(a):
    t0 = time.time()
    plain, gl = load_manifest('plain'), load_manifest('gl')
    srcs = sorted(s for s, r in gl.items() if r.get('ok') and (not a.only or re.search(a.only, s)))
    selected = gl_selection(a.gl_list, srcs) if a.gl_list else None
    outdir = L.LINK / ('ltcg' + ('-all' if a.include_all else '') + ('-glall' if a.gl_scope == 'all' else '') +
                       ('-exevis' if a.visibility == 'exe' else '') +
                       ('-sel-' + Path(a.gl_list).stem if a.gl_list else ''))
    outdir.mkdir(parents=True, exist_ok=True)
    funcs = [f for f in annotated_functions(plain) if f[0] in set(srcs)]
    excluded, dup_rows, defines = duplicate_definitions(srcs, funcs, a.jobs)
    if selected is not None:
        # only a clash with a /GL definer is fatal (LNK1179); plain objects' duplicates are the plain link's LNK4006
        keep_rows, excluded = [], set()
        for r in dup_rows:  # rows name their definers by src path
            definers = set(r['strong']) | set(r['shared'])
            if definers & selected:
                keep_rows.append(r)
                excluded |= definers - set(r['kept'])
        dup_rows = keep_rows
        excluded &= set(selected)  # a plain definer stays in: its duplicate is harmless
    (outdir / 'duplicates.json').write_text(json.dumps(dup_rows, indent=1), encoding='utf-8')
    print('[ltcg] %d functions have an out-of-line definition beside another: %d units left out of the link' % (
        len(dup_rows), len(excluded)), flush=True)
    srcs = [s for s in srcs if s not in excluded]
    funcs = [f for f in funcs if f[0] not in excluded]
    by_sym = Counter(sym for _, _, sym, _ in funcs)
    addrs = {addr for _, addr, _, _ in funcs}
    if selected is not None:
        plain_units = {s for s in srcs if s not in selected}
    else:
        plain_units = {s for s in srcs if a.gl_scope == 'engine' and prebuilt(s)}
    # a prebuilt library's functions are outside code generation: kept whole, as the exe has them
    visible = addrs if a.include_all else exe_visible(addrs) | {addr for s, addr, _, _ in funcs if s in plain_units}
    include = {sym for _, addr, sym, _ in funcs if addr in visible}
    if a.visibility == 'exe+helpers':
        # every other function a /GL unit defines (a helper, often a stand-in for a callee the exe has elsewhere, under
        # a name of its own): kept external, so the code generator gives it no custom convention its few callers in
        # this tree would adopt (the exe's real callee has the standard one: it has callers everywhere)
        own = {sym for _, _, sym, _ in funcs}
        helpers = {n for s in srcs if s not in plain_units for n in defines.get(s, ()) if n not in own}
        include |= helpers
        print('[ltcg] %d helper functions of /GL units kept external' % len(helpers), flush=True)
    include = sorted(include)
    libs, syslibs, missing = L.libraries()
    print('[ltcg] %d objects, %d annotated functions (%d kept visible: /INCLUDEd; %d symbols annotated in more '
          'than one unit)' % (len(srcs), len(funcs), len(visible), sum(1 for n in by_sym.values() if n > 1)), flush=True)
    objects = [L.LINK / ('plain' if s in plain_units else 'gl') / 'objs' / (s + '.obj') for s in srcs]
    print('[ltcg] %d units /GL, %d prebuilt middleware units as plain objects' % (len(srcs) - len(plain_units),
          len(plain_units)), flush=True)
    rc, log, dropped = link_dropping_corrupt(outdir, objects, libs, syslibs,
                                             BASE_FLAGS + ['/LTCG', '/OPT:REF', '/OPT:ICF'] + ['/INCLUDE:' + s for s in include])
    summary, unres, dups = L.link_summary(log)
    summary['left_out_corrupt'] = dropped
    summary.update(mode=outdir.name, exit=rc, objects=len(srcs), included=len(include), plain_units=len(plain_units),
                   duplicate_functions=len(dup_rows), units_left_out=len(excluded),
                   seconds_link=round(time.time() - t0))
    print('[ltcg] link exit %d in %d s: %s' % (rc, summary['seconds_link'], json.dumps(
        {k: summary[k] for k in ('codes', 'unresolved_symbols', 'duplicate_symbols')})), flush=True)
    if rc != 0 and not (outdir / 'measure.exe').exists():
        (outdir / 'summary.json').write_text(json.dumps(summary, indent=1), encoding='utf-8')
        print(log[-3000:])
        raise SystemExit(1)
    res = compare_all(outdir, funcs, lambda sym, addr: sym)
    for k, v in res.items():  # a name several units define: the map can't say whose copy survived
        if by_sym[v['symbol']] > 1 and v['status'] != 'absent':
            v['status'], v['detail'] = 'duplicate', 'the symbol is annotated in %d units' % by_sym[v['symbol']]
    (outdir / 'compare.json').write_text(json.dumps(res, indent=0), encoding='utf-8')
    summary['compare'] = tally(res.values())
    gl_rows = {k: v for k, v in res.items() if v['file'] not in plain_units}
    summary['compare_gl'] = tally(gl_rows.values())
    summary['compare_gl_visible'] = tally(v for k, v in gl_rows.items() if int(k, 16) in visible)
    summary['compare_gl_internal'] = tally(v for k, v in gl_rows.items() if int(k, 16) not in visible)
    summary['compare_prebuilt'] = tally(v for v in res.values() if v['file'] in plain_units)
    summary['seconds'] = round(time.time() - t0)
    (outdir / 'summary.json').write_text(json.dumps(summary, indent=1), encoding='utf-8')
    print('[ltcg] compared: %s (%d s)' % (summary['compare'], summary['seconds']))


def ltcg_note(src):
    try:
        text = (L.ROOT / src).read_text(encoding='utf-8', errors='replace')
    except OSError:
        return ''
    m = re.search(r'//\s*(LTCG:[^\r\n]*)', text)
    return m.group(1)[:160] if m else ''


def report(a):
    modes = {}
    for m in ('plain', 'ltcg', 'ltcg-all'):
        p = L.LINK / m / 'compare.json'
        if p.exists():
            modes[m] = json.loads(p.read_text(encoding='utf-8'))
    if 'plain' not in modes or 'ltcg' not in modes:
        raise SystemExit('run the plain and ltcg modes first')
    P, G = modes['plain'], modes['ltcg']
    keys = sorted(set(P) | set(G))
    ident = lambda d, k: d.get(k, {}).get('status') == 'identical'  # noqa: E731
    table = Counter()
    for k in keys:
        table[('plain' if ident(P, k) else '-') + '/' + ('ltcg' if ident(G, k) else '-')] += 1
    per_file = Counter(P[k]['per_file'] for k in P)
    set_aside = []
    for k in keys:
        row = P.get(k) or G.get(k)
        if row['per_file'] == 'bytes' or ltcg_note(row['file']):
            set_aside.append(dict(address=k, file=row['file'], per_file=row['per_file'],
                                  plain=P.get(k, {}).get('status'), ltcg=G.get(k, {}).get('status'),
                                  ltcg_detail=G.get(k, {}).get('detail'), note=ltcg_note(row['file']),
                                  ltcg_all=modes.get('ltcg-all', {}).get(k, {}).get('status')))
    out = dict(functions=len(keys), per_file=dict(per_file), plain=tally(P.values()),
               ltcg=tally(G.values()), identical=dict(table),
               set_aside=dict(total=len(set_aside),
                              identical_in_ltcg=sum(1 for x in set_aside if x['ltcg'] == 'identical'),
                              identical_in_ltcg_all=sum(1 for x in set_aside if x['ltcg_all'] == 'identical')),
               set_aside_rows=set_aside)
    if 'ltcg-all' in modes:
        out['ltcg_all'] = tally(modes['ltcg-all'].values())
    (L.LINK / 'report.json').write_text(json.dumps(out, indent=1), encoding='utf-8')
    print(json.dumps({k: v for k, v in out.items() if k != 'set_aside_rows'}, indent=1))
    print('set-aside functions (the per-file check finds their bytes differ, or the source notes LTCG):')
    for x in sorted(set_aside, key=lambda x: (x['ltcg'] != 'identical', x['address'])):
        print('  %s %-9s plain %-9s ltcg %-9s %s' % (x['address'], x['per_file'], x['plain'], x['ltcg'], x['file']))


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('mode', choices=['plain', 'ltcg', 'report'])
    ap.add_argument('--include-all', action='store_true', help='ltcg: /INCLUDE every annotated function')
    ap.add_argument('--visibility', default='exe+helpers', choices=['exe+helpers', 'exe'],
                    help='ltcg: also keep every non-annotated function of a /GL unit external (default), or not')
    ap.add_argument('--gl-scope', default='engine', choices=['engine', 'all'],
                    help='ltcg: /GL objects for the engine only (middleware as plain objects), or for every unit')
    ap.add_argument('--gl-list', help='ltcg: a file listing the units compiled /GL (src paths or regexes, one a '
                                      'line); every other unit is linked as its plain object. Overrides --gl-scope')
    ap.add_argument('--only', help='a regex on src paths: link only those objects (for trials)')
    ap.add_argument('--jobs', type=int, default=8)
    a = ap.parse_args()
    {'plain': plain_mode, 'ltcg': ltcg_mode, 'report': report}[a.mode](a)


if __name__ == '__main__':
    main()
