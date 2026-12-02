"""Restore an original translation unit: the src files that make up one tools/tu_map.py object, merged into one file.

  plan     per object (tu_map's build/tu/map.json): the src files and annotated functions that make it up, which of
           them move and which stay (and why), and whether the merge can be done by script (problems listed).
  restore  writes the merged file and takes the moved functions out of their old files (a file left with no annotated
           function is deleted); dev/nonmatching.tsv and dev/hack-matches.tsv rows follow their function's file.
           --check then runs tools/daocheck.py on the new file and on every file that lost functions and compares each
           function with its status before (build/link/plain/manifest.json results); --revert-on-fail puts every file
           back when a function that matched no longer does.

What moves: every annotated definition in the object's extent, in the engine's files (not src/ThirdParty_*), except
template code (`template ...` explicit instantiations and specialisations: COMDATs the original emitted from its
headers wherever they were used; they stay in their template files and the link's /ORDER places them).

The merge (one file per object, functions in exe address order):
  - each file is cut into scope-tagged pieces: glue (includes, declarations, file-local helpers and types) and
    function definitions (from the comment run above `// FUNCTION:` to the end of the body), inside their namespace /
    extern "C" blocks; an annotation inside a class body is not cut (the object is reported, not merged);
  - the preamble is every file's glue before its first function, files in the order of their first function, each
    declaration or directive once (same scope and same text without comments and spacing; #include lines resolved to
    the same header); the glue between two functions goes with the function after it;
  - functions sorted by their lowest annotated address, namespaces reopened around them as needed;
  - refused (reported): `// FLAGS:` or `// TOOLCHAIN:` lines that differ, different #define/#undef/#pragma switches in
    the files' preambles (a switch changes the header for every function after it), two different definitions of
    one file-local name, a relative #include that does not resolve from the new folder.
The file keeps the name and folder of the file holding most of the moved functions, unless --name gives one.

usage: python tools/tu_restore.py plan [0xSTART ...] [--all] [--json OUT]
       python tools/tu_restore.py restore 0xSTART [--name src/Sub/Name.cpp] [--check] [--revert-on-fail] [--dry]
"""
import argparse
import collections
import json
import re
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
from consolidate import mask  # noqa: E402  (comments and literals blanked, same length)

REPO = HERE.parent
SRC = REPO / 'src'
INCLUDE = REPO / 'include'
TU_MAP = REPO / 'build' / 'tu' / 'map.json'
PLAIN = REPO / 'build' / 'link' / 'plain' / 'manifest.json'
FUNC = re.compile(r'^[ \t]*//[ \t]*FUNCTION:[ \t]*(0x[0-9A-Fa-f]+)', re.M)
SWITCH = re.compile(r'^[ \t]*#[ \t]*(define|undef|pragma)\b')
INC = re.compile(r'^[ \t]*#[ \t]*include[ \t]*([<"])([^">]+)[">]')
NOWIN = 0x08000000 | 0x00004000  # CREATE_NO_WINDOW | BELOW_NORMAL_PRIORITY_CLASS


class Unsupported(Exception):
    pass


# ------------------------------------------------------------------------------------------------------ parsing
def _line_start(t, i):
    return t.rfind('\n', 0, i) + 1


def _line_end(t, i):
    j = t.find('\n', i)
    return len(t) if j < 0 else j + 1


def _match(m, i):
    """Index after the bracket closing the one at m[i] (masked text)."""
    op = m[i]
    cl = {'{': '}', '(': ')'}[op]
    d = 0
    for k in range(i, len(m)):
        if m[k] == op:
            d += 1
        elif m[k] == cl:
            d -= 1
            if d == 0:
                return k + 1
    raise Unsupported('unbalanced %s at %d' % (op, i))


def _def_end(t, m, i):
    """End of the definition starting at i: after its body's `}` (and a `;` on that line), or its `;`."""
    mac = re.match(r'\s*[A-Z][A-Z0-9_]*\s*\(', m[i:])
    if mac:  # a macro that expands to the definition, DAO_IMPLEMENT_CLASS_INFO(...): to its closing parenthesis
        e = _match(m, i + mac.end() - 1)
        if not m[e:_line_end(m, e)].strip().startswith(('{', ':')):
            return _line_end(t, e)
    depth = 0
    k = i
    while k < len(m):
        c = m[k]
        if c == '#' and m[_line_start(m, k):k].strip() == '':
            k = _line_end(m, k)
            continue
        if c == '(':
            depth += 1
        elif c == ')':
            depth -= 1
        elif depth == 0 and c == ';':
            return _line_end(t, k)
        elif depth == 0 and c == '{':
            e = _match(m, k)
            rest = m[e:_line_end(m, e)]
            if rest.strip() == ';':
                e = _line_end(t, e)
            elif rest.strip() == '':
                e = _line_end(t, e)
            return e
        k += 1
    raise Unsupported('no end for the definition at %d' % i)


def parse(path):
    """[(kind, scope, text, addrs)]: kind 'glue' | 'func' | 'open' | 'close'."""
    t = path.read_text(encoding='utf-8').replace('\r\n', '\n')
    m = mask(t)
    lines_at = [mm.start() for mm in re.finditer(r'^', t, re.M)]
    # function blocks
    blocks = []
    ann = [mm.start() for mm in FUNC.finditer(t)]
    used = set()
    for a in ann:
        if a in used:
            continue
        # the comment run around the annotation
        s = a
        while True:
            p = _line_start(t, s - 1) if s > 0 else 0
            if s > 0 and t[p:s].lstrip().startswith('//'):
                s = p
            else:
                break
        e = a
        while e < len(t) and t[e:_line_end(t, e)].lstrip().startswith('//'):
            e = _line_end(t, e)
        e2 = e
        while e2 < len(t) and t[e2:_line_end(t, e2)].strip() == '':
            e2 = _line_end(t, e2)
        run = t[s:e]
        addrs = [int(x, 16) for x in FUNC.findall(run)]
        for mm in FUNC.finditer(run):
            used.add(s + mm.start())
        if e2 >= len(t) or t[e2:_line_end(t, e2)].lstrip().startswith(('//', '/*')) or t[e2] == '}':
            # an annotation with no definition of its own: the function is emitted implicitly (bound by its name)
            blocks.append((s, e, addrs))
            continue
        end = _def_end(t, m, e2)
        blocks.append((s, end, addrs))
    blocks.sort()
    for (s1, e1, _), (s2, e2, _) in zip(blocks, blocks[1:]):
        if s2 < e1:
            raise Unsupported('annotation inside a definition at line %d' % (t.count('\n', 0, s2) + 1))
    # walk the top level: namespaces, other braces (glue), function blocks
    out, scope, cur, k, bi = [], [], 0, 0, 0
    starts = {b[0]: b for b in blocks}

    def glue(upto):
        if upto > cur and t[cur:upto].strip():
            out.append(('glue', tuple(scope), t[cur:upto], None))

    while k < len(t):
        if k in starts:
            s, e, addrs = starts[k]
            glue(s)
            out.append(('func', tuple(scope), t[s:e], addrs))
            cur = k = e
            continue
        c = m[k]
        if c == '#' and m[_line_start(m, k):k].strip() == '':
            k = _line_end(m, k)
            continue
        if c == '{':
            head = m[max(0, k - 200):k]
            raw = t[max(0, k - 200):k]
            ns = re.search(r'(?:^|[;{}\s])namespace(\s+\w+)?\s*$', head)
            ex = re.search(r'extern\s*"C"\s*$', raw)
            if ns or ex:
                kw = k - (len(head) - (ns.start() + (1 if head[ns.start()] in ';{} \t\n' else 0))) if ns \
                    else k - (len(raw) - ex.start())
                glue(kw)
                scope.append((ns.group(1) or '').strip() if ns else 'extern "C"')
                out.append(('open', tuple(scope), None, None))
                cur = k = _line_end(t, k) if t[k + 1:_line_end(t, k)].strip() == '' else k + 1
                continue
            e = _match(m, k)
            inner = [b for b in starts if k < b < e]
            if inner:
                raise Unsupported('annotated definition inside a class or function body (line %d)'
                                  % (t.count('\n', 0, min(inner)) + 1))
            k = e
            continue
        if c == '}':
            if not scope:
                raise Unsupported('unbalanced } at line %d' % (t.count('\n', 0, k) + 1))
            glue(k)
            out.append(('close', tuple(scope), None, None))
            scope.pop()
            cur = k = _line_end(t, k)
            continue
        k += 1
    glue(len(t))
    del lines_at
    return out


def units(text):
    """A glue text cut into declarations and directives (a comment run goes with what follows it)."""
    m = mask(text)
    res, k, s, depth = [], 0, 0, 0
    while k < len(text):
        ls = _line_start(text, k)
        if k == ls and depth == 0:
            line = text[k:_line_end(text, k)]
            if line.lstrip().startswith('#'):
                e = _line_end(text, k)
                while text[k:e].rstrip('\n').endswith('\\') and e < len(text):
                    e = _line_end(text, e)
                if re.match(r'\s*#\s*if', line):
                    # a conditional group is one unit, to its #endif
                    nest = 1
                    while e < len(text) and nest:
                        ln = text[e:_line_end(text, e)]
                        if re.match(r'\s*#\s*if', ln):
                            nest += 1
                        elif re.match(r'\s*#\s*endif', ln):
                            nest -= 1
                        e = _line_end(text, e)
                col = line.find('//')
                if col > 0:
                    # a trailing comment continued on the next lines (aligned with it) belongs to the directive
                    while e < len(text) and text[e:_line_end(text, e)].find('//') == col and \
                            not text[e:e + col].strip():
                        e = _line_end(text, e)
                if text[s:k].strip():
                    res.append(text[s:k])
                res.append(text[k:e])
                s = k = e
                continue
        c = m[k]
        if c in '({':
            depth += 1
        elif c in ')}':
            depth -= 1
            if depth == 0 and c == '}':
                rest = m[k + 1:_line_end(m, k + 1)]
                if not rest.strip().startswith(';') and not re.match(r'\s*\w', rest):
                    e = _line_end(text, k)
                    res.append(text[s:e])
                    s = k = e
                    continue
        elif c == ';' and depth == 0:
            e = _line_end(text, k)
            res.append(text[s:e])
            s = k = e
            continue
        k += 1
    if text[s:].strip():
        res.append(text[s:])
    # a unit that is only comments joins the next one
    merged, carry = [], ''
    for u in res:
        if not mask(u).strip():
            carry += u
            continue
        merged.append(carry + u)
        carry = ''
    if carry.strip():
        merged.append(carry)
    return merged


def norm(unit, folder):
    """The dedupe key of a unit: an #include as the header it resolves to, else the code without comments/spacing."""
    mi = INC.match(unit.strip().splitlines()[-1]) if unit.strip() else None
    code = mask(unit)
    if mi and code.strip().startswith('#'):
        q, name = mi.groups()
        for c in ([folder / name] if q == '"' else []) + [INCLUDE / name]:
            if c.is_file():
                return 'inc:' + str(c.resolve()).lower()
        return 'inc:%s%s' % (q, name)
    return ' '.join(uncomment(unit).split())


def uncomment(text):
    """text without its comments (string and character literals kept)."""
    out, i, n = [], 0, len(text)
    while i < n:
        if text.startswith('//', i):
            j = text.find('\n', i)
            i = n if j < 0 else j
        elif text.startswith('/*', i):
            j = text.find('*/', i + 2)
            i = n if j < 0 else j + 2
            out.append(' ')
        elif text[i] in '"\'':
            q, j = text[i], i + 1
            while j < n and text[j] != q and text[j] != '\n':
                j += 2 if text[j] == '\\' else 1
            out.append(text[i:j + 1])
            i = j + 1
        else:
            out.append(text[i])
            i += 1
    return ''.join(out)


def defined_name(unit):
    """The file-local name a glue unit defines (static function/variable, class/struct/enum/typedef), or None."""
    code = ' '.join(mask(unit).split())
    if code.startswith('#'):
        return None
    mm = re.match(r'(?:template\s*<[^>]*>\s*)?(class|struct|union|enum)\s+(\w+)\s*(?::[^{;]*)?\{', code)
    if mm:
        return mm.group(2)
    mm = re.match(r'typedef\b.*?(\w+)\s*(?:\[[^\]]*\])?\s*;$', code)
    if mm:
        return mm.group(1)
    mm = re.match(r'static\b[^=;{(]*?(\w+)\s*(\(|=|\[|;)', code)
    if mm and (mm.group(2) != '(' or '{' in code):
        return mm.group(1)
    return None


def ctor_variable(code):
    """`T x(1, 0);` / `T C::s(12);`: a variable defined by a constructor call with literal arguments (a function
    declaration's parameters are types)."""
    mm = re.match(r'[\w:<>,\s\*&]+?[\s\*&>]([\w:]+)\s*\(([^()]+)\)\s*;$', code)
    if not mm or re.match(r'(return|typedef|using|friend|extern|static)', code):
        return False
    args = [a.strip() for a in mm.group(2).split(',')]
    return all(re.match(r'(-?\d[\w.]*|L?"[^"]*"|true|false|nullptr|NULL)$', a) for a in args)


def external_definition(unit):
    """'variable' or 'function' when a glue unit defines something with external linkage (a namespace-scope variable
    that is not static/extern/const, a function body that is not static/inline/a template), else None."""
    code = ' '.join(mask(unit).split())
    if not code or code.startswith(('#', 'static ', 'extern ', 'typedef ', 'template', 'using ', 'class ', 'struct ',
                                    'union ', 'enum ', 'namespace', 'inline ', '__forceinline ', 'friend ')):
        return None
    if re.search(r'\b(inline|__forceinline|static)\b', code.split('(')[0]):
        return None
    head = code.split('=')[0]
    if ctor_variable(code):
        return 'variable'
    if code.endswith(';') and '(' not in head and '{' not in head:
        if re.match(r'const\b', code) and '*' not in head:
            return None  # a namespace-scope const: internal linkage
        return 'variable'
    if '{' in code and ')' in code.split('{')[0]:
        return 'function'
    return None


def as_extern(unit):
    """The definition `T x = init;` as the declaration `extern T x;` (comments before it kept)."""
    m = mask(unit)
    lead = len(m) - len(m.lstrip())
    body = unit[lead:]
    mb = mask(body)
    eq = mb.find('=')
    if eq < 0 and ctor_variable(' '.join(mb.split())):
        eq = mb.find('(')
    semi = mb.rfind(';')
    decl = body[:eq if eq >= 0 else semi].rstrip()
    if '::' in decl.split()[-1]:
        return unit[:lead]  # a static data member's definition: the class already declares it
    return unit[:lead] + 'extern ' + decl + ';' + body[semi + 1:]


def is_switch(unit):
    """A unit of #define lines only (maybe in an #if group): a switch that must come before every #include."""
    lines = [l.strip() for l in mask(unit).splitlines() if l.strip()]
    return bool(lines) and all(re.match(r'#\s*(define|ifndef|ifdef|if|endif)\b', l) for l in lines) \
        and any(re.match(r'#\s*define\b', l) for l in lines)


def is_template(text):
    """A template's code: an explicit instantiation or specialisation, a class template's member, or an annotation
    with no definition of its own naming a template."""
    code = ' '.join(mask(text).split())
    if not code:
        names = re.findall(r'FUNCTION:[ 	]*0x[0-9A-Fa-f]+[ 	]+(\S.*)', text)
        return any('<' in re.sub(r'operator\s*\S+', '', n) for n in names)
    if code.startswith('template'):
        return True
    head = re.sub(r'\boperator\s*[^(\s]+\s*$', 'operator', code.split('(')[0].rstrip())
    i, depth = len(head), 0
    while i > 0:
        c = head[i - 1]
        if c == '>':
            depth += 1
        elif c == '<':
            depth -= 1
        elif depth == 0 and not (c.isalnum() or c in '_:~'):
            break
        i -= 1
    return '<' in head[i:]


# ------------------------------------------------------------------------------------------------------ the map
def src_index():
    """address -> repo-relative src file (engine and third-party), from the `// FUNCTION:` annotations."""
    idx = {}
    for p in sorted(SRC.rglob('*.cpp')):
        t = p.read_text(encoding='utf-8', errors='replace')
        for a in FUNC.findall(t):
            idx[int(a, 16)] = p.relative_to(REPO).as_posix()
    return idx


def load_objects():
    m = json.loads(TU_MAP.read_text(encoding='utf-8'))
    return [(int(o['start'], 16), int(o['end'], 16), o) for o in m['objects']]


def engine(f):
    return not f.split('/')[1].startswith('ThirdParty_')


def plan_object(start, end, idx, obj=None):
    files = collections.OrderedDict()
    for a in sorted(x for x in idx if start <= x < end):
        files.setdefault(idx[a], []).append(a)
    res = dict(start='0x%08X' % start, end='0x%08X' % end, keys=(obj or {}).get('keys', []), files=[], move=[],
               stay=[], problems=[])
    pieces_of = {}
    for f, addrs in files.items():
        if not engine(f):
            res['problems'].append('third-party file %s' % f)
            continue
        try:
            pieces = parse(REPO / f)
        except Unsupported as e:
            res['problems'].append('%s: %s' % (f, e))
            continue
        pieces_of[f] = pieces
        total = sum(len(p[3]) for p in pieces if p[0] == 'func')
        mv = []
        for kind, scope, text, a in pieces:
            if kind != 'func' or not any(start <= x < end for x in a):
                continue
            if not all(start <= x < end for x in a):
                res['problems'].append('%s: one definition annotates addresses in and out of the object' % f)
            if is_template(text):
                res['stay'].append(dict(file=f, address='0x%08X' % min(a), why='template'))
                continue
            mv.append(min(a))
        res['files'].append(dict(file=f, functions=len(addrs), file_functions=total, moving=len(mv)))
        res['move'] += [dict(file=f, address='0x%08X' % x) for x in mv]
    res['pieces'] = pieces_of
    return res


# ------------------------------------------------------------------------------------------------------ merging
# objects whose merged includes bring windows.h in before a header that turns the min/max macros off
NOMINMAX = {0x0054FEE0, 0x0055D280, 0x00840B00}


def merge(plan, target, late=False):
    """(text of the merged file, {old file: its new text or None to delete}, problems). late: every file's preamble
    but the first goes right before that file's first function instead of at the top (an earlier function then
    compiles without the later files' declarations and specialisations, as in its own file)."""
    start, end = int(plan['start'], 16), int(plan['end'], 16)
    moving = collections.defaultdict(set)
    for mv in plan['move']:
        moving[mv['file']].add(int(mv['address'], 16))
    files = sorted(moving, key=lambda f: min(moving[f]))
    problems = []
    folder = (REPO / target).parent
    # FLAGS / TOOLCHAIN and preamble switches must agree
    texts = {f: (REPO / f).read_text(encoding='utf-8').replace('\r\n', '\n') for f in files}
    if target not in texts and (REPO / target).is_file():
        problems.append('the target %s exists and is not one of the object\'s files' % target)
    for tag in ('FLAGS', 'TOOLCHAIN'):
        vals = {f: tuple(re.findall(r'^[ \t]*//[ \t]*%s:[ \t]*(.*?)[ \t]*$' % tag, texts[f], re.M)) for f in files}
        if len(set(vals.values())) > 1:
            problems.append('%s lines differ: %s' % (tag, vals))
    # pragmas (other than warning/once/comment) must agree; differing #define switches go to the top of the file
    pragmas, defines = {}, {}
    for f in files:
        pr, de = [], []
        for kind, scope, text, a in plan['pieces'][f]:
            if kind == 'func':
                break
            if kind == 'glue':
                for u in units(text):
                    for line in mask(u).splitlines():
                        mm = re.match(r'\s*#\s*(pragma|define|undef)\s+(.*)', line)
                        if not mm:
                            continue
                        if mm.group(1) == 'pragma':
                            if not re.match(r'(warning|once|comment)\b', mm.group(2)):
                                pr.append(' '.join(mm.group(2).split()))
                        else:
                            de.append(mm.group(1) + ' ' + ' '.join(mm.group(2).split()))
        pragmas[f], defines[f] = tuple(pr), tuple(sorted(set(de)))
    # differing switches are not refused: the check decides (a switch that changes another file's code shows as a
    # function that no longer matches); they are noted
    plan.setdefault('notes', [])
    if len(set(pragmas.values())) > 1:
        plan['notes'].append('#pragma switches differ: %s' % {f: v for f, v in pragmas.items() if v})
    hoist = len(set(defines.values())) > 1
    if hoist and any(d.startswith('undef') for v in defines.values() for d in v):
        plan['notes'].append('#undef switches differ: %s' % {f: v for f, v in defines.items() if v})
    if hoist:
        plan['notes'].append('#define switches differ (put first): %s' % {f: v for f, v in defines.items() if v})
    # relative includes must resolve from the new folder
    for f in files:
        for line in texts[f].splitlines():
            mi = INC.match(line)
            if mi and mi.group(1) == '"':
                name = mi.group(2)
                here = (REPO / f).parent / name
                if here.is_file() and not (folder / name).is_file() and not (INCLUDE / name).is_file():
                    problems.append('%s includes %s relative to its folder' % (f, name))
    # files that keep functions (of other objects) keep their definitions of globals: the copy here declares them
    kept = {f for f in files if any(p[0] == 'func' and min(p[3]) not in moving[f] for p in plan['pieces'][f])}

    def adapt(u, f):
        if f not in kept:
            return u
        kind = external_definition(u)
        if kind == 'variable':
            return as_extern(u)
        if kind == 'function':
            problems.append('%s defines a non-inline function outside the moved ones, and keeps other functions: %s'
                            % (f, ' '.join(mask(u).split())[:80]))
        return u

    # the pieces: preamble units, then functions with the glue before them
    pre, funcs, seen, defs = [], [], set(), {}
    for f in files:
        pending, first = [], True
        fold = (REPO / f).parent
        for kind, scope, text, a in plan['pieces'][f]:
            if kind in ('open', 'close'):
                continue
            if kind == 'glue':
                pending.append((scope, text))
                continue
            take = a and min(a) in moving[f]
            if first:
                for sc, tx in pending:
                    pre += [(sc, u, fold, f) for u in units(tx)]
                pending, first = [], False
            if take:
                funcs.append((min(a), scope, [(sc, u, fold, f) for sc, tx in pending for u in units(tx)], text, f))
            pending = [] if take else pending
        # glue after the last function: with the last moved function of this file
        if pending and moving[f]:
            last = max((x for x in funcs if x[4] == f), key=lambda x: x[0])
            funcs.append((last[0] + 0.5, last[1], [(sc, u, fold, f) for sc, tx in pending for u in units(tx)], '', f))
    funcs.sort(key=lambda x: x[0])

    def keep(sc, u, fold, f):
        key = (sc, norm(u, fold))
        if key in seen:
            return False
        name = defined_name(u)
        if name:
            prev = defs.get((sc, name))
            if prev and prev[0] != key[1] and prev[1] != f:
                plan['notes'].append('%s defines %s differently from %s' % (f, name, prev[1]))
            defs.setdefault((sc, name), (key[1], f))
        seen.add(key)
        return True

    first_file = files[0]
    top = [x for x in pre if not late or x[3] == first_file or (hoist and x[0] == () and is_switch(x[1]))]
    items = [(sc, adapt(u, f)) for sc, u, fold, f in top if keep(sc, u, fold, f)]
    if hoist:
        sw = [x for x in items if x[0] == () and is_switch(x[1])]
        items = sw + [x for x in items if x not in sw]
    opened = {first_file} if late else set(files)
    for _, scope, glue_units, text, f in funcs:
        if f not in opened:
            opened.add(f)
            items += [(sc, adapt(u, ff)) for sc, u, fold, ff in pre if ff == f and keep(sc, u, fold, ff)]
        items += [(sc, adapt(u, ff)) for sc, u, fold, ff in glue_units if keep(sc, u, fold, ff)]
        if text:
            items.append((scope, text))
    _mc = {}

    def cmask(t):
        r = _mc.get(t)
        if r is None:
            r = _mc[t] = mask(t)
        return r
    # a function defined twice in the unit (an unannotated copy in some file's glue, and the annotated definition):
    # the glue copy goes; the annotated definition is the one the exe has
    def pkey(params):
        out = []
        for q in params.split(','):
            q = ' '.join(q.split())
            m2 = re.match(r'(.*?[\s\*&])(\w+)$', q)
            out.append(m2.group(1).strip() if m2 and m2.group(1).strip() not in ('const', 'unsigned', 'struct') else q)
        return ','.join(out)

    def head_key(code):
        code = ' '.join(cmask(code).split())
        hd = code.split('{')[0]
        hd = re.sub(r'\b(inline|__forceinline|static|__declspec\(noinline\)|extern)\b', '', hd)
        mm = re.search(r'([~\w:<>]+)\s*\(([^)]*)\)\s*(const)?\s*(:|$)', hd.strip())
        return ('::'.join(mm.group(1).split('::')[-2:]), pkey(mm.group(2)), bool(mm.group(3))) if mm else None
    annotated = set()
    for sc, u in items:
        if '// FUNCTION:' in u:
            k = head_key(re.sub(r'(?m)^\s*//.*$', '', u))
            if k:
                annotated.add(k)

    def dup_copy(sc, u):
        code = cmask(u)
        if '// FUNCTION:' in u or '{' not in code or code.lstrip().startswith(('#', 'template', 'class', 'struct')):
            return False
        k = head_key(u)
        return bool(k) and k in annotated
    items = [(sc, u) for sc, u in items if not dup_copy(sc, u)]
    # a file-local helper defined after an earlier-sorted function that calls it (its own file had it first): hoist
    # it right before that first caller
    for _ in range(12):
        moved = False
        for k in range(len(items)):
            sc, u = items[k]
            code = cmask(u).lstrip()
            nm = defined_name(u) if code.startswith('static ') and '(' in code.split('{')[0] else None
            if nm and not nm.startswith('~'):
                pat = re.compile(r'(?<![\w:])%s\s*\(' % re.escape(nm))
                j = next((j for j in range(k) if pat.search(cmask(items[j][1]))), None)
                if j is not None:
                    items.insert(j, items.pop(k))
                    moved = True
        if not moved:
            break
    # emit with namespace transitions
    out, cur, prev_pp = ['// The original translation unit of the object %s..%s (tools/tu_map.py), functions in exe '
                         'order (tools/tu_restore.py).\n' % (plan['start'], plan['end'])], (), False
    for sc, u in items:
        n = 0
        while n < min(len(cur), len(sc)) and cur[n] == sc[n]:
            n += 1
        pp = mask(u).strip().startswith('#')
        if not (pp and prev_pp) or n < len(cur) or n < len(sc):
            out.append('\n')
        for _ in range(len(cur) - n):
            out.append('}\n\n')
        for name in sc[n:]:
            out.append(('%s\n{\n' % name) if name == 'extern "C"' else ('namespace %s\n{\n' % name)
                       if name else 'namespace\n{\n')
        cur, prev_pp = sc, pp
        out.append(u.strip('\n') + '\n')
    out += ['}\n'] * len(cur)
    text = ''.join(out)
    text = re.sub(r'\n{3,}', '\n\n', text).lstrip('\n')
    if int(plan['start'], 16) in NOMINMAX:  # PhysX NxMath.h: #error min or max is #defined (windows.h came first)
        text = text.replace('\n', '\n#define NOMINMAX\n', 1)
    # what is left of the old files
    rest = {}
    for f in files:
        t = texts[f]
        left = sum(1 for p in plan['pieces'][f] if p[0] == 'func' and min(p[3]) not in moving[f])
        if not left:
            rest[f] = None
            continue
        for kind, scope, ptext, a in plan['pieces'][f]:
            if kind == 'func' and min(a) in moving[f]:
                t = t.replace(ptext, '', 1)
        rest[f] = re.sub(r'\n{3,}', '\n\n', t)
    return text, rest, problems


def clang_format(path):
    import lint
    cf = lint.find_clang_format()
    if cf:
        subprocess.run([cf, '-i', '--style=file', str(path)], cwd=str(REPO), creationflags=NOWIN, check=False)


def write(path, text):
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_bytes(text.encode('utf-8'))  # LF: the repository's line ending (.gitattributes eol=lf)


def daocheck(f):
    r = subprocess.run([sys.executable, str(HERE / 'daocheck.py'), str(REPO / f), '--json'], cwd=str(REPO),
                       capture_output=True, text=True, creationflags=NOWIN)
    try:
        data = json.loads(r.stdout[r.stdout.index('['):] if '[' in r.stdout else r.stdout)
    except ValueError:
        return None, r.stdout[:6000]
    if isinstance(data, dict):
        data = data.get('results', [])
    return {int(x['address'], 16): bool(x['match'] or x.get('nonmatching')) for x in data}, ''


def registries(homes):
    """Rows of dev/nonmatching.tsv / dev/hack-matches.tsv follow their functions to their new files."""
    for name in ('nonmatching.tsv', 'hack-matches.tsv'):
        p = REPO / 'dev' / name
        if not p.is_file():
            continue
        raw = p.read_bytes().decode('utf-8')
        nl = '\r\n' if '\r\n' in raw else '\n'
        lines = raw.split(nl)
        head = lines[0].split('\t')
        if 'file' not in head:
            continue
        fi, changed = head.index('file'), False
        for i, line in enumerate(lines[1:], 1):
            cols = line.split('\t')
            addr = cols[0].upper().replace('0X', '0x') if cols else ''
            if addr in homes and len(cols) > fi and cols[fi] != homes[addr]:
                cols[fi] = homes[addr]
                lines[i] = '\t'.join(cols)
                changed = True
        if changed:
            p.write_bytes(nl.join(lines).encode('utf-8'))


def choose_target(plan):
    """The file holding most of the moved functions (on a tie, the one with the lowest address)."""
    counts = collections.Counter(mv['file'] for mv in plan['move'])
    first = {f: min(int(m['address'], 16) for m in plan['move'] if m['file'] == f) for f in counts}
    return max(counts, key=lambda f: (counts[f], -first[f]))


def take_target_templates(plan, target):
    """Template code of the object that sits in the target file moves with the rest (it stays in this object)."""
    keep = [x for x in plan['stay'] if x['file'] == target]
    plan['stay'] = [x for x in plan['stay'] if x['file'] != target]
    plan['move'] += [dict(file=x['file'], address=x['address']) for x in keep]
    for x in plan['files']:
        if x['file'] == target:
            x['moving'] += len(keep)


def evict_name(target):
    """Where the target's functions of other objects go until their own objects are restored: <stem>_Rest.cpp."""
    name = target[:-4] + '_Rest.cpp'
    if (REPO / name).exists():
        raise Unsupported('%s exists' % name)
    return name


def restore(args, objects, idx):
    start = int(args.start, 16)
    hit = [o for o in objects if o[0] == start]
    if not hit:
        sys.exit('no tu_map object starts at %s' % args.start)
    s, e, obj = hit[0]
    if args.end:
        # one original object that tu_map cut in several (evidence in the caller's notes): its objects up to END
        e = int(args.end, 16)
        obj = dict(obj, keys=[k for o in objects if s <= o[0] < e for k in o[2].get('keys', [])])
    plan = plan_object(s, e, idx, obj)
    if not plan['move']:
        sys.exit('nothing to move: %s' % plan['problems'])
    target = args.name or choose_target(plan)
    take_target_templates(plan, target)
    text, rest, problems = merge(plan, target, late=args.late)
    problems = plan['problems'] + problems
    evict = None
    if rest.get(target):
        # the target file also holds functions of other objects: they move to a file of their own
        try:
            evict = evict_name(target)
        except Unsupported as ex:
            problems.append(str(ex))
    report = dict(object=plan['start'], end=plan['end'], keys=plan['keys'], target=target, evicted_to=evict,
                  files={f: ('deleted' if v is None else 'kept') for f, v in rest.items()},
                  moved=len(plan['move']), stayed=plan['stay'], notes=plan.get('notes', []), problems=problems)
    if problems or args.dry:
        if args.dry:
            print(text)
        print(json.dumps(report, indent=1))
        return 1 if problems else 0
    before = {}
    if PLAIN.is_file():
        man = json.loads(PLAIN.read_text(encoding='utf-8'))
        for f in rest:
            for r in man.get(f, {}).get('results', []) or []:
                before[int(r['address'], 16)] = bool(r.get('match') or r.get('nonmatching'))
    touched = set(rest) | {target} | ({evict} if evict else set())
    saved = {f: (REPO / f).read_bytes() for f in touched if (REPO / f).is_file()}
    homes = {}
    for f, t in rest.items():
        if f == target:
            continue
        if t is None:
            (REPO / f).unlink()
        else:
            write(REPO / f, t)
    if evict:
        write(REPO / evict, rest[target])
        homes.update({'0x%08X' % int(x, 16): evict for x in FUNC.findall(rest[target])})
    write(REPO / target, text)
    homes.update({'0x%08X' % int(mv['address'], 16): target for mv in plan['move']})
    checked = [target] + ([evict] if evict else []) + [f for f, t in rest.items() if t is not None and f != target]
    for f in checked:
        clang_format(REPO / f)
    if args.check:
        after, errs = {}, []
        for f in checked:
            r, err = daocheck(f)
            if r is None:
                errs.append('%s: %s' % (f, err))
                continue
            after.update(r)
        lost = sorted('0x%08X' % a for a, ok in before.items() if ok and not after.get(a, False))
        gained = sorted('0x%08X' % a for a, ok in after.items() if ok and not before.get(a, True))
        report.update(lost=lost, gained=gained, errors=errs, checked=len(after), matched_before=sum(before.values()))
        if (lost or errs) and args.revert_on_fail:
            for f in touched:
                if f in saved:
                    (REPO / f).write_bytes(saved[f])
                elif (REPO / f).is_file():
                    (REPO / f).unlink()
            report['reverted'] = True
    if not report.get('reverted'):
        registries(homes)
    print(json.dumps(report, indent=1))
    return 1 if report.get('lost') or report.get('errors') else 0


def trial_one(s, e, o, idx, late, before):
    """Merge one object into a temporary file next to its target and check it; nothing else is written."""
    pl = plan_object(s, e, idx, o)
    res = dict(start=pl['start'], end=pl['end'], keys=pl['keys'][:3], late=late, moved=len(pl['move']))
    if not pl['move']:
        return dict(res, status='nothing')
    target = choose_target(pl)
    take_target_templates(pl, target)
    res.update(target=target, moved=len(pl['move']), files=len(pl['files']))
    text, rest, probs = merge(pl, target, late=late)
    if pl['problems'] or probs:
        return dict(res, status='refused', problems=pl['problems'] + probs)
    tmp = (REPO / target).parent / ('__tu_trial_%08X%s.cpp' % (s, '_late' if late else ''))
    write(tmp, text)
    try:
        r, err = daocheck(tmp.relative_to(REPO).as_posix())
    finally:
        tmp.unlink()
    if r is None:
        codes = sorted(set(re.findall(r'error (C\d{4})', err)))
        first = next((l for l in err.splitlines() if ' error ' in l), err.strip().splitlines()[-1:] or [''])
        first = first if isinstance(first, str) else first[0]
        return dict(res, status='compile', codes=codes, notes=pl.get('notes', []), error=first.split(': ', 1)[-1][:300])
    moved = {int(m['address'], 16) for m in pl['move']}
    lost = sorted('0x%08X' % a for a in moved if before.get(a) and not r.get(a))
    return dict(res, status='lost' if lost else 'ok', lost=lost, notes=pl.get('notes', []),
                matched=sum(1 for a in moved if r.get(a)), was=sum(1 for a in moved if before.get(a)))


def trial(args, objects, idx):
    from concurrent.futures import ThreadPoolExecutor
    want = {int(x, 16) for x in args.starts}
    man = json.loads(PLAIN.read_text(encoding='utf-8'))
    before = {int(r['address'], 16): bool(r.get('match') or r.get('nonmatching'))
              for v in man.values() for r in (v.get('results') or [])}
    todo = []
    for s, e, o in objects:
        if want and s not in want:
            continue
        fs = {idx[a] for a in idx if s <= a < e}
        if not want and (len(fs) < 2 or not all(engine(f) for f in fs)):
            continue
        todo.append((s, e, o))
    out = []

    def one(x):
        r = trial_one(*x, idx, False, before)
        if r['status'] in ('compile', 'lost') and args.late:
            r2 = trial_one(*x, idx, True, before)
            if r2['status'] == 'ok' or (r['status'] == 'compile' and r2['status'] == 'lost'):
                r2['top'] = {k: r[k] for k in ('status', 'codes', 'error', 'lost') if k in r}
                return r2
        return r

    with ThreadPoolExecutor(args.jobs) as ex:
        for k, r in enumerate(ex.map(one, todo)):
            out.append(r)
            print('%4d/%d %s %s %s' % (k + 1, len(todo), r['start'], r['status'],
                                       r.get('error') or r.get('lost') or r.get('problems') or ''), flush=True)
    Path(args.json).write_text(json.dumps(out, indent=1), encoding='utf-8')
    c = collections.Counter(r['status'] for r in out)
    print(dict(c), 'functions in ok objects: %d' % sum(r['moved'] for r in out if r['status'] == 'ok'))
    return 0


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest='cmd', required=True)
    p = sub.add_parser('plan')
    p.add_argument('starts', nargs='*')
    p.add_argument('--all', action='store_true', help='every engine object with functions in several files')
    p.add_argument('--json')
    r = sub.add_parser('restore')
    r.add_argument('start')
    r.add_argument('--name', help='repo-relative path of the restored file')
    r.add_argument('--end', help="the object's end, when tu_map cut one original object in several")
    r.add_argument('--check', action='store_true')
    r.add_argument('--revert-on-fail', action='store_true')
    r.add_argument('--dry', action='store_true')
    r.add_argument('--late', action='store_true', help="the later files' preambles before their first function")
    t = sub.add_parser('trial', help='merge each object into a temporary file and check it (writes nothing else)')
    t.add_argument('starts', nargs='*')
    t.add_argument('--jobs', type=int, default=12)
    t.add_argument('--late', action='store_true', help='retry a failing object with --late preambles')
    t.add_argument('--json', default=str(REPO / 'build' / 'tu' / 'restore-trial.json'))
    args = ap.parse_args()
    objects, idx = load_objects(), src_index()
    if args.cmd == 'trial':
        return trial(args, objects, idx)
    if args.cmd == 'restore':
        return restore(args, objects, idx)
    want = {int(x, 16) for x in args.starts}
    out = []
    for s, e, o in objects:
        if want and s not in want:
            continue
        fs = {idx[a] for a in idx if s <= a < e}
        if not want and (len(fs) < 2 or not all(engine(f) for f in fs)):
            continue
        pl = plan_object(s, e, idx, o)
        if pl['move']:
            pl['target'] = choose_target(pl)
            take_target_templates(pl, pl['target'])
            _, _, probs = merge(pl, pl['target'])
            pl['problems'] += probs
        pl.pop('pieces')
        out.append(pl)
        if not args.json:
            print('%s..%s %s: %d move, %d stay, files %s%s' % (
                pl['start'], pl['end'], ','.join(pl['keys'][:3]), len(pl['move']), len(pl['stay']),
                ', '.join('%s(%d/%d)' % (x['file'], x['moving'], x['file_functions']) for x in pl['files']),
                ('\n    ' + '\n    '.join(pl['problems'])) if pl['problems'] else ''))
    if args.json:
        Path(args.json).write_text(json.dumps(out, indent=1), encoding='utf-8')
        print('%d objects, %d with problems' % (len(out), sum(1 for x in out if x['problems'])))
    return 0


if __name__ == '__main__':
    sys.exit(main())
