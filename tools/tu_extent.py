"""Propose an original translation unit (object file) around an address, from the exe's layout and the library.

The linker kept each object file's functions contiguous and in the object's order, so a run of neighbouring
functions from one family (namespace or class) is a candidate object. Two kinds of function sit inside such a run
without being written in its .cpp:
- COMDAT copies of inline or template functions (STL instantiations, header-inline members), which land in the
  first object (in link order) that emits them;
- folded stubs (Stub::*), which the linker shares across objects.
And members of the run's classes found elsewhere in the exe are, by the same rule, inline members defined in a
header, emitted with the first user that did not inline them.

The placement test that tells them apart (2026-11-24, Gff4 pilot):
- a function that sits in the run although callers exist in an EARLIER object was defined out of line in this
  object (a COMDAT would have gone with that earlier caller);
- a member of the run's classes that sits outside the run, just before its lowest caller, is a COMDAT of an
  inline header member;
- a function whose callers all come later is ambiguous on placement alone.

usage: python tools/tu_extent.py <address> [--stop N] [--json out.json]
  --stop N: end the run after N consecutive functions of another family (default 2); STL, compiler-made,
            Stub:: and unnamed functions never end it.
The whole-exe version is tools/tu_map.py (every object, with static-data, initialiser and funclet evidence,
and the readiness cross-check); this tool stays the quick look at one address.
Callers come from the facts store (Ghidra's references, tools/daodb.py facts()); without facts, a raw scan of
E8 calls in .text.
"""

import argparse
import bisect
import json
import re
import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import daodb  # noqa: E402

NEUTRAL = re.compile(
    r"^(std::|stdext::|Stub::|Catch|Unwind|`|\?|_|ATL::|operator |FUN_)|scalar deleting|vector deleting"
    r"|`dynamic|::s_default$|^ECBase::ECDynArray<|^GraphicsStructures::Array<"
)


def family(name):
    """The run key of a name: its outermost namespace and class (Gff4::File::X -> Gff4); None if neutral."""
    if not name or NEUTRAL.search(name):
        return None
    base = daodb.strip_templates(name) if hasattr(daodb, "strip_templates") else name
    parts = base.split("::")
    return parts[0] if len(parts) > 1 else "(global)"


def owner(name):
    """Class part of a member name: Gff4::BlockRef::GetField -> Gff4::BlockRef."""
    base = daodb.strip_templates(name) if name else ""
    return base.rsplit("::", 1)[0] if "::" in base else ""


_CACHE = {}


def e8_callers():
    out = _CACHE.get("e8")
    if out is None:
        import pefile

        pe = pefile.PE(
            str(daodb.EXE)
            if hasattr(daodb, "EXE")
            else r"C:\project\DAOAddressLibrary\game\gog\DAOrigins.exe",
            fast_load=True,
        )
        ib = pe.OPTIONAL_HEADER.ImageBase
        text = next(s for s in pe.sections if s.Name.startswith(b".text"))
        base, data = ib + text.VirtualAddress, text.get_data()
        out = {}
        for i in range(len(data) - 5):
            if data[i] == 0xE8:
                dest = (
                    base + i + 5 + struct.unpack_from("<i", data, i + 1)[0]
                ) & 0xFFFFFFFF
                out.setdefault(dest, []).append(base + i)
        _CACHE["e8"] = out
    return out


def callers(address):
    f = daodb.facts(address)
    raw = f.get("callers") if f else None
    if isinstance(raw, str):
        raw = [int(m, 16) for m in re.findall(r"'address': '0x([0-9A-Fa-f]+)'", raw)]
    elif isinstance(raw, list):
        raw = [
            int(c["address"], 16) if isinstance(c, dict) else int(str(c), 16)
            for c in raw
        ]
    if raw:
        return sorted(raw)
    return sorted(e8_callers().get(address, []))


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("address")
    ap.add_argument("--stop", type=int, default=3)
    ap.add_argument("--json")
    a = ap.parse_args()
    seed = int(a.address, 16)
    t = daodb.table()
    fn = sorted(
        (addr, r.get("name", ""))
        for addr, r in t.items()
        if r.get("kind") == "function"
    )
    addrs = [x for x, _ in fn]
    i = bisect.bisect_left(addrs, seed)
    fam = family(fn[i][1])

    def walk(step):
        j, other, last_in = i, 0, i
        while 0 <= j + step < len(fn):
            j += step
            f = family(fn[j][1])
            if f is None:
                continue
            if f == fam:
                other, last_in = 0, j
            else:
                other += 1
                if other >= a.stop:
                    break
        return last_in

    lo, hi = walk(-1), walk(1)
    run = fn[lo : hi + 1]
    start, end = run[0][0], (fn[hi + 1][0] if hi + 1 < len(fn) else run[-1][0] + 1)
    classes = {owner(n) for _, n in run if family(n) == fam and owner(n)}

    # source files that define each address
    src = {}
    for p in daodb.src_files():
        for m in re.finditer(
            r"//\s*FUNCTION:\s*0x([0-9A-Fa-f]+)",
            p.read_text(encoding="utf-8", errors="replace"),
        ):
            src.setdefault(int(m.group(1), 16), []).append(
                p.relative_to(daodb.REPO).as_posix()
            )

    rows = []
    for addr, name in run:
        c = callers(addr)
        earlier = [x for x in c if x < start]
        inside = [x for x in c if start <= x < end]
        if family(name) is None:
            kind = "comdat/neutral"
        elif earlier:
            kind = "defined here"  # a COMDAT would have gone with the earlier caller's object
        elif inside or not c:
            kind = "here (ambiguous)"
        else:
            kind = "here (callers later)"
        rows.append(
            dict(
                address="0x%08X" % addr,
                name=name,
                kind=kind,
                callers=len(c),
                lowest="0x%08X" % c[0] if c else None,
                src=src.get(addr, []),
            )
        )

    # members of the run's classes outside the run
    def name_at(x):
        j = bisect.bisect_right(addrs, x) - 1
        return fn[j][1] if j >= 0 else ""

    outside = []
    for addr, name in fn:
        if (
            (addr < start or addr >= end)
            and owner(name) in classes
            and family(name) == fam
        ):
            c = callers(addr)
            first = c[0] if c else None
            if first is None:
                reading = "no callers: check"
            elif first < addr:
                reading = (
                    "placed after a caller: ICF-folded or a separate object: check"
                )
            elif family(name_at(first)) not in (fam, None) and first - addr < 0x8000:
                reading = (
                    "inline in a header (COMDAT placed with its first, foreign, user)"
                )
            elif family(name_at(first)) == fam:
                reading = "first user is the same family: another object of this family, or this unit is wider: check"
            else:
                reading = "elsewhere: check"
            outside.append(
                dict(
                    address="0x%08X" % addr,
                    name=name,
                    lowest="0x%08X" % first if first else None,
                    lowest_name=name_at(first) if first else None,
                    reading=reading,
                    src=src.get(addr, []),
                )
            )
    out = dict(
        seed="0x%08X" % seed,
        family=fam,
        start="0x%08X" % start,
        end="0x%08X" % end,
        classes=sorted(classes),
        functions=rows,
        members_elsewhere=outside,
    )
    if a.json:
        Path(a.json).write_text(json.dumps(out, indent=1), encoding="utf-8")
    print(
        "unit %s..%s  family %s  %d functions (%d in src)  classes: %s"
        % (
            out["start"],
            out["end"],
            fam,
            len(rows),
            sum(1 for r in rows if r["src"]),
            ", ".join(sorted(classes)),
        )
    )
    for r in rows:
        print(
            "  %s %-22s %-60s %s"
            % (r["address"], r["kind"], r["name"][:60], " ".join(r["src"])[:70])
        )
    if outside:
        print("members of these classes outside the unit: %d" % len(outside))
        for r in outside:
            print(
                "  %s %-48s lowest caller %s  %s"
                % (r["address"], r["name"][:48], r["lowest"], r["reading"])
            )


if __name__ == "__main__":
    main()
