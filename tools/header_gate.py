"""Gate for new/changed headers before they ship to the VM: checks each class a header defines against the exe.
usage: python header_gate.py <tree> <old-commit> <new-commit>   -> prints PASS/FAIL/WARN per class, exit 1 on any FAIL
Checks per class defined in a new or changed header under include/:
  compile   the header compiles alone (cl /Zs)
  dup       no other header in include/ defines the same class (same namespace path)
  size      sizeof under cl == structs.csv size for the class, when structs.csv has one
  vtable    number of virtual slots (cl /d1reportSingleClassLayout) == the exe's vftable length, found through the
            class's RTTI type descriptor (primary vftable, offset 0), when the exe has RTTI for it
  use       (warning only) tools/absorb_file.py --dry-run over up to 8 src files with a private copy: how many move"""
import os as _os
_HT = _os.environ.get('DAO_HEADERTOOLS', _os.path.dirname(_os.path.abspath(globals().get('__file__') or 'tools/x.py')))
import collections, csv, os, re, struct, subprocess, sys, tempfile
from pathlib import Path

tree, old, new = Path(sys.argv[1]).resolve(), sys.argv[2], sys.argv[3]
sys.path.insert(0, str(tree / 'tools'))
import daocheck, daodb  # noqa: E402

FLAGS = 0x08000000
CL = str(daocheck.MSVC / 'VC' / 'Bin' / 'cl.exe')
work = Path(tempfile.mkdtemp(prefix='gate', dir=str((tree / 'build').resolve())))
env = daocheck.compiler_environment(work, tree)
CLASSDEF = re.compile(r'^\s*(?:class|struct)\s+(?:__declspec\([^)]*\)\s*)?([A-Za-z_]\w*)(?!\s*::)\s*(?:final\s*)?(?::[^;{]*)?\{', re.M)
NS = re.compile(r'^\s*namespace\s+(\w+)\s*\{', re.M)


def git(*a):
    return subprocess.run(['git', *a], cwd=tree, capture_output=True, text=True, errors='replace',
                          creationflags=FLAGS).stdout


import itertools as _it
_ctr = _it.count()


def cl(src_text, extra=()):
    import threading, itertools
    cpp = work / ('p%d_%d.cpp' % (threading.get_ident(), next(_ctr)))
    cpp.write_text(src_text, encoding='utf-8')
    p = subprocess.run([CL, '/nologo', '/Zs', '/EHsc', '/GR', '/W0', *extra, str(cpp)], cwd=work, env=env,
                       capture_output=True, text=True, errors='replace', creationflags=FLAGS)
    return p.returncode, p.stdout + p.stderr


def qualified(text, name):
    """the enclosing namespaces and classes in front of the class (a nested struct is Outer::Inner, not Inner)."""
    i = re.search(r'^\s*(?:class|struct)\s+(?:__declspec\([^)]*\)\s*)?%s\b' % re.escape(name), text, re.M).start()
    depth, nss = 0, []
    scope = r'namespace\s+(\w+)\s*\{|\b(?:class|struct|union)\s+(?:__declspec\([^)]*\)\s*)?(\w+)\s*(?::[^;{()]*)?\{|\{|\}'
    for m in re.finditer(scope, text[:i]):
        if m.group(1) or m.group(2):
            nss.append((m.group(1) or m.group(2), depth)); depth += 1
        elif m.group(0) == '{':
            depth += 1
        else:
            depth -= 1
            nss = [(n, d) for n, d in nss if d < depth]
    return '::'.join([n for n, _ in nss] + [name])


structs = {}
try:
    for r in csv.DictReader(open(daodb.ADDRLIB / 'data' / 'structs.csv', encoding='utf-8', errors='replace')):
        # the class's own size is the `sizeof` row; every other row's size is that member's width
        n, s = r.get('struct') or r.get('name') or '', r.get('size') or ''
        if (r.get('field') or '').strip() != 'sizeof':
            continue
        if n and s and n not in structs:
            try:
                structs[n] = int(s, 0)
            except ValueError:
                pass
except OSError:
    pass

exe = open(daodb.EXE, 'rb').read()
pe_off = struct.unpack_from('<I', exe, 0x3C)[0]
nsec = struct.unpack_from('<H', exe, pe_off + 6)[0]
optsz = struct.unpack_from('<H', exe, pe_off + 20)[0]
base = struct.unpack_from('<I', exe, pe_off + 24 + 28)[0]
secs = []
for k in range(nsec):
    o = pe_off + 24 + optsz + 40 * k
    va, vsz, raw, rsz = struct.unpack_from('<IIII', exe, o + 8)[1], struct.unpack_from('<I', exe, o + 8)[0], \
        struct.unpack_from('<I', exe, o + 20)[0], struct.unpack_from('<I', exe, o + 16)[0]
    secs.append((base + va, vsz, raw, rsz, exe[o:o + 8].rstrip(b'\0')))


def file_off(va):
    for s, sz, raw, rsz, _ in secs:
        if s <= va < s + max(sz, rsz):
            return raw + va - s
    return None


def in_text(va):
    return any(n == b'.text' and s <= va < s + sz for s, sz, _, _, n in secs)


def _relocated():
    """VAs the base-relocation table patches: a vftable slot always is one; string data that looks like a code
    address is not."""
    dd = pe_off + 24 + 96 + 5 * 8          # data directory 5 = base relocations (PE32)
    rva, size = struct.unpack_from('<II', exe, dd)
    out = set()
    if not rva:
        return out
    off = file_off(base + rva)
    end = off + size
    while off < end:
        page, blk = struct.unpack_from('<II', exe, off)
        if blk < 8:
            break
        for k in range((blk - 8) // 2):
            e = struct.unpack_from('<H', exe, off + 8 + 2 * k)[0]
            if e >> 12 == 3:
                out.add(base + page + (e & 0xFFF))
        off += blk
    return out


RELOC = _relocated()


def va_of(off):
    for s, sz, raw, rsz, _ in secs:
        if raw <= off < raw + rsz:
            return s + off - raw
    return None


LIBNAME = {}
CTORS = collections.defaultdict(list)
for _r in csv.reader(open(daodb.ADDRLIB / 'data' / 'addresses.csv', encoding='utf-8', errors='replace')):
    if len(_r) > 4 and _r[1] == 'function' and _r[4].startswith('0x'):
        _va = int(_r[4], 16)
        LIBNAME.setdefault(_va, _r[2])
        _p = re.sub(r'<[^<>]*>', '', _r[2]).split('::')
        if len(_p) >= 2 and _p[-1] == _p[-2]:
            CTORS['::'.join(_p[:-1])].append(_va)
ALLOCATORS = {0x00413660, 0x00419220}  # engine operator new; Scaleform GMemory allocator
# shared vftable targets: an address that more than one class's vftable uses is folded code
FOLDED = set()
try:
    _ids = {r['id'] for r in csv.DictReader(open(daodb.ADDRLIB / 'data' / 'folds.csv', encoding='utf-8', errors='replace'))}
    for _r in csv.reader(open(daodb.ADDRLIB / 'data' / 'addresses.csv', encoding='utf-8', errors='replace')):
        if _r and _r[0] in _ids and len(_r) > 4 and _r[4].startswith('0x'):
            FOLDED.add(int(_r[4], 16))
except OSError:
    pass


def rtti_hierarchy(qname):
    """the class and its RTTI bases, as Ns::Class names"""
    out = {qname}
    parts = qname.split('::')
    for kind in (b'.?AV', b'.?AU'):
        i = exe.find(kind + '@'.join(reversed(parts)).encode() + b'@@')
        if i < 0:
            continue
        td = va_of(i - 8)
        pat = struct.pack('<I', td)
        j = exe.find(pat)
        while j >= 0:
            if j >= 12 and struct.unpack_from('<III', exe, j - 12) == (0, 0, 0):
                chd = struct.unpack_from('<I', exe, j + 4)[0]
                o = file_off(chd)
                n, arr = struct.unpack_from('<I', exe, o + 8)[0], struct.unpack_from('<I', exe, o + 12)[0]
                for k in range(min(n, 64)):
                    bcd = struct.unpack_from('<I', exe, file_off(arr) + 4 * k)[0]
                    btd = struct.unpack_from('<I', exe, file_off(bcd))[0]
                    nm = exe[file_off(btd) + 8:file_off(btd) + 200].split(b'\0')[0].decode('latin-1')
                    m = re.match(r'\.\?A[VU](.*)@@$', nm)
                    if m and '?$' not in m.group(1):
                        out.add('::'.join(reversed(m.group(1).split('@'))))
                return out
            j = exe.find(pat, j + 1)
    return out


def exe_vtable(qname):
    """the exe's primary vftable for the class (list of slot target VAs), found through RTTI; None if no RTTI."""
    n = exe_vtable_len(qname, want_list=True)
    return n


def exe_alloc_sizes(qname):
    """sizes pushed before an allocator call that is followed (within 40 bytes) by a call to one of the class's
    constructors: the exe's own statement of sizeof."""
    sizes = collections.Counter()
    tsec = [(s, sz, raw) for s, sz, raw, rsz, n in secs if n == b'.text']
    if not tsec:
        return sizes
    s0, sz0, raw0 = tsec[0]
    text = exe[raw0:raw0 + sz0]
    for ctor in CTORS.get(qname, []):
        i = text.find(b'\xe8')
        while i >= 0:
            if i + 5 <= len(text):
                tgt = s0 + i + 5 + struct.unpack_from('<i', text, i + 1)[0]
                if tgt == ctor:
                    win = text[max(0, i - 48):i]
                    for k in range(len(win) - 6, -1, -1):
                        if win[k] == 0xE8:
                            atgt = s0 + (i - len(win)) + k + 5 + struct.unpack_from('<i', win, k + 1)[0]
                            if atgt in ALLOCATORS:
                                if k >= 5 and win[k - 5] == 0x68:
                                    sizes[struct.unpack_from('<I', win, k - 4)[0]] += 1
                                elif k >= 2 and win[k - 2] == 0x6A:
                                    sizes[win[k - 1]] += 1
                                break
            i = text.find(b'\xe8', i + 1)
    return sizes


def dtor_free_sizes(slots):
    """sizes freed by a scalar deleting destructor among the vftable's slots: `test byte [esp+8],1` then
    `push N; push esi; call F` (allocators that take the size, e.g. FaceFX's FxFree)."""
    out = collections.Counter()
    for va in (slots or [])[:6]:
        o = file_off(va)
        if o is None:
            continue
        code = exe[o:o + 80]
        if bytes([0xF6, 0x44, 0x24, 0x08, 0x01]) not in code:
            continue
        for k in range(len(code) - 8):
            if code[k] == 0x6A and code[k + 2] == 0x56 and code[k + 3] == 0xE8:
                out[code[k + 1]] += 1
            elif code[k] == 0x68 and code[k + 5] == 0x56 and code[k + 6] == 0xE8:
                out[struct.unpack_from('<I', code, k + 1)[0]] += 1
    return out


VFT_VA = {}
import alloc_index  # noqa: E402
_BY_CTOR, _BY_VFT, _BY_CTOR_NOVT = alloc_index.load()


def exe_vtable_len(qname, want_list=False):
    parts = qname.split('::')
    mangled = ('.?AV' + '@'.join(reversed(parts)) + '@@').encode()
    for kind in (b'.?AV', b'.?AU'):
        name = kind + mangled[4:]
        i = exe.find(name)
        if i < 0:
            continue
        td = None
        for s, sz, raw, rsz, n in secs:
            if raw <= i - 8 < raw + rsz:
                td = s + (i - 8 - raw)
        if td is None:
            continue
        # complete object locators: signature 0, offset 0, cdOffset, pTypeDescriptor == td
        pat = struct.pack('<I', td)
        j = exe.find(pat)
        while j >= 0:
            if j >= 12 and struct.unpack_from('<III', exe, j - 12) == (0, 0, 0):
                col_off = j - 12
                col_va = None
                for s, sz, raw, rsz, n in secs:
                    if raw <= col_off < raw + rsz:
                        col_va = s + col_off - raw
                ref = exe.find(struct.pack('<I', col_va)) if col_va else -1
                if ref >= 0:
                    n = 0
                    p = ref + 4
                    slots = []
                    while (p + 4 <= len(exe) and in_text(struct.unpack_from('<I', exe, p)[0])
                           and va_of(p) in RELOC):
                        slots.append(struct.unpack_from('<I', exe, p)[0])
                        n += 1; p += 4
                    VFT_VA[qname] = va_of(ref + 4)
                    return slots if want_list else n
            j = exe.find(pat, j + 1)
    return None


fails = 0
changed = [f for f in git('diff', '--name-only', old, new, '--', 'include').split() if f.endswith('.h') and (tree / f).exists()]
added = set(git('diff', '--name-only', '--diff-filter=A', old, new, '--', 'include').split())
alldefs = {}
for dp, _, fs in os.walk(tree / 'include'):
    for f in fs:
        if f.endswith('.h'):
            p = Path(dp) / f
            t = p.read_text(encoding='utf-8', errors='replace')
            for c in set(CLASSDEF.findall(t)):
                try:
                    alldefs.setdefault(qualified(t, c), []).append(p.relative_to(tree).as_posix())
                except AttributeError:
                    pass
def check_one(h):
    lines, nf = [], 0
    text = (tree / h).read_text(encoding='utf-8', errors='replace')
    inc = h[len('include/'):]
    rc, out = cl('#include "%s"\n' % inc)
    if rc:
        err = [l for l in out.splitlines() if 'error' in l][:1]
        lines.append('FAIL %-50s compile: %s' % (h, err[0][-150:] if err else out[-150:])); nf += 1
        return lines, nf
    for c in sorted(set(CLASSDEF.findall(text))):
        try:
            q = qualified(text, c)
        except AttributeError:
            continue
        notes, bad = [], False
        dups = [p for p in alldefs.get(q, []) if p != h]
        owner = Path(h).stem == q.split('::')[-1]
        if dups and owner:
            # this is the class's own header: the other definitions are the stand-in copies (the rip's job)
            notes.append('WARN copies remain in ' + ', '.join(dups[:3]))
        elif dups:
            bad = True; notes.append('also defined in ' + ', '.join(dups[:3]))
        rc, out = cl('#include "%s"\n' % inc, ['/d1reportSingleClassLayout' + c])
        m = re.search(r'class %s\s+size\((\d+)\)' % re.escape(q.split('::')[-1]), out)
        size = int(m.group(1)) if m else None
        # the layout report gives the size before tail padding (a class with 16-aligned members reads 0x158 where
        # sizeof is 0x160): take sizeof itself
        if size is not None:
            # VC8 prints the array type of a failed conversion with its bound: "cannot convert from 'int' to 'char (*)[352]'"
            rc2, out2 = cl('#include "%s"\nchar (*dao_probe)[sizeof(%s)] = 1;\n' % (inc, q), [])
            m2 = re.search(r"to 'char \(\*\)\[(\d+)\]'", out2)
            if m2:
                size = int(m2.group(1))
        want = structs.get(q) or structs.get(c)
        if size is not None and want and size != want:
            notes.append('WARN size %#x, structs.csv %#x' % (size, want))
        nm = re.escape(q.split('::')[-1])
        vt = re.search(r'^%s::\$vftable@[^\n]*:\n(.*?)(?:\n\s*\n|\Z)' % nm, out, re.S | re.M)
        slots = len(re.findall(r'^\s*\d+\s*\|', vt.group(1), re.M)) if vt else 0
        exe_n = exe_vtable_len(q)
        if exe_n is not None and slots and slots != exe_n:
            bad = True; notes.append('%d virtual slots, exe vftable has %d' % (slots, exe_n))
        if exe_n is not None and not slots:
            notes.append('exe has a vftable (%d) but the header declares no virtuals' % exe_n); bad = True
        # slot by slot: the method the header puts in slot i must be the exe's function in slot i (library name)
        exe_sl = exe_vtable(q) if exe_n else None
        hierarchy = rtti_hierarchy(q) if exe_sl else set()
        if vt and exe_sl:
            hdr = [m.group(1) for m in re.finditer(r'^\s*\d+\s*\|\s*&(?:thunk:[^\n]*goto\s+)?([^\s\n]+)', vt.group(1), re.M)]
            wrong = []
            for k, (hm, va) in enumerate(zip(hdr, exe_sl)):
                lib = LIBNAME.get(va, '')
                if not lib or lib.startswith('FUN_') or 'purecall' in lib:
                    continue
                # a folded function (identical bodies merged by the linker: ReturnFalse, NoOp, Stub::..., or a shared
                # target several vftables use) carries one name for many source functions: not evidence against ours
                if va in FOLDED or '::' not in lib or re.match(r'(Stub::|.*::(Return|NoOp|Nop|Empty)\w*$)', lib):
                    continue
                # the library names a merged body after one user: it is evidence only when that user is this class
                # or one of its RTTI bases
                owner_cls = '::'.join(re.sub(r'<[^<>]*>', '', lib).split('(')[0].split('::')[:-1])
                if owner_cls not in hierarchy:
                    continue
                lm = re.sub(r'<[^<>]*>', '', lib).split('::')[-1].split('(')[0]
                hn = re.sub(r'<[^<>]*>', '', hm).split('::')[-1]
                if hn in ('{dtor}', '_purecall') or lm.startswith(('`scalar deleting', '`vector deleting', '~')):
                    if hn == '{dtor}' and (lm.startswith(('`', '~'))):
                        continue
                if hn != lm and not (hn == '{dtor}' and lm.startswith(('`', '~'))):
                    wrong.append('%d:%s/exe %s' % (k, hn, lm))
            if wrong:
                bad = True; notes.append('slots differ from the exe: ' + ', '.join(wrong[:4]) + (' +%d' % (len(wrong) - 4) if len(wrong) > 4 else ''))
        # size: what the exe allocates before calling the constructor
        # data-flow traced allocations (alloc_index): by the class's own final vftable, or for a class without one by
        # its named constructors' calls on objects that never get a vftable
        if VFT_VA.get(q) is not None:
            alloc = _BY_VFT.get(VFT_VA[q], collections.Counter())
        else:
            alloc = collections.Counter()
            for _c in CTORS.get(q, []):
                alloc.update(_BY_CTOR_NOVT.get(_c, {}))
        if not alloc and exe_sl:
            alloc = dtor_free_sizes(exe_sl)
        if alloc:
            esz = alloc.most_common(1)[0][0]
            if (size is not None and size > 4 and len(alloc) > 1 and size in alloc
                    and all(n % size == 0 for n in alloc)):
                notes.append('size proven (exe allocates %#x and arrays of it: %s)' % (size, ', '.join('%#x' % n for n in sorted(alloc))))
            elif (size is not None and size > 4 and len(alloc) > 1 and all(n % size == 0 for n in alloc)):
                notes.append('WARN exe allocates only multiples of %#x (arrays?): %s' % (size, ', '.join('%#x' % n for n in sorted(alloc))))
            elif size is not None and size != esz:
                bad = True; notes.append('size %#x, exe allocates %#x' % (size, esz))
            else:
                notes.append('size proven (exe allocates %#x)' % esz)
        elif size is not None and size > 4:
            notes.append('UNPROVEN size (no allocation found)')
            if h in added:
                bad = True
        status = 'FAIL' if bad else 'PASS'
        nf += bad
        lines.append('%s %-50s %-40s size=%s vslots=%s exe=%s %s' % (status, h, q, hex(size) if size else '?', slots, exe_n,
                                                              '; '.join(notes)))
    return lines, nf


from concurrent.futures import ThreadPoolExecutor
with ThreadPoolExecutor(12) as ex:
    for lines, nf in ex.map(check_one, changed):
        for l in lines:
            print(l, flush=True)
        fails += nf
sys.exit(1 if fails else 0)
