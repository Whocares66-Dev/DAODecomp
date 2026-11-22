#!/usr/bin/env python3
"""Compare annotated functions after a VC8 /GL cluster build. The temporary DLL is never loaded.

Usage: python tools/ltcgcheck.py candidate.cpp [--json] [--full]
Requires the project VC8 toolchain and llvm-pdbutil (PATH or LLVM_PDBUTIL).
Exit 0 for all MATCH, 1 for differences, 2 for an incomplete check.
"""
import argparse
import bisect
from collections import defaultdict
from dataclasses import dataclass
import json
import os
from pathlib import Path
import re
import shutil
import struct
import subprocess
import tempfile

import daocheck as dc
import daodb
from coff import Coff, Pe, REL32, DIR32, DIR32NB


class CheckError(Exception):
    pass


def address(n):
    return '0x%08X' % n


def annotations(path):
    return {int(a, 16) for a, _ in dc.ANNOT.findall(path.read_text(encoding='utf-8', errors='replace'))}


def source_index():
    index = defaultdict(list)
    for path in daodb.src_files():
        try:
            for a in annotations(path):
                index[a].append(path)
        except FileNotFoundError:
            continue  # a concurrent consolidation
    return index


def cluster(src, index):
    targets = annotations(src)
    if not targets:
        raise CheckError('candidate has no FUNCTION annotations')
    needed = defaultdict(set)
    needed[src] = set(targets)
    graph = {}
    for a in sorted(targets):
        facts = daodb.facts(a)
        if not facts:
            raise CheckError('missing facts for ' + address(a))
        graph[address(a)] = {}
        for direction in ('callers', 'callees'):
            edges = {}
            for row in facts.get(direction, []):
                value = row.get('address') or ''
                if not re.fullmatch(r'0x[0-9a-fA-F]+', value):
                    continue
                b = int(value, 16)
                paths = [src] if b in targets else index.get(b, [])
                if len(paths) > 1:
                    raise CheckError('multiple matched sources for ' + address(b))
                edges[address(b)] = None
                if paths:
                    path = paths[0]
                    display = path.relative_to(daodb.REPO) if path.is_relative_to(daodb.REPO) else Path(path.name)
                    edges[address(b)] = display.as_posix()
                    needed[path].add(b)
            graph[address(a)][direction] = edges
    return needed, graph


def invoke(args, work, env):
    p = subprocess.run(args, cwd=work, env=env, stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                       stdin=subprocess.DEVNULL, text=True, errors='replace',
                       creationflags=getattr(subprocess, 'BELOW_NORMAL_PRIORITY_CLASS', 0))
    return p.returncode, p.stdout.strip()


def checked(args, work, env):
    code, output = invoke(args, work, env)
    if code:
        raise CheckError(output or '%s exited %d' % (Path(args[0]).name, code))
    return output


@dataclass
class Unit:
    obj: Path
    native: Coff
    procs: dict


def compile_unit(path, work, addresses, pe, private):
    text = path.read_text(encoding='utf-8', errors='replace')
    m = re.search(r'^\s*//\s*FLAGS:\s*(/[^\r\n]+?)\s*$', text, re.M)
    flags = (m[1] if m else dc.DEFAULT_FLAGS).split()
    if private.is_dir():
        flags.insert(0, '/I' + str(private))
    work.mkdir()
    # /GL objects contain IL. Use a disposable ordinary listing solely to bind the annotations.
    native_flags = [f for f in flags if f.lower() not in ('/gl', '-gl')]
    code, output, obj, asm = dc.compile_unit(path, native_flags, work)
    if code:
        raise CheckError('compile %s: %s' % (path.name, output))
    native = Coff(obj)
    mapped, errors = dc.map_annotations(path, dc.listing_procs(asm, path))
    procs = {}
    for a, p in mapped:
        if p[0] == 'overloads':
            def distance(q):
                sym = native.defined(q[0])
                if not sym:
                    return float('inf')
                body = native.sections[sym['section']]['data'][sym['value']:]
                orig = pe.read(a, dc.comparison_extent(pe, a)[1] or len(body))
                return abs(len(orig) - len(body)) + sum(x != y for x, y in zip(body, orig))
            ranked = sorted((distance(q), q) for q in p[1])
            if ranked[0][0] == ranked[1][0]:
                if a in addresses:
                    raise CheckError('ambiguous annotated overload at ' + address(a))
                continue
            p = ranked[0][1]
        if a in procs:
            raise CheckError('duplicate annotation at ' + address(a))
        procs[a] = p
    if addresses - procs.keys():
        raise CheckError('annotation in %s: %s' % (path.name, ' '.join(errors)))
    code, output, obj, _ = dc.compile_unit(path, flags + ['/GL', '/Z7'], work)
    if code:
        raise CheckError('compile /GL %s: %s' % (path.name, output))
    return Unit(obj, native, procs)


def opaque_object(path, names):
    """Native COFF definitions. No IL, calls, references back into the cluster, or executable entry point."""
    # Distinct symbol slots also prevent an unresolved data reference being mistaken for its neighbour.
    size = 16 * len(names)
    raw = 60
    strings = bytearray(b'\0' * 4)
    symbols = bytearray()
    for i, name in enumerate(sorted(names)):
        symbols += struct.pack('<IIIhHBB', 0, len(strings), 16 * i, 1, 0, 2, 0)
        strings += name.encode('ascii') + b'\0'
    struct.pack_into('<I', strings, 0, len(strings))
    header = struct.pack('<HHIIIHH', 0x14c, 1, 0, raw + size, len(names), 0, 0)
    section = struct.pack('<8sIIIIIIHHI', b'.opaque', 0, 0, size, raw, 0, 0, 0, 0, 0xc0500040)
    path.write_bytes(header + section + b'\xcc' * size + symbols + strings)


def retention(units, required):
    """Root boundary functions. Internal direct callees can still acquire private conventions."""
    edges = defaultdict(set)
    for unit in units:
        for name, _, _ in unit.procs.values():
            if name not in required:
                continue
            sym = unit.native.defined(name)
            if sym:
                for _, target, _ in unit.native.sections[sym['section']]['relocs']:
                    other = unit.native.symbols[target]['name']
                    if other in required and other != name:
                        edges[name].add(other)
    roots = required - {n for children in edges.values() for n in children}
    seen = set()

    def mark(start):
        todo = list(start)
        while todo:
            n = todo.pop()
            if n not in seen:
                seen.add(n)
                todo.extend(edges[n])

    mark(roots)
    for n in sorted(required):
        if n not in seen:  # disconnected cycle
            roots.add(n)
            mark([n])
    # /INCLUDE names external symbols. A private, address-taken function is already reachable
    # through its defining unit (/OPT:NOREF); an /INCLUDE would request a different external.
    return {n for n in roots if any(s['storage'] == 2 and s['section'] > 0
                                    for u in units for s in u.native.by_name.get(n, []))}


def link(work, units, roots, env, internal):
    args = ['/NOLOGO', '/DLL', '/NOENTRY', '/NODEFAULTLIB', '/LTCG', '/INCREMENTAL:NO',
            '/OPT:NOREF,NOICF', '/DEBUG', '/DEBUGTYPE:CV,FIXUP', '/FIXED:NO',
            '/OUT:cluster.dll', '/MAP:cluster.map', '/PDB:cluster.pdb']
    args.extend('/INCLUDE:' + s for s in sorted(roots))
    args.extend(str(u.obj) for u in units)
    stubs = set()
    while True:
        rsp = work / 'link.rsp'
        rsp.write_text('\n'.join('"' + arg + '"' for arg in args + (['opaque.obj'] if stubs else [])))
        code, output = invoke([dc.MSVC / 'VC/Bin/link.exe', '@link.rsp'], work, env)
        if not code:
            return stubs
        missing = set()
        for line in output.splitlines():
            m = re.search(r'error LNK(?:2001|2019): unresolved external symbol (.+?)(?: referenced in function |$)', line)
            if m:
                token = m[1].strip()
                decorated = re.search(r'\(([^ ()]+)\)$', token)
                name = decorated[1] if decorated else token
                if not re.fullmatch(r'[^\s"]+', name):
                    raise CheckError(line)
                missing.add(name)
        if not missing - stubs or re.search(r'error LNK(?!2001|2019|1120)\d+', output):
            raise CheckError(output)
        conflicts = sorted(missing & internal.keys())
        if conflicts:
            raise CheckError('in-cluster reference cannot be stubbed: ' + ', '.join(
                '%s belongs to %s' % (name, address(internal[name])) for name in conflicts))
        stubs.update(missing)
        opaque_object(work / 'opaque.obj', stubs)


class LinkedObject(Coff):
    """Present PDB section contributions and linker fixups to the ordinary object checker."""

    def __init__(self, work, env, stubs, units):
        image = Pe(work / 'cluster.dll')
        pdbutil = (os.environ.get('LLVM_PDBUTIL') or shutil.which('llvm-pdbutil') or
                   str(Path(os.environ.get('ProgramFiles', 'C:/Program Files')) / 'LLVM/bin/llvm-pdbutil.exe'))
        dump = checked([pdbutil, 'dump', '-streams', '-section-contribs', '-symbols', 'cluster.pdb'], work, env)
        contribs = re.findall(r'SC\[([^\]]+)\]\s*\| mod = \d+, (\d+):(\d+), size = (\d+)', dump)
        self.sections = [None]
        self.symbols = {}
        self.by_name = defaultdict(list)
        self.errors = defaultdict(list)
        self.rvas = []
        spans = []
        for secname, seg, off, size in contribs:
            if int(size) and 0 < int(seg) <= len(image.sections):
                spans.append((image.sections[int(seg)-1][1] + int(off), int(size), secname))
        for rva, size, secname in sorted(spans):
            data = image.read(image.base + rva, size)
            self.rvas.append(rva)
            self.sections.append(dict(name=secname, flags=0x20 if secname == '.text' else 0,
                                      data=bytearray(data), relocs=[]))
        if not spans:
            raise CheckError('PDB has no readable section contributions')

        def locate(rva):
            i = bisect.bisect_right(self.rvas, rva)
            if i and rva - self.rvas[i-1] < len(self.sections[i]['data']):
                return i, rva - self.rvas[i-1]
            return 0, 0

        by_rva = defaultdict(list)
        def symbol(name, i, off, code=False):
            s = dict(name=name, index=len(self.symbols), section=i, value=off, type=0x20 if code else 0, storage=2)
            self.symbols[s['index']] = s
            self.by_name[name].append(s)
            return s

        rows = (work / 'cluster.map').read_text(errors='replace').splitlines()
        for row in rows:
            m = re.match(r'\s+(?!0000:)\w{4}:\w{8}\s+(\S+)\s+([\da-fA-F]{8})\s+(.*)', row)
            if not m:
                continue
            name, rva = m[1], int(m[2], 16) - image.base
            i, off = locate(rva)
            # Common symbols in .bss have a public RVA but no PDB contribution.
            if i or image.section_of(image.base + rva) == '.data':
                s = symbol(name, 0 if name in stubs else i, off, m[3].startswith('f '))
                by_rva[rva].append(s)
        # MAP omits function-local statics. Pair the PDB's lexical owner and data RVA with
        # the ordinary object's exact decorated name. Local spelling by itself is ambiguous.
        local_names = {s['name'] for u in units for s in u.native.symbols.values()
                       if s['section'] > 0 and '@?1?' in s['name']}
        record = re.compile(r'^\s*(\d+) \| (S_\w+)[^\n]*', re.M)
        records = list(record.finditer(dump))
        owner, end = None, 0
        for count, m in enumerate(records):
            meta = dump[m.end():records[count+1].start() if count+1 < len(records) else len(dump)]
            if int(m[1]) >= end or m[2] == 'S_OBJNAME':
                owner = None
            if m[2] not in ('S_GPROC32', 'S_LPROC32', 'S_LDATA32'):
                continue
            loc = re.search(r'addr = (\d+):(\d+)', meta)
            if not loc or not 0 < int(loc[1]) <= len(image.sections):
                continue
            rva = image.sections[int(loc[1])-1][1] + int(loc[2])
            if m[2] != 'S_LDATA32':
                end_at = re.search(r'\bend = (\d+)', meta)
                owner = by_rva[rva][0]['name'] if end_at and len(by_rva[rva]) == 1 else None
                end = int(end_at[1]) if end_at else 0
            elif owner and not by_rva[rva]:
                short = re.search(r'`([^`]+)`$', m[0])
                if short:
                    prefix = '?' + short[1] + '@?1?' + owner + '@'
                    names = [n for n in local_names if n.startswith(prefix)]
                    i, off = locate(rva)
                    if i and len(names) == 1:
                        by_rva[rva].append(symbol(names[0], i, off))
        weak = {s['name']: u.native.symbols[s['weak_default']]['name'] for u in units
                for s in u.native.symbols.values() if 'weak_default' in s}
        # The fixup stream supplies the field, its kind AND its target contribution/symbol RVA.
        # The PE field retains the original addend. Never infer a target from DAOrigins.exe.
        stream = re.search(r'Stream\s+(\d+)\s+\(\s*(\d+) bytes\): \[Fixup Data\]', dump)
        if not stream:
            raise CheckError('linker did not publish the requested FIXUP stream')
        checked([pdbutil, 'export', '-stream=' + stream[1], '-out=fixups.bin', 'cluster.pdb'], work, env)
        fixups = (work / 'fixups.bin').read_bytes()
        if len(fixups) != int(stream[2]):
            raise CheckError('truncated PDB fixup stream')
        for flags, site, target in struct.iter_unpack('<III', fixups):
            i, off = locate(site)
            if not i:
                continue  # linker-owned directory, outside any input contribution
            sec = self.sections[i]
            kind = flags & 0xffff
            if kind not in (REL32, DIR32, DIR32NB) or off + 4 > len(sec['data']):
                self.errors[i].append((off, 'unsupported or truncated linker fixup 0x%x' % flags))
                continue
            choices = by_rva[target]
            if len(choices) > 1:
                # Native weak externals (e.g. vector -> scalar deleting destructor) can have
                # two public names at the same linked RVA. Require COFF evidence for the alias.
                aliases = {s['name'] for s in choices}
                choices = [s for s in choices if weak.get(s['name']) not in aliases]
            j, delta = locate(target)
            if not choices and j:
                # A field or local label within a contribution with a known owner.
                owners = by_rva[self.rvas[j-1]]
                if len(owners) == 1 and owners[0]['section'] == j:
                    target -= delta
                    choices = owners
            if len(choices) != 1:
                self.errors[i].append((off, 'unidentified or ambiguous fixup target RVA 0x%x' % target))
                continue
            s = choices[0]
            word, = struct.unpack_from('<I', sec['data'], off)
            base = site + 4 if kind == REL32 else -image.base if kind == DIR32 else 0
            addend = (word + base - target) & 0xffffffff
            struct.pack_into('<I', sec['data'], off, addend)
            sec['relocs'].append((off, s['index'], kind))
            if kind == REL32 and s['name'] in stubs:
                s['type'] = 0x20


class ClusterChecker(dc.Checker):
    def __init__(self, coff, pe, annotated, bound, stubs):
        super().__init__(coff, pe, annotated, bound)
        self.stubs = stubs
        self.cluster_addresses = set(self.annot.values())

    def target_of(self, sym, addend, observed, where, thunk=None):
        # LTCG may align a call site that was unrecognizable in the ordinary object.
        # A coincidentally correct operand cannot validate a stub for a compiled neighbour.
        target = (observed - addend) & 0xffffffff
        if sym['name'] in self.stubs and target in self.cluster_addresses:
            self.problems.append((sym['name'], '%s: opaque %s reached an in-cluster game address' %
                                  (where, sym['name'])))
        return super().target_of(sym, addend, observed, where, thunk)

    def compare(self, index, address, compiled, label, start=0):
        rep = super().compare(index, address, compiled, label, start)
        for off, message in self.coff.errors[index]:
            if start <= off < start + len(compiled):
                rep['errors'].append('%s+0x%x: %s' % (label, off - start, message))
        return rep


def internal_symbols(units, needed, pe):
    """Also recognize a caller's differently decorated declaration of a selected neighbour."""
    selected = {a for addresses in needed.values() for a in addresses}
    internal = {u.procs[a][0]: a for u, addresses in zip(units, needed.values()) for a in addresses}
    for u, addresses in zip(units, needed.values()):
        for a in addresses:
            name = u.procs[a][0]
            s = u.native.defined(name)
            if not s:
                continue
            sec = u.native.sections[s['section']]
            start = s['value']
            data = sec['data'][start:]
            fixups = [(o-start, u.native.symbols[idx], k) for o, idx, k in sec['relocs']
                      if start <= o and o + 4 <= start + len(data)]
            facts = daodb.facts(a) or {}
            neighbours = {int(row['address'], 16) for row in facts.get('callees', [])
                          if re.fullmatch(r'0x[\da-fA-F]+', row.get('address') or '')} & selected
            if not neighbours:
                continue
            # When every non-relocation byte aligns, the original call site identifies the
            # neighbour even if the standalone source used a completely different class name.
            extent = dc.comparison_extent(pe, a)[1]
            original = pe.read(a, len(data)) if extent == len(data) else b''
            fields = {pos for off, _, _ in fixups for pos in range(off, off+4)}
            aligned = original and all(data[i] == original[i] for i in range(len(data)) if i not in fields)
            for off, callee, kind in fixups:
                if kind != REL32 or not off or data[off-1] not in (0xe8, 0xe9):
                    continue
                symbol = callee['name']
                if aligned:
                    dest = a + off + 4 + struct.unpack_from('<i', original, off)[0]
                    if dest in neighbours and data[off:off+4] == bytes(4):
                        internal[symbol] = dest
                    continue
                # An unfinished candidate can have different instruction offsets. Use a named
                # direct neighbour only when the address library identifies it unambiguously.
                hits = [b for b in neighbours if daodb.names_agree(symbol, b) is True]
                if len(hits) == 1:
                    internal[symbol] = hits[0]
    return internal


def compare(work, src, needed, graph, pe, full, env):
    private = src.parent / 'include'
    units = [compile_unit(p, work / ('u%d' % i), addrs, pe, private)
             for i, (p, addrs) in enumerate(needed.items())]
    annotated = {}
    for u in units:
        for a, p in u.procs.items():
            if p[0] in annotated and annotated[p[0]] != a:
                raise CheckError('same decorated name for different game addresses: ' + p[0])
            annotated[p[0]] = a
    required = {u.procs[a][0] for u, addrs in zip(units, needed.values()) for a in addrs}
    roots = retention(units, required)
    internal = internal_symbols(units, needed, pe)
    stubs = link(work, units, roots, env, internal)
    coff = LinkedObject(work, env, stubs, units)
    missing = [s for s in sorted(required) if not coff.defined(s)]
    if missing:
        raise CheckError('cluster body missing, ambiguous or inlined: ' + ', '.join(missing))
    bound = json.loads(dc.SYMBOLS.read_text()) if dc.SYMBOLS.exists() else {}
    ck = ClusterChecker(coff, pe, [(a, (s, '', 0)) for s, a in annotated.items()],
                        {s: int(v, 16) for s, v in bound.items()}, stubs)
    results = []
    for a in sorted(needed[src]):
        sym, name, _ = units[0].procs[a]
        if name == 'COMDAT':
            name = daodb.demangle(sym) or sym
        s = coff.defined(sym)
        sec = coff.sections[s['section']]
        if sec['name'] != '.text' or s['value'] != 0:
            raise CheckError('no separate code contribution for ' + sym)
        body = sec['data']
        first, size = dc.comparison_extent(pe, a)
        if not size:
            raise CheckError('no original extent for ' + address(a))
        rep = ck.compare(s['section'], a, body, sym)
        rep['errors'].extend(msg for _, msg in ck.problems)
        ck.problems.clear()
        if len(body) != size:
            longer = len(body) > size and size == first and not rep['diffs']
            if not (longer and (pe.read(a + len(body), 1) in (b'\xcc', b'\x90') or a + len(body) in daodb.table())):
                rep['errors'].append('size: linked %d, original %d' % (len(body), size))
        score = dc.score(rep)
        row = dict(address=address(a), symbol=sym, name=name, match=score == 0, score=score,
                   byte_diffs=len(rep['diffs']), errors=rep['errors'], size=len(body), original_size=size,
                   root=sym in roots, references=len(rep['relocs']))
        if score:
            _, row['listing'] = dc.show_diff(a, pe.read(a, size), rep['patched'], 100000 if full else 120,
                                             {}, rep['relocs'])
        results.append(row)
    return dict(graph=graph, roots=sorted(roots), stubs=sorted(stubs), results=results)


def check(src, index, pe, full=False):
    src = src.resolve()
    needed, graph = cluster(src, index)
    parent = daodb.check_work(daodb.REPO / 'build/out/tmp')
    parent.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(prefix='ltcg-', dir=parent) as folder:
        work = Path(folder).resolve()
        env = dict(os.environ, TEMP=str(work), TMP=str(work),
                   PATH=str(dc.MSVC / 'VC/Bin') + os.pathsep + os.environ.get('PATH', ''))
        try:
            return compare(work, src, needed, graph, pe, full, env)
        except (CheckError, OSError, ValueError, struct.error) as exc:
            return dict(graph=graph, error=str(exc), results=[])


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('source', type=Path)
    parser.add_argument('--json', action='store_true')
    parser.add_argument('--full', action='store_true')
    args = parser.parse_args()
    try:
        result = check(args.source, source_index(), Pe(daodb.EXE), args.full)
    except (CheckError, OSError, ValueError) as exc:
        result = dict(error=str(exc), results=[])
    if args.json:
        print(json.dumps(result, indent=2))
    else:
        graph = result.get('graph', {})
        for a, edges in graph.items():
            parts = []
            for direction, neighbours in edges.items():
                mapped = sum(path is not None for path in neighbours.values())
                parts.append('%d/%d %s' % (mapped, len(neighbours), direction))
            print('%s sources: %s' % (a, ', '.join(parts)))
        if 'error' in result:
            print('INCOMPLETE:', result['error'])
        for r in result['results']:
            print('%s %s %s (linked %d bytes, original %d, score %d%s)' %
                  ('MATCH' if r['match'] else 'DIFFERS', r['address'], r['name'] or r['symbol'],
                   r['size'], r['original_size'], r['score'], ', /INCLUDE root' if r['root'] else ''))
            for msg in r['errors'] + r.get('listing', []):
                print('  ' + msg)
    if 'error' in result:
        return 2
    return 0 if all(r['match'] for r in result['results']) else 1


if __name__ == '__main__':
    raise SystemExit(main())
