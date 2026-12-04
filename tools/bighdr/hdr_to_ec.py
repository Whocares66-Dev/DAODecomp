"""Move one shared header off its stand-in std::wstring onto the real string type, with the files that use it.

- In the header: every `namespace std { ... }` block whose only content is a stand-in wstring class/struct (optionally
  inside DAO_DECL guards) is removed, and `#include "ECBase/ECString.h"` (or <string>) added after #pragma once.
  A private `namespace ECBase { class ECString ... }` copy is removed too.
- In the header and the listed files: `std::wstring` -> the chosen type (ECBase::ECString or stays std::wstring).
usage: python tools/bighdr/hdr_to_ec.py <header> <ec|std> [file ...]
"""

import re
import sys

WSTRING_BLOCK = re.compile(
    r"namespace std \{\s*"
    r"(?:#if[^\n]*\n(?:#if[^\n]*\n#define[^\n]*\n#endif\s*\n)?)?"
    r"(?:class|struct) wstring\b[^{]*\{(?:[^{}]|\{[^{}]*\})*\};\s*"
    r"(?:#endif\s*)?"
    r"\}\s*\n",
    re.S,
)
ECSTRING_BLOCK = re.compile(
    r"namespace ECBase \{\s*"
    r"(?:#if[^\n]*\n(?:#if[^\n]*\n#define[^\n]*\n#endif\s*\n)?)?"
    r"class ECString\b[^{]*\{(?:[^{}]|\{[^{}]*\})*\};\s*"
    r"(?:#endif\s*)?"
    r"\}\s*\n",
    re.S,
)


def edit_header(path, kind):
    s = open(path, encoding="utf-8", newline="").read()
    nl = "\r\n" if "\r\n" in s else "\n"
    t = s.replace("\r\n", "\n")
    n1 = len(WSTRING_BLOCK.findall(t))
    t = WSTRING_BLOCK.sub("", t)
    n2 = len(ECSTRING_BLOCK.findall(t))
    t = ECSTRING_BLOCK.sub("", t)
    inc = '#include "ECBase/ECString.h"' if kind == "ec" else "#include <string>"
    if inc not in t:
        if t.startswith("#pragma once\n"):
            t = "#pragma once\n" + inc + "\n" + t[len("#pragma once\n") :]
        else:
            t = inc + "\n" + t
    if kind == "ec":
        t = re.sub(r"\bstd::wstring\b", "ECBase::ECString", t)
    open(path, "w", encoding="utf-8", newline="").write(t.replace("\n", nl))
    return n1, n2


def edit_file(path, kind):
    if kind != "ec":
        return 0
    s = open(path, encoding="utf-8", newline="").read()
    t, n = re.subn(r"\bstd::wstring\b", "ECBase::ECString", s)
    if n:
        open(path, "w", encoding="utf-8", newline="").write(t)
    return n


if __name__ == "__main__":
    h, kind = sys.argv[1], sys.argv[2]
    print(
        h,
        "wstring blocks removed %d, ECString copies removed %d" % edit_header(h, kind),
    )
    for f in sys.argv[3:]:
        print(" ", f, edit_file(f, kind), "renamed")
