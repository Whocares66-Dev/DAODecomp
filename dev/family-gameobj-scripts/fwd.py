"""fwd.py <header> <probe.cpp>: add forward declarations (or includes when include/<X>.h exists) for identifiers the
compiler reports as unknown, repeating until none are left. Prints the remaining other errors."""
import sys, re, subprocess, os
hdr, probe = sys.argv[1:3]
added = set()
for rnd in range(12):
    out = subprocess.run([sys.executable, 'scratch/cl.py', probe], capture_output=True, text=True, env=dict(os.environ, CLMAX='400000')).stdout
    names = set()
    for m in re.finditer(r"error C2061: syntax error : identifier '(\w+)'|error C2065: '(\w+)' : undeclared identifier", out):
        n = m.group(1) or m.group(2)
        if n[0].isupper() and n not in added:
            names.add(n)
    if not names:
        break
    t = open(hdr, newline='').read()
    nl = '\r\n' if '\r\n' in t else '\n'
    add = ''
    for n in sorted(names):
        added.add(n)
        add += 'class %s;%s' % (n, nl)
    k = t.index('class ', t.index('#include')) if 'class ' in t else 0
    # insert before the first top-level class definition
    m = re.search(r'^class \w+ : public', t, re.M)
    k = m.start() if m else k
    t = t[:k] + add + t[k:]
    open(hdr, 'w', newline='').write(t)
    print('round', rnd, sorted(names))
out = subprocess.run([sys.executable, 'scratch/cl.py', probe], capture_output=True, text=True, env=dict(os.environ, CLMAX='400000')).stdout
errs = [l for l in out.splitlines() if 'error' in l]
print(len(errs), 'errors')
for l in errs[:int(sys.argv[3]) if len(sys.argv) > 3 else 25]:
    print(re.sub(r'^.*?include.', '', l)[:220])
