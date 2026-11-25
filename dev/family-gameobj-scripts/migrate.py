"""migrate.py <Class> <header> [--drop A,B] [--also-include h1,h2] files|@list
Replace each file's private definition of <Class> by the include of <header>; iteratively drop every private
definition (class/struct/template, any nesting) of a name the compiler reports as redefined, so the real headers win.
A file is kept changed only if every function MATCHes; else restored. Writes scratch/mig_<Class>.json."""
import sys, re, os, json, subprocess
from concurrent.futures import ThreadPoolExecutor

REPO = os.getcwd()
TPL = r'(?:template\s*<(?:[^<>]|<[^<>]*>)*>\s*)?'


def find_block(text, name, stop, pos=0):
    pat = r'^[ \t]*' + TPL + r'(?:class|struct)\s+(?:__declspec\([^)]*\)\s*)?' + re.escape(name) + r'\b(?:\s*<[^;{]*>)?[^;{]*\{'
    for m in re.finditer(pat, text[pos:], re.M):
        s = m.start() + pos
        if s >= stop:
            break
        depth = 0
        i = m.end() + pos - 1
        while i < len(text):
            c = text[i]
            if c == '{':
                depth += 1
            elif c == '}':
                depth -= 1
                if depth == 0:
                    j = i + 1
                    while j < len(text) and text[j] in ' \t':
                        j += 1
                    if j < len(text) and text[j] == ';':
                        j += 1
                        while j < len(text) and text[j] in ' \t':
                            j += 1
                        if j < len(text) and text[j] == '\n':
                            j += 1
                        return s, j
                    return None
            i += 1
    return None


def find_blocks(text, name, stop):
    out, pos = [], 0
    while True:
        b = find_block(text, name, stop, pos)
        if not b:
            return out
        out.append(b)
        pos = b[1]


MSVC = r'C:\toolchains\msvc8'
_real = {}


def layout(path, cls):
    import tempfile
    env = dict(os.environ, INCLUDE=';'.join([os.path.join(REPO, 'include'), MSVC + r'\VC\INCLUDE', MSVC + r'\SDK\Include']),
               PATH=MSVC + r'\VC\Bin;' + os.environ['PATH'])
    with tempfile.TemporaryDirectory(prefix='lay') as tmp:
        p = subprocess.run([MSVC + r'\VC\Bin\cl.exe', '/nologo', '/c', '/O2', '/GS', '/EHsc', '/GR', '/MT',
                            '-d1reportSingleClassLayout' + cls, '/Fo' + tmp + '\\x.obj', os.path.abspath(path)],
                           env=env, capture_output=True, text=True, errors='replace')
    return p.stdout


def parse_layout(out, direct_only):
    members = {}
    started = False
    for line in out.splitlines():
        if line.startswith('class ') and 'size(' in line:
            started = True
            continue
        if not started:
            continue
        m = re.match(r'^\s*(\d+)\t((?:\| )+)(.*)$', line)
        if not m:
            continue
        depth = m.group(2).count('|')
        rest = m.group(3).strip()
        if rest.startswith('{') or rest.startswith('<') or rest.startswith('+'):
            continue
        name = rest.split()[-1]
        if direct_only and depth != 1:
            continue
        members.setdefault(int(m.group(1)), name)
    return members


def real_layout(cls, header):
    if cls not in _real:
        tmp = os.path.join(REPO, 'scratch', 'real_%s.cpp' % cls)
        open(tmp, 'w').write('#include "%s"\nint x;\n' % header)
        _real[cls] = parse_layout(layout(tmp, cls), False)
    return _real[cls]


def renames(orig_path, cls, header):
    priv = parse_layout(layout(orig_path, cls), True)
    real = real_layout(cls, header)
    names = set(real.values())
    out = {}
    for off, n in priv.items():
        if n.startswith('pad') or n in names:
            continue
        r = real.get(off)
        if r and r != n:
            out[n] = r
    return out


def check(path):
    p = subprocess.run([sys.executable, os.path.join(REPO, 'tools', 'daocheck.py'), path], cwd=REPO, capture_output=True,
                       text=True, errors='replace', creationflags=0x4000 | 0x8000000)
    out = p.stdout + p.stderr
    errs = [l for l in out.splitlines() if re.search(r'error C\d+', l)]
    ok = bool(re.search(r'^MATCH', out, re.M)) and not re.search(r'^(DIFFERS|MISSING|FAIL)', out, re.M) and p.returncode == 0
    return ok, errs, out


ERR_NAMES = [r"error C2011: '([\w:<>, ]+)'", r"error C2371: '([\w:]+)'", r"error C2989: '([\w:]+)'", r"error C2953: '([\w:]+)'",
             r"error C2977: '([\w:]+)'", r"error C2990: '([\w:]+)'", r"error C2504: '([\w:]+)'"]


SUBS = []


def migrate(path, cls, header, drops, extra):
    orig = open(path, 'rb').read()
    raw = orig.decode('utf-8-sig')
    crlf = '\r\n' in raw
    text = raw.replace('\r\n', '\n')
    fn = text.find('// FUNCTION:')
    if fn < 0:
        return 'nofunc', []
    cb = find_blocks(text, cls, fn)
    if not cb:
        return 'noblock', []
    names = {cls}
    names.update(drops)
    for a, b in SUBS:
        text = text[:fn] + re.sub(a, b, text[fn:])
    rn = renames(path, cls, header)
    if rn:
        body = text[fn:]
        for a, b in rn.items():
            body = re.sub(r'\b' + re.escape(a) + r'\b', b, body)
        text = text[:fn] + body
    inc = '#include "%s"\n' % header + ''.join('#include "%s"\n' % h for h in extra)
    last = []
    for rnd in range(10):
        spans = []
        for n in names:
            spans += find_blocks(text, n, fn)
            for m in re.finditer(r'^[ \t]*(?:class|struct)\s+' + re.escape(n) + r'\s*;[ \t]*\n?', text[:fn], re.M):
                spans.append((m.start(), m.end()))
            for m in re.finditer(r'^[ \t]*template\s*<(?:[^<>]|<[^<>]*>)*>\s*(?:class|struct)\s+' + re.escape(n) + r'\s*;[ \t]*\n?', text[:fn], re.M):
                spans.append((m.start(), m.end()))
        # drop overlapping (nested) spans
        spans.sort()
        merged = []
        for s in spans:
            if merged and s[0] < merged[-1][1]:
                if s[1] > merged[-1][1]:
                    merged[-1] = (merged[-1][0], s[1])
                continue
            merged.append(s)
        pos = merged[0][0]
        t = text
        for a, b in sorted(merged, reverse=True):
            t = t[:a] + t[b:]
        t = inc + t
        open(path, 'wb').write((t.replace('\n', '\r\n') if crlf else t).encode())
        ok, errs, out = check(path)
        last = errs
        if ok:
            return 'ok', []
        more = False
        for e in errs:
            for pat in ERR_NAMES:
                m = re.search(pat, e)
                if m:
                    n = m.group(1).split('::')[-1].split('<')[0].strip()
                    if n not in names and find_blocks(text, n, fn):
                        names.add(n)
                        more = True
        if not more:
            break
    open(path, 'wb').write(orig)
    return 'fail', last[:4]


if __name__ == '__main__':
    args = sys.argv[1:]
    cls, header = args[0], args[1]
    drops, extra, files = [], [], []
    i = 2
    while i < len(args):
        if args[i] == '--drop':
            drops = args[i + 1].split(','); i += 2
        elif args[i] == '--sub':
            a, b = args[i + 1].split('=>'); SUBS.append((a, b)); i += 2
        elif args[i] == '--also-include':
            extra = args[i + 1].split(','); i += 2
        elif args[i].startswith('@'):
            files += [l.strip() for l in open(args[i][1:]) if l.strip()]; i += 1
        else:
            files.append(args[i]); i += 1

    def one(f):
        try:
            return f, migrate(f, cls, header, drops, extra)
        except Exception as e:
            return f, ('exc', [str(e)])
    res = {}
    real_layout(cls, header)
    with ThreadPoolExecutor(6) as ex:
        for f, r in ex.map(one, files):
            res[f] = r
    json.dump(res, open('scratch/mig_%s.json' % cls.replace(':', '_'), 'w'), indent=1)
    from collections import Counter
    print(Counter(r[0] for r in res.values()))
