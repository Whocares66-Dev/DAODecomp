import subprocess,re,sys,os
os.chdir(r'C:\project\DAODecomp\.claude\worktrees\agent-a554681a8e7a53659\scratch\stl')
SRC='''#include <list>
#include <vector>
%s
std::list<int> gl; std::vector<void*> gv; std::vector<int> gi;
void Fa(std::list<int>& l,int x){ l.push_back(x); }
struct V { std::vector<void*> a,b; ~V(); };
V::~V() {}
int Fc(std::vector<int>& v,int i){ return v[i] + v[i+1]; }
void Fd(std::vector<int>& v,int x){ v.push_back(x); }
int Fe(std::vector<int>& v){ return (int)v.size() + (v.empty()?1:0); }
void Ff(std::vector<int>& v){ v.clear(); }
'''
def run(pragma,flags):
    open('dep.cpp','w').write(SRC%pragma)
    if os.path.exists('dep.asm'): os.remove('dep.asm')
    subprocess.run(['powershell','-File','cc.ps1','dep.cpp',flags,'dep.obj'],capture_output=True)
    t=open('dep.asm').read().replace('\r','')
    out={}
    for fn,key in (('?Fa@@','Fa push_back'),('??1V@@','~V two vec'),('?Fc@@','Fc op[]x2'),('?Fd@@','Fd vec.push_back'),('?Fe@@','Fe size/empty'),('?Ff@@','Ff clear')):
        i=t.find(fn); j=t.find(' ENDP',i); seg=t[i:j]
        calls=re.findall(r'(?:call|jmp)\s+(\S+)',seg)
        calls=[c.split('@')[0].lstrip('?') for c in calls if not c.startswith('$')]
        out[key]=calls
    return out
base='/O2 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR'
for p in ('','#pragma inline_depth(1)','#pragma inline_depth(2)','#pragma inline_depth(3)','#pragma inline_depth(0)'):
    print('==',p or 'default')
    for k,v in run(p,base).items(): print('  %-18s %s'%(k,v))
