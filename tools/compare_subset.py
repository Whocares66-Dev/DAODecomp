"""Run the header comparison (header_compare.run_compare, what header_gen --compare calls) on a class subset, in-process
(no command-line length limit). Names the census doesn't know are mapped by their last component to a census name seen
in the last full run's ledger, else dropped; retried until the selection is accepted.
usage (from the verify tree): python run_compare_subset.py <classes.txt> <full-run ledger.jsonl>"""
import re, sys
from pathlib import Path

names = [l.strip() for l in open(sys.argv[1]) if l.strip()]
census = set()
with open(sys.argv[2], encoding='utf-8') as f:
    for line in f:
        m = re.search(r'"class":\s*"((?:[^"\\]|\\.)*)"', line)
        if m:
            census.add(m.group(1))
bylast = {}
for c in census:
    bylast.setdefault(c.split('<')[0].split('::')[-1], set()).add(c)
sel = set()
for n in names:
    if n in census:
        sel.add(n)
    else:
        sel |= bylast.get(n.split('::')[-1], set())
sel = {s for s in sel if not s.startswith(('std::', 'stdext::', '.?A'))}
# the units that can see the selected classes: every src file that includes (transitively) a header defining one of
# them, plus every src file naming one of them (private copies)
import os, subprocess  # noqa: E402
short = {s.split('<')[0].split('::')[-1] for s in sel}
DEF = re.compile(r'^\s*(?:template\s*<[^>]*>\s*)?(?:class|struct)\s+(?:__declspec\([^)]*\)\s*)?(\w+)\b[^;]*?\{', re.M)
hdrs = set()
for p in Path('include').rglob('*.h'):
    if short & set(DEF.findall(p.read_text(encoding='utf-8', errors='replace'))):
        hdrs.add(p.as_posix())
sys.path.insert(0, str(Path(__file__).resolve().parent))
_src = open(str(Path(__file__).resolve().parent / 'reach_compare.py'), encoding='utf-8').read().split(
    '\nafter, before = Path')[0]
_rc = {}
exec(compile(_src, 'rc', 'exec'), _rc)  # reach_compare's include closure, without its main part
units = set(_rc['reverse_closure'](Path('.').resolve(), sorted(hdrs)))
pat = re.compile(r'\b(' + '|'.join(sorted(map(re.escape, short), key=len, reverse=True)) + r')\b') if short else None
if pat:
    for p in Path('src').rglob('*.cpp'):
        if pat.search(p.read_text(encoding='utf-8', errors='replace')):
            units.add(p.as_posix())
ulist = Path('build/compare-units.txt').resolve()
ulist.parent.mkdir(parents=True, exist_ok=True)
ulist.write_text('\n'.join(sorted(units)) + '\n', encoding='utf-8')
os.environ['DAO_COMPARE_UNITS'] = str(ulist)
print('%d classes in %d headers; %d of the src units can see them' % (len(sel), len(hdrs), len(units)), flush=True)
sys.path.insert(0, str(Path('tools').resolve()))
import header_gen  # noqa: E402  (sets up the tools path and ROOT)
from header_compare import run_compare  # noqa: E402
out = (header_gen.ROOT / 'build/headergen/compare').resolve()
# keep only the names the census knows, by the tool's own test (run_compare rejects a selection with any other name)
import header_compare as hc  # noqa: E402
from tempfile import TemporaryDirectory  # noqa: E402
with TemporaryDirectory() as tmp:
    ev = hc.Evidence(Path(tmp), header_gen.ROOT)
    facts = hc.census(ev, sel)
known = {s for s in sel if any(hc.canonical(n) == hc.canonical(s) or hc.family(n) == s for n in facts)}
print('census knows %d of %d selected names' % (len(known), len(sel)), flush=True)
sel = known
for attempt in range(8):
    try:
        print('comparing %d classes' % len(sel), flush=True)
        rc = run_compare(out, sel, 8)
        print('done rc', rc)
        break
    except ValueError as e:
        m = re.search(r'Unknown class in selection: (.*)', str(e))
        if not m:
            raise
        bad = {x.strip() for x in m.group(1).split(',')}
        from header_compare import canonical, family  # the tool's own spellings of a name
        before = len(sel)
        sel = {s for s in sel if s not in bad and canonical(s) not in bad and family(s) not in bad}
        print('dropped %d unknown names (%d -> %d)' % (len(bad), before, len(sel)), flush=True)
        if len(sel) == before:
            raise SystemExit('the unknown names did not match the selection: ' + ', '.join(sorted(bad)[:10]))
