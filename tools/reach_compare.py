"""Before/after check of a candidate branch against master over the whole reach of what it changes.
usage: python reach_compare.py <after-tree> <before-tree> [jobs]   (before-tree must be checked out at the base commit)
Reach = every src file the candidate changes + every src file including (transitively) a header it changes.
Prints LOST <addr> <file> for each function matched before and not after, then a summary; exit 1 if anything is lost."""
import os as _os
_HT = _os.environ.get('DAO_HEADERTOOLS', _os.path.dirname(_os.path.abspath(globals().get('__file__') or 'tools/x.py')))
import json, os, re, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path.insert(0, _HT)
from header_spans import reverse_closure  # noqa: E402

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
