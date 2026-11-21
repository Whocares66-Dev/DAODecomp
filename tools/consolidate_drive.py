#!/usr/bin/env python3
"""The consolidation pipeline: complete classes into verified class files, then GPT agents for what the script
cannot settle.

usage: python tools/consolidate_drive.py script [--limit N]      the script pass (no model): every complete class in
                                                                  hierarchy order, consolidated where it verifies
       python tools/consolidate_drive.py status                  what the log says so far

Script pass: `tools/hierarchy.py --order` lists complete classes, bases before derived classes. For each one with
matched functions, `tools/consolidate_class.py <Class>` builds its header and class .cpp and runs the 4-part class
check (functions, vftables, RTTI, size); only on a full pass does it replace the class's function files (staged in
git; the decompilation pipeline's next commit carries it). A class that fails is left as it is, with its draft and
classcheck.json under build/consolidate/<Class>/, for the agent pass. One line per class in
build/consolidate/log.jsonl. Sequential, since the tool stages files in git while the pipeline commits too.
"""
import argparse
import collections
import datetime
import json
import subprocess
import sys
import time
from pathlib import Path

REPO = Path(__file__).resolve().parent.parent
LOG = REPO / 'build' / 'consolidate' / 'log.jsonl'
LOW = getattr(subprocess, 'BELOW_NORMAL_PRIORITY_CLASS', 0)


def done_classes():
    out = {}
    if LOG.exists():
        for l in LOG.read_text(encoding='utf-8').splitlines():
            try:
                r = json.loads(l)
                out[r['class']] = r
            except (ValueError, KeyError):
                pass
    return out


def safe_dir(cls):
    return cls.replace('::', '__').replace('<', '_').replace('>', '_').replace(',', '_').replace(' ', '')


def one(cls):
    for attempt in range(3):
        t0 = time.time()
        r = subprocess.run([sys.executable, str(REPO / 'tools' / 'consolidate_class.py'), cls], cwd=REPO,
                           capture_output=True, text=True, timeout=1800, creationflags=LOW)
        out = (r.stdout + r.stderr).strip()
        if 'index.lock' in out and attempt < 2:
            time.sleep(10)  # the pipeline is committing: try again
            continue
        rep = {}
        p = REPO / 'build' / 'consolidate' / safe_dir(cls) / 'classcheck.json'
        try:
            rep = json.loads(p.read_text(encoding='utf-8'))
        except (OSError, ValueError):
            pass
        funcs = rep.get('functions') or {}
        return dict(cls=cls, status='replaced' if r.returncode == 0 else 'failed',
                    verified=bool(rep.get('verified')), compile=(rep.get('compile') or {}).get('status'),
                    functions=funcs.get('status') if isinstance(funcs, dict) else str(funcs)[:40],
                    summary=out.splitlines()[0][:200] if out else '', seconds=round(time.time() - t0))
    return dict(cls=cls, status='failed', summary='git index locked three times')


def script_pass(limit=None):
    order = subprocess.run([sys.executable, str(REPO / 'tools' / 'hierarchy.py'), '--order'], cwd=REPO,
                           capture_output=True, text=True, timeout=1800).stdout.splitlines()
    seen = done_classes()
    # real classes only: a vftable, a base, or a known layout (a namespace of free functions is not a class)
    sys.path.insert(0, str(REPO / 'tools'))
    import daodb
    h = json.loads((REPO / 'build' / 'out' / 'hierarchy.json').read_text(encoding='utf-8'))
    layouts = set(daodb.structs())
    def is_class(c):
        e = h.get(c) or {}
        return bool(e.get('vftables') or e.get('bases') or c in layouts)
    todo = [c.strip() for c in order if c.strip() and not c.startswith(('.?', '?')) and c.strip() not in seen
            and is_class(c.strip())]
    if limit:
        todo = todo[:limit]
    print('%d classes to try' % len(todo), flush=True)
    LOG.parent.mkdir(parents=True, exist_ok=True)
    n = collections.Counter()
    for cls in todo:
        rec = one(cls)
        rec = dict(**{'class': rec.pop('cls')}, **rec, when=datetime.datetime.now().isoformat(timespec='seconds'))
        with open(LOG, 'a', encoding='utf-8') as f:
            f.write(json.dumps(rec) + '\n')
        n[rec['status']] += 1
        print('%-8s %-50s %s' % (rec['status'], rec['class'][:50], rec.get('summary', '')[:90]), flush=True)
    print(dict(n))


def status():
    rs = list(done_classes().values())
    c = collections.Counter(r['status'] for r in rs)
    why = collections.Counter('compile' if r.get('compile') not in ('pass', None) else 'checks' for r in rs
                              if r['status'] == 'failed')
    print('%d classes tried: %s; failures: %s' % (len(rs), dict(c), dict(why)))


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('mode', choices=['script', 'status'])
    ap.add_argument('--limit', type=int)
    a = ap.parse_args()
    if a.mode == 'script':
        script_pass(a.limit)
    else:
        status()


if __name__ == '__main__':
    raise SystemExit(main())
