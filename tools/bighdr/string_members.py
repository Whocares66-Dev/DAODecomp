"""The exe's wide-string functions by family, with the address library's evidence for each name.

Families: std (std::wstring = basic_string<wchar_t, char_traits, std::allocator>), pool (basic_string<wchar_t, ...,
ECMemory::StringAllocator<wchar_t>>), ecstring (ECBase::ECString's own members), stdnarrow (std::string), poolnarrow.
usage: python tools/bighdr/string_members.py   -> build/bighdr/string-members.tsv and a summary
"""

import csv
import re
from collections import Counter
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
LIB = Path(r"C:\project\DAOAddressLibrary")


def family(name):
    n = re.sub(r"\s+", "", name)
    if n.startswith("ECBase::ECString::"):
        return "ecstring"
    if "StringAllocator<wchar_t>" in n:
        return "pool"
    if "StringAllocator<char>" in n:
        return "poolnarrow"
    if n.startswith("std::wstring::") or n.startswith("std::basic_string<wchar_t"):
        return "std"
    if n.startswith("std::string::") or n.startswith("std::basic_string<char"):
        return "stdnarrow"
    if re.match(r"std::operator(\+|==|!=|<)", n) and ("wchar_t" in n or "wstring" in n):
        return "std-free"
    return None


def main():
    ev = {
        int(r["address"], 16): (r["evidence"], r["detail"])
        for r in csv.DictReader(open(LIB / "build" / "evidence.csv", encoding="utf-8"))
    }
    stl = {
        int(r["address"], 16): r
        for r in csv.DictReader(open(LIB / "data" / "stlmatch.csv", encoding="utf-8"))
    }
    rows = []
    for r in csv.DictReader(open(LIB / "data" / "addresses.csv", encoding="utf-8")):
        if r["kind"] != "function":
            continue
        f = family(r["name"])
        if not f:
            continue
        a = int(r["gog-1.05"], 16)
        e, d = ev.get(a, ("?", ""))
        s = stl.get(a)
        rows.append(
            (f, a, r["name"], e, (s["name"] + " (" + s["how"] + ")") if s else "")
        )
    rows.sort()
    out = ROOT / "build" / "bighdr" / "string-members.tsv"
    out.parent.mkdir(parents=True, exist_ok=True)
    with open(out, "w", encoding="utf-8") as fo:
        fo.write("family\taddress\tname\tevidence\tstlmatch\n")
        for f, a, n, e, s in rows:
            fo.write("%s\t0x%08X\t%s\t%s\t%s\n" % (f, a, n, e, s))
    c = Counter((f, e) for f, _, _, e, _ in rows)
    for k, v in sorted(c.items()):
        print("%-12s %-10s %d" % (k[0], k[1], v))


if __name__ == "__main__":
    main()
