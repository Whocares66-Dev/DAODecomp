"""Remove the rename macros wrapped around one header's #include (`#define std X` / `#include "H"` / `#undef std`):
once that header is on the real types, the rename only breaks it. Other renames in the file stay.

usage: python tools/bighdr/unwrap_include.py <header basename> <file>...
"""

import re
import sys
from pathlib import Path

base = sys.argv[1]
n = 0
for f in sys.argv[2:]:
    p = Path(f)
    s = p.read_bytes().decode("utf-8", "surrogateescape")
    nl = "\r\n" if "\r\n" in s else "\n"
    lines = s.split(nl)
    inc = [
        i
        for i, line in enumerate(lines)
        if re.match(r'\s*#\s*include\s*[<"]([^>"]*/)?%s[>"]' % re.escape(base), line)
    ]
    drop = set()
    for i in inc:
        j = i - 1
        names = []
        while j >= 0 and re.match(
            r"\s*#\s*define\s+[A-Za-z_]\w*\s+[A-Za-z_]\w*\s*$", lines[j]
        ):
            names.append(lines[j].split()[1])
            drop.add(j)
            j -= 1
        k = i + 1
        while k < len(lines) and re.match(
            r"\s*#\s*undef\s+(%s)\s*$" % "|".join(map(re.escape, names))
            if names
            else r"(?!)",
            lines[k],
        ):
            drop.add(k)
            k += 1
    if drop:
        p.write_bytes(
            nl.join(line for i, line in enumerate(lines) if i not in drop).encode(
                "utf-8", "surrogateescape"
            )
        )
        n += 1
        print("unwrapped", f, len(drop), "lines")
print(n, "files")
