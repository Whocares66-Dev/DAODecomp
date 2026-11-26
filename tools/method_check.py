"""Method declarations in headers against the exe: every declaration with its address in a `// 0xADDR` comment is checked
for (1) the address library's name at that address (the method's own name must agree), (2) the stack bytes the
declaration passes against the function's `ret N` (thiscall and stdcall pop their arguments; cdecl, variadic and static
members default to ret 0), (3) `static` against the body reading ecx before writing it, (4) the parameter count against
an address-library `signature` row (read from the code) when one exists.
usage: python tools/method_check.py <base> [HEAD]       the declarations added or changed in include/ since <base>
       python tools/method_check.py --all <header.h>...  every addressed declaration in the given headers
Prints FAIL/PASS per declaration; exit 1 if anything fails."""
import re, subprocess, sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import daocheck  # noqa: E402
import exe_functions as F  # noqa: E402
import header_spans  # noqa: E402

DECL = re.compile(r'^\s*(?P<pre>(?:(?:virtual|static|inline|explicit|__forceinline)\s+)*)(?P<ret>[\w:<>,\s\*&]*?)\s*'
                  r'(?P<conv>__thiscall|__cdecl|__stdcall|__fastcall)?\s*(?P<name>~?\w+|operator\s*[^\s(]+)\s*'
                  r'\((?P<params>[^;{]*)\)\s*(?:const)?\s*(?:=\s*0)?\s*[;{].*?//(?P<comment>.*)$')
ADDR = re.compile(r'\b0x([0-9A-Fa-f]{6,8})\b')
BUILTIN = (r'(?:unsigned\s+|signed\s+)?(?:void|bool|char|short|int|long|float|double|__int64|wchar_t|unsigned|signed)'
           r'(?:\s+(?:int|long|char|short))?')
MACRO = re.compile(r'^[ \t]*#[ \t]*define[ \t]+(\w+)[ \t]*(__stdcall|__cdecl|__fastcall|__thiscall)?[ \t]*$', re.M)
_MACROS = {}


def macros():
    """the project's empty or calling-convention macros (GKERNEL_EXPORT, GSTDCALL...): name -> expansion"""
    if not _MACROS:
        for p in Path('include').rglob('*.h'):
            for m in MACRO.finditer(p.read_text(encoding='utf-8', errors='replace')):
                _MACROS.setdefault(m.group(1), m.group(2) or '')
        _MACROS['GSTDCALL'] = '__stdcall'
    return _MACROS


def expand_macros(line):
    """the code before the `//` comment with those macros expanded, as the compiler would see it"""
    code, sep, comment = line.partition('//')
    table = macros()
    return re.sub(r'\b\w+\b', lambda m: table.get(m.group(0), m.group(0)), code) + sep + comment


def library_name(lib):
    """the function's own name in a library name (no class, template arguments, parameters or adjustor)"""
    return re.sub(r'<.*', '', re.sub(r"`adjustor\{\d+\}'", '', re.sub(r'\(.*', '', lib)).split('::')[-1])


def param_type(p):
    p = re.sub(r'=.*$', '', p).strip()                          # default argument
    m = re.match(r'(.*?)(\b\w+)?(\s*\[[^\]]*\])?$', p)
    t = p
    if m and m.group(2) and m.group(1).strip() and not m.group(1).strip().endswith(('::', ',')):
        t = m.group(1).strip() + (m.group(3) or '')
    return t


def scope_kind_at(text, pos):
    """Return (qualified_scope, is_class_scope) at pos using header_spans' opening pattern."""
    code = header_spans.classdb.strip(text)
    opens = {m.end() - 1: (m.group(1), m.group(2)) for m in header_spans.HEADER_OPEN.finditer(code)}
    stack = []
    for i, ch in enumerate(code):
        if i >= pos:
            break
        if ch == '{':
            info = opens.get(i)
            stack.append(info if info and info[0] != 'union' else None)
        elif ch == '}' and stack:
            stack.pop()
    named = [s for s in stack if s]
    q = '::'.join(n for _, n in named)
    is_cls = bool(named) and named[-1][0] in ('class', 'struct')
    return q, is_cls


def declared_bytes(header, cls, is_cls, ptypes):
    """the stack bytes of the declared parameters, measured by VC8 in the header's own context"""
    if not ptypes:
        return 0
    terms = ' + '.join('((sizeof(%s) + 3) & ~3)' % (('void*' if t.rstrip().endswith(('&', '*')) else t)) for t in ptypes)
    inc = header[len('include/'):] if header.startswith('include/') else header
    w = Path('build/method_check').resolve(); w.mkdir(parents=True, exist_ok=True)
    if is_cls and cls:
        # Derive from the class so nested typedefs (e.g. size_type, BaseString) resolve in scope
        ns = cls.rsplit('::', 1)[0] if '::' in cls else ''
        open_ns = ('namespace %s {\n' % ' { namespace '.join(ns.split('::'))) if ns else ''
        close_ns = ('}' * len(ns.split('::')) + '\n') if ns else ''
        body = '#include "%s"\n%sstruct _DaoProbe : public ::%s { static void _p() { char (*dao_probe)[%s] = 1; } };\n%s' % (
            inc, open_ns, cls, terms, close_ns)
    else:
        ns = cls
        open_ns = ('namespace %s {\n' % ' { namespace '.join(ns.split('::'))) if ns else ''
        close_ns = ('}' * len(ns.split('::')) + '\n') if ns else ''
        body = '#include "%s"\n%schar (*dao_probe)[%s] = 1;\n%s' % (inc, open_ns, terms, close_ns)
    import os, threading
    probe = 'probe_%d_%d.cpp' % (os.getpid(), threading.get_ident())  # one per process/thread: no shared, locked file
    (w / probe).write_text(body, encoding='utf-8')
    env = daocheck.compiler_environment(w, Path('.').resolve())
    p = subprocess.run([str(daocheck.MSVC / 'VC' / 'Bin' / 'cl.exe'), '/nologo', '/Zs', '/EHsc', '/GR', '/W0', probe],
                       cwd=w, env=env, capture_output=True, text=True, errors='replace')
    m = re.search(r"to 'char \(\*\)\[(\d+)\]'", p.stdout)
    return int(m.group(1)) if m else None


def check(header, lines):
    text = Path(header).read_text(encoding='utf-8', errors='replace')
    offsets = [0]
    for l in text.split('\n'):
        offsets.append(offsets[-1] + len(l) + 1)
    fails = 0
    for ln in lines:
        line = text.split('\n')[ln - 1] if 0 < ln <= len(text.split('\n')) else ''
        m = DECL.match(expand_macros(line))
        if not m:
            continue
        # the declaration's own address: the first one in its comment that is a function start (comments also cite
        # instruction addresses, vftables and callers)
        cands = [int(a, 16) for a in ADDR.findall(m.group('comment'))]
        starts = [a for a in cands if F.name_at(a)]
        if not starts:
            continue
        name = re.sub(r'\s+', '', m.group('name'))
        # a comment can cite several functions (the non-virtual wrapper beside a virtual slot): the one the declaration's
        # own name agrees with, else the first
        va = next((a for a in starts if library_name(F.name_at(a)) == re.sub(r'<.*', '', name)), starts[0])
        cls, is_cls = scope_kind_at(text, offsets[ln - 1])
        is_static = 'static' in m.group('pre')
        conv = m.group('conv') or ''
        params = header_spans.split_params(m.group('params'))
        if params == ['void']:
            params = []
        variadic = any(p.strip() == '...' for p in params)
        problems = []
        lib = F.name_at(va)
        if name.startswith('~') and lib and 'deleting destructor' in lib:
            # a virtual destructor's slot holds the deleting destructor: one flags argument, ret 4
            rb = F.ret_n(va)
            if rb not in (4, None):
                problems.append('deleting destructor ends ret %d, expected ret 4' % rb)
            fails += bool(problems)
            print('%s %s:%d %s::%s %#x %s' % ('FAIL' if problems else 'PASS', header, ln, cls, name, va, '; '.join(problems)))
            continue
        if lib is not None and library_name(lib) == '_purecall':
            # a pure virtual's slot holds the CRT's _purecall: the declaration must be pure; its name and ret say nothing
            if not re.search(r'=\s*0\s*;', line.split('//')[0]):
                problems.append('the slot holds _purecall: the declaration should be pure (= 0)')
            fails += bool(problems)
            print('%s %s:%d %s::%s %#x %s' % ('FAIL' if problems else 'PASS', header, ln, cls, name, va, '; '.join(problems)))
            continue
        if lib is None:
            problems.append('no library function at %#x' % va)
        else:
            libname = library_name(lib)
            if libname != re.sub(r'<.*', '', name) and not lib.startswith(('Stub::', 'FUN_')):
                problems.append('library name %s' % lib)
        rb = F.ret_n(va)
        member = is_cls and not is_static and conv not in ('__cdecl', '__stdcall', '__fastcall')
        callee_pops = (member or conv == '__stdcall') and not variadic
        rtype = re.sub(r'\b(virtual|static|inline|explicit|__forceinline|const)\b', '', m.group('ret') or '').strip()
        builtin = re.fullmatch(r'(?:unsigned\s+|signed\s+)?(?:void|bool|char|short|int|long|float|double|__int64|wchar_t'
                               r'|unsigned|signed|size_t|size_type|ptrdiff_t|difference_type|DWORD|UINT|ULONG|BOOL|HRESULT)'
                               r'(?:\s+(?:int|long|char|short))?', rtype or 'void')
        # a class returned by value (including value-returning operators like operator+): VC8 passes a hidden result pointer
        hidden = bool(rtype and not builtin and not rtype.endswith(('*', '&')) and not name.startswith('~')
                      and (not is_cls or name != cls.split('::')[-1]))
        declared_stack = None
        if rb is not None and params is not None and not variadic:
            want = declared_bytes(header, cls, is_cls, [param_type(p) for p in params if p.strip() != '...'])
            declared_stack = want
            if want is not None and hidden:
                want += 4
            if want is not None:
                expect = want if callee_pops else 0
                if rb != expect:
                    problems.append('ret %d, declaration pops %d (%s%s)' % (rb, expect, 'thiscall' if member else conv or 'cdecl', '' if callee_pops else ', caller pops'))
        if is_static and F.reads_ecx_first(va):
            problems.append('declared static but the body reads ecx first (thiscall?)')
        sig = F.signature(va)
        if sig:
            try:
                parsed = F.parse_signature(sig)
                sig_params = [p for p in parsed.params if p.strip() != '...']
                # Raw __thiscall signature rows always pass `this` as param 0 even when named `lhs` or `self`
                if member and parsed.conv == '__thiscall' and not parsed.has_this and sig_params:
                    sig_params = sig_params[1:]
                n = len(sig_params)
            except ValueError:
                n = None  # a row not of the `ret conv f(params)` shape has no countable parameters
            if n is not None:
                declared = len([p for p in params if p.strip() != '...'])
                if hidden and n == declared + 1:
                    n -= 1  # the row is in raw ABI form: its first parameter is the hidden result pointer
                byvalue = any(not t.rstrip().endswith(('*', '&')) and not re.fullmatch(BUILTIN, t.replace('const', '').strip())
                              for t in (param_type(p) for p in params if p.strip() != '...'))
                if byvalue and declared_stack is not None:
                    # a class by value is several raw dwords in the row: compare stack bytes, not counts
                    if n * 4 != declared_stack:
                        problems.append('row passes %d bytes, declaration %d: %s' % (n * 4, declared_stack, sig[:80]))
                elif n != declared:
                    problems.append('%d parameters, signature row has %d: %s' % (declared, n, sig[:80]))
        tag = 'FAIL' if problems else 'PASS'
        fails += bool(problems)
        print('%s %s:%d %s::%s %#x %s' % (tag, header, ln, cls, name, va, '; '.join(problems)))
    return fails


if __name__ == '__main__':
    if sys.argv[1] == '--all':
        targets = {h: set(range(1, len(Path(h).read_text(encoding='utf-8', errors='replace').split('\n')) + 1)) for h in sys.argv[2:]}
    else:
        targets = header_spans.changed_lines(sys.argv[1], sys.argv[2] if len(sys.argv) > 2 else 'HEAD')
    fails = sum(check(h, sorted(ls)) for h, ls in targets.items() if Path(h).exists())
    print('%d declarations fail' % fails)
    sys.exit(1 if fails else 0)
