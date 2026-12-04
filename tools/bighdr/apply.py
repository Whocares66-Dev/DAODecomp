"""Apply destandin's variants to files, measure each, keep the best one that is no worse than the baseline.

usage: python tools/bighdr/apply.py <files.txt> <baseline.jsonl> <log.jsonl> [threads] [--dry]
For each file: try the variants (std, ec, pool), check with daocheck, keep the first-best variant whose every function
is at least as good as the baseline (no MATCH lost, no score worse); otherwise restore the file. Log one row a file.
"""

import json
import sys
import threading
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path.insert(0, str(Path(__file__).parent))
import destandin  # noqa: E402
import fixes  # noqa: E402
import temps  # noqa: E402
from measure import check  # noqa: E402

ROOT = Path(__file__).resolve().parents[2]
VARIANTS = tuple(
    __import__("os").environ.get("BIGHDR_VARIANTS", "ec,pool,std").split(",")
)


def score(res):
    if not res["ok"]:
        return None
    fs = res["functions"]
    return sum(f["match"] for f in fs), -sum((f["score"] or 0) for f in fs)


def no_worse(res, base):
    if not res["ok"]:
        return False
    if base is None or not base.get("ok"):
        return True
    b = {f["address"]: f for f in base["functions"]}
    a = {f["address"]: f for f in res["functions"]}
    for addr, bf in b.items():
        af = a.get(addr)
        if af is None:
            return False
        if bf["match"] and not af["match"]:
            return False
        if (af["score"] or 0) > (bf["score"] or 0):
            return False
    return True


def run(f, base, dry):
    p = ROOT / f
    orig = p.read_bytes()
    text = orig.decode("utf-8", "surrogateescape")
    tried = []
    best = None
    for v in VARIANTS:
        new, note = destandin.transform(text, v.replace("tmp", "").replace("imp", ""))
        if new is not None and v.endswith(("tmp", "imp")):
            new, n = temps.to_temporaries(new, implicit=v.endswith("imp"))
            if not n:
                tried.append(
                    {"variant": v, "skip": "no single-use local to make a temporary"}
                )
                continue
            note += "; %d named locals made temporaries" % n
        if new is None:
            tried.append({"variant": v, "skip": note})
            continue
        p.write_bytes(new.encode("utf-8", "surrogateescape"))
        res = check(str(ROOT), f)
        for _ in range(5):  # compiler-error-driven fixes (fixes.py), each re-checked
            if res["ok"]:
                break
            fixed, what = fixes.fix_errors(new, res.get("error", []))
            if fixed is None:
                break
            new = fixed
            note += "; " + what
            p.write_bytes(new.encode("utf-8", "surrogateescape"))
            res = check(str(ROOT), f)
        ok = no_worse(res, base)
        tried.append(
            {
                "variant": v,
                "ok": res["ok"],
                "no_worse": ok,
                "score": score(res),
                "error": res.get("error", [])[:3],
                "note": note,
                "functions": [
                    {k: x[k] for k in ("address", "match", "score", "errors")}
                    for x in res["functions"]
                ],
            }
        )
        if ok and (best is None or score(res) > best[1]):
            best = (v, score(res), new, res)
    if best and not dry:
        p.write_bytes(best[2].encode("utf-8", "surrogateescape"))
    else:
        p.write_bytes(orig)
    return {
        "file": f,
        "chosen": best[0] if best else None,
        "result": best[3] if best else None,
        "tried": tried,
    }


def main():
    args = [a for a in sys.argv[1:] if not a.startswith("--")]
    files = [line.strip() for line in open(args[0], encoding="utf-8") if line.strip()]
    base = {}
    for line in open(args[1], encoding="utf-8"):
        r = json.loads(line)
        base[r["file"]] = r
    n = int(args[3]) if len(args) > 3 else 12
    dry = "--dry" in sys.argv
    lock = threading.Lock()
    stats = {"kept": 0, "restored": 0}
    with open(args[2], "w", encoding="utf-8") as fo, ThreadPoolExecutor(n) as ex:
        for row in ex.map(lambda f: run(f, base.get(f), dry), files):
            with lock:
                fo.write(json.dumps(row) + "\n")
                stats["kept" if row["chosen"] else "restored"] += 1
    print(stats)


if __name__ == "__main__":
    main()
