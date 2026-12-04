"""What the exe and the address library say about one function: the one implementation the header tools (method_check,
fill_headers, ...) share. Names come from daodb.table() (the address's primary row, as the comparison reads them);
signature rows from ghidra_fixes.csv (`signature` rows were read from the code); `ret N`, and whether the body reads
ecx before writing it, from the exe's .text (alloc_index holds the image and the disassembler)."""

import collections
import csv
import functools
import re

import alloc_index as A
import daodb
import header_spans
from capstone import x86

CONVENTIONS = ("__thiscall", "__cdecl", "__stdcall", "__fastcall")


def name_at(va):
    """the library's name of the function at va (its primary row), or None"""
    row = daodb.table().get(va)
    return row["name"] if row and row["kind"] == "function" else None


def is_function(va):
    """is there a library function row at va (named or not)?"""
    row = daodb.table().get(va)
    return bool(row and row["kind"] == "function")


@functools.lru_cache(None)
def _signatures():
    out = {}
    with open(
        daodb.ADDRLIB / "data" / "ghidra_fixes.csv", encoding="utf-8", errors="replace"
    ) as f:
        for r in csv.DictReader(f):
            if r["what"] == "signature":
                out[int(r["address"], 16)] = r["value"]
    return out


def signature(va):
    """the `signature` row for va (text), or None"""
    return _signatures().get(va)


Signature = collections.namedtuple("Signature", "ret conv name params has_this")


def parse_signature(value):
    """A signature row `RET __conv NAME(PARAMS)` as Signature(ret, conv, name, [parameter text], has_this); `this` is
    taken off the parameter list. Rows read from the code are named `f`. ValueError when the row is not of that shape."""
    value = re.sub(r"__declspec\s*\(\s*\w+\s*\)|\bnoalias\b|\brestrict\b", "", value)
    m = re.match(
        r"^(.*?)\s*(__thiscall|__cdecl|__stdcall|__fastcall)\s+([^(]*?)\s*\((.*)\)\s*$",
        value.strip(),
    )
    if not m:
        raise ValueError("unparsed signature / other convention: " + value[:60])
    params = header_spans.split_params(m.group(4))
    if params and params[0] == "void":
        params = []
    has_this = bool(params) and re.search(r"(?:^|[\s\*&])this$", params[0]) is not None
    if has_this:
        params = params[1:]
    return Signature(m.group(1), m.group(2), m.group(3), params, has_this)


def ret_n(va, _depth=0):
    """the function's `ret N` (0 for a plain ret), from its first ret; None if not found. A function whose body ends in
    an unconditional jump (no branch of its own reaches past it) is a tail call: its ret is the target's, never the
    bytes of the next function in the image."""
    o = va - A.T0
    if not 0 <= o < A.TSZ:
        return None
    furthest = va
    for ins in A.md.disasm(A.text[o : o + 0x4000], va):
        if ins.mnemonic == "ret":
            return ins.operands[0].imm if ins.operands else 0
        if ins.mnemonic == "int3":
            return None
        imm = (
            ins.operands[0].imm
            if (
                ins.mnemonic.startswith("j")
                and ins.operands
                and ins.operands[0].type == 2
            )
            else None
        )
        if ins.mnemonic == "jmp" and ins.address >= furthest:
            # no branch of the body reaches past this jump
            if imm is not None and name_at(imm):
                return (
                    ret_n(imm, _depth + 1) if _depth < 4 else None
                )  # a tail call: the target's ret
            if imm is None or imm <= ins.address:
                return None  # a backward or indirect jump ends the body (a loop back-edge or a jump table)
        if imm is not None and imm > furthest:
            furthest = imm  # a forward jump within the body: the body continues at least to its target
    return None


def reads_ecx_first(va):
    """does the body read ecx (this) before writing it? (a `push ecx` slot reservation and `xor ecx, ecx` are not reads)"""
    o = va - A.T0
    for ins in A.md.disasm(A.text[o : o + 0x200], va, 40):
        regs_r, regs_w = ins.regs_access()
        rr = {ins.reg_name(r) for r in regs_r}
        ww = {ins.reg_name(r) for r in regs_w}
        if ins.mnemonic == "push" and ins.op_str == "ecx":
            continue
        ops = ins.operands
        if (
            ins.mnemonic in ("mov", "movzx", "movsx")
            and len(ops) == 2
            and ops[0].type == x86.X86_OP_REG
            and ins.reg_name(ops[0].reg) in ("cx", "cl", "ch")
        ):
            # a partial write overwrites part of ecx: what it reads is its source operand only
            src = ops[1]
            used = (
                {ins.reg_name(src.reg)}
                if src.type == x86.X86_OP_REG
                else (
                    {ins.reg_name(r) for r in (src.mem.base, src.mem.index) if r}
                    if src.type == x86.X86_OP_MEM
                    else set()
                )
            )
            return bool(used & {"ecx", "cx", "cl", "ch"})
        if "ecx" in rr or "cx" in rr or "cl" in rr:
            zeroing = (
                ins.mnemonic in ("xor", "sub")
                and len(ops) == 2
                and ops[0].type == x86.X86_OP_REG
                and ops[1].type == x86.X86_OP_REG
                and ops[0].reg == ops[1].reg
            )
            if not zeroing:
                return True
        if "ecx" in ww:
            return False
        if ins.mnemonic in ("ret", "call", "jmp"):
            return False
    return False
