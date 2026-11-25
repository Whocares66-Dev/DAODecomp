"""Write dev/worklist.tsv: every function this project has to decompile (tools/next.py's rules: no compiler- or
linker-produced code), with its address, its name and whether it has been decompiled (a matched file in src/).
usage: python tools/worklist.py   (from a master checkout; prints how many are not decompiled yet)"""
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import daodb  # noqa: E402
import next as N  # noqa: E402

done = N.matched()
N.matched = lambda: set()                          # list matched functions too
N.CLAIMS = daodb.REPO / 'build' / 'no-claims'       # and claimed ones
rows = sorted((addr, name) for _, addr, _, _, name in N.candidates(0, 10 ** 9))
out = daodb.REPO / 'dev' / 'worklist.tsv'
with open(out, 'w', encoding='utf-8', newline='\n') as f:
    f.write('address\tname\tdecompiled\n')
    for addr, name in rows:
        f.write('0x%08X\t%s\t%s\n' % (addr, name, 'yes' if addr in done else 'no'))
left = sum(1 for a, _ in rows if a not in done)
print('%d functions, %d decompiled, %d not decompiled yet -> %s' % (len(rows), len(rows) - left, left, out))
