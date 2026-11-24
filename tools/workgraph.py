"""The work dependency graph: which shared headers still carry stand-ins, what each depends on, what it blocks, and
which are ready to be fixed next (every header they include is already clean).

Nodes are the headers in include/. A header is DIRTY when it carries stand-in machinery: a `namespace std {` block,
a #define renaming std/wstring/string/vector/allocator/ECBase/Vector4f, its own wstring/basic_string class, or a
definition of a class that another header also defines (a private copy of a shared class). Edges are #includes.
Impact comes from the latest full check: a failing function (bytes differ, or only a name) counts against every dirty
header its unit includes, directly or transitively; a header's reach is how many src units include it transitively.

READY = dirty, and none of the headers it includes (transitively) is dirty. Ranked by blocked functions, then reach.
usage: python tools/workgraph.py <master worktree> [check.jsonl]
  -> build/out/workgraph.json and a printed summary
"""
import json
import re
import sys
from collections import defaultdict
from pathlib import Path

INC = re.compile(r'^[ \t]*#[ \t]*include[ \t]*[<"]([^">]+)[">]', re.M)
DIRTY = re.compile(r'namespace\s+std\s*\{|#\s*define\s+(std|wstring|string|vector|allocator|ECBase|Vector4f|Messages)\b'
                   r'|\b(class|struct)\s+(wstring|basic_string)\b')
CLASSDEF = re.compile(r'^\s*(?:template\s*<[^>]*>\s*)?(?:class|struct)\s+([A-Za-z_]\w*)\s*(?::[^;{]*)?\{', re.M)


def main(tree, check):
    tree = Path(tree).resolve()
    inc_root = tree / 'include'
    headers = {p.relative_to(inc_root).as_posix(): p for p in inc_root.rglob('*.h')}
    by_base = defaultdict(list)
    for rel in headers:
        by_base[rel.rsplit('/', 1)[-1]].append(rel)
    text = {rel: p.read_text(encoding='utf-8', errors='replace') for rel, p in headers.items()}

    def resolve(name, here):
        name = name.replace('\\', '/')
        if name in headers:
            return name
        cand = (here.rsplit('/', 1)[0] + '/' + name) if '/' in here else name
        if cand in headers:
            return cand
        hits = by_base.get(name.rsplit('/', 1)[-1], [])
        return hits[0] if len(hits) == 1 else None

    deps = {rel: set(filter(None, (resolve(n, rel) for n in INC.findall(t)))) - {rel} for rel, t in text.items()}
    # classes defined in more than one header: each header defining such a class carries a copy
    definers = defaultdict(set)
    for rel, t in text.items():
        for n in CLASSDEF.findall(t):
            definers[n].add(rel)
    # a copy: the header defines a class whose own header (named after the class) is another file. Where no header is
    # named after the class, the class has no canonical home yet: not counted here (it is the class-extraction work)
    own = defaultdict(set)
    for n, hs in definers.items():
        for h in hs:
            if h.rsplit('/', 1)[-1][:-2] == n:
                own[n].add(h)
    shared_copy = {rel: sorted(n for n, hs in definers.items() if rel in hs and own.get(n) and rel not in own[n])
                   for rel in text}
    dirty = {rel: bool(DIRTY.search(t)) or bool(shared_copy[rel]) for rel, t in text.items()}

    closure = {}
    def down(rel, stack=()):
        if rel in closure:
            return closure[rel]
        if rel in stack:
            return set()
        s = set()
        for d in deps[rel]:
            s |= {d} | down(d, stack + (rel,))
        closure[rel] = s
        return s
    for rel in headers:
        down(rel)

    # src units: their headers (direct + transitive) and their failing functions
    src_root = tree / 'src'
    unit_hdrs = {}
    for p in src_root.rglob('*.cpp'):
        rel = p.relative_to(tree).as_posix()
        t = p.read_text(encoding='utf-8', errors='replace')
        direct = set(filter(None, (resolve(n, '') for n in INC.findall(t))))
        hs = set(direct)
        for d in direct:
            hs |= closure.get(d, set())
        unit_hdrs[rel] = hs
    failing = defaultdict(int)
    if check and Path(check).exists():
        for line in open(check, encoding='utf-8'):
            row = json.loads(line)
            failing[row['file']] = sum(1 for x in row['results'] if not x.get('match'))
    reach, blocked = defaultdict(int), defaultdict(int)
    for unit, hs in unit_hdrs.items():
        for h in hs:
            reach[h] += 1
            if dirty.get(h):
                blocked[h] += failing.get(unit, 0)

    nodes = {}
    for rel in headers:
        dirty_below = sorted(d for d in closure[rel] if dirty[d])
        nodes[rel] = dict(dirty=dirty[rel], reach=reach[rel], blocked_functions=blocked[rel] if dirty[rel] else 0,
                          shared_class_copies=shared_copy[rel], depends_on_dirty=dirty_below,
                          ready=dirty[rel] and not dirty_below)
    # layers: a dirty header's layer is 1 + the max layer of the dirty headers below it
    layer = {}
    def lay(rel):
        if rel in layer:
            return layer[rel]
        below = [d for d in nodes[rel]['depends_on_dirty'] if d != rel]
        layer[rel] = 0
        layer[rel] = 1 + max((lay(d) for d in below), default=-1)
        return layer[rel]
    for rel, n in nodes.items():
        if n['dirty']:
            n['layer'] = lay(rel)
    out = tree.parent / 'out' / 'workgraph.json'
    out.write_text(json.dumps(nodes, indent=1, sort_keys=True), encoding='utf-8')

    d = [r for r, n in nodes.items() if n['dirty']]
    ready = sorted((r for r in d if nodes[r]['ready']), key=lambda r: (-nodes[r]['blocked_functions'], -nodes[r]['reach']))
    print('headers %d | dirty %d | ready now %d | layers %d' % (len(nodes), len(d), len(ready),
          1 + max((nodes[r]['layer'] for r in d), default=-1)))
    for k in range(0, 1 + max((nodes[r]['layer'] for r in d), default=-1)):
        print('  layer %d: %d headers' % (k, sum(1 for r in d if nodes[r]['layer'] == k)))
    print('ready, by blocked functions (then reach):')
    for r in ready[:25]:
        n = nodes[r]
        print('  %-55s blocks %4d  reach %4d  copies:%s' % (r, n['blocked_functions'], n['reach'], ','.join(n['shared_class_copies'][:4])))
    print('largest blockers overall (any layer):')
    for r in sorted(d, key=lambda r: -nodes[r]['blocked_functions'])[:12]:
        n = nodes[r]
        print('  %-55s blocks %4d  reach %4d  layer %d  waits on %d' % (r, n['blocked_functions'], n['reach'], n['layer'], len(n['depends_on_dirty'])))


if __name__ == '__main__':
    main(sys.argv[1], sys.argv[2] if len(sys.argv) > 2 else None)
