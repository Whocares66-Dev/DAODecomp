"""Instruction alignment for diagnostics. It never masks bytes in the comparison."""

import difflib
import re
import struct

from coff import DIR32


def compiled_tables(coff, index, start, code):
    """Recognize relocated jump-table words through the COFF dispatch operand."""
    rels = {
        o - start: coff.symbols[i]
        for o, i, k in coff.sections[index]["relocs"]
        if k == DIR32 and start <= o < start + len(code)
    }
    words = {}
    for off, symbol in rels.items():
        if (
            off < 3
            or code[off - 3 : off - 1] != b"\xff\x24"
            or code[off - 1] & 0xC7 != 0x85
        ):
            continue
        if symbol["section"] != index or off + 4 > len(code):
            continue
        table = symbol["value"] - start + struct.unpack_from("<i", code, off)[0]
        while (
            table in rels and rels[table]["section"] == index and table + 4 <= len(code)
        ):
            words[table] = 4
            table += 4
        # A second relocation on the preceding MOVZX addresses the bounded
        # byte-to-case map directly after the pointers (MSVC compressed switch).
        site = off - 3
        if site >= 7 and code[site - 7 : site - 5] == b"\x0f\xb6" and site - 4 in rels:
            map_sym = rels[site - 4]
            base = (
                map_sym["value"] - start + struct.unpack_from("<i", code, site - 4)[0]
            )
            if map_sym["section"] != index or not words:
                continue
            from daocheck import disasm
            from function_body import index_bounds

            ins = disasm(code[:site], 0)
            if not ins:
                continue
            mov = re.fullmatch(
                r"movzx (e\w+), byte ptr \[(e\w+)(?: [+-] (?:0x[0-9a-f]+|\d+))?\]",
                ins[-1][2],
            )
            bounds = index_bounds([row[2] for row in ins[:-1]], mov[2]) if mov else None
            if bounds:
                first, count = bounds
                if base + first == table and table + count <= len(code):
                    words.update((i, 1) for i in range(table, table + count))
    return words


def instruction_rows(data, addr, words):
    from daocheck import disasm

    rows = []
    pos = 0
    for stop in [*sorted(words), len(data)]:
        if stop > pos:
            for off, n, text in disasm(data[pos:stop], addr + pos):
                op, _, args = text.partition(" ")
                rows.append(dict(offset=pos + off, size=n, mnemonic=op, operands=args))
        pos = stop + words.get(stop, 0)
    return rows


def pad(r):
    op, args = r["mnemonic"], r["operands"]
    if op == "nop":
        return True
    reg, _, source = args.partition(", ")
    return (
        op == "mov"
        and reg == source
        or op == "lea"
        and source in ("[" + reg + "]", "[" + reg + " + 0]")
    )


def diagnostics(addr, spans, orig, code, rep, words, aux):
    main = [s for s in spans if s.main]
    table = {}
    for s in main:
        if s.kind in ("jump table", "switch index table"):
            width = 4 if s.kind == "jump table" else 1
            table.update((p - addr, width) for p in range(s.start, s.end, width))
    left = instruction_rows(orig, addr, table)
    right = instruction_rows(rep["patched"], addr, words)

    def shape(r):
        op, args = r["mnemonic"], r["operands"]
        if re.fullmatch("0x[0-9a-f]+", args) and (op.startswith("j") or op == "call"):
            return op, "target"
        return op, args

    def padding_offsets(rows):
        offsets = {r["offset"] for r in rows if pad(r)}
        for i, r in enumerate(rows[:-1]):
            if r["mnemonic"] != "jmp" or not re.fullmatch("0x[0-9a-f]+", r["operands"]):
                continue
            j = i + 1
            while j < len(rows) and rows[j]["offset"] in offsets:
                j += 1
            if (
                j > i + 1
                and j < len(rows)
                and int(r["operands"], 16) == addr + rows[j]["offset"]
            ):
                offsets.add(r["offset"])
        return offsets

    left_pad, right_pad = padding_offsets(left), padding_offsets(right)
    changes = []
    structural = 0
    align = difflib.SequenceMatcher(
        None, list(map(shape, left)), list(map(shape, right)), autojunk=False
    )
    matching_targets = {
        addr + left[a + i]["offset"]: addr + right[b + i]["offset"]
        for a, b, n in align.get_matching_blocks()
        for i in range(n)
    }
    for tag, a, b, c, d in align.get_opcodes():
        for i in range(max(b - a, d - c)):
            x = left[a + i] if a + i < b else None
            y = right[c + i] if c + i < d else None
            if tag == "equal":
                if (
                    orig[x["offset"] : x["offset"] + x["size"]]
                    == rep["patched"][y["offset"] : y["offset"] + y["size"]]
                    and x["operands"] == y["operands"]
                ):
                    continue
                if shape(x)[1] == "target":
                    original_target = int(x["operands"], 16)
                    compiled_target = int(y["operands"], 16)
                    relocation = rep["relocs"].get(y["offset"] + 1)
                    if not (relocation and relocation[1] is None):
                        expected = matching_targets.get(
                            original_target, original_target
                        )
                        structural += int(expected != compiled_target)
            elif not (
                (x is None or x["offset"] in left_pad)
                and (y is None or y["offset"] in right_pad)
            ):
                structural += 1
            changes.append(dict(original=x, compiled=y))
    diffs = set(rep["diffs"])
    skips = [
        dict(
            offset=o,
            symbol=s,
            differing_offsets=sorted(diffs.intersection(range(o, o + 4))),
            reason="preceding opcode bytes differ",
        )
        for o, (s, w, _) in rep["relocs"].items()
        if w is None
    ]
    ranges = []
    for s in spans:
        offset = s.start - addr
        measured = (
            max(0, min(s.size, len(code) - offset)) if s.main else aux.get(s.start)
        )
        ranges.append(
            dict(
                address="0x%08X" % s.start,
                offset=offset,
                kind=s.kind,
                evidence=s.evidence,
                original_size=s.size,
                compiled_overlap=measured,
                in_main=s.main,
            )
        )
    return dict(
        ranges=ranges,
        original_table_size=sum(table.values()),
        compiled_table_size=sum(words.values()),
        original_code_size=len(orig) - sum(table.values()),
        compiled_code_size=len(code) - sum(words.values()),
        original_padding=sum(r["size"] for r in left if r["offset"] in left_pad),
        compiled_padding=sum(r["size"] for r in right if r["offset"] in right_pad),
        instruction_diffs=changes,
        differing_instructions=len(changes),
        structural_instruction_diffs=structural,
        skipped_relocations=skips,
        table_diffs=[
            dict(
                offset=o,
                original=orig[o : o + table.get(o, 0)].hex() if o in table else None,
                compiled=rep["patched"][o : o + words.get(o, 0)].hex()
                if o in words
                else None,
            )
            for o in sorted(table | words)
            if o not in table
            or o not in words
            or orig[o : o + table.get(o, 0)] != rep["patched"][o : o + words.get(o, 0)]
        ],
    )
