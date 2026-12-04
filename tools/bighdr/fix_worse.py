"""Give every unit that is worse than the baseline (per a measurement) group_pass's per-file treatment: its own stand-ins
replaced, its rename macros removed, the compiler-error fixes; each kept only when no function is worse than baseline.

usage: python tools/bighdr/fix_worse.py <baseline.jsonl> <now.jsonl> <log.jsonl> [threads]
"""

import json
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path.insert(0, str(Path(__file__).parent))
import apply  # noqa: E402
from group_pass import fix_file  # noqa: E402


def main():
    base = {
        json.loads(line)["file"]: json.loads(line)
        for line in open(sys.argv[1], encoding="utf-8")
    }
    now = {
        json.loads(line)["file"]: json.loads(line)
        for line in open(sys.argv[2], encoding="utf-8")
    }
    worse = [f for f, r in now.items() if not apply.no_worse(r, base.get(f))]
    threads = int(sys.argv[4]) if len(sys.argv) > 4 else 16
    with ThreadPoolExecutor(threads) as ex:
        rows = list(ex.map(lambda f: fix_file(f, base.get(f)), worse))
    with open(sys.argv[3], "w", encoding="utf-8") as fo:
        for r in rows:
            fo.write(
                json.dumps({k: r.get(k) for k in ("file", "chosen", "error")}) + "\n"
            )
    fixed = [r for r in rows if r["chosen"]]
    print("worse %d | fixed %d" % (len(worse), len(fixed)))
    for r in fixed:
        print("  fixed", r["file"], r["chosen"])


if __name__ == "__main__":
    main()
