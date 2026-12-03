"""Stand-ins the stand-in check of tools/lint.py (workgraph.DIRTY: std machinery, private class copies) does not see,
counted per file and kind. tools/lint.py --strict fails when a kind's total grows past dev/stand-in-baseline.json;
`tools/lint.py --standin-tsv FILE` lists them for the owners.

  fake overload       a second declaration of a function the exe has once: two decorated names of one qualified
                      name bound to one exe address (tools/link/name_splits.py's 'two declarations' rows); the files
                      of the names fewer files use
  placeholder         a placeholder used as if real: a member access or call to an unkNN / padNN / field_NN / FUN_
                      member, a class or struct named FUN_..., a `void *operator=(void *)`, a call to a Stub:: fold
                      name
  class copy          a class a src/ file defines that is a shared class, the standard library's, or a placeholder
                      name (tools/accept.py's standins rule), in every src/ file, the legacy and leftover ones
                      (0x*.cpp, *_block_*, *_Rest*) too; the Fesl names below are counted there, not here
  Fesl stand-in       a made-up Fesl class name (FeslUnknown_<address>, Fesl<hex digits><Name> such as Fesl43CNode,
                      FeslBase / FeslDerived): distinct names per file, definitions and uses
"""
import json
import re
import sys
from collections import Counter, defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))
sys.path.insert(0, str(ROOT / 'tools' / 'link'))
import accept  # noqa: E402
import classdb  # noqa: E402
import name_splits  # noqa: E402

BASELINE = ROOT / 'dev' / 'stand-in-baseline.json'
KINDS = ('fake overload', 'placeholder', 'class copy', 'Fesl stand-in')

FESL = re.compile(r'\bFesl(?:Unknown_[0-9A-Fa-f]{6,8}|(?=[0-9A-F]*\d)[0-9A-F]{3,}[A-Za-z]\w*|Base|Derived)\b')
PLACEHOLDERS = (
    ('member', re.compile(r'(?:->|\.)\s*(unk_?[0-9A-Fa-f]+|pad_?[0-9A-Fa-f]*|field_?[0-9A-Fa-f]+|FUN_[0-9A-Fa-f]{6,8})\b')),
    ('FUN_ class', re.compile(r'\b(?:class|struct)\s+(\w*FUN_[0-9A-Fa-f]{6,8}\w*)')),
    ('operator=(void *)', re.compile(r'(void\s*\*\s*operator\s*=\s*\(\s*void\s*\*)')),
    ('Stub:: call', re.compile(r'\b(Stub::\w+)\s*\(')),
)


def code_files():
    for base in ('include', 'src'):
        for p in sorted((ROOT / base).rglob('*')):
            if p.suffix.lower() in ('.h', '.hpp', '.cpp', '.c') and not p.relative_to(ROOT).as_posix().startswith(
                    ('include/EASTL/', 'include/EABase/')):
                yield p


def census(splits=name_splits.OUTPUT):
    """{kind: {file: [items]}}. The fake overloads need the measuring link's name_splits.json (None when absent)."""
    out = {k: defaultdict(list) for k in KINDS}
    for p in code_files():
        rel = p.relative_to(ROOT).as_posix()
        text = p.read_text(encoding='utf-8', errors='replace')
        code = classdb.strip(text)
        fesl = sorted(set(FESL.findall(code)))
        out['Fesl stand-in'][rel] += fesl
        for what, rx in PLACEHOLDERS:
            out['placeholder'][rel] += ['%s %s' % (what, m) for m in rx.findall(code)]
        if rel.startswith('src/') and p.suffix.lower() == '.cpp':
            out['class copy'][rel] += [n for n in accept.standins(text) if not FESL.search(n)]
    fake = name_splits.fake_overloads(splits)
    if fake is None:
        out['fake overload'] = None
    else:
        for rel, items in fake.items():
            out['fake overload'][rel] += items
    return {k: ({f: v for f, v in d.items() if v} if d is not None else None) for k, d in out.items()}


def totals(c):
    return {k: (sum(len(v) for v in d.values()) if d is not None else None) for k, d in c.items()}


def gate(c):
    """(ok, message): ok False when a kind's total grew past the baseline, None when there is no baseline."""
    cur = totals(c)
    msg = ', '.join('%s %s' % (k, '?' if v is None else v) for k, v in cur.items())
    if not BASELINE.exists():
        return None, msg + ' (no %s)' % BASELINE.relative_to(ROOT).as_posix()
    base = json.loads(BASELINE.read_text(encoding='utf-8'))
    worse = ['%s %d > %d' % (k, v, base[k]) for k, v in cur.items() if v is not None and k in base and v > base[k]]
    return (False, msg + ': grew: ' + '; '.join(worse)) if worse else (True, msg + ' (baseline %s)' % ', '.join(
        '%d' % base.get(k, 0) for k in KINDS))


def update(c, force=False):
    """Lower the baseline to the current totals (refused when one grew, unless force). Returns the message."""
    cur = totals(c)
    if any(v is None for v in cur.values()):
        return 'not written: a count is unknown (run tools/link/measure_link.py plain first)'
    if BASELINE.exists() and not force:
        base = json.loads(BASELINE.read_text(encoding='utf-8'))
        worse = [k for k, v in cur.items() if k in base and v > base[k]]
        if worse:
            return 'not written: grew: %s (--force to accept)' % ', '.join(worse)
    BASELINE.write_text(json.dumps(cur, indent=1) + '\n', encoding='utf-8')
    return 'written: %s' % json.dumps(cur)


def write_tsv(c, path):
    """kind, file, count, items (one row a file)."""
    lines = ['kind\tfile\tcount\titems']
    for k in KINDS:
        for rel, items in sorted((c.get(k) or {}).items()):
            shown = ', '.join('%s x%d' % (i, n) if n > 1 else i for i, n in Counter(items).most_common())
            lines.append('%s\t%s\t%d\t%s' % (k, rel, len(items), shown))
    Path(path).write_text('\n'.join(lines) + '\n', encoding='utf-8')
    return len(lines) - 1
