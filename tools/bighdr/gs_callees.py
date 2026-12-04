"""For files still worse by a /GS cookie: the named string locals passed by address, grouped by callee.

usage: python tools/bighdr/gs_callees.py <files.txt> -> prints callees by count, with where each is declared
"""

import re
import sys
from collections import Counter, defaultdict
from pathlib import Path

sys.path.insert(0, str(Path(__file__).parent))
import destandin  # noqa: E402
import temps  # noqa: E402

ROOT = Path(__file__).resolve().parents[2]


def main():
    files = [
        line.strip() for line in open(sys.argv[1], encoding="utf-8") if line.strip()
    ]
    c, where, ex = Counter(), defaultdict(set), {}
    other = Counter()
    for f in files:
        t = (ROOT / f).read_text(encoding="utf-8", errors="replace")
        x, _ = destandin.transform(t, "ec")
        if not x:
            continue
        for m in temps.DECL.finditer(x):
            indent, typ, name, paren, args = m.groups()
            if "ECString" not in typ or not temps.in_function(x, m.start()):
                continue
            end = temps.function_end(x, m.end())
            body = x[m.end() : end]
            uses = list(re.finditer(r"(?<![\w.>])%s\b" % re.escape(name), body))
            if len(uses) != 1:
                other["used %d times" % min(len(uses), 3)] += 1
                continue
            u = uses[0]
            before = body[: u.start()].rstrip()
            if not before.endswith("&"):
                other["single use, not by address"] += 1
                continue
            site = temps.call_site(body, u.start())
            if not site:
                other["address not a call argument"] += 1
                continue
            callee = site[0]
            c[callee] += 1
            ex.setdefault(callee, f)
            in_file = bool(
                re.search(r"\b%s\s*\([^()]*\)\s*(?:const\s*)?;" % re.escape(callee), x)
            )
            where[callee].add("file" if in_file else "header")
    print("by-address single-use locals, by callee:", sum(c.values()))
    for k, v in c.most_common(30):
        print("%4d %-40s %s  e.g. %s" % (v, k, ",".join(sorted(where[k])), ex[k]))
    print("other shapes:", dict(other))


if __name__ == "__main__":
    main()
