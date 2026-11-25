"""Method declarations in headers against the exe: every declaration with its address in a `// 0xADDR` comment is checked
for (1) the address library's name at that address (the method's own name must agree), (2) the stack bytes the
declaration passes against the function's `ret N` (thiscall and stdcall pop their arguments; cdecl, variadic and static
members default to ret 0), (3) `static` against the body reading ecx before writing it, (4) the parameter count against
an address-library `signature` row (read from the code) when one exists.
usage: python tools/method_check.py <base> [HEAD]       the declarations added or changed in include/ since <base>
       python tools/method_check.py --all <header.h>...  every addressed declaration in the given headers
Prints FAIL/PASS per declaration; exit 1 if anything fails."""
import csv, re, struct, subprocess, sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import daodb  # noqa: E402
import daocheck  # noqa: E402
import alloc_index as A  # noqa: E402  (exe sections, capstone)
from capstone import x86  # noqa: E402

LIB = {}
for r in csv.reader(open(daodb.ADDRLIB / 'data' / 'addresses.csv', encoding='utf-8', errors='replace')):
    if len(r) > 4 and r[1] == 'function' and r[4].startswith('0x'):
        LIB[int(r[4], 16)] = r[2]
SIG = {}
for r in csv.reader(open(daodb.ADDRLIB / 'data' / 'ghidra_fixes.csv', encoding='utf-8', errors='replace')):
    if len(r) > 2 and r[1] == 'signature' and r[0].startswith('0x'):
        SIG[int(r[0], 16)] = r[2]

DECL = re.compile(r'^\s*(?P<pre>(?:(?:virtual|static|inline|explicit|__forceinline)\s+)*)(?P<ret>[\w:<>,\s\*&]*?)\s*'
                  r'(?P<conv>__thiscall|__cdecl|__stdcall|__fastcall)?\s*(?P<name>~?\w+|operator\s*[^\s(]+)\s*'
                  r'\((?P<params>[^;{]*)\)\s*(?:const)?\s*(?:=\s*0)?\s*[;{].*?//(?P<comment>.*)$')
ADDR = re.compile(r'\b0x([0-9A-Fa-f]{6,8})\b')


def split_params(p):
    p = p.strip()
    if not p or p == 'void':
        return []
    out, depth, cur = [], 0, ''
    for ch in p:
        if ch in '<(':
            depth += 1
        elif ch in '>)':
            depth -= 1
        if ch == ',' and depth == 0:
            out.append(cur.strip()); cur = ''
        else:
            cur += ch
    out.append(cur.strip())
    return out


def param_type(p):
    p = re.sub(r'=.*$', '', p).strip()                          # default argument
    m = re.match(r'(.*?)(\b\w+)?(\s*\[[^\]]*\])?$', p)
    t = p
    if m and m.group(2) and m.group(1).strip() and not m.group(1).strip().endswith(('::', ',')):
        t = m.group(1).strip() + (m.group(3) or '')
    return t


def ret_bytes(va):
    """the function's ret N (0 for a plain ret), from its first ret; None if not found"""
    o = va - A.T0
    if not 0 <= o < A.TSZ:
        return None
    for ins in A.md.disasm(A.text[o:o + 0x4000], va):
        if ins.mnemonic == 'ret':
            return ins.operands[0].imm if ins.operands else 0
        if ins.mnemonic == 'int3':
            return None
    return None


def reads_ecx_first(va):
    o = va - A.T0
    for ins in A.md.disasm(A.text[o:o + 0x200], va, 40):
        regs_r, regs_w = ins.regs_access()
        rr = {ins.reg_name(r) for r in regs_r}
        ww = {ins.reg_name(r) for r in regs_w}
        if ins.mnemonic == 'push' and ins.op_str == 'ecx':
            continue  # `push ecx` reserves a 4-byte stack slot; it isn't a use of this
        if 'ecx' in rr or 'cx' in rr or 'cl' in rr:
            ops = ins.operands
            zeroing = (ins.mnemonic in ('xor', 'sub') and len(ops) == 2 and ops[0].type == x86.X86_OP_REG
                       and ops[1].type == x86.X86_OP_REG and ops[0].reg == ops[1].reg)
            if not zeroing:
                return True
        if 'ecx' in ww:
            return False
        if ins.mnemonic in ('ret', 'call', 'jmp'):
            return False
    return False


def declared_bytes(header, cls, ptypes):
    """the stack bytes of the declared parameters, measured by VC8 in the header's own context"""
    if not ptypes:
        return 0
    terms = ' + '.join('((sizeof(%s) + 3) & ~3)' % (('void*' if t.rstrip().endswith(('&', '*')) else t)) for t in ptypes)
    inc = header[len('include/'):] if header.startswith('include/') else header
    w = Path('build/method_check').resolve(); w.mkdir(parents=True, exist_ok=True)
    ns = cls.rsplit('::', 1)[0] if '::' in cls else ''
    body = '#include "%s"\n%schar (*dao_probe)[%s] = 1;\n%s' % (inc, ('namespace %s {\n' % ' { namespace '.join(ns.split('::'))) if ns else '',
                                                           terms, ('}' * len(ns.split('::')) + '\n') if ns else '')
    import os, threading
    probe = 'probe_%d_%d.cpp' % (os.getpid(), threading.get_ident())  # one per process/thread: no shared, locked file
    (w / probe).write_text(body, encoding='utf-8')
    env = daocheck.compiler_environment(w, Path('.').resolve())
    p = subprocess.run([str(daocheck.MSVC / 'VC' / 'Bin' / 'cl.exe'), '/nologo', '/Zs', '/EHsc', '/GR', '/W0', probe],
                       cwd=w, env=env, capture_output=True, text=True, errors='replace')
    m = re.search(r"to 'char \(\*\)\[(\d+)\]'", p.stdout)
    return int(m.group(1)) if m else None


def owner_of(text, pos):
    """the class/namespace scope at a position of a header (by brace depth)"""
    scope = []
    for m in re.finditer(r'\b(namespace|class|struct)\s+(\w+)[^;{}()]*\{|\{|\}', text[:pos]):
        if m.group(0) == '}':
            if scope:
                scope.pop()
        elif m.group(0) == '{':
            scope.append(None)
        else:
            scope.append(m.group(2))
    return '::'.join(s for s in scope if s)


def check(header, lines):
    text = Path(header).read_text(encoding='utf-8', errors='replace')
    offsets = [0]
    for l in text.split('\n'):
        offsets.append(offsets[-1] + len(l) + 1)
    fails = 0
    for ln in lines:
        line = text.split('\n')[ln - 1] if 0 < ln <= len(text.split('\n')) else ''
        m = DECL.match(line)
        if not m:
            continue
        # the declaration's own address: the first one in its comment that is a function start (comments also cite
        # instruction addresses, vftables and callers)
        cands = [int(a, 16) for a in ADDR.findall(m.group('comment'))]
        starts = [a for a in cands if a in LIB]
        if not starts:
            continue
        va = starts[0]
        name = re.sub(r'\s+', '', m.group('name'))
        cls = owner_of(text, offsets[ln - 1])
        is_static = 'static' in m.group('pre')
        conv = m.group('conv') or ''
        params = split_params(m.group('params'))
        variadic = any(p.strip() == '...' for p in params)
        problems = []
        lib = LIB.get(va)
        if name.startswith('~') and lib and 'deleting destructor' in lib:
            # a virtual destructor's slot holds the deleting destructor: one flags argument, ret 4
            rb = ret_bytes(va)
            if rb not in (4, None):
                problems.append('deleting destructor ends ret %d, expected ret 4' % rb)
            fails += bool(problems)
            print('%s %s:%d %s::%s %#x %s' % ('FAIL' if problems else 'PASS', header, ln, cls, name, va, '; '.join(problems)))
            continue
        if lib is None:
            problems.append('no library function at %#x' % va)
        else:
            libname = re.sub(r"`adjustor\{\d+\}'", '', re.sub(r'\(.*', '', lib)).split('::')[-1]
            libname = re.sub(r'<.*', '', libname)
            if libname != re.sub(r'<.*', '', name) and not lib.startswith(('Stub::', 'FUN_')):
                problems.append('library name %s' % lib)
        rb = ret_bytes(va)
        member = bool(cls) and not is_static and conv not in ('__cdecl', '__stdcall', '__fastcall')
        callee_pops = (member or conv == '__stdcall') and not variadic
        rtype = re.sub(r'\b(virtual|static|inline|explicit|__forceinline|const)\b', '', m.group('ret') or '').strip()
        builtin = re.fullmatch(r'(?:unsigned\s+|signed\s+)?(?:void|bool|char|short|int|long|float|double|__int64|wchar_t'
                               r'|unsigned|signed)(?:\s+(?:int|long|char|short))?', rtype or 'void')
        # a class returned by value: the caller passes a hidden pointer to the result
        hidden = bool(rtype and not builtin and not rtype.endswith(('*', '&')) and not name.startswith(('~', 'operator'))
                      and name != cls.split('::')[-1])
        if rb is not None and params is not None and not variadic:
            want = declared_bytes(header, cls, [param_type(p) for p in params if p.strip() != '...'])
            if want is not None and hidden:
                want += 4
            if want is not None:
                expect = want if callee_pops else 0
                if rb != expect:
                    problems.append('ret %d, declaration pops %d (%s%s)' % (rb, expect, 'thiscall' if member else conv or 'cdecl', '' if callee_pops else ', caller pops'))
        if is_static and reads_ecx_first(va):
            problems.append('declared static but the body reads ecx first (thiscall?)')
        sig = SIG.get(va)
        if sig:
            sp = split_params(re.search(r'\((.*)\)', sig).group(1)) if '(' in sig else []
            n = len([p for p in sp if not re.match(r'.*\bthis\b', p)])
            if hidden and n == len([p for p in params if p.strip() != '...']) + 1:
                n -= 1  # the row is in raw ABI form: its first parameter is the hidden result pointer
            if n != len([p for p in params if p.strip() != '...']):
                problems.append('%d parameters, signature row has %d: %s' % (len(params), n, sig[:80]))
        tag = 'FAIL' if problems else 'PASS'
        fails += bool(problems)
        print('%s %s:%d %s::%s %#x %s' % (tag, header, ln, cls, name, va, '; '.join(problems)))
    return fails


def changed_lines(base, head):
    diff = subprocess.run(['git', 'diff', '-U0', base, head, '--', 'include'], capture_output=True, text=True,
                          errors='replace').stdout
    out, cur = {}, None
    for l in diff.split('\n'):
        if l.startswith('+++ b/'):
            cur = l[6:]
        elif l.startswith('@@') and cur:
            m = re.search(r'\+(\d+)(?:,(\d+))?', l)
            a, n = int(m.group(1)), int(m.group(2) or 1)
            out.setdefault(cur, set()).update(range(a, a + n))
    return out


if __name__ == '__main__':
    if sys.argv[1] == '--all':
        targets = {h: set(range(1, len(Path(h).read_text(encoding='utf-8', errors='replace').split('\n')) + 1)) for h in sys.argv[2:]}
    else:
        targets = changed_lines(sys.argv[1], sys.argv[2] if len(sys.argv) > 2 else 'HEAD')
    fails = sum(check(h, sorted(ls)) for h, ls in targets.items() if Path(h).exists())
    print('%d declarations fail' % fails)
    sys.exit(1 if fails else 0)
