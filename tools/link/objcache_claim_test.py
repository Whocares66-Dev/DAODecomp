#!/usr/bin/env python3
"""Concurrency test of build_objs.py's shared object cache claims (cached_compile), on a private cache.

  python tools/link/objcache_claim_test.py [--builders 4] [--unit src/Core/CoreListIterator.cpp]

1. N builder processes ask for the same uncached unit at the same instant: it must be compiled exactly
   once, and every builder must get the same object.
2. A claimer that dies mid-compile: the waiting builder must take over and compile it (once).
Exit code 0 when both hold.
"""

import argparse
import hashlib
import json
import os
from pathlib import Path
import subprocess
import sys
import tempfile
import time

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
sys.path.insert(0, str(HERE))
NO_WINDOW_LOW = 0x08000000 | 0x00004000


def builder(a):
    import build_objs

    while time.time() < a.start:  # all builders start together
        time.sleep(0.005)
    work = Path(a.out).parent
    out_obj = Path(a.out)

    def compile_fn():
        with open(a.log, "a", encoding="utf-8") as f:
            f.write("%d compile\n" % os.getpid())
        if a.die:
            time.sleep(3)
            os._exit(9)  # the claimer dies mid-compile
        return build_objs.compile_plain(ROOT / a.unit, a.unit, out_obj, work)

    row, reused = build_objs.cached_compile(Path(a.cache), a.key, out_obj, compile_fn)
    digest = hashlib.sha1(out_obj.read_bytes()).hexdigest() if out_obj.exists() else None
    print(json.dumps({"pid": os.getpid(), "ok": row.get("ok"), "reused": reused, "obj": digest}))
    return 0


def run(n, unit, cache, die_first):
    key = hashlib.sha1(("claim-test|%s|%s|%d" % (unit, cache, die_first)).encode()).hexdigest()
    log = Path(cache) / ("compiles-%s.log" % key[:8])
    start = time.time() + 2.0
    procs = []
    for i in range(n):
        d = Path(tempfile.mkdtemp(prefix="b%d-" % i, dir=cache))
        cmd = [sys.executable, __file__, "--role", "builder", "--unit", unit, "--cache", cache]
        cmd += ["--key", key, "--out", str(d / "unit.obj"), "--log", str(log), "--start"]
        cmd += [str(start + (0 if (i == 0 or not die_first) else 0.5))]
        if die_first and i == 0:
            cmd.append("--die")
        procs.append(subprocess.Popen(cmd, cwd=str(ROOT), stdout=subprocess.PIPE, text=True, creationflags=NO_WINDOW_LOW))
    results = []
    for p in procs:
        out, _ = p.communicate()
        results.append((p.returncode, out.strip()))
    compiles = log.read_text(encoding="utf-8").count("compile") if log.exists() else 0
    return compiles, results


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--builders", type=int, default=4)
    ap.add_argument("--unit", default="src/Core/CoreListIterator.cpp")
    ap.add_argument("--role", help=argparse.SUPPRESS)
    ap.add_argument("--cache", help=argparse.SUPPRESS)
    ap.add_argument("--key", help=argparse.SUPPRESS)
    ap.add_argument("--out", help=argparse.SUPPRESS)
    ap.add_argument("--log", help=argparse.SUPPRESS)
    ap.add_argument("--start", type=float, help=argparse.SUPPRESS)
    ap.add_argument("--die", action="store_true", help=argparse.SUPPRESS)
    a = ap.parse_args()
    if a.role == "builder":
        return builder(a)

    (ROOT / "build" / "out").mkdir(parents=True, exist_ok=True)
    cache = tempfile.mkdtemp(prefix="objcache-claim-test-", dir=str(ROOT / "build" / "out"))
    ok = True

    compiles, results = run(a.builders, a.unit, cache, die_first=False)
    rows = [json.loads(o) for rc, o in results if rc == 0 and o]
    objs = {r["obj"] for r in rows}
    good = compiles == 1 and len(rows) == a.builders and all(r["ok"] for r in rows) and len(objs) == 1
    print(
        "[%s] %d builders of one unit at once: compiled %d time(s), %d got it from the cache, %d distinct object(s)"
        % ("OK" if good else "FAIL", a.builders, compiles, sum(r["reused"] for r in rows), len(objs))
    )
    ok &= good

    compiles, results = run(2, a.unit, cache, die_first=True)
    died = results[0][0] != 0
    rows = [json.loads(o) for rc, o in results[1:] if rc == 0 and o]
    good = died and compiles == 2 and len(rows) == 1 and rows[0]["ok"] and not rows[0]["reused"]
    print(
        "[%s] claimer killed mid-compile (exit %s): the waiting builder took over and compiled it (%d compile(s) logged)"
        % ("OK" if good else "FAIL", results[0][0], compiles)
    )
    ok &= good
    print("results in %s" % cache)
    return 0 if ok else 1


if __name__ == "__main__":
    raise SystemExit(main())
