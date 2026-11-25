"""Member evidence from the exe: for each class, every access to [this+offset] in its own functions (the address
library's Class::method names), with the access width and the instruction address. `this` is followed from ecx through
register moves (mov r, ecx; mov esi, ecx...), stopping at a call that clobbers it.
usage: python member_witness.py <Ns::Class> [...]            prints offset, widths, reads/writes, instruction addresses
       python member_witness.py --tsv <classes.txt> <out.tsv>  one row per (class, offset, width)
Use: a header member at +N of width W is proven by a witness (class, N, W); a draft member without one is not."""
import os as _os
_HT = _os.environ.get('DAO_HEADERTOOLS', _os.path.dirname(_os.path.abspath(globals().get('__file__') or 'tools/x.py')))
import bisect, collections, csv, os, re, sys
import alloc_index as A  # noqa: E402  (exe sections, capstone)
import daodb  # noqa: E402
from capstone import x86  # noqa: E402

rows = {}
starts = []
for r in csv.reader(open(os.path.join(str(daodb.ADDRLIB), 'data', 'addresses.csv'),
                         encoding='utf-8', errors='replace')):
    if len(r) > 4 and r[1] == 'function' and r[4].startswith('0x'):
        va = int(r[4], 16)
        rows[va] = r[2]
        starts.append(va)
starts.sort()


def owner(name):
    n = re.sub(r'\(.*', '', name)
    while '<' in n:
        n2 = re.sub(r'<[^<>]*>', '', n)
        if n2 == n:
            break
        n = n2
    p = n.split('::')
    return '::'.join(p[:-1]) if len(p) > 1 else None


by_class = collections.defaultdict(list)
for va, n in rows.items():
    o = owner(n)
    if o:
        by_class[o].append(va)

WIDTH = {1: 'byte', 2: 'word', 4: 'dword', 8: 'qword', 10: 'tbyte', 16: 'xmm'}


def scan(fva):
    k = bisect.bisect_right(starts, fva)
    end = starts[k] if k < len(starts) else fva + 0x800
    o = fva - A.T0
    if not 0 <= o < A.TSZ:
        return []
    code = A.text[o:o + min(end - fva, 0x4000)]
    regs = {'ecx'}
    out = []
    for ins in A.md.disasm(code, fva):
        m = ins.mnemonic
        if m in ('ret', 'int3'):
            break
        ops = ins.operands
        for i, op in enumerate(ops):
            if op.type == x86.X86_OP_MEM and op.mem.base and ins.reg_name(op.mem.base) in regs and op.mem.index == 0:
                disp = op.mem.disp
                if 0 <= disp < 0x100000 and m != 'lea':
                    out.append((disp, op.size, 'write' if i == 0 and m.startswith(('mov', 'and', 'or', 'add', 'sub', 'inc', 'dec', 'fst', 'movss', 'movaps', 'movups')) else 'read', ins.address, m))
                elif m == 'lea' and 0 < disp < 0x100000:
                    out.append((disp, 0, 'address', ins.address, m))  # a member's address (an embedded object or array)
        if m == 'call':
            regs -= {'eax', 'ecx', 'edx'}
        elif m == 'mov' and len(ops) == 2 and ops[0].type == x86.X86_OP_REG:
            d = ins.reg_name(ops[0].reg)
            if ops[1].type == x86.X86_OP_REG and ins.reg_name(ops[1].reg) in regs:
                regs.add(d)
            else:
                regs.discard(d)
        elif ops and ops[0].type == x86.X86_OP_REG and m not in ('test', 'cmp', 'push'):
            regs.discard(ins.reg_name(ops[0].reg))
        if not regs:
            break
    return out


def witnesses(cls):
    w = collections.defaultdict(lambda: {'widths': set(), 'kinds': set(), 'at': []})
    for fva in sorted(by_class.get(cls, [])):
        for disp, size, kind, at, m in scan(fva):
            e = w[disp]
            if size:
                e['widths'].add(size)
            e['kinds'].add(kind)
            if len(e['at']) < 4:
                e['at'].append('%#x %s' % (at, m))
    return w


if __name__ == '__main__':
    if sys.argv[1] == '--tsv':
        names = [l.strip() for l in open(sys.argv[2]) if l.strip()]
        with open(sys.argv[3], 'w', encoding='utf-8') as f:
            f.write('class\toffset\twidths\tkinds\tinstructions\n')
            for c in names:
                for off, e in sorted(witnesses(c).items()):
                    f.write('%s\t%#x\t%s\t%s\t%s\n' % (c, off, ','.join(str(x) for x in sorted(e['widths'])),
                                                    ','.join(sorted(e['kinds'])), '; '.join(e['at'])))
        print('written', sys.argv[3])
    else:
        for c in sys.argv[1:]:
            fns = by_class.get(c, [])
            print('%s: %d library functions' % (c, len(fns)))
            for off, e in sorted(witnesses(c).items()):
                print('  +%#06x %-10s %-18s %s' % (off, '/'.join(WIDTH.get(x, str(x)) for x in sorted(e['widths'])) or '-',
                                                    ','.join(sorted(e['kinds'])), '; '.join(e['at'])))
