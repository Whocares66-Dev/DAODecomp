"""Remove `#define NAME Other` / `#undef NAME` rename pairs for given names from files (the isolation a stand-in copy of
NAME needed; once the copy is gone, the rename only hides the real type).

usage: python tools/bighdr/drop_renames.py <names,comma,separated> <file>...
"""

import re
import sys
from pathlib import Path

names = sys.argv[1].split(",")
alt = "|".join(map(re.escape, names))
DEF = re.compile(
    r"^[ \t]*#[ \t]*define[ \t]+(%s)[ \t]+[A-Za-z_]\w*[ \t]*\r?\n" % alt, re.M
)
UNDEF = re.compile(r"^[ \t]*#[ \t]*undef[ \t]+(%s)[ \t]*\r?\n" % alt, re.M)
n = 0
for f in sys.argv[2:]:
    p = Path(f)
    s = p.read_bytes().decode("utf-8", "surrogateescape")
    t = UNDEF.sub("", DEF.sub("", s))
    if t != s:
        p.write_bytes(t.encode("utf-8", "surrogateescape"))
        n += 1
        print("changed", f)
print(n, "files")
