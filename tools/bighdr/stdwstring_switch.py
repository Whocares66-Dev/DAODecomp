"""StdWString.h's stand-in std::wstring onto the real ECBase::ECString, in the header and everything that reaches it.

The exe: LocString's string (the stand-in's main user) is copied through 0x004C2510 and assigned through
ECString::operator= 0x004C2AB0, so the stand-in stood for ECBase::ECString. StdWString.h becomes an include of
ECBase/ECString.h; in every file that reaches it (directly or through LocString.h, InputModeGroup.h, ...), the stand-in
spellings become the real type: `std::wstring` -> `ECBase::ECString`, `#define STDWSTRING_GS_BUFFER` (the /GS hack) and
`#define STDWSTRING_H` (the "skip the header" hack) are removed. Files are only rewritten in place; measuring is separate.

usage: python tools/bighdr/stdwstring_switch.py <out-list.txt>    (writes the list of changed files)
"""

import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).parent))
from group_units import includer_index  # noqa: E402

ROOT = Path(__file__).resolve().parents[2]
HEADER = "include/StdWString.h"
NEW_HEADER = (
    "// std::wstring stood here for ECBase::ECString (LocString's string copies through 0x004C2510 and assigns\n"
    "// through ECString::operator= 0x004C2AB0): the real type, from its one header.\n"
    '#pragma once\n#include "ECBase/ECString.h"\n'
)


def reach_files(base):
    by = includer_index()
    files, seen, todo = set(), set(), [base]
    while todo:
        b = todo.pop()
        if b in seen:
            continue
        seen.add(b)
        for f in by.get(b, ()):
            files.add(f)
            if f.startswith("include/"):
                todo.append(f.split("/")[-1])
    return files


def main(out):
    files = reach_files("StdWString.h")
    (ROOT / HEADER).write_text(NEW_HEADER, encoding="utf-8")
    changed = []
    for f in sorted(files):
        p = ROOT / f
        s = p.read_bytes().decode("utf-8", "surrogateescape")
        t = re.sub(
            r"^[ \t]*#[ \t]*define[ \t]+STDWSTRING_(GS_BUFFER|H)\b[^\n]*\n",
            "",
            s,
            flags=re.M,
        )
        t = re.sub(
            r"^[ \t]*#[ \t]*undef[ \t]+STDWSTRING_(GS_BUFFER|H)\b[^\n]*\n",
            "",
            t,
            flags=re.M,
        )
        t = re.sub(r"\bstd::wstring\b", "ECBase::ECString", t)
        if t != s:
            p.write_bytes(t.encode("utf-8", "surrogateescape"))
            changed.append(f)
    Path(out).write_text("\n".join(changed) + "\n", encoding="utf-8")
    print("files reaching StdWString.h:", len(files), "| changed:", len(changed))


if __name__ == "__main__":
    main(sys.argv[1])
