"""Done-criterion 5: every class or namespace the address library names (owner of a Class::method function) that
include/ doesn't define, by qualified name (header_spans.class_spans; namespaces by their own spans).
usage: python tools/missing_owners.py [out.tsv]   rows: scope (engine/third), owner, function count, has RTTI"""
import collections, csv, re, sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import daodb  # noqa: E402
import header_spans  # noqa: E402

defined = set()
for p in Path('include').rglob('*.h'):
    text = header_spans.classdb.strip(p.read_text(encoding='utf-8', errors='replace'))
    # every class/struct/union/namespace scope by its exact qualified name (header_spans.HEADER_OPEN finds the openings)
    opens = {m.end() - 1: m for m in header_spans.HEADER_OPEN.finditer(text)}
    stack = []
    for i, ch in enumerate(text):
        if ch == '{':
            m = opens.get(i)
            if m:
                name = '::'.join([n for n in stack if n] + [m.group(2)])
                defined.add(name)
                stack.append(m.group(2))
            else:
                stack.append(None)
        elif ch == '}' and stack:
            stack.pop()
sub = {r['id']: r['subsystem'] for r in csv.DictReader(open(daodb.ADDRLIB / 'data' / 'subsystems.csv', encoding='utf-8', errors='replace'))}
exe = open(daodb.EXE, 'rb').read()
owners = collections.Counter(); scope = {}
for r in csv.reader(open(daodb.ADDRLIB / 'data' / 'addresses.csv', encoding='utf-8', errors='replace')):
    if len(r) > 4 and r[1] == 'function' and r[4].startswith('0x') and '::' in r[2]:
        n = r[2]
        while '<' in n:
            n2 = re.sub(r'<[^<>]*>', '', n)
            if n2 == n:
                break
            n = n2
        n = re.sub(r'\(.*', '', n)
        if n.startswith(('`', 'std::', 'stdext::', 'Stub::', 'FUN_')) or '`' in n:
            continue
        o = n.rsplit('::', 1)[0]
        if not re.match(r'^[A-Za-z_][\w:]*$', o):
            continue
        owners[o] += 1
        s = sub.get(r[0], '?')
        scope[o] = 'third' if s.startswith(('ThirdParty', 'Compiler', 'Linker')) else 'engine'
rows = []
for o, n in owners.items():
    if o in defined:
        continue
    mangled = ('.?AV' + '@'.join(reversed(o.split('::'))) + '@@').encode()
    rtti = mangled in exe or mangled.replace(b'.?AV', b'.?AU') in exe
    rows.append((scope[o], o, n, 'rtti' if rtti else ''))
rows.sort(key=lambda r: (r[0], -r[2]))
eng = [r for r in rows if r[0] == 'engine']
print('owners without a definition in include/: engine %d (%d functions), third-party %d' % (
    len(eng), sum(r[2] for r in eng), len(rows) - len(eng)))
for r in eng[:30]:
    print('  %-55s %4d %s' % (r[1], r[2], r[3]))
if len(sys.argv) > 1:
    open(sys.argv[1], 'w', encoding='utf-8').write(''.join('\t'.join(map(str, r)) + '\n' for r in rows))
