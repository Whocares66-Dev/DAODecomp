"""cleanunk.py <Class> <header>: drop unk<off> members that lie inside a structs.csv row's range whose member is declared."""
import sys, re, csv
cls, hdr = sys.argv[1:3]
rows = []
for r in csv.reader(open(r'C:\project\DAOAddressLibrary\data\structs.csv', encoding='utf-8')):
    if r[0] == cls and r[4] != 'sizeof':
        rows.append((int(r[1], 16), int(r[2], 16), r[4]))
t = open(hdr, newline='').read()
nl = '\r\n' if '\r\n' in t else '\n'
lines = t.replace('\r\n', '\n').split('\n')
out = []
dropped = 0
for l in lines:
    m = re.match(r'\s+(?:unsigned char|unsigned short|int) unk([0-9A-F]+)(?:\[0x[0-9A-F]+\])?;', l)
    if m:
        o = int(m.group(1), 16)
        hit = [r for r in rows if r[0] < o < r[0] + r[1] and re.search(r'\b' + re.escape(r[2]) + r'\b', t)]
        if hit:
            dropped += 1
            continue
    out.append(l)
open(hdr, 'w', newline='').write(nl.join(out))
print('dropped', dropped)
