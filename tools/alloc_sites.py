"""List the traced allocation sites behind a class's size. usage: python alloc_sites.py <Ns::Class> ..."""
import os as _os
_HT = _os.environ.get('DAO_HEADERTOOLS', _os.path.dirname(_os.path.abspath(globals().get('__file__') or 'tools/x.py')))
import struct, sys
names = sys.argv[1:]
import alloc_index as A  # noqa: E402
src = open(_os.path.join(_HT, 'header_gate.py'), encoding='utf-8').read()
cut = src.index('\ndef check_one(h):')
sys.argv = ['x', _os.environ.get('DAO_MASTER_TREE', _os.path.dirname(_HT)), 'HEAD', 'HEAD']
ns = {'__name__': 'g', '__file__': _os.path.join(_HT, 'header_gate.py')}
exec(compile(src[:cut], 'g', 'exec'), ns)
for q in names:
    ns['exe_vtable_len'](q)
    vt = ns['VFT_VA'].get(q)
    ctors = set(ns['CTORS'].get(q, []))
    print(q, 'vftable', hex(vt) if vt else None, 'ctors', [hex(c) for c in ctors])
    i = A.text.find(b'\xe8')
    while i >= 0:
        if i + 5 <= A.TSZ:
            tgt = A.T0 + i + 5 + struct.unpack_from('<i', A.text, i + 1)[0]
            if tgt in A.ALLOCATORS:
                cva = A.T0 + i
                n = A.size_before(cva)
                if n:
                    c, va, vaft = A.trace(cva + 5, {'eax'})
                    v = vaft or (A.ctor_final_vt(c) if c else None) or va
                    if (vt and v == vt) or (not vt and c in ctors and v is None):
                        print('  alloc at %#x size %#x ctor %s' % (cva, n, hex(c) if c else None))
        i = A.text.find(b'\xe8', i + 1)
