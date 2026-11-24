"""Which string shapes make VC8 /GS add a buffer cookie to a function with such a local (probe, prints per shape).

usage: python tools/bighdr/gsprobe.py
"""
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools'))
import daocheck  # noqa: E402

COMMON = 'void use(const void*);\n'
SHAPES = {
    'standin-anon-union': 'struct S { int a; union { wchar_t buf[8]; wchar_t* ptr; }; unsigned size, cap; ~S(); };',
    'standin-named-union': 'struct S { int a; union U { wchar_t buf[8]; wchar_t* ptr; } u; unsigned size, cap; ~S(); };',
    'standin-pad': 'struct S { int pad[7]; ~S(); };',
    'real-wstring': '#include <string>\ntypedef std::wstring S;',
    'real-wstring-ool-dtor': '#include <string>\ntemplate<> std::basic_string<wchar_t>::~basic_string();\ntypedef std::wstring S;',
    'base-with-union': 'struct B { int a; union U { wchar_t buf[8]; wchar_t* ptr; } u; unsigned size, cap; };\n'
                       'struct S : B { ~S(); };',
    'union-type-member': 'union U { wchar_t buf[8]; wchar_t* ptr; };\nstruct S { int a; U u; unsigned size, cap; ~S(); };',
    'ec-named-local': '#BODY#include "ECBase/ECString.h"\nvoid g(ECBase::ECString*);\n'
                      'void f() { ECBase::ECString s(L"x"); g(&s); }\n',
    'ec-temp-arg': '#BODY#include "ECBase/ECString.h"\nvoid g(const ECBase::ECString&);\n'
                   'void f() { g(ECBase::ECString(L"x")); }\n',
    'ec-concat': '#BODY#include "ECBase/ECString.h"\n'
                 'void f(ECBase::ECString& out, const ECBase::ECString& t) { out = out + L"x" + t; }\n',
    'ec-member-local': '#BODY#include "ECBase/ECString.h"\nstruct E { void* c; ECBase::ECString n; int fl; '
                       'E(const ECBase::ECString& x) : n(x) {} ~E(); };\nvoid g(E*);\n'
                       'void f(const ECBase::ECString& x) { E e(x); g(&e); }\n',
    'union-with-ctor-type':'struct S { int a; union U { wchar_t buf[8]; wchar_t* ptr; } u; unsigned size, cap; S(); ~S(); };',
}


def main():
    work = Path(tempfile.mkdtemp(prefix='gsprobe'))
    for name, shape in SHAPES.items():
        src = work / (name + '.cpp')
        body = shape if shape.startswith('#BODY') else (shape + '\nvoid f() { S s; use(&s); }\n')
        src.write_text(COMMON + body.replace('#BODY', ''), encoding='utf-8')
        rc, out, obj, asm = daocheck.compile_unit(src, daocheck.DEFAULT_FLAGS.split(), work)
        if rc:
            print(name, 'COMPILE ERROR', out[-300:])
            continue
        import coff
        c = coff.Coff(obj)
        code = None
        for s in c.symbols.values():
            if s['name'] == '?f@@YAXXZ':
                code = c.sections[s['section']]['data'][s['value']:]
        import capstone
        md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
        frame = []
        if code:
            for i in md.disasm(code, 0):
                frame.append('%s %s' % (i.mnemonic, i.op_str))
                if i.mnemonic.startswith('ret'):
                    break
        print('%-24s %s' % (name, ' | '.join(frame[:12])))


if __name__ == '__main__':
    main()
