"""Check a list of units with daocheck, in parallel threads, and save per-function results.

usage: python tools/bighdr/measure.py <list.txt> <out.jsonl> [threads] [--repo DIR]
Each line of out.jsonl: {"file", "ok": compiled, "error": first compiler errors (if not), "functions": [{address, name,
match, score, errors}]}. --repo runs the checker in another checkout (its own tools/ and include/).
"""

import json
import re
import subprocess
import sys
import threading
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

FLAGS = 0x08000000 | 0x00004000  # CREATE_NO_WINDOW | BELOW_NORMAL_PRIORITY_CLASS


def check(repo, f):
    r = subprocess.run(
        [sys.executable, "tools/daocheck.py", f, "--json"],
        capture_output=True,
        text=True,
        encoding="utf-8",
        errors="replace",
        cwd=repo,
        creationflags=FLAGS,
        check=False,
    )
    out = r.stdout
    try:
        res = json.loads(out[out.index("[") :])
        funcs = [
            {k: x.get(k) for k in ("address", "name", "match", "score", "errors")}
            for x in res
        ]
        for fn, x in zip(funcs, res, strict=True):
            # string, vector and Vector4f calls: which exe function each symbol was bound to (stage choices use it)
            fn["learned"] = {
                s: a
                for s, a in (x.get("learned") or {}).items()
                if re.search(r"wstring|basic_string|ECString|Vector4f|vector@", s)
            }
        return {"file": f, "ok": True, "functions": funcs}
    except ValueError:
        errs = [
            line.strip()
            for line in (out + r.stderr).splitlines()
            if ": error " in line or "fatal error" in line
        ]
        return {
            "file": f,
            "ok": False,
            "error": errs[:8] or [(out + r.stderr).strip()[-600:]],
            "functions": [],
        }


def main():
    args = [a for a in sys.argv[1:] if not a.startswith("--")]
    repo = (
        Path(sys.argv[sys.argv.index("--repo") + 1]).resolve()
        if "--repo" in sys.argv
        else Path.cwd()
    )
    if "--repo" in sys.argv:
        args = [a for a in args if Path(a).resolve() != repo]
    lst, out = args[0], args[1]
    n = int(args[2]) if len(args) > 2 else 12
    files = [line.strip() for line in open(lst, encoding="utf-8") if line.strip()]
    lock = threading.Lock()
    done = [0]
    with open(out, "w", encoding="utf-8") as fo, ThreadPoolExecutor(n) as ex:
        for row in ex.map(lambda f: check(repo, f), files):
            with lock:
                fo.write(json.dumps(row) + "\n")
                done[0] += 1
                if done[0] % 500 == 0:
                    print(done[0], "of", len(files), flush=True)
    rows = [json.loads(line) for line in open(out, encoding="utf-8")]
    fn = sum(len(r["functions"]) for r in rows)
    m = sum(x["match"] for r in rows for x in r["functions"])
    print(
        "units %d | compiled %d | functions %d | MATCH %d"
        % (len(rows), sum(r["ok"] for r in rows), fn, m)
    )


if __name__ == "__main__":
    main()
