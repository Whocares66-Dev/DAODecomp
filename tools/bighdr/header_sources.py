"""For units whose stand-in string comes from a header: which headers define a stand-in wstring, and how many of the
listed units reach each.

usage: python tools/bighdr/header_sources.py <files.txt> -> prints headers by unit count; build/bighdr/hdr-sources.json
"""

import json
import re
import sys
from collections import Counter
from pathlib import Path

sys.path.insert(0, str(Path(__file__).parent))
from affected import INCLUDE, files, text  # noqa: E402

ROOT = Path(__file__).resolve().parents[2]
WSTD = re.compile(r"namespace\s+std\s*\{[^}]*?(?:class|struct)\s+wstring\b", re.S)


def resolve(f, name, hset):
    d = Path(f).parent
    for cand in ((d / name).as_posix(), "include/" + name):
        parts = []
        for p in cand.split("/"):
            if p == ".." and parts:
                parts.pop()
            elif p not in (".", ""):
                parts.append(p)
        c = "/".join(parts)
        if c in hset:
            return c
    return None


def main():
    units = [
        line.strip() for line in open(sys.argv[1], encoding="utf-8") if line.strip()
    ]
    headers = files("include")
    hset = set(headers)
    texts = {}

    def t(f):
        if f not in texts:
            texts[f] = text(f)
        return texts[f]

    standin = {h for h in headers if WSTD.search(t(h))}
    per = {}
    c = Counter()
    for u in units:
        seen, todo, hits = set(), [u], []
        while todo:
            f = todo.pop()
            for name in INCLUDE.findall(t(f)):
                h = resolve(f, name, hset)
                if h and h not in seen:
                    seen.add(h)
                    todo.append(h)
                    if h in standin:
                        hits.append(h)
        per[u] = hits
        for h in hits:
            c[h] += 1
    json.dump(per, open(ROOT / "build" / "bighdr" / "hdr-sources.json", "w"), indent=1)
    print(
        "units:",
        len(units),
        "| with a stand-in header:",
        sum(1 for v in per.values() if v),
        "| distinct headers:",
        len(c),
    )
    for h, n in c.most_common(25):
        print("%5d %s" % (n, h))


if __name__ == "__main__":
    main()
