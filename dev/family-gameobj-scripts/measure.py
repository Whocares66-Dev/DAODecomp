"""usage: measure.py <repo> <out.json> files... : daocheck each (6 parallel), store {file: [matched,total,minscore info]}"""
import sys,subprocess,json,os
from concurrent.futures import ThreadPoolExecutor
repo=sys.argv[1]; out=sys.argv[2]; files=sys.argv[3:]
if len(files)==1 and files[0].startswith('@'): files=[l.strip() for l in open(files[0][1:]) if l.strip()]
def run(f):
    try:
        p=subprocess.run([sys.executable,os.path.join(repo,'tools','daocheck.py'),f,'--json'],cwd=repo,capture_output=True,text=True,errors='replace',timeout=300,creationflags=0x4000|0x8000000)
        try:
            d=json.loads(p.stdout)
            return f,[sum(1 for r in d if r['match']),len(d),sum(r.get('score',0) or 0 for r in d)]
        except Exception: return f,'ERR'
    except Exception as e: return f,'ERR'
with ThreadPoolExecutor(6) as ex: res=dict(ex.map(run,files))
json.dump(res,open(out,'w'),indent=0)
print(sum(1 for v in res.values() if v!='ERR' and v[0]==v[1]),'full match of',len(res),'; err',sum(1 for v in res.values() if v=='ERR'))
