import re,struct
from pe import *
nm,va,vs,rp,rs=text
t=d[rp:rp+rs]
DEL=0x4136c0
rx=re.compile(rb'[\x50-\x57]\xe8....\x83\xc4\x04',re.S)
def fstart(a):
    o=a-va
    while o>0 and not (t[o-1]==0xcc and t[o-2]==0xcc): o-=1
    return va+o
tails=[]
for m in rx.finditer(t):
    i=m.start()+1
    r=struct.unpack_from('<i',t,i+1)[0]
    if va+i+5+r!=DEL: continue
    tail=t[m.end():m.end()+48]
    s4=re.search(rb'(?:\xc7[\x40-\x47\x80-\x87]\x04\x00\x00\x00\x00|\x89[\x40-\x7f]\x04)',tail)
    s8=re.search(rb'(?:\xc7[\x40-\x47]\x08\x00\x00\x00\x00|\x89[\x40-\x7f]\x08)',tail)
    sc=re.search(rb'(?:\xc7[\x40-\x47]\x0c\x00\x00\x00\x00|\x89[\x40-\x7f]\x0c)',tail)
    if s4 and s8 and sc: tails.append(va+m.start())
print(len(tails))
import collections
fs=collections.Counter(fstart(a) for a in tails)
print(len(fs),'functions;',[hex(f) for f in list(fs)[:20]])
def fend(a):
    o=a-va
    while not (t[o]==0xcc and t[o+1]==0xcc): o+=1
    return va+o
sz=sorted((fend(f)-f,f) for f in fs)
print([ (s,hex(f)) for s,f in sz][:40])
print('median size',sz[len(sz)//2][0])
for a in tails[:0]: pass
