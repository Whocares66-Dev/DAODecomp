import struct,sys,collections
import os
EXE=os.environ.get('XEXE',r'C:\project\DAOAddressLibrary\game\gog\DAOrigins.exe')
d=open(EXE,'rb').read()
pe=struct.unpack_from('<I',d,0x3c)[0]
nsec=struct.unpack_from('<H',d,pe+6)[0]; opt=struct.unpack_from('<H',d,pe+20)[0]
base=struct.unpack_from('<I',d,pe+24+28)[0]
secs=[]
o=pe+24+opt
for i in range(nsec):
    n,vs,va,rs,rp=struct.unpack_from('<8sIIII',d,o+i*40)
    secs.append((n.rstrip(b'\0'),va+base,vs,rp,rs))
def rd(a,n):
    for nm,va,vs,rp,rs in secs:
        if va<=a<va+max(vs,rs): return d[rp+a-va:rp+a-va+n]
text=[s for s in secs if s[0]==b'.text'][0]
def calls():
    nm,va,vs,rp,rs=text
    t=d[rp:rp+rs]; c=collections.defaultdict(list)
    for i in range(len(t)-5):
        if t[i] in (0xe8,0xe9):
            r=struct.unpack_from('<i',t,i+1)[0]; tg=va+i+5+r
            if va<=tg<va+vs: c[(t[i],tg)].append(va+i)
    return c
def dis(a,n=400,stop=True):
    import capstone
    md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32)
    for i in md.disasm(rd(a,n),a):
        print('%08x %-6s %s'%(i.address,i.mnemonic,i.op_str))
        if stop and i.mnemonic=='ret' : break
if __name__=='__main__':
    for a in sys.argv[1:]: dis(int(a,16)); print()
