"""usage: python tools/daocheck_list.py LISTFILE  (one source path per line): tools/daocheck.py on each, 12 at a time;
prints each file's exit code and its first compile errors or differing functions."""

import subprocess
import sys
import concurrent.futures as cf

files = [line.strip() for line in open(sys.argv[1]) if line.strip().endswith(".cpp")]


def run(f):
    r = subprocess.run(
        [sys.executable, "tools/daocheck.py", f],
        capture_output=True,
        text=True,
        errors="replace",
        creationflags=0x08000000,
        check=False,
    )
    errs = [
        line
        for line in r.stdout.splitlines() + r.stderr.splitlines()
        if "error C" in line
        or "DIFF" in line
        or "differ" in line
        and "NONMATCHING" not in line
    ]
    return f, r.returncode, errs[:6]


with cf.ThreadPoolExecutor(12) as ex:
    for f, rc, e in ex.map(run, files):
        print(f, "rc=%d" % rc)
        for x in e:
            print("   ", x[-200:])
