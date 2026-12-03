"""Name consistency across the whole program: one exe address, one name.

daocheck compares each function with address fields set aside and binds every reference to the exe address the
original holds there (its learned bindings); the measuring link then renames each bound reference to __dao_<address>.
Two different declarations of one thing therefore both pass there: a global declared with different types or names in
two files, a call to a wrongly named function, a stand-in struct or table cast. In a real link they are two symbols:
two copies of a variable, or a call to another function. This check finds them in the measuring link's own bindings.

For every exe address our objects reference or define, the distinct decorated names used for it (each object's learned
bindings and the measuring link's bindings for its references, and the annotated definitions) are collected:

  several names     more than one name for one address, unless the evidence says the exe holds one thing under several
                    names:
                    - code the linker folded (/OPT:ICF): every name is the address library's name there or one of
                      the functions folds.csv lists for it (template arguments aside: instances of one template), or
                      the library names the code Stub::, or the exe's vftables put it in several slots, or our
                      definitions of every name are identical as the linker compares them (Bodies). Never two
                      declarations of one function (the same qualified name, different parameter or return types);
                    - pooled read-only constants (/GF string literals ??_C@, __real@, __xmm@, $SG, identical
                      vbtables ??_8) and a function's exception tables (their function's address is checked);
                    - writable data (.data, .bss, .tls) is never legitimate under two names.
  undefined name    a name bound to the address that no object of ours and no library defines, while another name for
                    the same address is defined: in a real link the reference reaches the exe's copy, not ours.
  several addresses a writable variable's name bound to more than one exe address: one variable of ours stands for
                    several of the exe's (a per-unit static in the original, or a template static of the wrong type).

Output: build/link/plain/name_splits.json ({'count', 'by_kind', 'rows'}), written by tools/link/measure_link.py.
`python tools/link/name_splits.py --check` compares the count with dev/name-splits-baseline.json (exit 1 when it
grew); `--update` lowers the baseline to the current count (refused when the count grew, unless --force);
`--tsv FILE` writes the rows as a table.
"""
import argparse
import json
import re
import sys
from collections import Counter, defaultdict
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parent.parent
sys.path.insert(0, str(HERE.parent))
sys.path.insert(0, str(HERE))
import daodb  # noqa: E402

BASELINE = ROOT / 'dev' / 'name-splits-baseline.json'
OUTPUT = ROOT / 'build' / 'link' / 'plain' / 'name_splits.json'
POOLED = re.compile(r'\?\?_C@|\?\?_8|__real@|__xmm@|\$SG')
EH = re.compile(r'_{0,2}(?:ehfuncinfo|unwindtable|tryblocktable|catchsym|ehhandler|unwindfunclet|catch)\$')
WRITABLE = ('.data', '.tls', '.bss')


def qualified(sym):
    """The qualified name with template arguments, without parameters or return type: two decorated names with the
    same qualified name are two declarations of one function or variable."""
    if sym.startswith('?'):
        import linklib as L
        return L.undecorate(sym) or sym
    return sym


def _key(name):
    return daodb.strip_templates(daodb._norm(name)).split('::')[-2:]


def collect(learned, binds, defined_annotated, external):
    """{address: {name: set of files}} and {name: set of addresses}.
    learned: {src: {name: '0x..'}} (daocheck's bindings, kept only for the object's external names: a static symbol is
    per unit); binds: {src: {name: '0x..'}} (the measuring link's bindings of the object's references);
    defined_annotated: {src: {name: '0x..'}} (annotated functions and bound globals the object defines);
    external: {src: set of the object's external names}."""
    uses = defaultdict(lambda: defaultdict(set))
    for table, own in ((learned, True), (binds, False), (defined_annotated, False)):
        for src, b in table.items():
            ext = external.get(src, ())
            for name, addr in b.items():
                if own and name not in ext:
                    continue
                uses[int(addr, 16)][name].add(src)
    return uses


class Bodies:
    """Our definitions of code, compared as /OPT:ICF compares them: the same bytes, and relocations at the same places
    reaching the same targets. Two targets agree when they are one name, a label at one offset in the function, the
    function's own exception tables, or names bound to a common exe address (by the object's bindings or any object's);
    two names not both bound agree when they differ only in template arguments (instances that fold in turn)."""

    def __init__(self, objdir, defining, bindings, addresses):
        """defining: {name: [src defining it]}; bindings: {src: {name: '0x..'}} (every binding the object has);
        addresses: {name: set of exe addresses} over all objects."""
        self.objdir, self.defining, self.bindings, self.addresses = objdir, defining, bindings, addresses
        self.coffs, self.memo = {}, {}

    def coff(self, src):
        if src not in self.coffs:
            from coff import Coff
            try:
                self.coffs[src] = Coff(self.objdir / (src + '.obj'))
            except (OSError, ValueError):
                self.coffs[src] = None
        return self.coffs[src]

    def body(self, name):
        """(bytes, [(offset, type, target)]) of the first object's definition, or None."""
        if name in self.memo:
            return self.memo[name]
        out = None
        for src in self.defining.get(name, ())[:1]:
            c = self.coff(src)
            s = c and c.defined(name)
            if not s:
                continue
            sec = c.sections[s['section']]
            lo = s['value']
            later = [x['value'] for x in c.section_symbols(sec['index']) if x['type'] == 0x20 and x['value'] > lo]
            hi = min(later) if later else len(sec['data'])
            bind = self.bindings.get(src, {})
            rel = []
            for off, index, typ in sec['relocs']:
                if not lo <= off < hi:
                    continue
                t = c.symbols[index]
                n = t['name']
                if t['section'] == sec['index'] and t['storage'] in (3, 6):
                    target = ('label', t['value'] - lo)
                elif EH.match(n):
                    target = ('eh', EH.match(n).group(0))
                elif t['storage'] == 3 and t['section'] > 0:
                    target = ('data', c.sections[t['section']]['data'])
                else:
                    at = set(self.addresses.get(n, ()))
                    if n in bind:
                        at.add(int(bind[n], 16))
                    target = ('name', n, frozenset(at))
                rel.append((off - lo, typ, target))
            out = (sec['data'][lo:hi], rel)
        self.memo[name] = out
        return out

    @staticmethod
    def agree(x, y):
        if x == y:
            return True
        if x[0] != 'name' or y[0] != 'name':
            return False
        if x[2] and y[2]:
            return bool(x[2] & y[2])
        return daodb.strip_templates(qualified(x[1])) == daodb.strip_templates(qualified(y[1]))

    def alike(self, a, b):
        if a is None or b is None or a[0] != b[0] or len(a[1]) != len(b[1]):
            return False
        return all(o1 == o2 and t1 == t2 and self.agree(x, y) for (o1, t1, x), (o2, t2, y) in zip(a[1], b[1]))

    def odd(self, names):
        """The names whose definition differs from the largest set of mutually identical ones (or has none)."""
        classes = []
        for n in names:
            b = self.body(n)
            if b is None:
                continue
            for c in classes:
                if self.alike(c[0], b):
                    c[1].append(n)
                    break
            else:
                classes.append((b, [n]))
        best = max((c[1] for c in classes), key=len, default=[])
        return [n for n in names if n not in best]


def code_fold(addr, names, bodies):
    """None when the names are one exe function folded under several names by evidence, else why not."""
    if len({qualified(n) for n in names}) < len(names):
        dup = Counter(qualified(n) for n in names).most_common(1)[0][0]
        return 'two declarations of %s' % dup
    row = daodb.table().get(addr) or {}
    if (row.get('name') or '').startswith('Stub::'):
        return None
    if addr in daodb._multi_slot():
        return None
    if row.get('name'):
        # the address library's name, and the other functions folded there (folds.csv): each name must be one of
        # them (template arguments aside: instances of one template the linker folded)
        keys = [_key(t) for t in [row['name']] + daodb.folds().get(row.get('id'), [])]
        odd = [n for n in names if _key(daodb.demangle(n) or n) not in keys]
        if not odd:
            return None
        if len(keys) > 1:
            return 'not a folded name (folds.csv): %s' % ', '.join(sorted(odd))
    if bodies is None:
        return 'no evidence of a fold'
    odd = bodies.odd(sorted(names))
    if not odd:
        return None
    return 'no evidence of a fold: %s' % ('; '.join(
        '%s %s' % (n, 'differs' if bodies.body(n) else 'not defined') for n in odd))


def check(uses, defined, section_of, bodies=None):
    """The rows: one per address with several names or an undefined name, one per writable name at several addresses.
    defined: every name an object of ours or a linked library defines; bodies: a Bodies (our code compared as the
    linker's identical-code folding compares it), or None."""
    rows = []
    by_name = defaultdict(set)
    for addr, names in uses.items():
        for n in names:
            by_name[n].add(addr)
    for addr in sorted(uses):
        names = uses[addr]
        if len(names) < 2:
            continue
        sec = section_of(addr)
        kind = 'code' if sec == '.text' else 'writable data' if sec in WRITABLE else 'const data'
        problems = []
        plain = [n for n in names if not EH.match(n)]
        if kind == 'writable data':
            problems.append('several names for one variable')
        elif len(plain) > 1 and not all(POOLED.match(n) for n in plain):
            why = code_fold(addr, plain, bodies) if kind == 'code' else 'several names for one constant'
            if why:
                problems.append(why)
        undefined = sorted(n for n in names if n not in defined)
        if undefined and len(undefined) < len(names):
            problems.append('undefined: %s' % ' '.join(undefined))
        if problems:
            rows.append(dict(address='0x%08X' % addr, kind=kind, section=sec, problems=problems,
                             exe_name=(daodb.table().get(addr) or {}).get('name') or '',
                             names={n: sorted(f) for n, f in sorted(names.items())},
                             defined=sorted(n for n in names if n in defined)))
    for name, addrs in sorted(by_name.items()):
        if len(addrs) < 2 or POOLED.match(name) or EH.match(name):
            continue
        if all(section_of(a) in WRITABLE for a in addrs):
            files = set()
            for a in addrs:
                files |= uses[a][name]
            rows.append(dict(address=' '.join('0x%08X' % a for a in sorted(addrs)), kind='writable data',
                             section=section_of(min(addrs)), problems=['one name at %d addresses' % len(addrs)],
                             exe_name=' | '.join((daodb.table().get(a) or {}).get('name') or '?' for a in sorted(addrs)),
                             names={name: sorted(files)}, defined=[name] if name in defined else []))
    return rows


def summarize(rows):
    """{'count', 'by_kind'}: by_kind counts rows per kind and per problem class."""
    by = Counter()
    for r in rows:
        by[r['kind']] += 1
        for p in r['problems']:
            cls = 'undefined name' if p.startswith('undefined') else 'several addresses' if p.startswith('one name') \
                else 'several names'
            by['%s: %s' % (r['kind'], cls)] += 1
    return dict(count=len(rows), by_kind=dict(sorted(by.items())))


def analyze(srcs, defined_by_src, refs_by_src, learned, binds, annotated, libsyms, section_of, objdir):
    """The rows for one set of plain objects (objdir/<src>.obj): defined_by_src / refs_by_src are each object's
    external definitions and references, learned / binds / annotated as in collect()."""
    external = {s: defined_by_src[s] | refs_by_src[s] for s in srcs}
    uses = collect(learned, binds, annotated, external)
    defining = defaultdict(list)
    for s in srcs:
        for n in defined_by_src[s]:
            defining[n].append(s)
    bindings = {s: dict(learned.get(s, {}), **binds.get(s, {}), **annotated.get(s, {})) for s in srcs}
    addresses = defaultdict(set)
    for addr, names in uses.items():
        for n in names:
            addresses[n].add(addr)
    defined = set(defining) | libsyms
    return check(uses, defined, section_of, Bodies(objdir, defining, bindings, addresses))


def run(ctx, section_of, outdir, partial=False):
    """The measuring link's check (tools/link/measure_link.py prepare's ctx). Writes outdir/name_splits.json; returns
    the summary."""
    syms, srcs = ctx['syms'], ctx['srcs']
    rows = analyze(srcs, {s: syms[s].defined for s in srcs}, {s: syms[s].refs for s in srcs}, ctx['learned'],
                   ctx['binds_by_src'], ctx['annotated_by_src'], ctx['libsyms'], section_of, ctx['objdir'])
    out = summarize(rows)
    out['partial'] = partial
    out['rows'] = rows
    (outdir / 'name_splits.json').write_text(json.dumps(out, indent=0), encoding='utf-8')
    return out


def write_tsv(rows, path):
    with open(path, 'w', encoding='utf-8', newline='') as f:
        f.write('address\tkind\tproblem\texe_name\tname\tdefined\tfiles\n')
        for r in rows:
            for n, files in r['names'].items():
                f.write('%s\t%s\t%s\t%s\t%s\t%s\t%s\n' % (
                    r['address'], r['kind'], '; '.join(r['problems']), r['exe_name'], n,
                    'yes' if n in r['defined'] else 'no', ' '.join(files)))


def gate(path=OUTPUT):
    """(ok, message): the current count against the committed baseline. ok None when there is no current count."""
    if not path.exists():
        return None, 'no %s: run tools/link/measure_link.py plain' % path.relative_to(ROOT)
    cur = json.loads(path.read_text(encoding='utf-8'))
    if cur.get('partial'):
        return None, 'name_splits.json is from a partial link (--only)'
    base = json.loads(BASELINE.read_text(encoding='utf-8'))['count'] if BASELINE.exists() else None
    if base is None:
        return False, 'no baseline %s' % BASELINE.relative_to(ROOT)
    if cur['count'] > base:
        return False, 'name splits %d > baseline %d (build/link/plain/name_splits.json lists them)' % (cur['count'], base)
    return True, 'name splits %d (baseline %d)' % (cur['count'], base)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--check', action='store_true', help='compare with the baseline; exit 1 when the count grew')
    ap.add_argument('--update', action='store_true', help='set the baseline to the current count')
    ap.add_argument('--force', action='store_true', help='with --update: also when the count grew')
    ap.add_argument('--tsv', help='write the rows to this file')
    a = ap.parse_args()
    if not OUTPUT.exists():
        raise SystemExit('no %s: run tools/link/measure_link.py plain' % OUTPUT)
    cur = json.loads(OUTPUT.read_text(encoding='utf-8'))
    print('name_splits %d %s' % (cur['count'], json.dumps(cur['by_kind'])))
    if a.tsv:
        write_tsv(cur['rows'], a.tsv)
    ok, msg = gate()
    if a.update:
        if cur.get('partial'):
            raise SystemExit('refused: a partial link (--only)')
        if ok is False and BASELINE.exists() and not a.force:
            raise SystemExit('refused: %s' % msg)
        BASELINE.write_text(json.dumps(dict(count=cur['count'], by_kind=cur['by_kind']), indent=1) + '\n',
                            encoding='utf-8')
        print('baseline %d written' % cur['count'])
        return
    if a.check:
        print(msg)
        sys.exit(1 if ok is False else 0)


if __name__ == '__main__':
    main()
