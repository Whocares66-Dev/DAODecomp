import sys,re,collections
sys.path.insert(0,r'C:\project\DAODecomp\.claude\worktrees\agent-a554681a8e7a53659\scratch\stl')
import idx
from pe import calls
C=calls()
res=idx.search(sys.argv[1])
rows=[]
for n,sz,nh,fh in res:
    addrs=[]
    # all hits where preceded by int3/ret = function start; else include any
    import pe
    for h in (fh or []):
        addrs.append(h)
    if not addrs: continue
    tot=0
    for a in addrs:
        tot+=len(C.get((0xe8,a),[]))+len(C.get((0xe9,a),[]))
    rows.append((tot,sz,n,[hex(a) for a in addrs[:3]]))
rows.sort(reverse=True)
for tot,sz,n,a in rows[:int(sys.argv[2]) if len(sys.argv)>2 else 60]:
    print('%5d callers %4d bytes %s %s'%(tot,sz,re.sub(r'@\?\$|@std@@|V\?\$allocator@[^@]*@2@','|',n)[:90],a))
