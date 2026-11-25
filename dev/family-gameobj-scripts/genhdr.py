"""genhdr.py <Class> <BaseClass> <BaseHeader> [<size hex>] > include/<Class>.h  (from tools/classview.py, cleaned up)"""
import re, subprocess, sys, os
cls, base, basehdr = sys.argv[1:4]
view = subprocess.run([sys.executable, 'tools/classview.py', cls], capture_output=True, text=True, errors='replace').stdout
basetext = ''.join(open('include/' + h, errors='replace').read() for h in basehdr.split(',') if h)
basehdr = basehdr.split(',')[0]
lines = view.splitlines()
out = []
asserts = []
members = []
inclass = False
for l in lines:
    if l.startswith('//') and not inclass:
        continue
    if l.startswith('class %s' % cls):
        inclass = True
        out.append(l)
        continue
    if not inclass:
        continue
    if l.startswith('};'):
        out.append(l)
        break
    s = l.strip()
    if s.startswith('// virtual functions') or s.startswith('// you declare') or s.startswith('// virtual'):
        continue
    m = re.match(r'char pad_([0-9A-Fa-f]+)\[(0x[0-9A-Fa-f]+|\d+)\];\s*// \+0x([0-9A-Fa-f]+)', s)
    if m:
        n = int(m.group(2), 0)
        off = int(m.group(3), 16)
        if n == 1:
            out.append('    unsigned char unk%X;' % off)
        elif n == 2:
            out.append('    unsigned short unk%X;' % off)
        elif n == 4:
            out.append('    int unk%X;' % off)
        else:
            out.append('    unsigned char unk%X[0x%X];' % (off, n))
        continue
    mv = re.match(r'virtual [^(]*?\b(\w+)\(', s)
    if mv and '~' not in s:
        bm = re.search(r'^\s*virtual [^\n;]*\b' + mv.group(1) + r'\([^\n;]*\);', basetext, re.M)
        if bm:
            out.append(bm.group(0).rstrip())
            continue
    if re.match(r'~%s\(\);' % cls, s):
        continue
    # virtual with unknown signature: take the base's
    m = re.match(r'virtual (?:/\*\?\*/ )?void (\w+)\(/\* signature not read', s)
    if m:
        bm = re.search(r'^\s*virtual [^\n;]*\b' + m.group(1) + r'\([^\n;]*\);', basetext, re.M)
        out.append(bm.group(0) if bm else '    // ' + s)
        continue
    m = re.match(r'virtual void (vf\w+)\(\);\s*/\* override', s)
    if m:
        bm = re.search(r'^\s*virtual [^\n;]*\b' + m.group(1) + r'\([^\n;]*\);', basetext, re.M)
        if bm:
            out.append(bm.group(0))
            continue
    # strip the trailing evidence comment on members, keep the offset
    mm = re.match(r'(.*?;)\s*// \+0x([0-9A-Fa-f]+)\b.*', s)
    if mm and not s.startswith('//') and '(' not in mm.group(1):
        decl = mm.group(1)
        out.append('    ' + decl + '  // +0x' + mm.group(2))
        nm = re.search(r'(\w+)(?:\[[^\]]*\])?;$', decl)
        members.append((nm.group(1), int(mm.group(2), 16)))
        continue
    out.append(l)
text = '\n'.join(out)
head = '#pragma once\n#include "%s"\n' % basehdr
size = sys.argv[4] if len(sys.argv) > 4 else None
tail = '\n'
for n, o in members:
    tail += 'typedef char %s_%s_at_0x%X[offsetof(%s, %s) == 0x%X ? 1 : -1];\n' % (cls, n, o, cls, n, o)
if size:
    tail += 'typedef char %s_size_%s[sizeof(%s) == %s ? 1 : -1];\n' % (cls, size, cls, size)
sys.stdout.write(head + '#include <stddef.h>\n\n' + text + '\n' + tail)
