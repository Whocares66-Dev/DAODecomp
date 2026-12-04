"""The stand-ins in a header group's headers and their direct includer files, by kind.

usage: python tools/bighdr/group_inventory.py <groups.json> <group key> [--files]
"""

import collections
import json
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
PATS = {
    "std block": re.compile(r"namespace\s+std\s*\{"),
    "#define std/wstring/string": re.compile(
        r"^\s*#\s*define\s+(std|wstring|string)\b", re.M
    ),
    "pair stand-in": re.compile(r"(struct|class)\s+pair\b"),
    "vector stand-in": re.compile(r"(struct|class)\s+vector\b"),
    "list stand-in": re.compile(r"(struct|class)\s+list\b"),
    "map/_Tree stand-in": re.compile(r"(struct|class)\s+(map|_Tree)\b"),
    "wstring stand-in": re.compile(r"(struct|class)\s+(wstring|basic_string)\b"),
    "ECString copy": re.compile(r"(struct|class)\s+ECString\b[^;]*$", re.M),
    "Vector4f copy": re.compile(
        r"(struct|class)\s+(__declspec\([^)]*\)\s*)?Vector4f\b[^;]*$", re.M
    ),
    "ECDynArray copy": re.compile(r"(struct|class)\s+ECDynArray\b[^;]*$", re.M),
    "operator_new/delete": re.compile(r"\boperator_(new|delete)\b"),
    "#define other name": re.compile(
        r"^\s*#\s*define\s+(?!WIN32\b|_|DAO_|NOMINMAX|STRICT)[A-Za-z]\w*[ \t]+[A-Za-z_]",
        re.M,
    ),
}


def kinds_of(text):
    return [k for k, p in PATS.items() if p.search(text)]


def main(groups, key, show_files):
    g = json.load(open(groups))[key]
    headers = [h for x in g for h in x["headers"]]
    files = sorted({f for x in g for f in x["files"]})
    count = collections.Counter()
    for f in files:
        for k in kinds_of((ROOT / f).read_text(encoding="utf-8", errors="replace")):
            count[k] += 1
    print("direct includer files:", len(files))
    for k, v in count.most_common():
        print("  %4d  %s" % (v, k))
    print("headers:")
    for h in headers:
        t = (ROOT / h).read_text(encoding="utf-8", errors="replace")
        print("  %-45s %5d lines  %s" % (h, t.count("\n"), kinds_of(t)))
    if show_files:
        for f in files:
            print(f, kinds_of((ROOT / f).read_text(encoding="utf-8", errors="replace")))


if __name__ == "__main__":
    main(sys.argv[1], sys.argv[2], "--files" in sys.argv)
