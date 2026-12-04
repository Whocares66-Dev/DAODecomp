"""The units a group of shared headers reaches: every src/ .cpp that includes one of them, directly or through other
include/ headers (transitively).

usage: python tools/bighdr/group_units.py <groups.json> <group key> <out.txt>
groups.json: {key: [{headers: [...], files: [...]}, ...]} (the coordinator's build/out/header-groups.json)
"""

import json
import re
import sys
from collections import defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
INCLUDE = re.compile(r'^\s*#\s*include\s*[<"]([^>"]+)[>"]', re.M)


def includer_index():
    """header basename/path -> files (src .cpp and include headers) that include it."""
    by = defaultdict(set)
    for p in list((ROOT / "src").rglob("*.cpp")) + list(
        (ROOT / "include").rglob("*.h")
    ):
        rel = p.relative_to(ROOT).as_posix()
        try:
            t = p.read_text(encoding="utf-8", errors="replace")
        except OSError:
            continue
        for inc in INCLUDE.findall(t):
            by[inc.replace("\\", "/").split("/")[-1]].add(rel)
    return by


def reach(headers, by):
    units, seen, todo = set(), set(), [h.split("/")[-1] for h in headers]
    while todo:
        base = todo.pop()
        if base in seen:
            continue
        seen.add(base)
        for f in by.get(base, ()):
            if f.startswith("src/"):
                units.add(f)
            else:
                todo.append(f.split("/")[-1])
    return units


def main(groups, key, out):
    g = json.load(open(groups))[key]
    headers = [h for x in g for h in x["headers"]]
    files = {f for x in g for f in x["files"]}
    units = reach(headers, includer_index()) | files
    Path(out).write_text("\n".join(sorted(units)) + "\n", encoding="utf-8")
    print(
        "headers",
        len(headers),
        "| direct files",
        len(files),
        "| units reached",
        len(units),
    )


if __name__ == "__main__":
    main(*sys.argv[1:4])
