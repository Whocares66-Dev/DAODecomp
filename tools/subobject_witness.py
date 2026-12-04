#!/usr/bin/env python3
"""Composite subobject member witness extractor from constructors, destructors, and EH funclets.

Extracts non-trivial embedded member types and exact byte offsets directly from DAOrigins.exe
by data-flow tracking `this` (`ecx`) through a class's constructors, copy constructors,
destructors, and EH unwind funclets (`lea ecx, [reg + off]; call Member::Member / ~Member`).

Unlike scalar `[this+N]` witnesses (tools/member_witness.py), this proves composite types
(`ECBase::ECString`, `ECBase::ECDynArray<T>`, `std::vector<T>`, `std::map<...>`, `LocString`,
`SmartData::Attribute<...>`, etc.) upfront from the binary before decompiling consumers.

Usage:
    python tools/subobject_witness.py AddInItem CTlkTable Online::EntitlementInfo
    python tools/subobject_witness.py --json out.json AddInItem
"""

import argparse
import collections
import json
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import daodb  # noqa: E402
import header_gen  # noqa: E402

LINE = re.compile(r"^([\da-fA-F]{8}): (\w+)(?: (.*))?$")
REG = re.compile(r"^e(?:ax|cx|dx|bx|si|di|bp|sp)$")
LEA_MEM = re.compile(r"\[(e\w\w)(?:\s*([+-])\s*(0x[\da-f]+|\d+))?\]")
HEX_ADDR = re.compile(r"^0x[\da-f]+$")

# Known canonical engine/STL types whose folded ctor/dtor addresses map to one real C++ type.
KNOWN_SUBOBJECT_CALLEES = {
    0x004C0D90: ("ECBase::ECString", "ctor", 0x1C),
    0x004C0DB0: ("ECBase::ECString", "dtor", 0x1C),
    0x004C2480: ("ECBase::ECString", "ctor", 0x1C),
    0x004C2510: ("ECBase::ECString", "copy_ctor", 0x1C),
    0x004C2540: ("ECBase::ECString", "ctor", 0x1C),
    0x004C4140: ("ECBase::ECString", "ctor", 0x1C),
    0x004C42B0: ("ECBase::ECString", "ctor", 0x1C),
    0x004C2AB0: ("ECBase::ECString", "assign", 0x1C),
}


def classify_callee(va, names):
    """Return (type_name, role, known_size_or_None) if va is a subobject ctor/dtor/assign, else None."""
    if va in KNOWN_SUBOBJECT_CALLEES:
        return KNOWN_SUBOBJECT_CALLEES[va]
    name = names.get(va) or ""
    if not name or name.startswith(("FUN_", "Stub::", "_")):
        return None
    base_name = re.sub(r"\([^()]*\)$", "", name)
    # Find last :: outside <>
    depth = 0
    split_at = -1
    for i in range(len(base_name) - 1):
        ch = base_name[i]
        if ch == "<":
            depth += 1
        elif ch == ">":
            depth -= 1
        elif depth == 0 and base_name[i : i + 2] == "::":
            split_at = i
    if split_at < 0:
        return None
    owner = base_name[:split_at]
    method = base_name[split_at + 2 :]
    owner_short = owner.split("<", 1)[0].split("::")[-1]
    if method == owner_short:
        return (owner, "ctor", None)
    if method == "~" + owner_short or method == "_Tidy":
        return (owner, "dtor", None)
    if method == "operator=":
        return (owner, "assign", None)
    return None


def find_class_lifecycle_funcs(cls, table):
    """Find constructors, copy constructors, and destructors of cls (plus direct EH unwind funclets)."""
    short = cls.split("::")[-1]
    prefix = cls + "::"
    funcs = []
    for va, row in sorted(table.items()):
        if row.get("kind") != "function":
            continue
        n = row.get("name") or ""
        if not n.startswith(prefix):
            continue
        rest = n[len(prefix) :]
        m = rest.split("(", 1)[0]
        if "deleting destructor" in rest or "adjustor" in rest:
            continue
        if m == short:
            funcs.append((va, n, "ctor"))
        elif m == "~" + short:
            funcs.append((va, n, "dtor"))
    return funcs


def scan_function_subobjects(va, fn_name, fn_role, names, rtti_bases):
    """Forward data-flow tracking of `this` through one ctor/dtor, recording every subobject call."""
    f = daodb.facts(va) or {}
    disasm = (f.get("disassembly") or "").lower().replace("\r", "")
    lines = []
    for raw in disasm.splitlines():
        m = LINE.match(raw.strip())
        if m:
            lines.append((int(m.group(1), 16), m.group(2), (m.group(3) or "").strip()))
    if not lines:
        return []

    # Build CFG basic blocks
    starts = {lines[0][0]}
    for i, (_, op, arg) in enumerate(lines):
        if op.startswith(("j", "ret", "loop")):
            if HEX_ADDR.match(arg):
                starts.add(int(arg, 16))
            if i + 1 < len(lines):
                starts.add(lines[i + 1][0])
    blocks = {}
    cur = None
    for row in lines:
        if row[0] in starts:
            cur = blocks[row[0]] = []
        cur.append(row)

    first = lines[0][0]
    incoming = {first: {"ecx": 0}}
    after = dict(zip(blocks, list(blocks)[1:], strict=False))
    queue = [first]
    found = {}  # (site, offset, typ, role) -> dict

    while queue:
        bstart = queue.pop()
        aliases = dict(incoming[bstart])
        block = blocks[bstart]
        for site, op, args in block:
            dest, _, src = args.partition(", ")
            if op in ("call", "jmp") and HEX_ADDR.match(dest):
                callee = int(dest, 16)
                if "ecx" in aliases:
                    off = aliases["ecx"]
                    info = classify_callee(callee, names)
                    if info:
                        typ, role, ksz = info
                        # Distinguish direct base-class subobject calls from own members
                        is_base = off in rtti_bases and typ in rtti_bases[off]
                        key = (site, off, typ, role)
                        found[key] = dict(
                            offset=off,
                            type=typ,
                            role=role,
                            is_base=is_base,
                            known_size=ksz,
                            callee="0x%08X" % callee,
                            callee_name=names.get(callee) or "",
                            site="0x%08X" % site,
                            in_func="0x%08X %s" % (va, fn_name),
                            in_role=fn_role,
                        )
                if op == "call":
                    for r in ("eax", "ecx", "edx"):
                        aliases.pop(r, None)
                    # Note: VC8 __thiscall constructors return `this` in eax!
                    # Conservatively leave eax cleared unless needed.
                continue
            if op.startswith(("j", "ret", "loop")):
                continue
            if op == "mov" and REG.match(dest):
                if src in aliases:
                    aliases[dest] = aliases[src]
                else:
                    aliases.pop(dest, None)
            elif op == "lea" and REG.match(dest):
                m = LEA_MEM.search(src)
                if m and m.group(1) in aliases:
                    delta = int(m.group(3), 0) if m.group(3) else 0
                    if m.group(2) == "-":
                        delta = -delta
                    aliases[dest] = aliases[m.group(1)] + delta
                else:
                    aliases.pop(dest, None)
            elif (
                op in ("add", "sub")
                and dest in aliases
                and re.fullmatch(r"0x[\da-f]+|\d+", src)
            ):
                delta = int(src, 0)
                aliases[dest] += delta if op == "add" else -delta
            elif op in ("push", "cmp", "test", "nop") or op.startswith("f"):
                continue
            elif op in ("pop",):
                aliases.pop(dest, None)
            elif op in ("leave", "popad", "xchg", "rep"):
                aliases.clear()
            else:
                if REG.match(dest):
                    aliases.pop(dest, None)
                else:
                    for r in list(aliases):
                        if dest in (r[1:], r[1] + "h", r[1] + "l"):
                            aliases.pop(r, None)

        _, last_op, last_arg = block[-1]
        targets = [] if last_op in ("ret", "jmp", "int3") else [after.get(bstart)]
        if last_op.startswith(("j", "loop")) and HEX_ADDR.match(last_arg):
            targets.append(int(last_arg, 16))
        for t in targets:
            if t not in blocks:
                continue
            if t in incoming:
                merged = {k: v for k, v in incoming[t].items() if aliases.get(k) == v}
            else:
                merged = dict(aliases)
            if merged != incoming.get(t):
                incoming[t] = merged
                queue.append(t)

    return list(found.values())


def extract_class(cls, table=None, names=None, ev=None):
    table = daodb.table() if table is None else table
    names = (
        {
            va: r.get("name") or ""
            for va, r in table.items()
            if r.get("kind") == "function"
        }
        if names is None
        else names
    )
    ev = header_gen.exe_evidence() if ev is None else ev

    rtti_bases = collections.defaultdict(set)
    rec = ev.records.get(cls)
    if rec:
        for b in rec.get("bases", []):
            if isinstance(b.get("offset"), int):
                rtti_bases[b["offset"]].add(b["class"])

    funcs = find_class_lifecycle_funcs(cls, table)
    raw_obs = []
    for va, fn_name, role in funcs:
        raw_obs.extend(scan_function_subobjects(va, fn_name, role, names, rtti_bases))

    # Group by (offset, type)
    by_off = collections.defaultdict(list)
    for ob in raw_obs:
        if ob["offset"] < 0:
            continue
        by_off[(ob["offset"], ob["type"], ob["is_base"])].append(ob)

    members = []
    for (off, typ, is_base), obs in sorted(by_off.items()):
        roles = sorted({o["role"] for o in obs})
        sites = sorted({o["site"] for o in obs})
        members.append(
            dict(
                offset=off,
                offset_hex=hex(off),
                type=typ,
                is_base=is_base,
                roles=roles,
                known_size=obs[0]["known_size"],
                sites=sites[:4],
                count=len(obs),
            )
        )
    return dict(
        cls=cls,
        lifecycle_funcs=[dict(va="0x%08X" % va, name=n, role=r) for va, n, r in funcs],
        subobjects=members,
    )


def main():
    ap = argparse.ArgumentParser(
        description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter
    )
    ap.add_argument(
        "classes", nargs="+", help="qualified class names (e.g. AddInItem CTlkTable)"
    )
    ap.add_argument("--json", default=None, help="write results to JSON file")
    args = ap.parse_args()

    table = daodb.table()
    names = {
        va: r.get("name") or ""
        for va, r in table.items()
        if r.get("kind") == "function"
    }
    ev = header_gen.exe_evidence()

    results = []
    for cls in args.classes:
        res = extract_class(cls, table, names, ev)
        results.append(res)
        print("=== %s (%d lifecycle funcs) ===" % (cls, len(res["lifecycle_funcs"])))
        if not res["subobjects"]:
            print("  (no composite subobjects witnessed in ctors/dtors)")
        for m in res["subobjects"]:
            tag = "[BASE]" if m["is_base"] else "      "
            sz = ("size=%#x" % m["known_size"]) if m["known_size"] else ""
            print(
                "  +%-6s %s %-52s roles=%-18s %s (%s)"
                % (
                    m["offset_hex"],
                    tag,
                    m["type"],
                    ",".join(m["roles"]),
                    sz,
                    ", ".join(m["sites"][:2]),
                )
            )

    if args.json:
        Path(args.json).write_text(json.dumps(results, indent=2), encoding="utf-8")
        print("wrote", args.json)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
