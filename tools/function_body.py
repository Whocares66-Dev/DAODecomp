"""Physical ranges owned by one VC8 function. End addresses are exclusive."""

from bisect import bisect_right
from dataclasses import dataclass
from functools import lru_cache
import re
import struct

import daodb


# Public symbols in the verified VC8 floor MASM object (GOG 1.05).
CRT_ENTRIES = {0x008E6150: "_floor_pentium4", 0x008F841C: "_floor_default"}


@lru_cache(None)
def catalog():
    return sorted(
        set(CRT_ENTRIES)
        | {a for a, row in daodb.table().items() if row["kind"] == "function"}
    )


def crosses_entry(start, end):
    entries = catalog()
    return bisect_right(entries, start - 1) != bisect_right(entries, end - 1)


@dataclass(frozen=True)
class Span:
    start: int
    end: int
    kind: str
    evidence: str
    main: bool = True

    @property
    def size(self):
        return self.end - self.start


def indexed_tables(pe, facts, ranges):
    """Only take consecutive words in a fact gap that a real indexed jump uses
    and whose contents identify instruction starts in this function."""
    starts = {
        int(x, 16)
        for x in re.findall(r"(?im)^([0-9a-f]+):", facts.get("disassembly", ""))
    }
    tables = {}
    for br in facts.get("branches", []):
        if br["kind"] != "switch":
            continue
        site = int(br["address"], 16)
        raw = pe.read(site, 7)
        if raw[:2] != b"\xff\x24" or raw[2] & 0xC7 != 0x85:
            continue
        (ptr,) = struct.unpack_from("<I", raw, 3)
        # Some hand-coded tables have a biased displacement into instructions.
        # Find the actual aligned pointer run inside the gap.
        for (_, left), (right, _) in zip(ranges, ranges[1:], strict=False):
            begin = (left + 3) & ~3
            if not begin < right or not begin - 32 <= ptr < right or (begin - ptr) % 4:
                continue
            end = begin
            targets = []
            while end + 4 <= right:
                (target,) = struct.unpack("<I", pe.read(end, 4))
                if target not in starts:
                    break
                targets.append(target)
                end += 4
            if targets:
                tables[begin] = (end, targets)
    return tables


def eh_targets(pe, addr):
    """VC8 FuncInfo is identified by its magic in the registered handler.
    Read unwind actions and catch entry pointers, never infer EH from distance."""
    result = {}
    head = pe.read(addr, 32)
    for m in re.finditer(rb"\x6a\xff\x68(....)", head, re.S):
        (handler,) = struct.unpack("<I", m[1])
        if pe.section_of(handler) != ".text":
            continue
        from daocheck import disasm

        for _, _, ins in disasm(pe.read(handler, 96), handler):
            if ins.startswith("mov eax, 0x"):
                info = int(ins.split()[-1], 16)
                if pe.section_of(info) == ".rdata":
                    magic, n, actions, tries, blocks = struct.unpack(
                        "<5I", pe.read(info, 20)
                    )
                    if (
                        magic & 0x1FFFFFFF in (0x19930520, 0x19930521, 0x19930522)
                        and n < 4096
                        and tries < 4096
                    ):
                        result[handler] = "registered C++ handler"
                        for _, action in struct.iter_unpack(
                            "<iI", pe.read(actions, 8 * n) if n else b""
                        ):
                            if pe.section_of(action) == ".text":
                                result[action] = "FuncInfo unwind map"
                        for *_try_head, count, catches in struct.iter_unpack(
                            "<5I", pe.read(blocks, 20 * tries) if tries else b""
                        ):
                            if count < 4096:
                                for *_catch_head, target in struct.iter_unpack(
                                    "<4I",
                                    pe.read(catches, 16 * count) if count else b"",
                                ):
                                    if pe.section_of(target) == ".text":
                                        result[target] = "FuncInfo catch map"
            if ins.startswith(("jmp ", "ret")):
                break
    return result


def body(pe, addr, facts=None):
    from daocheck import trailing_switch_end

    facts = (daodb.facts(addr) or {}) if facts is None else facts
    rr = sorted((int(lo, 16), int(hi, 16) + 1) for lo, hi in facts.get("ranges", []))
    if not any(lo == addr for lo, _ in rr):
        return []
    entries = catalog()
    lines = [
        (int(a, 16), t.strip().upper())
        for a, t in re.findall(
            r"(?im)^([0-9a-f]+):[ \t]+([^\r\n]+)", facts.get("disassembly", "")
        )
    ]
    targets = eh_targets(pe, addr)
    scopes = seh4_pieces(pe, addr, facts)
    targets.update({start: why for start, (_, why) in scopes.items()})
    tables = indexed_tables(pe, facts, rr) if len(rr) > 1 else {}
    spans = []
    for lo, hi in rr:
        next_i = bisect_right(entries, lo)
        if (
            lo != addr
            and lo not in targets
            and (
                lo in CRT_ENTRIES
                or daodb.table().get(lo, {}).get("kind") == "function"
                or daodb.facts(lo)
            )
        ):
            spans.append(
                Span(
                    lo,
                    hi,
                    "separate entry",
                    CRT_ENTRIES.get(lo, "independent function record"),
                    False,
                )
            )
            continue
        limit = min(hi, entries[next_i]) if next_i < len(entries) else hi
        incoming = any(
            re.match(r"J\w+\s+0X([0-9A-F]+)$", t)
            and lo <= int(t.split()[-1], 16) < limit
            for a, t in lines
            if not lo <= a < limit
        )
        switch = any(lo <= x < limit for _, tt in tables.values() for x in tt)
        evidence = (
            "function entry"
            if lo == addr
            else targets.get(lo)
            or (
                "branch target"
                if incoming
                else "indexed switch target"
                if switch
                else "Ghidra owned range"
            )
        )
        kind = "EH funclet" if lo in targets else "ordinary code"
        main = lo == addr
        if spans and lo > addr and spans[-1].main:
            end = spans[-1].end
            gap = lo - end
            before = [t for a, t in lines if spans[-1].start <= a < end]
            # Include the inter-block bytes only with bounded, local evidence.
            intervening = entries[
                bisect_right(entries, end - 1) : bisect_right(entries, lo)
            ]
            if (
                0 <= gap <= 512
                and all(e in targets for e in intervening)
                and (
                    incoming
                    or switch
                    or lo in targets
                    or (before and before[-1].startswith("CALL "))
                )
            ):
                main = True
                cursor = end
                for start, (stop, _) in sorted(tables.items()):
                    if end <= start < stop <= lo:
                        if cursor < start:
                            spans.append(
                                Span(
                                    cursor,
                                    start,
                                    "inter-block bytes",
                                    "before indexed table",
                                )
                            )
                        spans.append(
                            Span(start, stop, "jump table", "indexed dispatch")
                        )
                        cursor = stop
                if cursor < lo:
                    spans.append(
                        Span(
                            cursor,
                            lo,
                            "EH funclet" if cursor in targets else "inter-block bytes",
                            targets.get(cursor, "between owned blocks"),
                        )
                    )
        spans.append(Span(lo, limit, kind, evidence, main))
        if hi > limit:
            spans.append(
                Span(
                    limit,
                    hi,
                    "separate entry",
                    CRT_ENTRIES.get(limit, "independent function record"),
                    False,
                )
            )
    last = next(s for s in reversed(spans) if s.main)
    end = last.end
    table_end = trailing_switch_end(pe, addr, end, facts.get("branches", []))
    if table_end and bisect_right(entries, end - 1) == bisect_right(
        entries, table_end - 1
    ):
        table = (end + 3) & ~3
        if table > end:
            spans.append(Span(end, table, "alignment", "aligned table start"))
        spans.append(Span(table, table_end, "jump table", "bounds-checked dispatch"))
    elif packed := compressed_switch(pe, addr, end, facts):
        spans.extend(packed)
    elif trailing := bounded_pointer_tables(pe, end, facts, spans):
        spans.extend(trailing)
    else:
        # Scope tables can follow the epilogue of a multi-range body.
        while end in scopes:
            stop, why = scopes[end]
            spans.append(Span(end, stop, "EH funclet", why))
            end = stop
        if scopes:
            # A noreturn call (e.g. abort) can hide the compiler's epilogue
            # immediately after an except block. Verify the linked epilogue.
            tail = pe.read(end, 6)
            if tail[0] == 0xE8 and tail[5] == 0xC3 and not crosses_entry(end, end + 6):
                callee = end + 5 + struct.unpack_from("<i", tail, 1)[0]
                if daodb.table().get(callee, {}).get("name") == "_SEH_epilog4":
                    spans.append(
                        Span(end, end + 6, "ordinary code", "SEH4 epilogue and return")
                    )
    for target, why in sorted(targets.items()):
        if any(s.start <= target < s.end for s in spans):
            continue
        records = (daodb.facts(target) or {}).get("ranges", [])
        for lo, hi in records:
            spans.append(Span(int(lo, 16), int(hi, 16) + 1, "EH funclet", why, False))
    return catch_continuations(pe, addr, spans, lines)


def seh4_entries(pe, addr):
    """VC8 registers a scope table with _SEH_prolog4. Each record names its
    enclosing scope and separate filter/handler or a single __finally."""
    head = pe.read(addr, 21)
    if head[0] == 0x6A and head[2] == 0x68 and head[7] == 0xE8:
        prolog = addr + 12 + struct.unpack_from("<i", head, 8)[0]
        if daodb.table().get(prolog, {}).get("name") != "_SEH_prolog4":
            return {}
        (scope,) = struct.unpack_from("<I", head, 3)
    elif (
        head.startswith(b"\x55\x8b\xec\x6a\xfe\x68")
        and head[10] == 0x68
        and head[15:] == b"\x64\xa1\0\0\0\0"
    ):
        # Inline registration: push -2; push scope; push _except_handler4;
        # mov eax, fs:[0]. The table layout is identical to _SEH_prolog4's.
        (handler,) = struct.unpack_from("<I", head, 11)
        if daodb.table().get(handler, {}).get("name") != "_except_handler4":
            return {}
        (scope,) = struct.unpack_from("<I", head, 6)
    else:
        return {}
    if pe.section_of(scope) != ".rdata":
        return {}
    entries = {}
    for index in range(256):
        try:
            outer, filter_va, handler = struct.unpack(
                "<iII", pe.read(scope + 16 + index * 12, 12)
            )
        except ValueError:
            break
        if outer != -2 and not 0 <= outer < index or pe.section_of(handler) != ".text":
            break
        if filter_va:
            if pe.section_of(filter_va) != ".text":
                break
            entries[filter_va] = "SEH4 filter"
            entries[handler] = "SEH4 exception handler"
        else:
            entries[handler] = "SEH4 finally"
    return entries


def single_range_end(start, facts=None):
    if facts is None:
        facts = daodb.facts(start) or {}
    pieces = facts.get("ranges", [])
    if len(pieces) == 1 and int(pieces[0][0], 16) == start:
        end = int(pieces[0][1], 16) + 1
        if start < end:
            return end


def seh4_pieces(pe, addr, facts):
    from daocheck import disasm

    entries = seh4_entries(pe, addr)
    if not entries:
        return {}
    records = {start: daodb.facts(start) or {} for start in entries}
    normal_calls = {
        c.get("address")
        for record in [facts, *records.values()]
        for c in record.get("callees", [])
    }
    result = {}
    for start, why in entries.items():
        end = single_range_end(start, records[start])
        if end is None:
            continue
        result[start] = (end, why)
        # Exceptional entry restores registers, then falls through to the same
        # cleanup the ordinary path calls. Ghidra splits them at that call target.
        if why == "SEH4 finally" and "0x%08X" % end in normal_calls:
            ins = disasm(pe.read(start, end - start), start)
            if all(text.startswith(("mov ", "xor ", "lea ")) for _, _, text in ins):
                stop = single_range_end(end)
                if stop:
                    result[end] = (stop, "SEH4 normal cleanup")
    return result


def adjacent_finally_end(pe, addr, end):
    if seh4_entries(pe, addr).get(end) == "SEH4 finally":
        return single_range_end(end)


def bounded_pointer_tables(pe, end, facts, spans):
    """A terminal dispatch table may have a register bound, or share the tail
    with other switches. Bound the pointer run at the next independent entry.
    Every word must target an instruction in this body's main ranges.
    """
    sites = [
        int(b["address"], 16)
        for b in facts.get("branches", [])
        if b["kind"] == "switch"
    ]
    if not sites:
        return []
    main = [s for s in spans if s.main and s.kind == "ordinary code"]

    def owned(p):
        return any(s.start <= p < s.end for s in main)

    bases = set()
    for site in sites:
        if not owned(site):
            continue
        raw = pe.read(site, 7)
        if raw[:2] == b"\xff\x24" and raw[2] & 0xC7 == 0x85 and raw[2] != 0xA5:
            bases.add(struct.unpack_from("<I", raw, 3)[0])
    start = (end + 3) & ~3
    if start not in bases:
        return []
    entries = catalog()
    idx = bisect_right(entries, end - 1)
    if idx == len(entries):
        return []
    limit = entries[idx]
    if not start < limit <= start + 65536:
        return []
    starts = {
        int(a, 16)
        for a in re.findall(r"(?im)^([0-9a-f]+):", facts.get("disassembly", ""))
    }
    pos = start
    while pos + 4 <= limit:
        (target,) = struct.unpack("<I", pe.read(pos, 4))
        if target not in starts or not owned(target):
            break
        pos += 4
    if (
        pos == start
        or limit - pos > 15
        or any(b != 0xCC for b in pe.read(pos, limit - pos))
    ):
        return []
    boundaries = [start, *sorted(b for b in bases if start < b < pos), pos]
    if any((b - start) % 4 for b in boundaries):
        return []
    result = (
        [Span(end, start, "alignment", "aligned table start")] if end < start else []
    )
    return result + [
        Span(a, b, "jump table", "indexed pointers before next function")
        for a, b in zip(boundaries, boundaries[1:], strict=False)
    ]


def main_size(spans):
    return sum(s.size for s in spans if s.main) or None


def index_bounds(prefix, register):
    """Return (first index, count) for a byte lookup guarded by unsigned JA."""
    if len(prefix) < 2 or not prefix[-1].startswith("ja "):
        return None
    pos = len(prefix) - 2
    if prefix[pos].startswith("fld "):  # x87 load preserves flags and GPRs
        pos -= 1
    if pos < 0:
        return None
    cmp = re.fullmatch(r"cmp (e\w+), (0x[0-9a-f]+|\d+)", prefix[pos])
    if not cmp or int(cmp[2], 0) >= 65536:
        return None
    count = int(cmp[2], 0) + 1
    if cmp[1] == register:
        return 0, count
    # A biased table can use the original index after checking index - first.
    if pos:
        lea = re.fullmatch(
            r"lea (e\w+), \[(e\w+) - (0x[0-9a-f]+|\d+)\]", prefix[pos - 1]
        )
        if lea and lea[1] == cmp[1] and lea[2] == register:
            return int(lea[3], 0), count
    return None


def compressed_switch(pe, addr, end, facts):
    """Two-level dispatch: CMP/JA bounds a byte map whose values index pointers."""
    from daocheck import disasm

    starts = {
        int(x, 16)
        for x in re.findall(r"(?im)^([0-9a-f]+):", facts.get("disassembly", ""))
    }
    branches = [b for b in facts.get("branches", []) if b["kind"] == "switch"]
    if len(branches) != 1:
        return []
    site = int(branches[0]["address"], 16)
    if not addr <= site < end:
        return []
    block = max(
        (
            int(lo, 16)
            for lo, hi in facts.get("ranges", [])
            if int(lo, 16) <= site <= int(hi, 16)
        ),
        default=addr,
    )
    listing = disasm(pe.read(block, site - block + 7), block)
    if len(listing) < 4 or listing[-1][0] != site - block:
        return []
    lookup, dispatch = (r[2] for r in listing[-2:])
    m = re.fullmatch(r"movzx (e\w+), byte ptr \[(e\w+) \+ (0x[0-9a-f]+)\]", lookup)
    j = re.fullmatch(r"jmp dword ptr \[(e\w+)\*4 \+ (0x[0-9a-f]+)\]", dispatch)
    bounds = index_bounds([row[2] for row in listing[:-2]], m[2]) if m else None
    if not (bounds and j and m[1] == j[1]):
        return []
    first, count = bounds
    table, mapping = int(j[2], 16), int(m[3], 16) + first
    if (
        table != (end + 3) & ~3
        or not table < mapping
        or count > 65536
        or mapping - table > 1024
    ):
        return []
    indices = pe.read(mapping, count)
    if (max(indices) + 1) * 4 != mapping - table or crosses_entry(end, mapping + count):
        return []
    if any(
        t not in starts
        for (t,) in struct.iter_unpack("<I", pe.read(table, mapping - table))
    ):
        return []
    align = (
        [Span(end, table, "alignment", "aligned table start")] if end < table else []
    )
    return align + [
        Span(table, mapping, "jump table", "two-level dispatch"),
        Span(mapping, mapping + count, "switch index table", "bounds-checked byte map"),
    ]


def catch_continuations(pe, addr, spans, lines):
    """Follow the ordinary continuation returned by a VC8 catch in EAX.
    Only grow through known catches or reachable, contiguous instructions."""
    import capstone
    from dataclasses import replace

    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    end = max(s.end for s in spans if s.main)
    catches = {
        s.start: s
        for s in spans
        if s.kind == "EH funclet" and s.evidence == "FuncInfo catch map" and not s.main
    }
    if end not in catches:
        return spans
    pending = {
        int(t.split()[-1], 16) for _, t in lines if re.fullmatch(r"J\w+ 0X[0-9A-F]+", t)
    }

    def direct(text):
        return int(text, 16) if re.fullmatch(r"0x[0-9a-f]+", text) else None

    limit = end
    while True:
        if end in catches:
            part = catches[end]
            spans[spans.index(part)] = replace(part, main=True)
            ins = list(md.disasm_lite(pe.read(end, part.size), end))
            end = part.end
            if (
                len(ins) > 1
                and ins[-1][2] == "ret"
                and ins[-2][2] == "mov"
                and ins[-2][3].startswith("eax, 0x")
            ):
                pending.add(int(ins[-2][3][5:], 16))
            if (
                ins
                and ins[-1][2] == "call"
                and daodb.table().get(direct(ins[-1][3]), {}).get("name")
                == "_CxxThrowException"
            ):
                if pe.read(end, 1) == b"\xcc" and not crosses_entry(end, end + 1):
                    spans.append(
                        Span(end, end + 1, "EH funclet", "unreachable trap after throw")
                    )
                    end += 1
            continue
        if end not in pending or crosses_entry(end, end + 1):
            break
        # Stop before a separate catalogued entry or a known funclet.
        entries = catalog()
        i = bisect_right(entries, end)
        limit = min(
            [end + 65536, *(entries[i : i + 1]), *(p for p in catches if p > end)]
        )
        start = end
        reachable = True
        for at, n, op, args in md.disasm_lite(pe.read(end, limit - end), end):
            if not reachable and at not in pending or op == "int3":
                break
            if op.startswith("j") and direct(args) is not None:
                pending.add(direct(args))
            end = at + n
            reachable = op != "jmp" and not op.startswith("ret")
        if end == start:
            break
        spans.append(
            Span(start, end, "ordinary code", "catch return and branch targets")
        )
    return sorted(spans, key=lambda s: s.start)
