import json, re, sys
from collections import Counter
d = json.load(open(sys.argv[1]))
n = int(sys.argv[2]) if len(sys.argv) > 2 else 30
c = Counter()
ex = {}
for f, (s, e) in d.items():
    if s == 'fail' and e:
        x = e[0]
        m = re.search(r'error (C\d+): (.*)', x)
        k = (m.group(1) + ' ' + m.group(2))[:120] if m else x[:90]
        c[k] += 1
        ex.setdefault(k, f)
    elif s != 'fail' and s not in ('ok', 'noblock'):
        c[s + str(e)[:80]] += 1
for k, v in c.most_common(n):
    print(v, k, '|', ex.get(k, ''))
