#!/usr/bin/env python3
"""Absorb a file's private copies of classes into the real headers, all at once.

usage: python tools/absorb_file.py --files list.txt [--jobs 6] [--json out.json] [--dry-run] [--keep-dir DIR]
       python tools/absorb_file.py --all [--limit N]

For each listed .cpp (repo-relative, one per line) the tool
  1. finds every private `class|struct Name {...};` (also inside `namespace X {...}`) whose class has a clean real header
     in include/ (a header named after the class, no stand-in machinery of its own, tools/workgraph.py rules), and every
     fake `namespace std {...}` block that is not only `template<> ...;` declarations;
  2. removes them all at once and puts the real includes in their place (deduplicated; <string>, <vector>, <list>,
     <map>, <set>, <utility> for the fake std);
  3. renames every member the private view named differently to the real member at the same offset, using cl's
     /d1reportSingleClassLayout<Class> on the original file and on a probe including the header (a name used for
     different real members by different classes is renamed only inside that class's member-function bodies);
  4. rewrites the signature of every member function DEFINED in the file to the header's declaration (return type,
     parameter types) and casts the `return` expressions where the type changed (pointer/integer returns);
  5. keeps the result only if every function that matched before still MATCHes (daocheck); otherwise the file is left
     untouched and the first reason is logged.
Only the listed .cpp files are ever written.
"""
import argparse
import json
import re
import subprocess
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import daocheck as D  # noqa: E402

REPO = Path(D.daodb.REPO).resolve()
INCLUDE = REPO / 'include'
CNW = getattr(subprocess, 'CREATE_NO_WINDOW', 0) | getattr(subprocess, 'BELOW_NORMAL_PRIORITY_CLASS', 0)

DIRTY = re.compile(r'namespace\s+std\s*\{|#\s*define\s+(std|wstring|string|vector|allocator|ECBase|Vector4f|Messages)\b'
                   r'|\b(class|struct)\s+(wstring|basic_string)\b')
INC = re.compile(r'^[ \t]*#[ \t]*include[ \t]*[<"]([^">]+)[">]', re.M)
STD_NAMES = {'wstring': '<string>', 'basic_string': '<string>', 'string': '<string>', 'vector': '<vector>',
             'list': '<list>', 'map': '<map>', 'multimap': '<map>', 'set': '<set>', 'pair': '<utility>',
             'allocator': '<memory>', 'char_traits': '<string>', '_Container_base': '<vector>'}


# ----------------------------------------------------------------------------------------------- text scanning
def match_brace(text, i):
    """Index of the `}` matching the `{` at text[i], skipping comments, strings and character literals; -1 if none."""
    depth, n = 0, len(text)
    while i < n:
        c = text[i]
        if c == '/' and text.startswith('//', i):
            j = text.find('\n', i)
            i = n if j < 0 else j
        elif c == '/' and text.startswith('/*', i):
            j = text.find('*/', i + 2)
            i = n if j < 0 else j + 1
        elif c in '"\'':
            q = c
            i += 1
            while i < n and text[i] != q:
                i += 2 if text[i] == '\\' else 1
        elif c == '{':
            depth += 1
        elif c == '}':
            depth -= 1
            if depth == 0:
                return i
        i += 1
    return -1


CLASS_START = re.compile(r'^(?P<tmpl>[ \t]*template\s*<[^>\n]*>[ \t]*\n)?[ \t]*(?:template\s*<[^>\n]*>\s*)?(?P<kw>class|struct)\s+(?:__declspec\([^)]*\)\s+)?(?P<name>[A-Za-z_]\w*)\s*(?::[^{;]*)?\{', re.M)
NS_START = re.compile(r'^[ \t]*namespace\s+(?P<name>[A-Za-z_]\w*)\s*\{', re.M)


def scan(text, lo=0, hi=None, ns=()):
    """Items at nesting depth 0 of text[lo:hi]: ('class', name, start, end, ns) and ('ns', name, start, end, ns, items)."""
    hi = len(text) if hi is None else hi
    items = []
    pos = lo
    pat = re.compile(CLASS_START.pattern + '|' + NS_START.pattern.replace('(?P<name>', '(?P<nsname>'), re.M)
    while pos < hi:
        m = pat.search(text, pos, hi)
        if not m:
            break
        brace = text.index('{', m.end() - 1) if text[m.end() - 1] == '{' else m.end() - 1
        close = match_brace(text, brace)
        if close < 0:
            break
        if m.group('nsname'):
            inner = scan(text, brace + 1, close, ns + (m.group('nsname'),))
            end = close + 1
            items.append(('ns', m.group('nsname'), m.start(), end, ns, inner))
            pos = end
        else:
            end = close + 1
            tail = re.match(r'[ \t]*;[ \t]*\n?', text[end:end + 40])
            start = m.start()
            if m.group('tmpl'):
                pass
            if tail:
                head = text[start:brace]
                tm = re.search(r'template\s*<([^>]*)>', head)
                kind = '' if not tm else ('primary' if tm.group(1).strip() else 'spec')
                items.append(('class', m.group('name'), start, end + tail.end(), ns, kind))
            pos = end + (tail.end() if tail else 0)
    return items


def flatten(items):
    for it in items:
        if it[0] == 'class':
            yield it
        else:
            yield from flatten(it[5])


# ----------------------------------------------------------------------------------------------- real headers
_registry = {}


def header_registry():
    """short class name -> [header rel path] for headers named after the class that are clean (transitively)."""
    if _registry:
        return _registry
    texts = {}
    for p in INCLUDE.rglob('*.h'):
        texts[p.relative_to(INCLUDE).as_posix()] = p.read_text(encoding='utf-8', errors='replace')
    from workgraph import _strip_decl_only_std  # noqa: E402
    dirty = {rel: bool(DIRTY.search(_strip_decl_only_std(t))) for rel, t in texts.items()}
    memo = {}

    def bad(rel, seen=()):
        if rel in memo:
            return memo[rel]
        if rel in seen:
            return False
        r = dirty.get(rel, False)
        if not r:
            for inc in INC.findall(texts.get(rel, '')):
                inc = inc.replace('\\', '/')
                cand = [inc, (Path(rel).parent / inc).as_posix()]
                for c in cand:
                    if c in texts and bad(c, seen + (rel,)):
                        r = True
                        break
                if r:
                    break
        memo[rel] = r
        return r
    for rel in texts:
        name = Path(rel).stem
        if not bad(rel) and re.search(r'\b(class|struct)\s+' + re.escape(name) + r'\b[^;]*\{', texts[rel]):
            _registry.setdefault(name, []).append(rel)
    return _registry


def header_is_template(hdr, name):
    t = (INCLUDE / hdr).read_text(encoding='utf-8', errors='replace')
    return bool(re.search(r'template\s*<[^>]+>\s*(?:class|struct)\s+' + re.escape(name) + r'', t))


def pick_header(name, ns):
    cands = header_registry().get(name)
    if not cands:
        return None
    if len(cands) == 1:
        return cands[0]
    for c in cands:
        if ns and Path(c).parent.as_posix() == '/'.join(ns):
            return c
    return sorted(cands, key=len)[0]


# ----------------------------------------------------------------------------------------------- layouts
def compiler_env(work):
    return D.compiler_environment(work)


def layout_rows(src, cls, work):
    cmd = [str(D.MSVC / 'VC' / 'Bin' / 'cl.exe'), '/nologo', '/c', '/Zs', '/EHsc', '/GR', '/MT',
           '/d1reportSingleClassLayout' + cls, str(src)]
    p = subprocess.run(cmd, env=compiler_env(work), capture_output=True, text=True, errors='replace',
                       stdin=subprocess.DEVNULL, cwd=str(work), creationflags=CNW)
    out = p.stdout + p.stderr
    rows, seen, bars = [], False, 0
    for line in out.splitlines():
        if re.match(r'^(class|struct) ' + re.escape(cls) + r'\b', line):
            seen = True
            rows, bars = [], 0
            continue
        if seen:
            if line.strip().startswith('+---'):
                bars += 1
                if bars == 2:
                    break
                continue
            m = re.match(r'^\s*(\d+)\s*\|\s*(.*)$', line)
            if m:
                d = m.group(2).strip()
                if d.startswith('{') or d.startswith('<') or not d:
                    continue
                rows.append((int(m.group(1)), d.split()[-1]))
    return rows, seen, out


_real_cache = {}


def real_members(cls, header, work):
    key = (cls, header)
    if key not in _real_cache:
        probe = work / ('probe_%s.cpp' % re.sub(r'\W', '_', cls))
        probe.write_text('#include "%s"\n' % header)
        rows, seen, _ = layout_rows(probe, cls, work)
        _real_cache[key] = ({o: n for o, n in rows if not re.match(r'^pad\w*$', n)}, seen)
    return _real_cache[key]


# ----------------------------------------------------------------------------------------------- signatures
def header_methods(header_text, cls):
    """name -> [(ret, params)] from the declarations in the class body of cls."""
    m = re.search(r'\b(?:class|struct)\s+' + re.escape(cls) + r'\b[^;{]*\{', header_text)
    if not m:
        return {}
    close = match_brace(header_text, m.end() - 1)
    body = header_text[m.end():close]
    out = {}
    depth = 0
    flat = []
    for ch in body:  # only depth-0 text: drop inline bodies and nested classes
        if ch == '{':
            depth += 1
            if depth == 1:
                flat.append(';')
            continue
        if ch == '}':
            depth -= 1
            continue
        if depth == 0:
            flat.append(ch)
    flat = re.sub(r'//[^\n]*', '', ''.join(flat))
    for decl in flat.split(';'):
        d = ' '.join(decl.split())
        d = re.sub(r'^(?:public|private|protected):\s*', '', d)
        mm = re.match(r'^(?:(?:virtual|static|inline|__forceinline|explicit)\s+)*(?P<ret>[\w:<>\*&,\s]*?[\w>\*&])\s*(?:__\w+\s+)?(?P<name>~?[A-Za-z_]\w*)\s*\((?P<params>.*)\)\s*(?:const)?\s*(?:=\s*0)?$', d)
        if mm and mm.group('name') not in ('if', 'while', 'return'):
            out.setdefault(mm.group('name'), []).append((mm.group('ret').strip(), mm.group('params').strip()))
    return out


def split_params(p):
    parts, depth, cur = [], 0, ''
    for ch in p:
        if ch in '<(':
            depth += 1
        elif ch in '>)':
            depth -= 1
        if ch == ',' and depth == 0:
            parts.append(cur.strip())
            cur = ''
        else:
            cur += ch
    if cur.strip():
        parts.append(cur.strip())
    return parts


def param_name(p):
    m = re.search(r'([A-Za-z_]\w*)\s*(?:\[[^\]]*\])?\s*$', p)
    if not m:
        return None
    # a lone type (`int`, `void*`, `const T&`) has no name
    rest = p[:m.start()].strip()
    return m.group(1) if rest and not rest.endswith(('::', '<', ',')) and m.group(1) not in ('int', 'char', 'float', 'void', 'short', 'long', 'double', 'unsigned', 'bool') else None


def norm(t):
    return re.sub(r'\s+', '', t.replace('const', '').replace('struct', '').replace('class', ''))


def is_castable(ret):
    r = ret.strip()
    return r.endswith('*') or r in ('int', 'unsigned', 'unsigned int', 'char', 'unsigned char', 'bool', 'short', 'unsigned short', 'float', 'double', 'unsigned long', 'long')


def rewrite_signatures(text, cls, methods):
    pat = re.compile(r'^(?P<pre>(?:[ \t]*//[^\n]*\n)*)(?P<ret>[A-Za-z_][\w:<>\*&,\s]*?[\w>\*&])\s+(?:(?:__stdcall|__cdecl|__fastcall)\s+)?' + re.escape(cls) + r'::(?P<name>~?[A-Za-z_]\w*)\s*\((?P<params>[^)]*)\)\s*(?P<const>const)?\s*(?P<init>:[^{;]*)?\{', re.M)
    out, pos = [], 0
    notes = []
    for m in pat.finditer(text):
        if m.start() < pos:
            continue
        name = m.group('name')
        cands = methods.get(name)
        ret_old = m.group('ret').strip()
        ret_old = re.sub(r'^(?:static|virtual|inline|__forceinline)\s+', '', ret_old)
        params_old = split_params(m.group('params'))
        if not cands:
            continue
        cand = [c for c in cands if len(split_params(c[1])) == len(params_old)] or None
        if not cand:
            notes.append('no declaration of %s::%s with %d parameters' % (cls, name, len(params_old)))
            continue
        ret_new, params_new = cand[0]
        new_params = []
        for pn, po in zip(split_params(params_new), params_old):
            nm = param_name(po)
            if param_name(pn) is None and nm:
                pn = pn + ' ' + nm
            new_params.append(pn)
        if name == cls or name.startswith('~'):
            ret_new = ''
        end_body = match_brace(text, m.end() - 1)
        body = text[m.end():end_body]
        if ret_new and norm(ret_new) != norm(ret_old) and ret_new != 'void' and is_castable(ret_new):
            body = re.sub(r'\breturn\s+([^;]+);', lambda r: 'return (%s)(%s);' % (ret_new, r.group(1)), body)
        head = (ret_new + ' ' if ret_new else '') + cls + '::' + name + '(' + ', '.join(new_params) + ')' + (' const' if m.group('const') else '')
        if m.group('init'):
            head += ' ' + m.group('init').strip()
        out.append(text[pos:m.start()] + m.group('pre') + head + '\n{' + body)
        pos = end_body
    out.append(text[pos:])
    return ''.join(out), notes


# ----------------------------------------------------------------------------------------------- the transform
def std_includes(block):
    inc = set()
    for n in re.findall(r'\b(?:class|struct)\s+(\w+)', block):
        if n in STD_NAMES:
            inc.add(STD_NAMES[n])
    return inc


def only_template_decls(body):
    lines = [l.split('//')[0].strip() for l in body.splitlines()]
    lines = [l for l in lines if l]
    return bool(lines) and all(l.startswith('template<>') and l.endswith(';') for l in lines)


def plan(text):
    """[(start, end, includes(list), classinfo or None)] spans to remove."""
    items = scan(text)
    spans, classes = [], []

    def visit(its, ns=()):
        for it in its:
            if it[0] == 'class':
                hdr = None if it[4] and it[4][0] == 'std' else pick_header(it[1], ns)
                if hdr and (it[5] == '' and not header_is_template(hdr, it[1]) or it[5] == 'primary' and header_is_template(hdr, it[1])):
                    spans.append((it[2], it[3], [hdr]))
                    classes.append((it[1], hdr, ns))
            else:
                name = it[1]
                body = text[text.index('{', it[2]) + 1:it[3] - 1]
                if name == 'std':
                    if not only_template_decls(body):
                        spans.append((it[2], it[3], sorted(std_includes(body))))
                    continue
                inner_spans_before = len(spans)
                visit(it[5], ns + (name,))
                # the namespace shell goes when everything inside was removed
                removed = [s for s in spans[inner_spans_before:]]
                if removed:
                    rest = body
                    for s in sorted(removed, reverse=True):
                        rest = rest[:s[0] - (text.index('{', it[2]) + 1)] + rest[s[1] - (text.index('{', it[2]) + 1):]
                    rest = re.sub(r'//[^\n]*|/\*.*?\*/', '', rest, flags=re.S)
                    rest = re.sub(r'\b(?:class|struct)\s+\w+\s*;', '', rest)
                    if not rest.strip():
                        incs = [i for s in removed for i in s[2]]
                        del spans[inner_spans_before:]
                        spans.append((it[2], it[3], incs))
    visit(items)
    return spans, classes


def apply_plan(text, spans):
    spans = sorted(spans)
    # drop spans nested in others
    clean = []
    for s in spans:
        if clean and s[0] < clean[-1][1]:
            continue
        clean.append(s)
    incs, seen = [], set(i.replace('\\', '/') for i in INC.findall(text))
    for s in clean:
        for i in s[2]:
            key = i.strip('<>')
            if key not in seen:
                seen.add(key)
                incs.append(i if i.startswith('<') else '"%s"' % i)
    out, pos = [], 0
    for k, s in enumerate(clean):
        out.append(text[pos:s[0]])
        if k == 0:
            out.append(''.join('#include %s\n' % i for i in incs))
        pos = s[1]
    out.append(text[pos:])
    return ''.join(out)


def rename_members(text, classes, renames):
    """renames: {cls: {old: new}}. Names mapped identically by all classes rename everywhere; clashes only in the
    bodies of that class's member functions (bare names)."""
    byname = {}
    for cls, mp in renames.items():
        for o, n in mp.items():
            byname.setdefault(o, {}).setdefault(n, []).append(cls)
    for o, targets in byname.items():
        if len(targets) == 1:
            n = next(iter(targets))
            text = re.sub(r'(?<![\w])' + re.escape(o) + r'(?![\w])', n, text)
        else:
            for n, cl in targets.items():
                for cls in cl:
                    text = rename_in_bodies(text, cls, o, n)
    return text


def rename_in_bodies(text, cls, old, new):
    pat = re.compile(r'\b' + re.escape(cls) + r'::~?\w+\s*\([^)]*\)\s*(?:const)?\s*(?::[^{;]*)?\{')
    out, pos = [], 0
    for m in pat.finditer(text):
        if m.start() < pos:
            continue
        end = match_brace(text, m.end() - 1)
        if end < 0:
            break
        body = re.sub(r'(?<![\w.>])' + re.escape(old) + r'(?![\w])', new, text[m.end():end])
        out.append(text[pos:m.end()] + body)
        pos = end
    out.append(text[pos:])
    return ''.join(out)


def check(path):
    p = subprocess.run([sys.executable, str(HERE / 'daocheck.py'), str(path), '--json'], cwd=str(REPO), capture_output=True,
                       text=True, timeout=900, creationflags=CNW)
    t = p.stdout
    try:
        return {r['address']: bool(r['match']) for r in json.loads(t[t.find('['):])}, ''
    except Exception:
        err = [l for l in (t + p.stderr).splitlines() if 'error' in l]
        return None, (err[0].strip() if err else (t + p.stderr)[:200].replace('\n', ' '))


def absorb(rel, dry=False, keep_dir=None):
    path = REPO / rel
    raw = path.read_text(encoding='utf-8', errors='replace')
    crlf = '\r\n' in raw
    text = raw.replace('\r\n', '\n')
    spans, classes = plan(text)
    if not spans:
        return 'skipped', 'no private copy of a class with a real header'
    work = Path(tempfile.mkdtemp(prefix='absorb', dir=str((REPO / 'build').resolve()))).resolve()
    before, err0 = check(path)
    # field renames by offset, per replaced class that has fields in the file
    renames = {}
    for cls, hdr, ns in classes:
        rows, seen, _ = layout_rows(path, cls, work)
        if not seen or not rows:
            continue
        real, ok = real_members(cls, hdr, work)
        if not ok:
            return 'left', 'the header %s does not compile alone (class %s)' % (hdr, cls)
        first = min(real) if real else 0
        mp = {}
        for off, name in rows:
            if re.match(r'^pad\w*$', name) or name.startswith('$'):
                continue
            if off in real:
                if real[off] != name:
                    mp[name] = real[off]
            elif off >= first:
                return 'left', '%s: private field %s at 0x%X does not start a real member' % (cls, name, off)
        renames[cls] = mp
    new = apply_plan(text, spans)
    new = rename_members(new, classes, renames)
    notes = []
    for cls, hdr, ns in classes:
        ht = (INCLUDE / hdr).read_text(encoding='utf-8', errors='replace')
        methods = header_methods(ht, cls)
        if methods:
            new, nn = rewrite_signatures(new, cls, methods)
            notes += nn
    if crlf:
        new = new.replace('\n', '\r\n')
    tmp = (Path(keep_dir) if keep_dir else work) / ('absorbed_' + Path(rel).name)
    tmp.parent.mkdir(parents=True, exist_ok=True)
    tmp.write_text(new, encoding='utf-8', newline='')
    after, err = check(tmp)
    if after is None:
        return 'left', 'compile error: ' + err
    lost = [a for a, m in (before or {}).items() if m and not after.get(a)]
    if lost:
        return 'left', 'function lost its match: ' + ','.join(lost)
    if not dry:
        path.write_text(new, encoding='utf-8', newline='')
    return 'moved', '%d classes: %s' % (len(classes), ','.join(c[0] for c in classes))


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--files')
    ap.add_argument('--all', action='store_true')
    ap.add_argument('--limit', type=int, default=0)
    ap.add_argument('--jobs', type=int, default=6)
    ap.add_argument('--json')
    ap.add_argument('--dry-run', action='store_true')
    ap.add_argument('--keep-dir')
    a = ap.parse_args()
    if a.all:
        files = sorted(p.relative_to(REPO).as_posix() for p in (REPO / 'src').rglob('*.cpp'))
    else:
        files = [l.strip().replace('\\', '/') for l in open(a.files) if l.strip()]
    header_registry()
    if a.all:
        files = [f for f in files if plan((REPO / f).read_text(encoding='utf-8', errors='replace').replace('\r\n', '\n'))[0]]
    if a.limit:
        files = files[:a.limit]

    def one(f):
        try:
            return f, absorb(f, a.dry_run, a.keep_dir)
        except Exception as e:  # noqa
            return f, ('error', repr(e))
    with ThreadPoolExecutor(a.jobs) as ex:
        res = dict(ex.map(one, files))
    for f, (st, why) in res.items():
        print('%-7s %s  %s' % (st, f, why[:160]))
    c = {}
    for st, _ in res.values():
        c[st] = c.get(st, 0) + 1
    print(c)
    if a.json:
        Path(a.json).write_text(json.dumps(res, indent=1))


if __name__ == '__main__':
    main()
