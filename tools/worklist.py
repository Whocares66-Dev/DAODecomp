"""Build dev/worklist.tsv: the functions this project has to decompile, one row each, with their status.
Source: tools/next.py's rules against master's src/ (build/rev-wt), claims ignored, plus each function's history in
build/attempts.jsonl. Status: open (never tried), tried (given up; best score), matched (in src/ on master).
usage: python tools/worklist.py <master-tree> dev/worklist.tsv"""
import json, re, sys
from pathlib import Path

tree, out = Path(sys.argv[1]), Path(sys.argv[2])
MAIN = Path(r'C:\project\DAODecomp')
sys.path.insert(0, str(tree / 'tools'))
import daodb  # noqa: E402
import next as N  # noqa: E402

done = N.matched()
daodb.REPO = MAIN
N.FAILED = MAIN / 'build' / 'attempts.jsonl'
N.CLAIMS = MAIN / 'build' / 'no-claims'      # ignore claims: the checklist lists everything
N.matched = lambda: set()                    # keep matched functions in the list, marked matched
best, tries = {}, {}
for line in open(N.FAILED, encoding='utf-8', errors='replace'):
    try:
        r = json.loads(line)
    except ValueError:
        continue
    a = r.get('address')
    if not (isinstance(a, str) and a.startswith('0x')):
        continue
    a = int(a, 16)
    tries[a] = tries.get(a, 0) + 1
    s = r.get('score')
    if isinstance(s, int) and (a not in best or s < best[a]):
        best[a] = s
rows = sorted(N.candidates(0, 10 ** 9), key=lambda r: r[0])
with open(out, 'w', encoding='utf-8', newline='\n') as f:
    f.write('# The functions DAODecomp has to decompile (tools/next.py rules: no compiler- or linker-produced code), easiest\n'
            '# first. status: matched (in src/), tried (attempts so far, best score; 0 = match), open (never tried).\n'
            '# Regenerate: python tools/worklist.py . dev/worklist.tsv (from a master checkout)\n')
    f.write('address\tsize\tsubsystem\tname\tstatus\tattempts\tbest\n')
    for cost, addr, size, sub, name in rows:
        st = 'matched' if addr in done else ('tried' if addr in tries else 'open')
        f.write('0x%08X\t%d\t%s\t%s\t%s\t%d\t%s\n' % (addr, size, sub, name, st, tries.get(addr, 0),
                                                       '' if addr not in best else best[addr]))
import collections
c = collections.Counter('matched' if a in done else ('tried' if a in tries else 'open') for _, a, *_ in rows)
eng = collections.Counter(('engine' if not s.startswith('ThirdParty') else 'third-party', 'matched' if a in done else
                           ('tried' if a in tries else 'open')) for _, a, _, s, _ in rows)
print(len(rows), 'functions:', dict(c))
print(dict(eng))
