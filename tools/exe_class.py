"""Print what the exe says about a class: RTTI vftable slots with library names, allocation sizes before its
constructor calls, library functions of the class. usage: python exe_class.py <tree> <Ns::Class> [...]"""
import os as _os
_HT = _os.environ.get('DAO_HEADERTOOLS', _os.path.dirname(_os.path.abspath(globals().get('__file__') or 'tools/x.py')))
import sys, re, csv
sys.argv = [sys.argv[0], sys.argv[1], 'HEAD', 'HEAD'] + sys.argv[2:]
src = open(_os.path.join(_HT, 'header_gate.py'), encoding='utf-8').read().split('\nfails = 0')[0]
ns = {'__name__': 'exe_class'}
exec(compile(src, 'header_gate', 'exec'), ns)
for q in sys.argv[4:]:
    sl = ns['exe_vtable'](q)
    print('== %s  vftable: %s' % (q, ('%d slots' % len(sl)) if sl else 'none (no RTTI)'))
    for k, va in enumerate(sl or []):
        print('   %2d %08X %s' % (k, va, ns['LIBNAME'].get(va, '?')))
    print('   alloc sizes:', dict(ns['exe_alloc_sizes'](q)) or 'none found', ' ctors:', ['%08X' % c for c in ns['CTORS'].get(q, [])])
    fns = sorted((n, a) for a, n in ns['LIBNAME'].items() if re.sub(r'<[^<>]*>', '', n).startswith(q + '::'))
    print('   library functions (%d):' % len(fns), ', '.join('%s %08X' % (n.split('::')[-1][:28], a) for n, a in fns[:12]))
