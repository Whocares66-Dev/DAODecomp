"""reach.py hdr1 hdr2 ... : src files transitively including any (include-relative names)"""
import re, os, sys
inc = re.compile(r'#\s*include\s*"([^"]+)"')
BS = chr(92)
hdrs = {}
for d, _, fs in os.walk('include'):
    for f in fs:
        p = os.path.join(d, f).replace(BS, '/')[8:]
        hdrs[p] = set(inc.findall(open(os.path.join(d, f), encoding='latin1').read()))
rev = {}
for h, s in hdrs.items():
    for x in s:
        rev.setdefault(x, set()).add(h)
tgt = set(sys.argv[1:]); seen = set(tgt); st = list(tgt)
while st:
    x = st.pop()
    for h in rev.get(x, ()):
        if h not in seen:
            seen.add(h); st.append(h)
for d, _, fs in os.walk('src'):
    for f in fs:
        p = os.path.join(d, f)
        if not f.endswith('.cpp'):
            continue
        if set(inc.findall(open(p, encoding='latin1').read())) & seen:
            print(p.replace(BS, '/'))
