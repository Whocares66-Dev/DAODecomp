"""Settle each wide-string function's family (std::wstring, the pool string, ECString's own) from its code.

Tells, in order:
  allocates: a call to operator_new 0x00413660 (std::allocator) or ECMemory::AllocateInPool 0x00413700 (the pool's
             StringAllocator::allocate), directly or through a settled callee;
  copies:    a call to a _Copy: std wchar 0x004057D0, pool wchar 0x00405EB0 (pool char 0x004C0C40, std char 0x004012A0);
  calls:     a call to another function whose family is settled;
  none:      frees only (both allocators free through operator_delete 0x004136C0, as include/ECMemory/StringAllocator.h
             has it) or touches no allocator: both families compile to these bytes, so the code does not decide.
The library's family (from its name) is compared with the code's. ECString's own members (ECBase::ECString::...) are
members of the pool string's derived class: the code proving 'pool' agrees with them.
usage: python tools/bighdr/string_family.py -> build/bighdr/string-family.tsv, and the disagreements
"""

import csv
import functools
import re
from pathlib import Path

import capstone
import pefile

ROOT = Path(__file__).resolve().parents[2]
B = ROOT / "build" / "bighdr"
EXE = Path(r"C:\project\DAOAddressLibrary\game\gog\DAOrigins.exe")
ALLOC = {0x00413660: "std", 0x00413700: "pool"}
COPY = {
    0x004057D0: "std",
    0x00405EB0: "pool",
    0x004C0C40: "poolnarrow",
    0x004012A0: "stdnarrow",
}


@functools.lru_cache(maxsize=1)
def function_starts():
    return sorted(
        int(r["gog-1.05"], 16)
        for r in csv.DictReader(
            open(
                Path("C:/project/DAOAddressLibrary/data/addresses.csv"),
                encoding="utf-8",
            )
        )
        if r["kind"] == "function" and r["gog-1.05"]
    )


def calls(pe, md, addr, limit=0x600):
    import bisect

    starts = function_starts()
    base = pe.OPTIONAL_HEADER.ImageBase
    i = bisect.bisect_right(starts, addr)
    if i < len(starts):
        limit = min(limit, starts[i] - addr)
    data = pe.get_data(addr - base, limit)
    out, seen_ret = [], False
    for i in md.disasm(data, addr):
        if i.mnemonic == "call" and i.op_str.startswith("0x"):
            out.append((i.address, int(i.op_str, 16)))
        if i.mnemonic.startswith("ret") or i.mnemonic == "int3":
            # functions may have several returns; stop at padding
            if i.mnemonic == "int3":
                break
            seen_ret = True
        if seen_ret and i.mnemonic == "int3":
            break
    return out


def main():
    rows = list(
        csv.DictReader(open(B / "string-members.tsv", encoding="utf-8"), delimiter="\t")
    )
    pe = pefile.PE(str(EXE), fast_load=True)
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    addrs = {int(r["address"], 16): r for r in rows}
    callmap = {a: calls(pe, md, a) for a in addrs}
    settled = {}
    for a, cs in callmap.items():
        for at, t in cs:
            if t in ALLOC and re.search(r"::_Copy|::_Grow", addrs[a]["name"]):
                settled[a] = (ALLOC[t], "allocates: call 0x%08X at 0x%08X" % (t, at))
                break
            if t in COPY:
                settled[a] = (COPY[t], "copies: call _Copy 0x%08X at 0x%08X" % (t, at))
                break
    changed = True
    while changed:
        changed = False
        for a, cs in callmap.items():
            if a in settled:
                continue
            for at, t in cs:
                if t in settled and settled[t][0] in ("std", "pool"):
                    settled[a] = (
                        settled[t][0],
                        "calls 0x%08X (%s) at 0x%08X" % (t, settled[t][0], at),
                    )
                    changed = True
                    break
    out = B / "string-family.tsv"
    dis = []
    with open(out, "w", encoding="utf-8") as fo:
        fo.write(
            "address\tname\tlibrary_family\tlibrary_evidence\tcode_family\tcode_evidence\tagrees\n"
        )
        for a in sorted(addrs):
            r = addrs[a]
            lib = r["family"]
            code, ev = settled.get(
                a,
                (
                    "undecided",
                    "no allocator, _Copy or settled callee: both families compile to it",
                ),
            )
            libcmp = {"ecstring": "pool", "std-free": "std"}.get(lib, lib)
            agrees = (
                "n/a" if code == "undecided" else ("yes" if libcmp == code else "NO")
            )
            fo.write(
                "0x%08X\t%s\t%s\t%s\t%s\t%s\t%s\n"
                % (a, r["name"], lib, r["evidence"], code, ev, agrees)
            )
            if agrees == "NO":
                dis.append((a, r["name"], lib, code, ev))
    from collections import Counter

    c = Counter()
    for a in addrs:
        code = settled.get(a, ("undecided",))[0]
        c[(addrs[a]["family"], code)] += 1
    for k, v in sorted(c.items()):
        print("library %-10s code %-10s %d" % (k[0], k[1], v))
    print("disagreements:")
    for d in dis:
        print("  0x%08X %s: library %s, code %s (%s)" % d)


if __name__ == "__main__":
    main()
