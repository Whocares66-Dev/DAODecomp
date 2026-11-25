"""Which STL member templates does the exe call out of line?

Compiles explicit instantiations of the VC8 containers with the project flags, finds each member's COMDAT body in the
exe (relocation fields wildcarded), counts the call/jmp sites that reach it, and looks for the body's core inlined
elsewhere. Writes build/stl-members.json (every member, evidence) and prints the member templates by verdict:
OUT (found and called, no inlined copy seen), MIXED (called, and an inlined-looking copy exists), ONCE (found, called
fewer than --min-callers times). The committed list, tools/stl_outofline.tsv, is curated from this output
(see tools/stl_overlay.py).

  python tools/stl_members.py [--exe PATH]
"""
import argparse
import collections
import json
import os
import re
import struct
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import coff

REPO = Path(__file__).resolve().parent.parent
MSVC = Path(os.environ.get('DAO_MSVC8_ROOT', r'C:\toolchains\msvc8'))
EXE = os.environ.get('DAO_EXE', r'C:\project\DAOAddressLibrary\game\gog\DAOrigins.exe')
FLAGS = '/O2 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR'

SRC = r'''
#include <string>
#include <list>
#include <vector>
#include <deque>
#include <map>
#include <set>
#include <queue>
#include <stack>
#include <algorithm>
struct S8 { int a, b; bool operator<(const S8& o) const { return a < o.a; } bool operator==(const S8& o) const { return a == o.a; } };
struct S12 { int a, b, c; bool operator<(const S12& o) const { return a < o.a; } bool operator==(const S12& o) const { return a == o.a; } };
struct S16 { int a, b, c, d; bool operator<(const S16& o) const { return a < o.a; } bool operator==(const S16& o) const { return a == o.a; } };
struct S20 { int a, b, c, d, e; bool operator<(const S20& o) const { return a < o.a; } bool operator==(const S20& o) const { return a == o.a; } };
struct Sc { char c[3]; bool operator<(const Sc& o) const { return c[0] < o.c[0]; } bool operator==(const Sc& o) const { return c[0] == o.c[0]; } };
#define V(T) template class std::vector<T>; template class std::list<T>; template class std::deque<T>;
V(int) V(void*) V(char) V(short) V(float) V(double) V(S8) V(S12) V(S16) V(S20) V(unsigned char) V(Sc)
template class std::vector<bool>;
template class std::map<int,int>; template class std::map<int,void*>; template class std::map<void*,int>;
template class std::map<unsigned,float>; template class std::map<int,S12>; template class std::multimap<int,int>;
template class std::set<int>; template class std::set<void*>; template class std::set<unsigned>; template class std::multiset<int>;
template class std::basic_string<char>; template class std::basic_string<wchar_t>;
template class std::map<std::string,int>; template class std::map<std::wstring,int>; template class std::map<std::string,void*>;
template class std::map<std::wstring,void*>; template class std::set<std::string>; template class std::set<std::wstring>;
template class std::vector<std::string>; template class std::vector<std::wstring>; template class std::list<std::string>;
template class std::list<std::wstring>;
'''


def build(work):
    work.mkdir(parents=True, exist_ok=True)
    (work / 'inst.cpp').write_text(SRC)
    env = os.environ.copy()
    env.update(INCLUDE=';'.join(str(p) for p in [MSVC / 'VC' / 'INCLUDE', MSVC / 'SDK' / 'Include']),
               LIB=str(MSVC / 'VC' / 'LIB'), PATH=str(MSVC / 'VC' / 'Bin') + os.pathsep + env['PATH'],
               TMP=str(work), TEMP=str(work))
    p = subprocess.run([str(MSVC / 'VC' / 'Bin' / 'cl.exe'), '/nologo', '/c', '/Fo' + str(work / 'inst.obj')]
                       + FLAGS.split() + [str(work / 'inst.cpp')], env=env, capture_output=True, text=True,
                       stdin=subprocess.DEVNULL, cwd=work)
    if not (work / 'inst.obj').exists():
        sys.exit(p.stdout + p.stderr)
    return work / 'inst.obj'


class Exe:
    def __init__(self, path):
        d = self.d = Path(path).read_bytes()
        pe = struct.unpack_from('<I', d, 0x3c)[0]
        n = struct.unpack_from('<H', d, pe + 6)[0]
        opt = struct.unpack_from('<H', d, pe + 20)[0]
        base = struct.unpack_from('<I', d, pe + 24 + 28)[0]
        for i in range(n):
            nm, vs, va, rs, rp = struct.unpack_from('<8sIIII', d, pe + 24 + opt + i * 40)
            if nm.rstrip(b'\0') == b'.text':
                self.va, self.vs = va + base, vs
                self.T = d[rp:rp + rs]
        T = self.T
        self.calls = collections.Counter()
        for m in re.finditer(rb'[\xe8\xe9]', T):
            i = m.start()
            if i + 5 > len(T):
                continue
            tg = self.va + i + 5 + struct.unpack_from('<i', T, i + 1)[0]
            if self.va <= tg < self.va + self.vs:
                self.calls[tg] += 1


def pattern(b, mask, lo, hi):
    return re.compile(b''.join(b'.' if mask[i] else re.escape(bytes([b[i]])) for i in range(lo, hi)), re.S)


def members(obj, exe):
    c = coff.Coff(obj)
    for s in c.sections[1:]:
        if not s['name'].startswith('.text'):
            continue
        syms = [x for x in c.section_symbols(s['index']) if x['storage'] == 2 and x['name'].startswith('?')]
        if not syms:
            continue
        name = syms[0]['name']
        b = bytearray(s['data'])
        mask = bytearray(len(b))
        for off, _, _ in s['relocs']:
            for k in range(4):
                if off + k < len(b):
                    mask[off + k] = 1
        n = len(b)
        while n > 0 and b[n - 1] == 0xcc:
            n -= 1
        if n < 6:
            continue
        starts = [exe.va + m.start() for m in pattern(b, mask, 0, n).finditer(exe.T)
                  if exe.T[m.start() - 1] in (0xcc, 0xc3, 0xc2)]
        core = []
        if n >= 24 and starts:  # a core without the first and last bytes may sit inline in another function
            hits = [exe.va + m.start() for m in pattern(b, mask, 8, n - 6).finditer(exe.T)]
            core = [h for h in hits if (h - 8) not in starts]
        yield name, n, starts, core


def undecorate(symbol):
    import ctypes
    buf = ctypes.create_string_buffer(2048)
    ctypes.WinDLL('dbghelp.dll').UnDecorateSymbolName(symbol.encode(), buf, 2048, 0x1000)  # UNDNAME_NAME_ONLY
    return buf.value.decode(errors='replace')


def strip_templates(text):
    out, depth = [], 0
    for ch in text:
        if ch == '<':
            depth += 1
        elif ch == '>':
            depth -= 1
        elif depth == 0:
            out.append(ch)
    return ''.join(out)


def split(name):
    """(class template, qualified member without template arguments) of a std member, or None."""
    q = strip_templates(undecorate(name))
    if not q.startswith('std::') or '::' not in q[5:]:
        return None
    parts = q[5:].split('::')
    return parts[0], q[5:]


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--exe', default=EXE)
    ap.add_argument('--min-callers', type=int, default=2)
    a = ap.parse_args()
    exe = Exe(a.exe)
    obj = build(REPO / 'build' / 'stl-members-work')
    rows = []
    for name, n, starts, core in members(obj, exe):
        sp = split(name)
        if not sp:
            continue
        callers = sum(exe.calls.get(s, 0) for s in starts)
        rows.append(dict(symbol=name, size=n, cls=sp[0], member=sp[1], found=[hex(s) for s in starts],
                         callers=callers, inline_hits=len(core)))
    out = REPO / 'build' / 'stl-members.json'
    out.write_text(json.dumps(rows, indent=1))
    byk = collections.defaultdict(list)
    for r in rows:
        byk[r['member']].append(r)
    print('%d COMDAT members, %d found in the exe, %d member templates' % (
        len(rows), sum(1 for r in rows if r['found']), len(byk)))
    for k in sorted(byk):
        f = [r for r in byk[k] if r['found']]
        if not f:
            continue
        called = [r for r in f if r['callers'] >= a.min_callers]
        inl = [r for r in f if r['inline_hits']]
        verdict = 'OUT' if called and not inl and len(called) == len(f) else 'MIXED' if called else 'ONCE'
        print('%-6s %-44s size=%-4d found=%-3d called=%-3d callers=%-5d inlinehits=%d' % (
            verdict, k, max(r['size'] for r in f), len(f), len(called), sum(r['callers'] for r in f),
            sum(r['inline_hits'] for r in f)))


if __name__ == '__main__':
    main()
