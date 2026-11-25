"""Before/after check of a candidate branch against master over the whole reach of what it changes.
usage: python reach_compare.py <after-tree> <before-tree> [jobs]   (before-tree must be checked out at the base commit)
Reach = every src file the candidate changes + every src file including (transitively) a header it changes.
Prints LOST <addr> <file> for each function matched before and not after, then a summary; exit 1 if anything is lost."""
import os as _os
_HT = _os.environ.get('DAO_HEADERTOOLS', _os.path.dirname(_os.path.abspath(globals().get('__file__') or 'tools/x.py')))
import json, os, re, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

INC = re.compile(r'^[ \t]*#[ \t]*include[ \t]*"([^"]+)"', re.M)


def reverse_closure(tree, changed_headers):
    """src files that include (transitively) any of the changed headers, by include name."""
    base = {os.path.basename(h) for h in changed_headers}
    includers = {}
    for root in ('include', 'src'):
        for dp, _, fs in os.walk(tree / root):
            for f in fs:
                if f.endswith(('.h', '.inl', '.cpp')):
                    p = os.path.join(dp, f)
                    rel = os.path.relpath(p, tree).replace(os.sep, '/')
                    try:
                        incs = INC.findall(open(p, encoding='utf-8', errors='replace').read())
                    except OSError:
                        continue
                    for i in incs:
                        includers.setdefault(os.path.basename(i.replace('\\', '/')), set()).add(rel)
    todo, seen, hit = list(base), set(base), set()
    while todo:
        b = todo.pop()
        for rel in includers.get(b, ()):
            if rel.startswith('src/'):
                hit.add(rel)
            else:
                nb = os.path.basename(rel)
                if nb not in seen:
                    seen.add(nb)
                    todo.append(nb)
    return hit

after, before = Path(sys.argv[1]).resolve(), Path(sys.argv[2]).resolve()
jobs = int(sys.argv[3]) if len(sys.argv) > 3 else 12
base = subprocess.run(['git', 'rev-parse', 'HEAD'], cwd=before, capture_output=True, text=True).stdout.strip()
changed = subprocess.run(['git', 'diff', '--name-only', base, 'HEAD'], cwd=after, capture_output=True, text=True).stdout.split()
files = sorted({f for f in changed if f.startswith('src/') and f.endswith('.cpp') and (after / f).exists()}
               | reverse_closure(after, [f for f in changed if f.startswith('include/')]))


def ck(tree, f):
    if not (tree / f).exists():
        return None
    r = subprocess.run([sys.executable, 'tools/daocheck.py', f, '--json'], cwd=tree, capture_output=True, text=True,
                       errors='replace', creationflags=0x08000000 | 0x00004000)
    try:
        return {x['address'] for x in json.loads(r.stdout[r.stdout.index('['):]) if x.get('match')}
    except ValueError:
        return set()


with ThreadPoolExecutor(jobs) as ex:
    b = dict(zip(files, ex.map(lambda f: ck(before, f), files)))
    a = dict(zip(files, ex.map(lambda f: ck(after, f), files)))
lost = gained = 0
for f in files:
    bb, aa = b[f] or set(), a[f] or set()
    for x in sorted(bb - aa):
        print('LOST', x, f); lost += 1
    gained += len(aa - bb)
print('reach %d files: lost %d, gained %d' % (len(files), lost, gained))
sys.exit(1 if lost else 0)
