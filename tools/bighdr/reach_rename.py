"""In every file that reaches a header (src units and include headers, transitively), spell the stand-in string the way
the exe has it: `std::wstring` -> `ECBase::ECString` (the stand-ins' strings are built, copied and assigned through
ECString's own members: 0x004C0D90, 0x004C2510, 0x004C2AB0). Files whose name is given with --skip are left alone.
Writes the changed files' list; measuring is separate.

usage: python tools/bighdr/reach_rename.py <header basename> <out-list.txt> [--skip file ...]
"""

import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).parent))
from group_units import includer_index  # noqa: E402

ROOT = Path(__file__).resolve().parents[2]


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


def main():
    args = sys.argv[1:]
    skip = set(args[args.index("--skip") + 1 :]) if "--skip" in args else set()
    base, out = args[0], args[1]
    changed = []
    for f in sorted(reach_files(base)):
        if f in skip:
            continue
        p = ROOT / f
        s = p.read_bytes().decode("utf-8", "surrogateescape")
        t = re.sub(r"\bstd::wstring\b", "ECBase::ECString", s)
        if t != s:
            p.write_bytes(t.encode("utf-8", "surrogateescape"))
            changed.append(f)
    Path(out).write_text("\n".join(changed) + "\n", encoding="utf-8")
    print("changed", len(changed))


if __name__ == "__main__":
    main()
