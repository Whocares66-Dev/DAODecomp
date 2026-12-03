"""usage: python tools/daocheck_list.py LISTFILE  (one source path per line): tools/daocheck.py on each, 12 at a time;
prints each file's exit code and its first compile errors or differing functions."""
import subprocess, sys, concurrent.futures as cf, re
files=[l.strip() for l in open(sys.argv[1]) if l.strip().endswith('.cpp')]
def run(f):
    r=subprocess.run([sys.executable,'tools/daocheck.py',f],capture_output=True,text=True,errors='replace',creationflags=0x08000000)
    errs=[l for l in r.stdout.splitlines()+r.stderr.splitlines() if 'error C' in l or 'DIFF' in l or 'differ' in l and 'NONMATCHING' not in l]
    return f, r.returncode, errs[:6]
with cf.ThreadPoolExecutor(12) as ex:
    for f,rc,e in ex.map(run, files):
        print(f, 'rc=%d'%rc)
        for x in e: print('   ', x[-200:])
