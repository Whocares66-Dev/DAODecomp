import sys,re,struct
sys.path.insert(0,r'C:\project\DAODecomp\.claude\worktrees\agent-a554681a8e7a53659\scratch\stl')
from pe import *
nm,va,vs,rp,rs=text
t=d[rp:rp+rs]
DEL=0x4136c0
def fstart(a):
    o=a-va
    while o>0 and not (t[o-1]==0xcc and t[o-2]==0xcc): o-=1
    return va+o
def fend(a):
    o=a-va
    while not (t[o]==0xcc and t[o+1]==0xcc): o+=1
    return va+o
# vector tidy tail: push r ; call delete ; add esp,4 ; (mov [r+4],0 ; mov [r+8],0 ; mov [r+0xc],0) in any form
rx=re.compile(rb'[\x50-\x57]\xe8....\x83\xc4\x04(?:\x8b.)?(?:\xc7[\x40-\x47]\x04\x00\x00\x00\x00|\x89.\x04)',re.S)
hits=[]
for m in rx.finditer(t):
    i=m.start()+1
    r=struct.unpack_from('<i',t,i+1)[0]
    if va+i+5+r!=DEL: continue
    tail=t[m.end():m.end()+40]
    # require +8 and +0xc zero stores nearby
    ok = (b'\x08\x00\x00\x00\x00' in tail[:30]) and (b'\x0c\x00\x00\x00\x00' in tail[:40])
    hits.append((va+m.start(),ok))
print('total delete-then-zero:',len(hits),' with +8 and +0xc zeros:',sum(1 for h in hits if h[1]))
small=[h for h in hits if h[1] and fend(h[0])-fstart(h[0])<=0x40]
big=[h for h in hits if h[1] and fend(h[0])-fstart(h[0])>0x40]
print('standalone tiny (the ~vector body itself):',len(small),[hex(x[0]) for x in small[:12]])
print('embedded in larger functions:',len(big),[(hex(x[0]),fend(x[0])-fstart(x[0])) for x in big])
