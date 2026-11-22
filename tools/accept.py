#!/usr/bin/env python3
"""Finish a claim: on MATCH, file the candidate into src/; otherwise record the give-up for the next agent.

usage: python tools/accept.py <candidate.cpp> --model "Claude Haiku 4.5" --checks 7 [--notes "what decided it"]
       python tools/accept.py <candidate.cpp> --giveup --model ... --checks 12 --notes "what still differs, what you tried"

On MATCH the file goes to src/<Subsystem>/<0xADDR>_<Name>.cpp (one function a file, with its own declarations, so
agents never edit the same file), the claim is released and a line is added to build/attempts.jsonl. A candidate that
does not MATCH is refused unless --giveup is given; then its best code is kept in build/attempts/<addr>.cpp for the next
agent and the claim released.
"""
import argparse
import datetime
import json
import re
import shutil
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import daodb  # noqa: E402

ANNOT = re.compile(r'//\s*FUNCTION:\s*(0x[0-9a-fA-F]+)')


def main(argv=None, *, provenance=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('candidate')
    ap.add_argument('--model', required=True)
    ap.add_argument('--checks', type=int, default=0, help='how many times you ran daocheck')
    ap.add_argument('--notes', default='')
    ap.add_argument('--giveup', action='store_true')
    ap.add_argument('--result', help='a JSON file {"giveup": bool, "checks": N, "notes": "..."} in place of those '
                                     'options (for agents allowed only one fixed command line)')
    a = ap.parse_args(argv)
    if a.result:
        import json as _json
        r = _json.loads(open(a.result, encoding='utf-8').read())
        a.giveup = bool(r.get('giveup', a.giveup))
        a.checks = int(r.get('checks', a.checks) or 0)
        a.notes = str(r.get('notes', a.notes) or '')
    src = Path(a.candidate).resolve()
    addrs = [int(m.group(1), 16) for m in ANNOT.finditer(src.read_text(errors='replace'))]
    if len(addrs) != 1:
        print('the candidate must annotate exactly one function (it has %d)' % len(addrs))
        return 2
    addr = addrs[0]
    p = subprocess.run([sys.executable, str(daodb.REPO / 'tools' / 'daocheck.py'), str(src), '--json'],
                       capture_output=True, text=True)
    try:
        results = json.loads(p.stdout[p.stdout.index('['):])
        res = results[0]
        if provenance and (p.returncode or len(results) != 1 or int(res['address'], 16) != addr):
            res = dict(match=False, score=res.get('score'))
    except (ValueError, IndexError):
        res = dict(match=False, score=None, errors=[p.stdout.strip()[:500]])
    name = daodb.table().get(addr, {}).get('name') or 'FUN_%08X' % addr
    record = dict(address='0x%08X' % addr, name=name, model=a.model, checks=a.checks, notes=a.notes,
                  result='match' if res.get('match') else 'giveup', score=res.get('score'),
                  when=datetime.datetime.now().isoformat(timespec='seconds'))
    if provenance:
        record.update({k: provenance[k] for k in ('host', 'vm_event', 'when')})
    if res.get('match'):
        sub = daodb.subsystem(addr).replace(':', '_')
        safe = re.sub(r'[^A-Za-z0-9_]+', '_', daodb.strip_templates(name)).strip('_')[:80]
        dest = daodb.REPO / 'src' / sub / ('0x%08X_%s.cpp' % (addr, safe))
        dest.parent.mkdir(parents=True, exist_ok=True)
        if provenance:
            from cloud.worker_host import atomic
            atomic(dest, src.read_bytes())
        else:
            shutil.copyfile(src, dest)
        record['file'] = dest.relative_to(daodb.REPO).as_posix()
        print('MATCH: filed as %s' % record['file'])
    elif a.giveup:
        keep = daodb.REPO / 'build' / 'attempts' / ('0x%08X.cpp' % addr)
        keep.parent.mkdir(parents=True, exist_ok=True)
        old = None
        if keep.exists():
            m = re.search(r'score (\d+)', keep.read_text(errors='replace').split('\n', 1)[0])
            old = int(m.group(1)) if m else None
        score, code = res.get('score'), src
        try:  # the agent's own best of this run (tools/daocheck.py keeps it), when better than where it ended
            mine = json.loads(src.with_name('best.json').read_text())['score']
            if src.with_name('best.cpp').exists() and (score is None or mine < score):
                score, code = mine, src.with_name('best.cpp')
                print('filing best.cpp (score %s), better than the candidate (score %s)' % (mine, res.get('score')))
        except (OSError, ValueError, KeyError):
            pass
        record['score'] = score
        if score is not None and (old is None or score < old):
            keep.write_text('// best attempt, score %s (0 = match), %s: %s\n' % (score, a.model, a.notes.replace('\n', ' '))
                            + code.read_text(errors='replace'))
        print('recorded the give-up (score %s)' % res.get('score'))
    else:
        print('not a MATCH (score %s): keep working, or pass --giveup with notes' % res.get('score'))
        return 1
    import jsonlog
    jsonlog.append(daodb.REPO / 'build' / 'attempts.jsonl', json.dumps(record))
    if not provenance:  # a batch owns its claim until every terminal artifact is durable
        (daodb.REPO / 'build' / 'claims' / ('0x%08X' % addr)).unlink(missing_ok=True)
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
