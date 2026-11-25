"""fillhdr.py: fill members and member functions of every real header in include/ from the exe, proven.

Members: member_witness-style witnesses ([this+N] in the class's own library functions and, for base members, in its
derived classes' functions) that fall inside a pad/unk byte array split that array and insert a member.
Methods: address-library names Class::name the header does not declare, with a ghidra_fixes `signature` row whose stack
bytes equal the exe's `ret N` and with a call site agreeing on ecx. Nothing else is declared.
usage: python fillhdr.py            (edits the worktree headers in place; reports in C:\\dao\\fix\\fillhdr-work)
"""
import bisect, collections, csv, os, re, subprocess, sys, tempfile, threading, json
_ARGV = list(sys.argv)
from pathlib import Path
from concurrent.futures import ThreadPoolExecutor

TOOLS = os.path.dirname(os.path.abspath(__file__))
REPO = Path(os.environ.get('DAO_FILL_TREE', os.path.dirname(TOOLS)))
WORK = REPO / 'build' / 'fillhdr-work'
os.environ.setdefault('DAO_HEADERTOOLS', TOOLS)
os.environ.setdefault('DAO_REPO', str(REPO))
os.environ.setdefault('DAO_MASTER_TREE', str(REPO))
sys.path.insert(0, TOOLS)
WORK.mkdir(parents=True, exist_ok=True)
import daodb, daocheck                      # noqa: E402
import alloc_index as A                     # noqa: E402
import member_witness as MW                 # noqa: E402
from capstone import x86                    # noqa: E402

INC = REPO / 'include'
FLAGS = 0x08000000


# ----------------------------------------------------------------------------------------------- header parsing
def blank(t):
    return re.sub(r'//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'',
                  lambda m: re.sub(r'[^\n]', ' ', m.group(0)), t, flags=re.S)


CLASSDEF = re.compile(r'^[ \t]*(class|struct)[ \t]+(?:__declspec\([^)]*\)[ \t]*)?([A-Za-z_]\w*)[ \t]*(?:final[ \t]*)?(?::([^;{]*))?\{', re.M)
SCOPE = re.compile(r'namespace\s+(\w+)\s*\{|\b(?:class|struct|union)\s+(?:__declspec\([^)]*\)\s*)?(\w+)\s*(?::[^;{()]*)?\{|\{|\}')


def qual_at(S, idx):
    depth, nss = 0, []
    for m in SCOPE.finditer(S, 0, idx):
        if m.group(1) or m.group(2):
            nss.append((m.group(1) or m.group(2), depth)); depth += 1
        elif m.group(0) == '{':
            depth += 1
        else:
            depth -= 1
            nss = [(n, d) for n, d in nss if d < depth]
    return [n for n, _ in nss]


def match_brace(S, i):  # S[i] == '{'
    d = 0
    for j in range(i, len(S)):
        c = S[j]
        if c == '{':
            d += 1
        elif c == '}':
            d -= 1
            if d == 0:
                return j
    return -1


def parse_header(path):
    raw = path.read_text(encoding='utf-8', errors='replace')
    S = blank(raw)
    out = []
    for m in CLASSDEF.finditer(S):
        bs = m.end()
        be = match_brace(S, bs - 1)
        if be < 0:
            continue
        pre = S[max(0, m.start() - 160):m.start()]
        if re.search(r'template\s*<[^;{}]*>\s*$', pre):
            continue
        scope = qual_at(S, m.start())
        short = m.group(2)
        out.append(dict(short=short, q='::'.join(scope + [short]), ns=scope, tag=m.group(1), start=m.start(), bs=bs, be=be,
                        bases=m.group(3) or ''))
    return raw, S, out


HEADERS = sorted(p for p in INC.rglob('*.h'))
PARSED = {}
KNOWN = {}       # qualified -> (tag, relpath)
BY_SHORT = collections.defaultdict(list)
BLOCKED = set()  # enums and typedef names
for p in HEADERS:
    rel = p.relative_to(INC).as_posix()
    try:
        raw, S, cl_ = parse_header(p)
    except Exception as e:  # noqa
        print('parse fail', rel, e)
        continue
    PARSED[rel] = (raw, S, cl_)
    for c in cl_:
        KNOWN.setdefault(c['q'], (c['tag'], rel))
        BY_SHORT[c['short']].append(c['q'])
    for m in re.finditer(r'\benum\s+(?:class\s+)?(\w+)', S):
        BLOCKED.add(m.group(1))
    for m in re.finditer(r'\btypedef\b[^;{}]*?(\w+)\s*(?:\[[^\]]*\])?\s*;', S):
        BLOCKED.add(m.group(1))
    for m in re.finditer(r'^\s*using\s+(\w+)\s*=', S, re.M):
        BLOCKED.add(m.group(1))
print('headers', len(PARSED), 'classes', len(KNOWN))


def resolve_class(name, ns):
    name = name.strip()
    if name in KNOWN:
        return name
    cands = []
    for k in range(len(ns), 0, -1):
        q = '::'.join(ns[:k] + [name])
        if q in KNOWN:
            return q
    if '::' not in name:
        cands = BY_SHORT.get(name, [])
        if len(set(cands)) == 1:
            return cands[0]
    return None


# ------------------------------------------------------------------------------------------------- library data
LIBROWS = []          # (va, name)
NAMES_AT = collections.defaultdict(set)
for r in csv.reader(open(daodb.ADDRLIB / 'data' / 'addresses.csv', encoding='utf-8', errors='replace')):
    if len(r) > 4 and r[1] == 'function' and r[4].startswith('0x'):
        va = int(r[4], 16)
        LIBROWS.append((va, r[2]))
        NAMES_AT[va].add(r[2])
SIGS = {}
for r in csv.DictReader(open(daodb.ADDRLIB / 'data' / 'ghidra_fixes.csv', encoding='utf-8', errors='replace')):
    if r['what'] == 'signature':
        SIGS[int(r['address'], 16)] = r['value']
STRUCTS = {}
for r in csv.DictReader(open(daodb.ADDRLIB / 'data' / 'structs.csv', encoding='utf-8', errors='replace')):
    try:
        STRUCTS.setdefault((r['struct'], int(r['offset'], 0)), r['field'])
    except (ValueError, KeyError):
        pass

CLASS_FUNCS = collections.defaultdict(list)    # owner class -> [(va, short name, fullname)]
for va, n in LIBROWS:
    if '<' in n.split('(')[0] and not n.split('(')[0].endswith('>') and False:
        pass
    base = n.split('(')[0] if not n.startswith('operator') else n
    if '<' in base or '`' in base or '$' in base:
        continue
    parts = base.split('::')
    if len(parts) > 1:
        CLASS_FUNCS['::'.join(parts[:-1])].append((va, parts[-1], n))


# ------------------------------------------------------------------------------------- exe access with evidence
MDLOCK = threading.Lock()
SIGNED_J = {'jl', 'jle', 'jg', 'jge', 'js', 'jns', 'setl', 'setle', 'setg', 'setge'}
UNSIGNED_J = {'jb', 'jbe', 'ja', 'jae', 'jc', 'jnc', 'setb', 'setbe', 'seta', 'setae'}
FLOAT_X87 = {'fld', 'fst', 'fstp', 'fadd', 'fsub', 'fsubr', 'fmul', 'fdiv', 'fdivr', 'fcom', 'fcomp', 'fucom'}
FLOAT_SSE = {'movss', 'addss', 'subss', 'mulss', 'divss', 'minss', 'maxss', 'sqrtss', 'comiss', 'ucomiss', 'cvtss2sd', 'cvtss2si',
             'cvttss2si'}
ISSIGNED_MEM = {'fild', 'fist', 'fistp', 'fisttp', 'movsx', 'movsxd'}


def jsign(L, j):
    if j < len(L):
        m = L[j].mnemonic
        if m in SIGNED_J:
            return True, L[j]
        if m in UNSIGNED_J:
            return False, L[j]
    return None, None


def reg_of(ins, op):
    return ins.reg_name(op.reg)


def analyse(L, k, disp, size):
    """type evidence for the access L[k] ([this+disp], width size)"""
    ins = L[k]
    m = ins.mnemonic
    ev = dict(float=False, dbl=False, ptr=None, sign=None)
    if m in FLOAT_X87 or m in FLOAT_SSE:
        if size == 4:
            ev['float'] = (ins.address, '%s %s' % (m, ins.op_str))
        elif size == 8 and m in FLOAT_X87:
            ev['dbl'] = True
    if m in ('fild', 'fist', 'fistp', 'fisttp') and size in (2, 4):
        ev['sign'] = (True, ins.address, '%s %s' % (m, ins.op_str))
    if m in ('movsx', 'movsxd'):
        ev['sign'] = (True, ins.address, '%s %s' % (m, ins.op_str))
    if m == 'movzx':
        ev['sign'] = (False, ins.address, '%s %s' % (m, ins.op_str))
    ops = ins.operands
    if m in ('cmp', 'test') and ops and ops[0].type == x86.X86_OP_MEM:
        s, j = jsign(L, k + 1)
        if s is not None:
            ev['sign'] = (s, j.address, '%s %s; %s' % (ins.mnemonic, ins.op_str, j.mnemonic))
    if (m in ('mov', 'movzx', 'movsx') and len(ops) == 2 and ops[0].type == x86.X86_OP_REG and ops[1].type == x86.X86_OP_MEM
            and size == 4 and m == 'mov'):
        R = reg_of(ins, ops[0])
        for j in range(k + 1, min(k + 9, len(L))):
            i2 = L[j]
            m2 = i2.mnemonic
            o2 = i2.operands
            if m2 in ('ret', 'jmp', 'int3'):
                break
            for q in o2:
                if q.type == x86.X86_OP_MEM and q.mem.base and i2.reg_name(q.mem.base) == R and m2 != 'lea':
                    ev['ptr'] = (i2.address, '%s %s' % (m2, i2.op_str))
            if m2 == 'call' and o2 and o2[0].type == x86.X86_OP_REG and reg_of(i2, o2[0]) == R:
                ev['ptr'] = (i2.address, '%s %s' % (m2, i2.op_str))
            if ev['ptr']:
                break
            if m2 in ('cmp', 'test') and o2 and o2[0].type == x86.X86_OP_REG and reg_of(i2, o2[0]) == R and ev['sign'] is None:
                s, jj = jsign(L, j + 1)
                if s is not None:
                    ev['sign'] = (s, jj.address, '%s %s; %s' % (m2, i2.op_str, jj.mnemonic))
            if m2 in ('idiv', 'sar') and o2 and o2[0].type == x86.X86_OP_REG and reg_of(i2, o2[0]) == R and ev['sign'] is None:
                ev['sign'] = (True, i2.address, '%s %s' % (m2, i2.op_str))
            if m2 in ('div', 'shr') and o2 and o2[0].type == x86.X86_OP_REG and reg_of(i2, o2[0]) == R and ev['sign'] is None:
                ev['sign'] = (False, i2.address, '%s %s' % (m2, i2.op_str))
            if o2 and o2[0].type == x86.X86_OP_REG and reg_of(i2, o2[0]) == R and m2 not in ('cmp', 'test', 'push', 'idiv', 'div', 'sar', 'shr', 'shl'):
                break
            if m2 == 'call' and R in ('eax', 'ecx', 'edx'):
                break
    return ev


def scan_ev(fva):
    """MW.scan(fva) with evidence: the same loop, same records"""
    k = bisect.bisect_right(MW.starts, fva)
    end = MW.starts[k] if k < len(MW.starts) else fva + 0x800
    o = fva - A.T0
    if not 0 <= o < A.TSZ:
        return []
    code = A.text[o:o + min(end - fva, 0x4000)]
    L = list(A.md.disasm(code, fva))
    regs = {'ecx'}
    out = []
    for idx, ins in enumerate(L):
        m = ins.mnemonic
        if m in ('ret', 'int3'):
            break
        ops = ins.operands
        for i, op in enumerate(ops):
            if op.type == x86.X86_OP_MEM and op.mem.base and ins.reg_name(op.mem.base) in regs and op.mem.index == 0:
                disp = op.mem.disp
                if 0 <= disp < 0x100000 and m != 'lea':
                    kind = 'write' if i == 0 and m.startswith(('mov', 'and', 'or', 'add', 'sub', 'inc', 'dec', 'fst', 'movss', 'movaps', 'movups')) else 'read'
                    out.append(dict(disp=disp, size=op.size, kind=kind, addr=ins.address, text='%s %s' % (m, ins.op_str),
                                    ev=analyse(L, idx, disp, op.size)))
                elif m == 'lea' and 0 < disp < 0x100000:
                    out.append(dict(disp=disp, size=0, kind='address', addr=ins.address, text='%s %s' % (m, ins.op_str), ev=None))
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


WIT = {}   # class -> {disp: [access dicts]}


def class_witness(q):
    if q in WIT:
        return WIT[q]
    w = collections.defaultdict(list)
    for fva in sorted(MW.by_class.get(q, [])):
        for a in scan_ev(fva):
            a = dict(a, cls=q, func=fva)
            w[a['disp']].append(a)
    WIT[q] = dict(w)
    return WIT[q]


# ---------------------------------------------------------------------------------------------------- methods
def ret_n(va):
    o = va - A.T0
    if not 0 <= o < A.TSZ:
        return None
    for ins in A.md.disasm(A.text[o:o + 0x3000], va):
        if ins.mnemonic in ('ret', 'retn'):
            return int(ins.op_str, 0) if ins.op_str else 0
        if ins.mnemonic == 'int3':
            return None
    return None


CALLSITES = None


def build_callsites(wanted):
    global CALLSITES
    CALLSITES = collections.defaultdict(list)
    t = A.text
    import struct
    for m in re.finditer(b'\xe8', t):
        i = m.start()
        if i + 5 > len(t):
            continue
        tgt = (A.T0 + i + 5 + struct.unpack_from('<i', t, i + 1)[0]) & 0xFFFFFFFF
        if tgt in wanted and len(CALLSITES[tgt]) < 12:
            CALLSITES[tgt].append(A.T0 + i)


def site_kind(c):
    """'ecx' if the instructions before call site c (since the last call/ret) set ecx, 'noecx' if not, None if unsynced"""
    for back in range(32, 0, -1):
        s = c - back
        o = s - A.T0
        if o < 0:
            continue
        L = list(A.md.disasm(A.text[o:c - A.T0], s))
        if L and L[-1].address + L[-1].size == c:
            seen = False
            for ins in reversed(L):
                if ins.mnemonic in ('call', 'ret', 'jmp'):
                    break
                ops = ins.operands
                if ops and ops[0].type == x86.X86_OP_REG and ins.reg_name(ops[0].reg) in ('ecx', 'cx', 'cl') \
                        and ins.mnemonic not in ('cmp', 'test', 'push'):
                    return 'ecx', ins
            return 'noecx', None
    return None, None


BUILTIN = {'void': 0, 'bool': 4, 'char': 4, 'short': 4, 'int': 4, 'long': 4, 'float': 4, 'double': 8, '__int64': 8, 'long long': 8,
           'wchar_t': 4, 'unsigned char': 4, 'unsigned short': 4, 'unsigned int': 4, 'unsigned long': 4, 'signed char': 4,
           'unsigned __int64': 8, 'unsigned long long': 8, 'size_t': 4}
GHIDRA = {'uint': 'unsigned int', 'ushort': 'unsigned short', 'uchar': 'unsigned char', 'byte': 'unsigned char',
          'ulong': 'unsigned long', 'longlong': '__int64', 'ulonglong': 'unsigned __int64', 'unsigned': 'unsigned int',
          'bool': 'bool'}


def norm_type(t, ns, need, ret=False):
    """-> (text, stack_size or None); adds forward-declaration needs; raises ValueError(reason) when it can't be declared"""
    t = re.sub(r'__declspec\s*\(\s*\w+\s*\)|\bnoalias\b|\brestrict\b', '', t)
    t = re.sub(r'\b(struct|class|enum|union)\s+', '', t.strip())
    m = re.match(r'^(.*?)((?:\s*\*\s*(?:const\b)?|\s*&)*)\s*$', t)
    base, stars = m.group(1).strip(), re.sub(r'\s+', '', m.group(2))
    base = re.sub(r'\bconst\b', '', base).strip()
    base = re.sub(r'\s+', ' ', base)
    lead_const = 'const ' if re.match(r'^\s*const\b', t) else ''
    base = GHIDRA.get(base, base)
    if re.search(r'[<>()\[\]]|\.\.\.|undefined', base):
        raise ValueError('type not declarable: ' + base)
    if base in BUILTIN:
        size = 4 if stars else BUILTIN[base]
        txt = lead_const + base + (' ' + stars.replace('const', ' const') if stars else '')
        if not stars and base == 'void' and not ret:
            raise ValueError('void param')
        return txt, size
    if base in ('std::wstring', 'std::string'):
        need['<string>'] = True
        if not stars:
            raise ValueError('std string by value (hidden stack bytes unknown)')
        return lead_const + base + ' ' + stars, 4
    if base in BLOCKED and base not in KNOWN:
        raise ValueError('enum/typedef type ' + base)
    q = resolve_class(base, ns)
    if not q:
        raise ValueError('unknown type ' + base)
    if q.split('::')[-1] in TEMPLATES:
        raise ValueError('template type (needs its arguments): ' + base)
    need[q] = True
    if not stars:
        raise ValueError('class by value: ' + base)
    # from the global scope: a class with the namespace's name (Renderer::Renderer) can't capture it
    return lead_const + '::' + '::'.join(q.split('::')) + ' ' + stars.replace('const', ' const'), 4


def split_params(s):
    out, d, cur = [], 0, ''
    for ch in s:
        if ch in '(<[':
            d += 1
        elif ch in ')>]':
            d -= 1
        if ch == ',' and d == 0:
            out.append(cur); cur = ''
        else:
            cur += ch
    if cur.strip():
        out.append(cur)
    return [x.strip() for x in out]


KW = {'int', 'char', 'short', 'long', 'unsigned', 'signed', 'float', 'double', 'void', 'bool', '__int64', 'wchar_t', 'const'}


def split_name(p):
    if re.search(r'[\*&]\s*$', p) or re.search(r'\bconst\s*$', p):
        return p, None
    m = re.match(r'^(.*[\s\*&])([A-Za-z_]\w*)$', p)
    if not m:
        return p, None
    left, nm = m.group(1).strip(), m.group(2)
    if nm in KW or (left in ('const', 'struct', 'class', 'unsigned', 'signed', 'enum')):
        return p, None
    return left, nm


def parse_sig(value, ns, owner_short, need):
    value = re.sub(r'__declspec\s*\(\s*\w+\s*\)|\bnoalias\b|\brestrict\b', '', value)
    m = re.match(r'^(.*?)\s*(__thiscall|__cdecl|__stdcall|__fastcall)\s+f\s*\((.*)\)\s*$', value.strip())
    if not m:
        raise ValueError('unparsed signature / other convention: ' + value[:60])
    rt, conv, ps = m.group(1), m.group(2), m.group(3)
    if conv == '__fastcall':
        raise ValueError('fastcall')
    params = split_params(ps)
    has_this = False
    names = []
    if params and params[0] == 'void':
        params = []
    if params:
        t0, n0 = split_name(params[0])
        if n0 == 'this':
            has_this = True
            params = params[1:]
    if conv == '__thiscall' and not has_this:
        raise ValueError('thiscall without this')
    if params:
        t1, n1 = split_name(params[0])
        if (n1 or '').lower() in ('out', 'result', 'ret', 'res') and re.sub(r'\s+', '', t1) == re.sub(r'\s+', '', rt) \
                and rt.strip().endswith('*'):
            # a raw-ABI row: the first parameter is the hidden result pointer, returned; the C++ declaration returns
            # the class by value, which the row's text doesn't give: left to a by-value declaration by hand
            raise ValueError('hidden-result row (returns its first parameter): declare by value')
    if has_this and conv != '__thiscall':
        raise ValueError('this with ' + conv)
    rtxt, _ = norm_type(rt, ns, need, ret=True)
    out, stack, used = [], 0, set()
    for i, p in enumerate(params):
        tp, nm = split_name(p)
        txt, sz = norm_type(tp, ns, need)
        if not nm or not re.match(r'^[A-Za-z_]\w*$', nm) or nm in used or nm == 'this':
            nm = 'a%d' % (i + 1)
        used.add(nm)
        stack += sz
        out.append((txt, nm))
    return rtxt, conv, has_this, out, stack


def method_candidates(c, S_body):
    """for class dict c (with 'q'): methods to declare. returns (declared list, skipped list of (name, va, reason))"""
    q = c['q']
    decl, skip = [], []
    vt = set(VT.get(q, []))
    byname = collections.defaultdict(list)
    for va, nm, full in CLASS_FUNCS.get(q, []):
        byname[nm].append((va, full))
    for nm, lst in byname.items():
        if nm.startswith('~'):
            for va, full in sorted(set(lst)):
                skip.append((q + '::' + nm, va, 'destructor'))
            continue
        if not (re.match(r'^[A-Za-z_]\w*$', nm) or re.match(r'^operator\S+$', nm)):
            continue
        if nm.startswith('`') or nm == 'scalar' or 'deleting' in nm or 'vftable' in nm or 'vbtable' in nm:
            continue
        pat = r'(?<![\w:])' + re.escape(nm) + r'\s*\('
        if re.search(pat, S_body):
            continue
        if nm in ('StaticClassInfo', 's_classInfo') and 'DAO_DECLARE_CLASS_INFO' in S_body:
            continue  # declared by the class-info macro
        for va, full in sorted(set(lst)):
            if va in vt:
                continue
            if len(NAMES_AT.get(va, ())) > 1 and len({re.sub(r'\(.*', '', x) for x in NAMES_AT[va]}) > 1:
                skip.append((q + '::' + nm, va, 'address has several library names (folded)')); continue
            if nm.startswith('~'):
                skip.append((q + '::' + nm, va, 'destructor')); continue
            if nm == c['short']:
                if va in SIGS:
                    skip.append((q + '::' + nm, va, 'constructor with a signature row: not declared (would remove the implicit ctor)'))
                else:
                    skip.append((q + '::' + nm, va, 'constructor, no signature row'))
                continue
            if va not in SIGS:
                skip.append((q + '::' + nm, va, 'no signature row')); continue
            decl.append((nm, va))
    return decl, skip


VT = {}
TEMPLATES = set()
for _p in INC.rglob('*.h'):
    TEMPLATES.update(re.findall(r'template\s*<(?:[^<>]|<(?:[^<>]|<[^<>]*>)*>)*>\s*(?:class|struct)\s+(\w+)\s*[:{;]',
                                _p.read_text(encoding='utf-8', errors='replace')))


def build_methods():
    """phase 1 (single thread, uses capstone): METHODS[key] = dict(lines=[...], need=set, skipped=[...])"""
    pending = []
    for rel, (raw, S, cls_) in PARSED.items():
        for c in cls_:
            body = S[c['bs']:c['be']]
            decl, skip = method_candidates(c, body)
            pending.append((rel, c, decl, skip))
    wanted = {va for _, _, decl, _ in pending for _, va in decl}
    build_callsites(wanted)
    res = {}
    for rel, c, decl, skip in pending:
        lines, need_all, seen = [], {}, set()
        skipped = list(skip)
        for nm, va in sorted(decl, key=lambda x: x[1]):
            need = {}
            try:
                rt, conv, has_this, params, stack = parse_sig(SIGS[va], c['ns'], c['short'], need)
                for n in need:
                    if n != '<string>' and any('::'.join(n.split('::')[:i]) in KNOWN for i in range(1, len(n.split('::')))):
                        raise ValueError('nested class type ' + n)
            except ValueError as e:
                skipped.append((c['q'] + '::' + nm, va, 'signature: ' + str(e))); continue
            if not has_this:
                import method_check  # a static whose body reads ecx first has a custom (per-file) convention
                if method_check.reads_ecx_first(va):
                    skipped.append((c['q'] + '::' + nm, va, 'no this in the row, but the body reads ecx first')); continue
            if not has_this and nm.startswith('operator'):
                skipped.append((c['q'] + '::' + nm, va, 'static operator cannot be declared')); continue
            if nm.startswith('operator') and nm not in ('operator()', 'operator new', 'operator delete') and len(params) > 1:
                skipped.append((c['q'] + '::' + nm, va, 'operator with %d parameters is a free function' % len(params))); continue
            rn = ret_n(va)
            want = 0 if conv == '__cdecl' else stack
            if rn is None:
                skipped.append((c['q'] + '::' + nm, va, 'ret not found in the exe')); continue
            if rn != want:
                skipped.append((c['q'] + '::' + nm, va, 'ret %d but the row has %d stack bytes (%s)' % (rn, want, conv))); continue
            sites = CALLSITES.get(va, [])
            good = None
            for s in sites:
                k, ins = site_kind(s)
                if (has_this and k == 'ecx') or (not has_this and k == 'noecx'):
                    good = (s, ins); break
            if not good:
                skipped.append((c['q'] + '::' + nm, va, 'no call site agrees on ecx (%d sites)' % len(sites))); continue
            sig = '%s(%s)' % (nm, ', '.join(t + ' ' + n if not t.endswith('*') else t + n for t, n in params))
            key = (nm, tuple(t for t, _ in params))
            if key in seen:
                skipped.append((c['q'] + '::' + nm, va, 'same signature as another candidate')); continue
            seen.add(key)
            ev = 'ret %d; call 0x%08X%s' % (rn, good[0], (' sets ecx: ' + good[1].mnemonic + ' ' + good[1].op_str) if good[1] else ' no ecx set')
            line = '    %s%s%s%s;  // 0x%08X %s' % ('' if has_this else 'static ', rt + ' ' if rt else '',
                                                    '__stdcall ' if conv == '__stdcall' else '', sig, va, ev)
            lines.append((va, nm, line, rt))
            need_all.update(need)
        res[(rel, c['q'], c['start'])] = dict(lines=lines, need=need_all, skipped=skipped)
    return res


# ------------------------------------------------------------------------------------------------------ layout
WORKDIR = Path(tempfile.mkdtemp(prefix='fillhdr', dir=str(REPO / 'build')))
CLEXE = str(daocheck.MSVC / 'VC' / 'Bin' / 'cl.exe')
ENV = daocheck.compiler_environment(WORKDIR, REPO)
_ctr = [0]
LAYOUT = {}
LLOCK = threading.Lock()


def run_layout(rel, short):
    with LLOCK:
        _ctr[0] += 1
        n = _ctr[0]
    cpp = WORKDIR / ('l%d.cpp' % n)
    cpp.write_text('#include "%s"\n' % rel, encoding='utf-8')
    p = subprocess.run([CLEXE, '/nologo', '/Zs', '/EHsc', '/GR', '/W0', '/d1reportSingleClassLayout' + short, str(cpp)],
                       cwd=WORKDIR, env=ENV, capture_output=True, text=True, errors='replace', creationflags=FLAGS)
    out = p.stdout + p.stderr
    m = re.search(r'^(?:class|struct) %s\s+size\((\d+)\)' % re.escape(short), out, re.M)
    if not m:
        return None
    size = int(m.group(1))
    tail = out[m.end():]
    members, bases = [], {}
    pend = None
    for ln in tail.splitlines():
        mb = re.match(r'^\t\| \+--- \(base class (.+)\)$', ln)
        if mb:
            pend = mb.group(1).strip(); continue
        mm = re.match(r'^\s*(\d+)\t\|\s(?![|+])(.+)$', ln)
        if mm:
            off = int(mm.group(1))
            if pend and pend not in bases:
                bases[pend] = off
            pend = None
            members.append((off, mm.group(2).split()[-1]))
            continue
        mm2 = re.match(r'^\s*(\d+)\t\| \|', ln)
        if mm2 and pend and pend not in bases:
            bases[pend] = int(mm2.group(1)); pend = None
    return dict(size=size, members=members, bases=bases)


def layout(rel, short, fresh=False):
    key = (rel, short)
    if not fresh and key in LAYOUT:
        return LAYOUT[key]
    r = run_layout(rel, short)
    if not fresh:
        LAYOUT[key] = r
    return r


# ------------------------------------------------------------------------------------ derived witnesses
CHILDREN = collections.defaultdict(list)
for rel_, (raw_, S_, cls__) in PARSED.items():
    for c_ in cls__:
        for b in c_['bases'].split(','):
            b = re.sub(r'\b(public|protected|private|virtual)\b', '', b).strip()
            b = re.sub(r'<.*', '', b).strip()
            if not b:
                continue
            bq = resolve_class(b, c_['ns'])
            if bq:
                CHILDREN[bq].append((c_['q'], rel_, c_['short']))
EFF = {}


def eff(q, short, rel, stack=()):
    key = (q, rel)
    if key in EFF:
        return EFF[key]
    if q in stack:
        return {}
    out = collections.defaultdict(list)
    for off, lst in WIT.get(q, {}).items():
        for a in lst:
            out[off].append(dict(a, via=None, src_cls=a['cls'], src_off=off))
    kids = CHILDREN.get(q, [])
    if kids:
        lay_q = None
        for dq, drel, dshort in kids:
            if dq == q:
                continue
            ed = eff(dq, dshort, drel, stack + (q,))
            if not ed:
                continue
            if lay_q is None:
                lay_q = layout(rel, short)
            lay_d = layout(drel, dshort)
            if not lay_q or not lay_d or short not in lay_d['bases']:
                continue
            bo = lay_d['bases'][short]
            for off, lst in ed.items():
                if bo <= off < bo + lay_q['size']:
                    for a in lst:
                        out[off - bo].append(dict(a, disp=off - bo, via=dq))
    EFF[key] = dict(out)
    return EFF[key]


# ----------------------------------------------------------------------------------------------- pad filling
from header_spans import PADRE  # noqa: E402  (shared with strict_lines)
TYPES = {1: 'char', 2: 'short', 4: 'int'}


def safe_eval(e):
    e = e.strip()
    if not re.match(r'^[0-9a-fA-FxX+\-*() \t]+$', e):
        return None
    try:
        return int(eval(e, {'__builtins__': {}}, {}))
    except Exception:
        return None


def choose_type(sel, w):
    flt = [a for a in sel if a['ev'] and a['ev']['float']]
    ptr = [a for a in sel if a['ev'] and a['ev']['ptr']]
    sg = [(a['ev']['sign']) for a in sel if a['ev'] and a['ev']['sign']]
    if w == 4 and flt and not ptr:
        ad, tx = flt[0]['ev']['float']
        return 'float', 'type: float, 0x%08X %s' % (ad, tx)
    if w == 4 and ptr and not flt:
        ad, tx = ptr[0]['ev']['ptr']
        return 'void*', 'type: pointer, dereferenced 0x%08X %s' % (ad, tx)
    kinds = {s[0] for s in sg}
    if len(kinds) == 1:
        s = sg[0]
        if s[0]:
            return TYPES[w], 'type: signed, 0x%08X %s' % (s[1], s[2])
        return 'unsigned ' + TYPES[w], 'type: unsigned, 0x%08X %s' % (s[1], s[2])
    return 'unsigned ' + TYPES[w], 'type: width only'


def place(P, ext, wit, name_of):
    offs = sorted(o for o in wit if P <= o < P + ext)
    members, notes = [], []
    last_end = P
    for o in offs:
        acc = wit[o]
        if o < last_end:
            continue
        if any(a['kind'] == 'address' for a in acc):
            notes.append((o, 'address-only / embedded object: ' + '; '.join('0x%08X %s' % (a['addr'], a['text']) for a in acc[:2]))); continue
        widths = {a['size'] for a in acc if a['size']}
        w = max(widths)
        if w not in (1, 2, 4):
            notes.append((o, 'width %d unsupported (%s)' % (w, acc[0]['text']))); continue
        if o % w or o + w > P + ext:
            notes.append((o, 'width %d not aligned/inside the pad' % w)); continue
        bad = [x for x in offs if o < x < o + w and (x + max([a['size'] for a in wit[x]] + [0]) > o + w or
                                                          any(a['kind'] == 'address' for a in wit[x]))]
        if bad:
            notes.append((o, 'width %d overlaps witnesses at %s' % (w, ','.join('%#x' % b for b in bad)))); continue
        sel = sorted([a for a in acc if a['size'] == w], key=lambda a: a['addr'])
        t, tev = choose_type(sel, w)
        nm = name_of(o)
        a0 = sel[0]
        via = '' if a0.get('via') is None else ' via %s 0x%08X' % (a0['via'], a0['func'])
        com = '+0x%X 0x%08X %s; %s%s' % (o, a0['addr'], a0['text'], tev, via)
        members.append(dict(off=o, w=w, type=t, name=nm, comment=com, acc=a0))
        last_end = o + w
    return members, notes


METHODS = {}


_STRICT = {}
_EV = []


def strict_fields(q):
    """{offset: (width, type or None)}: the members the exe comparison itself would call `agrees`: its own exe_facts
    for the class, a field-width fact with no weakness (two or more sites, or a constructor store, a structs.csv row
    with an instruction, an interpreted witness of rank >= 85); the type only where it emits a field-type fact.
    The generator accepts nothing else, so the generator and the proof (tools/strict_lines.py) agree by construction."""
    if q not in _STRICT:
        import header_compare as _hc
        if not _EV:
            _EV.append(_hc.Evidence(WORK / 'compare-evidence', REPO))
        widths, types = {}, {}
        try:
            for f in _hc.exe_facts(_EV[0], q, {}):
                if f.get('reason'):
                    continue
                off = f.get('offset')
                if f['kind'] == 'field width' and isinstance(f.get('value'), int):
                    widths[off] = f['value']
                elif f['kind'] == 'field type':
                    types[off] = f['value']
        except Exception:
            widths = {}
        _STRICT[q] = {o: (w, types.get(o)) for o, w in widths.items()}
    return _STRICT[q]


def process(rel, exclude=frozenset()):
    """returns (new_text or None, member records, notes, method records, skipped)"""
    raw, S, cls_ = PARSED[rel]
    edits, mrec, notes, mdrec, skipd = [], [], [], [], []
    need_fwd = {}
    first_start = [len(raw)]
    for c in cls_:
        q = c['q']
        body_lo, body_hi = c['bs'], c['be']
        nested = [(d['start'], d['be']) for d in cls_ if d is not c and c['bs'] < d['start'] < c['be']]
        pads = [m for m in PADRE.finditer(S, body_lo, body_hi) if not any(a <= m.start() < b for a, b in nested)]
        w = eff(q, c['short'], rel) if (pads and (WIT.get(q) or CHILDREN.get(q))) else {}
        if pads and w:
            lay = layout(rel, c['short'])
            if lay:
                names = collections.Counter(n for _, n in lay['members'])
                bodytxt = S[body_lo:body_hi]
                used = set(re.findall(r'\b\w+\b', bodytxt))
                for m in pads:
                    nm = m.group(3)
                    if names[nm] != 1 or len(re.findall(r'\b%s\b' % re.escape(nm), bodytxt)) != 1:
                        continue
                    P = [o for o, n in lay['members'] if n == nm][0]
                    ext = safe_eval(m.group(4))
                    if ext is None:
                        nxt = [o for o, n in lay['members'] if o > P]
                        ext = (min(nxt) if nxt else lay['size']) - P
                    if ext <= 0:
                        continue

                    def name_of(o, q=q, c=c, nm=nm, P=P):
                        if o == P and nm.lower() == ('unk%X' % o).lower():
                            return nm
                        base = STRUCTS.get((q, o)) or STRUCTS.get((c['short'], o))
                        if base and re.match(r'^[A-Za-z_]\w*$', base) and base not in used:
                            n = base
                        else:
                            n = 'unk%X' % o
                        k = 2
                        while n in used:
                            n = '%s_%d' % (n, k); k += 1
                        used.add(n)
                        return n
                    strict = strict_fields(q)
                    cand = {o: l for o, l in w.items() if (q, o) not in exclude and o in strict
                            and any(a['size'] == strict[o][0] for a in l)}
                    for o in w:
                        if o not in cand and P <= o < P + ext:
                            notes.append((q, o, 'not established by the exe comparison (weak witness): left in the pad'))
                    ms, ns_ = place(P, ext, cand, name_of)
                    for mem in ms:
                        st = strict.get(mem['off'])
                        if st and st[1] in ('float', 'double', 'bool'):
                            mem['type'] = st[1]
                        elif st and st[1] and st[1].endswith('*'):
                            mem['type'] = 'void*'
                        elif mem['type'] in ('float', 'void*'):
                            mem['type'] = 'unsigned ' + TYPES[mem['w']]  # no type fact: width only
                            mem['comment'] += ' (type: width only, the comparison emits no type fact)'
                    for o, why in ns_:
                        notes.append((q, o, why))
                    if not ms:
                        continue
                    ind, ty = m.group(1), m.group(2)
                    out, cur = [], P
                    for mem in ms:
                        if mem['off'] > cur:
                            pn = nm if cur == P else 'pad_%04X' % cur
                            out.append('%s%s %s[0x%X];  // +0x%X (split from %s)' % (ind, ty, pn, mem['off'] - cur, cur, nm))
                        out.append('%s%s %s;  // %s' % (ind, mem['type'], mem['name'], mem['comment']))
                        cur = mem['off'] + mem['w']
                    if cur < P + ext:
                        out.append('%s%s %s[0x%X];  // +0x%X (split from %s)' % (ind, ty, 'pad_%04X' % cur, P + ext - cur, cur, nm))
                    edits.append((m.start(), m.end(), '\n'.join(out)))
                    for mem in ms:
                        a = mem['acc']
                        mrec.append(dict(hdr=rel, cls=q, off=mem['off'], w=mem['w'], type=mem['type'], name=mem['name'],
                                         addr=a['addr'], text=a['text'], via=a.get('via'), srccls=a['src_cls'], srcoff=a['src_off'],
                                         comment=mem['comment']))
        md = METHODS.get((rel, q, c['start']))
        if md:
            for n in md['skipped']:
                skipd.append(n)
            keep = [(va, nm, l, rt) for (va, nm, l, rt) in md['lines'] if (q, va) not in exclude]
            if keep:
                be = c['be']
                ls = raw.rfind('\n', 0, be) + 1
                text = 'public:\n' + '\n'.join(l for _, _, l, _ in keep) + '\n'
                if raw[ls:be].strip():
                    edits.append((be, be, '\n' + text))
                else:
                    edits.append((ls, ls, text))
                for (va, nm, l, rt) in keep:
                    mdrec.append(dict(hdr=rel, cls=q, name=nm, va=va, line=l.strip()))
                need_fwd.update(md['need'])
                first_start[0] = min(first_start[0], c['start'])
    if not edits:
        return None, mrec, notes, mdrec, skipd
    pre = []
    fwd = collections.defaultdict(list)
    if '<string>' in need_fwd and re.search(r'\bclass\s+(wstring|basic_string)\b[^;]*\{', raw):
        return None, mrec, notes, mdrec, skipd  # its own stand-in std::wstring would collide with <string>
    for n in need_fwd:
        if n == '<string>':
            if not re.search(r'#include\s*<string>', raw):
                pre.append('#include <string>')
            continue
        parts = n.split('::')
        fwd[tuple(parts[:-1])].append('%s %s;' % (KNOWN[n][0], parts[-1]))
    for ns_, decls in fwd.items():
        pre.append(''.join('namespace %s { ' % x for x in ns_) + ' '.join(sorted(decls)) + ' ' + '}' * len(ns_))
    if pre:
        incs = [m_ for m_ in re.finditer(r'^[ '+chr(92)+'t]*#[ '+chr(92)+'t]*include[^'+chr(92)+'n]*'+chr(92)+'n?', raw, re.M) if m_.end() <= first_start[0]]
        if incs:
            pos = incs[-1].end()
            txt = ('' if raw[:pos].endswith('\n') else '\n') + '\n'.join(pre) + '\n'
        else:
            m = re.search(r'#pragma once[^\n]*\n', raw)
            pos = m.end() if m else 0
            txt = '\n'.join(pre) + '\n'
        edits.append((pos, pos, txt))
    new = raw
    for s, e, t in sorted(edits, key=lambda x: (-x[0], -x[1])):
        new = new[:s] + t + new[e:]
    return new, mrec, notes, mdrec, skipd


# ------------------------------------------------------------------------------------------------------- main
def wr(path, text):
    import time
    for k in range(60):
        try:
            tmp = str(path) + '.fh.tmp'
            with open(tmp, 'w', encoding='utf-8', newline='') as f:
                f.write(text)
            os.replace(tmp, path)
            return
        except PermissionError:
            time.sleep(0.5)
    raise PermissionError(str(path))


def verify_layout(rel, before_sizes, mrecs):
    """recompile: each class keeps its size and each added member sits at its offset"""
    raw, S, cls_ = PARSED[rel]
    for c in cls_:
        mine = [m for m in mrecs if m['cls'] == c['q']]
        if not mine:
            continue
        lay = layout(rel, c['short'], fresh=True)
        if not lay:
            return 'compile/layout failed for ' + c['q']
        if lay['size'] != before_sizes.get(c['q']):
            return 'size of %s changed %s -> %s' % (c['q'], before_sizes.get(c['q']), lay['size'])
        pos = {n: o for o, n in lay['members']}
        for m in mine:
            if pos.get(m['name']) != m['off']:
                return '%s.%s at %s, expected %#x' % (c['q'], m['name'], pos.get(m['name']), m['off'])
    return None


def main():
    global VT
    # exe_vtable for virtual exclusion
    sys.argv = [sys.argv[0], str(REPO), 'HEAD', 'HEAD']
    gsrc = open(os.path.join(TOOLS, 'header_gate.py'), encoding='utf-8').read().split('\nfails = 0')[0]
    gns = {'__name__': 'fillhdr_gate'}
    exec(compile(gsrc, 'header_gate', 'exec'), gns)
    allq = {}
    for rel, (raw, S, cls_) in PARSED.items():
        for c in cls_:
            if CLASS_FUNCS.get(c['q']):
                allq[c['q']] = 1
    print('classes with library functions', len(allq), flush=True)
    VT = {q: (gns['exe_vtable'](q) or []) for q in allq}
    n = 0
    for q in allq:
        class_witness(q)
        n += 1
    print('witnesses scanned', n, flush=True)
    METHODS.update(build_methods())
    print('methods built', sum(len(v['lines']) for v in METHODS.values()), flush=True)

    changed, allm, alln, allmd, alls, rolled = [], [], [], [], [], []
    before = {}

    def one(rel):
        raw, S, cls_ = PARSED[rel]
        try:
            new, mrec, notes, mdrec, skipd = process(rel)
        except Exception as e:  # noqa
            import traceback
            return rel, None, [], [], [], [], 'EXC ' + traceback.format_exc()[-300:]
        if new is None or new == raw:
            return rel, None, mrec, notes, mdrec, skipd, None
        sizes = {}
        for c in cls_:
            if any(m['cls'] == c['q'] for m in mrec):
                l0 = layout(rel, c['short'])
                sizes[c['q']] = l0['size'] if l0 else None
        wr(INC / rel, new)
        why = verify_layout(rel, sizes, mrec)
        return rel, new, mrec, notes, mdrec, skipd, why

    one_raw = one

    def one(rel):
        try:
            return one_raw(rel)
        except Exception as e:  # noqa
            try:
                wr(INC / rel, PARSED[rel][0])
            except Exception:
                pass
            return rel, None, [], [], [], [], 'EXC %r' % (e,)

    rels = sorted(PARSED)
    # --headers a.h,b.h  or  --headers @list.txt : fill only those headers (paths relative to include/); every header is
    # still parsed, so every class is known (vm-agent's option)
    if '--headers' in _ARGV:
        spec = _ARGV[_ARGV.index('--headers') + 1]
        names = [l.strip() for l in open(spec[1:], encoding='utf-8')] if spec.startswith('@') else spec.split(',')
        names = {n.replace('\\', '/').removeprefix('include/') for n in names if n.strip()}
        rels = [r for r in rels if r in names]
        print('filling', len(rels), 'of', len(PARSED), 'headers', flush=True)
    with ThreadPoolExecutor(10) as ex:
        for rel, new, mrec, notes, mdrec, skipd, why in ex.map(one, rels):
            alln += [(rel,) + x for x in notes]
            alls += [(rel,) + x for x in skipd]
            if new is None:
                if why:
                    rolled.append((rel, why))
                continue
            if why:
                wr(INC / rel, PARSED[rel][0])
                rolled.append((rel, why))
                continue
            changed.append(rel); allm += mrec; allmd += mdrec
    json.dump(dict(changed=changed, members=allm, methods=allmd, rolled=rolled), open(WORK / 'state.json', 'w'), default=str, indent=1)
    print('changed', len(changed), 'members', len(allm), 'methods', len(allmd), 'rolled', len(rolled), flush=True)
    with open(WORK / 'members_added.tsv', 'w', encoding='utf-8') as f:
        for m in allm:
            f.write('%s\t%s\t%#x\t%d\t%s\t%s\n' % (m['hdr'], m['cls'], m['off'], m['w'], m['type'], m['name']))
    with open(WORK / 'methods_declared.tsv', 'w', encoding='utf-8') as f:
        for m in allmd:
            f.write('%s\t%s\t0x%08X\t%s\n' % (m['hdr'], m['cls'], m['va'], m['line']))
    with open(WORK / 'members_skipped.tsv', 'w', encoding='utf-8') as f:
        for r in alln:
            f.write('%s\t%s\t%#x\t%s\n' % r)
    with open(WORK / 'methods_skipped.tsv', 'w', encoding='utf-8') as f:
        for r in alls:
            f.write('%s\t%s\t0x%08X\t%s\n' % r)
    with open(WORK / 'rolled_back.tsv', 'w', encoding='utf-8') as f:
        for r in rolled:
            f.write('%s\t%s\n' % r)

    # final pass: member_witness (the official tool) must show every added member's offset and width
    bad = []
    wcache = {}
    for m in allm:
        w = wcache.setdefault(m['srccls'], MW.witnesses(m['srccls']))
        e = w.get(m['srcoff'])
        if not e or m['w'] not in e['widths'] or 'address' in e['kinds']:
            bad.append(m)
    with open(WORK / 'final_pass.txt', 'w', encoding='utf-8') as f:
        f.write('members checked %d, failing %d\n' % (len(allm), len(bad)))
        for m in bad:
            f.write('FAIL %s %s +%#x w%d src %s +%#x\n' % (m['hdr'], m['cls'], m['off'], m['w'], m['srccls'], m['srcoff']))
    print('final pass: checked %d failing %d' % (len(allm), len(bad)), flush=True)
    if bad:
        print('re-applying without the failing members')
        ex_by = collections.defaultdict(set)
        for m in bad:
            ex_by[m['hdr']].add((m['cls'], m['off']))
        for rel, exs in ex_by.items():
            wr(INC / rel, PARSED[rel][0])
            new, *_ = process(rel, frozenset(exs))
            if new:
                wr(INC / rel, new)


if __name__ == '__main__':
    main()
