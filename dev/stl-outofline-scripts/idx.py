import sys,re,struct,collections
sys.path.insert(0,r'C:\project\DAODecomp\.claude\worktrees\agent-a554681a8e7a53659\tools')
sys.path.insert(0,r'C:\project\DAODecomp\.claude\worktrees\agent-a554681a8e7a53659\scratch\stl')
from coff import Coff
import pe as P
nm,va,vs,rp,rs=P.text
T=P.d[rp:rp+rs]
def undname(n):
    return n
def search(obj, filt=None, minsize=6):
    c=Coff(obj); res=[]
    for s in c.sections[1:]:
        if not s['name'].startswith('.text'): continue
        syms=[x for x in c.section_symbols(s['index']) if x['storage']==2 and x['name'].startswith('?')]
        if not syms: continue
        name=syms[0]['name']
        if filt and not re.search(filt,name): continue
        b=bytearray(s['data'])
        mask=bytearray(len(b))
        for (off,sym,typ) in s['relocs']:
            for k in range(4):
                if off+k<len(b): mask[off+k]=1
        # strip trailing int3 pad
        n=len(b)
        while n>0 and b[n-1]==0xcc: n-=1
        if n<minsize: continue
        pat=b''.join(b'.' if mask[i] else re.escape(bytes([b[i]])) for i in range(n))
        rx=re.compile(pat,re.S)
        hits=[va+m.start() for m in rx.finditer(T)]
        # only keep starts at function boundary (previous bytes cc or ret)
        fh=[h for h in hits if T[h-va-1]==0xcc or T[h-va-1] in (0xc3,0xc2)]
        res.append((name,n,len(hits),fh))
    return res
if __name__=='__main__':
    for name,n,nh,fh in search(sys.argv[1], sys.argv[2] if len(sys.argv)>2 else None):
        print('%4d  hits=%-4d starts=%-3d %s %s'%(n,nh,len(fh),name[:90],[hex(x) for x in fh[:4]]))
