"""Run daocheck over src/ with and without the STL overlay and compare per function.

  python tools/stl_measure.py run  off|on [--jobs 14] [--sample N] [--seed S] [--files LISTFILE]
  python tools/stl_measure.py diff [--show N]

Results go to build/stl-measure/<off|on>.jsonl (one line per file: path, [function results]); a run resumes where it
stopped. The sample is the same for both sides (seeded). A function counts as matched when daocheck says match.
"""
import argparse
import json
import os
import random
import subprocess
import sys
import time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

REPO = Path(__file__).resolve().parent.parent
OUT = REPO / 'build' / 'stl-measure'


def files(a):
    if a.files:
        return [REPO / l.strip() if not Path(l.strip()).is_absolute() else Path(l.strip())
                for l in Path(a.files).read_text().splitlines() if l.strip()]
    fs = sorted((REPO / 'src').rglob('*.cpp'))
    if a.sample:
        random.Random(a.seed).shuffle(fs)
        fs = sorted(fs[:a.sample])
    return fs


def check(args):
    side, p = args
    env = dict(os.environ, DAO_STL_OVERLAY='off' if side == 'off' else 'on')
    flags = 0x08000000 | 0x00004000  # CREATE_NO_WINDOW | BELOW_NORMAL_PRIORITY_CLASS
    try:
        r = subprocess.run([sys.executable, str(REPO / 'tools' / 'daocheck.py'), str(p), '--json'], env=env,
                           capture_output=True, text=True, creationflags=flags, stdin=subprocess.DEVNULL, timeout=900)
        res = json.loads(r.stdout[r.stdout.index('['):])
        res = [dict(address=x.get('address'), match=bool(x.get('match')), score=x.get('score'), size=x.get('size'),
                    err=(x.get('errors') or [''])[0][:200]) for x in res]
    except Exception as e:  # keep going; the file is recorded as failed
        res = [dict(address='?', match=False, score=None, size=0, err='harness: %s' % str(e)[:150])]
    return p, res


def run(a):
    OUT.mkdir(parents=True, exist_ok=True)
    dest = OUT / (a.side + '.jsonl')
    done = set()
    if dest.exists():
        done = {json.loads(l)['file'] for l in dest.read_text().splitlines() if l.strip()}
    todo = [p for p in files(a) if p.relative_to(REPO).as_posix() not in done]
    print('%s: %d files to do (%d done)' % (a.side, len(todo), len(done)), flush=True)
    t0 = time.time()
    with ThreadPoolExecutor(a.jobs) as ex, dest.open('a') as f:
        for n, (p, res) in enumerate(ex.map(check, [(a.side, p) for p in todo]), 1):
            f.write(json.dumps(dict(file=p.relative_to(REPO).as_posix(), res=res)) + '\n')
            f.flush()
            if n % 100 == 0:
                print('%d/%d  %.0f s' % (n, len(todo), time.time() - t0), flush=True)


def load(side):
    d = {}
    p = OUT / (side + '.jsonl')
    for l in p.read_text().splitlines():
        if l.strip():
            j = json.loads(l)
            d[j['file']] = {r['address']: r for r in j['res']}
    return d


def diff(a):
    off, on = load('off'), load('on')
    common = sorted(set(off) & set(on))
    gained, lost, same, both_bad = [], [], 0, 0
    for f in common:
        for addr in sorted(set(off[f]) | set(on[f])):
            x, y = off[f].get(addr), on[f].get(addr)
            xm, ym = bool(x and x['match']), bool(y and y['match'])
            if xm and ym:
                same += 1
            elif ym:
                gained.append((f, addr, x))
            elif xm:
                lost.append((f, addr, y))
            else:
                both_bad += 1
    print('files %d: both match %d, gained %d, lost %d, neither %d' % (len(common), same, len(gained), len(lost), both_bad))
    for tag, rows in (('GAINED', gained), ('LOST', lost)):
        for f, addr, r in rows[:a.show]:
            print('%s %s %s %s' % (tag, addr, f, (r or {}).get('err', '')))
    Path(OUT / 'diff.json').write_text(json.dumps(dict(gained=gained, lost=lost), indent=1))


if __name__ == '__main__':
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest='cmd', required=True)
    r = sub.add_parser('run')
    r.add_argument('side', choices=('off', 'on'))
    r.add_argument('--jobs', type=int, default=14)
    r.add_argument('--sample', type=int, default=0)
    r.add_argument('--seed', type=int, default=1)
    r.add_argument('--files')
    d = sub.add_parser('diff')
    d.add_argument('--show', type=int, default=50)
    a = ap.parse_args()
    run(a) if a.cmd == 'run' else diff(a)
