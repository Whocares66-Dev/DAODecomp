"""Register conventions read from the exe: which functions take inputs in registers no declaration can give them,
and which callers rely on a callee leaving a scratch register alone. VC8 gives a function a custom convention only
when it compiles the callee's body earlier in the same file as its callers (a static or same-file function): callers in
other files see a standard convention (__cdecl, __stdcall, __thiscall with `this` in ecx, __fastcall with ecx/edx) and
assume every call clobbers eax, ecx and edx. So a custom convention places caller and callee in one original file.

For every function in the facts store (Ghidra's ranges), a walk of its control flow from the entry finds:
  entry   the registers read before any write on some path from the entry (push of a callee-saved register is a
          save, not a read; `xor r,r` / `sub r,r` only write; a call clobbers eax/ecx/edx)
  after   reads of ecx or edx after a direct call, before any write: the caller relies on the callee preserving a
          scratch register (edx right after the call can be the high half of a 64-bit return: reported apart)
Classes:
  standard   entry reads nothing, or ecx (thiscall / fastcall), or ecx+edx (fastcall)
  custom     entry reads eax, ebx, esi or edi, or edx without ecx: only a same-file callee body gives this
  funclet    EH funclets (Unwind@/Catch@ names, or entered with ebp live): they run in their parent's frame
  asm        known hand-written CRT/runtime helpers (_chkstk, _alloca_probe*, __SEH_prolog4, _EH_prolog*, x87
             helpers): their conventions are written by hand

usage: python tools/link/conventions.py [--out build/link/conventions.json] [--claims tsv ...]
"""

import argparse
import functools
import json
import os
import re
import sys
from collections import Counter
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

import capstone
from capstone import x86

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools"))
import daodb  # noqa: E402

FACTS = Path(os.path.expandvars(r"%LOCALAPPDATA%\paragon-chain\facts"))
EXE = Path(
    os.environ.get("DAO_EXE", r"C:\project\DAOAddressLibrary\game\gog\DAOrigins.exe")
)
GPR = {"eax", "ebx", "ecx", "edx", "esi", "edi", "ebp"}
SUB = {
    "al": "eax",
    "ah": "eax",
    "ax": "eax",
    "bl": "ebx",
    "bh": "ebx",
    "bx": "ebx",
    "cl": "ecx",
    "ch": "ecx",
    "cx": "ecx",
    "dl": "edx",
    "dh": "edx",
    "dx": "edx",
    "si": "esi",
    "di": "edi",
    "bp": "ebp",
}
SAVED = {"ebx", "esi", "edi", "ebp"}
ASM_NAMES = re.compile(
    r"_chkstk|alloca_probe|SEH_prolog|SEH_epilog|EH_prolog|EH_epilog|_ftol|_CI|_allmul|_alldiv|"
    r"_aulldiv|_allrem|_aullrem|_allshl|_allshr|_aullshr|_alldvrm|_aulldvrm|__security_check_cookie|"
    r"memcpy|memset|memmove|strlen|strchr|strcmp|strcat|strcpy|_local_unwind|_global_unwind|"
    r"_except_handler|_NLG_|__CxxFrameHandler|_EH4_|_setjmp|longjmp|_chkesp|__sse2_|_libm_sse2|"
    r"_isa_available|_fltused|_dosmaperr",
    re.I,
)


@functools.lru_cache(maxsize=1)
def image():
    import pefile

    pe = pefile.PE(str(EXE), fast_load=True)
    base = pe.OPTIONAL_HEADER.ImageBase
    secs = [(base + s.VirtualAddress, s.get_data()) for s in pe.sections]
    return (base, secs)


def read(addr, n):
    for va, data in image()[1]:
        if va <= addr < va + len(data):
            return data[addr - va : addr - va + n]
    return b""


def norm(r):
    r = SUB.get(r, r)
    return r if r in GPR else None


@functools.lru_cache(maxsize=1)
def disasm():
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    md.detail = True
    return md


class Ins:
    """What the walk needs of one instruction, copied out of capstone's objects."""

    __slots__ = ("mnemonic", "size", "reads", "writes", "ops", "nop_lea", "save_slot")

    def __init__(self, i):
        self.mnemonic, self.size = i.mnemonic, i.size
        try:
            rd, wr = i.regs_access()
        except capstone.CsError:
            rd, wr = [], []
        self.reads = {norm(i.reg_name(r)) for r in rd} - {None}
        self.writes = {norm(i.reg_name(r)) for r in wr} - {None}
        # (type, reg name or None, imm or None)
        self.nop_lea = (
            i.mnemonic == "lea"
            and len(i.operands) == 2
            and i.operands[1].type == x86.X86_OP_MEM
            and i.operands[1].mem.index == 0
            and i.operands[1].mem.disp == 0
            and i.operands[1].mem.base == i.operands[0].reg
        )
        # a store of a register into the frame: mov [esp+x] / [ebp-x], reg
        self.save_slot = (
            i.mnemonic == "mov"
            and len(i.operands) == 2
            and i.operands[0].type == x86.X86_OP_MEM
            and i.operands[1].type == x86.X86_OP_REG
            and i.operands[0].mem.index == 0
            and i.reg_name(i.operands[0].mem.base) in ("esp", "ebp")
        )
        self.ops = [
            (
                o.type,
                norm(i.reg_name(o.reg)) if o.type == x86.X86_OP_REG else None,
                o.imm if o.type == x86.X86_OP_IMM else None,
            )
            for o in i.operands
        ]


def analyse(addr, ranges):
    md = disasm()

    def inside(a):
        return any(lo <= a <= hi for lo, hi in ranges)

    cache = {}
    for (
        lo,
        hi,
    ) in (
        ranges
    ):  # one linear sweep per range (a generator per address was ~0.2 s a function)
        for got in md.disasm(read(lo, hi - lo + 1), lo):
            cache[got.address] = Ins(got)

    def insn(a):
        if a not in cache:
            got = next(md.disasm(read(a, 16), a), None)
            cache[a] = Ins(got) if got is not None else None
            del got
        return cache[a]

    entry_live = set()
    after = Counter()
    # a forward data-flow walk, one state per block start: the registers written on every path reaching it (meet:
    # intersection) and the scratch registers a direct call clobbered that some path has not rewritten (meet: union).
    # Monotone and bounded: each block start is revisited only when its state shrinks/grows, at most ~9 times.
    state = {}
    work = [(addr, frozenset(), frozenset())]
    steps = 0
    while work and steps < 200000:
        a, written, pending = work.pop()
        old = state.get(a)
        if old is not None:
            nw, np_ = old[0] & written, old[1] | pending
            if (nw, np_) == old:
                continue
            written, pending = nw, np_
        state[a] = (written, pending)
        start = a
        while True:
            steps += 1
            if (
                a != start and a in state
            ):  # falling into a known join point: merge there
                work.append((a, frozenset(written), frozenset(pending)))
                break
            i = insn(a)
            if i is None or not inside(a):
                break
            m = i.mnemonic
            reads, writes, ops = set(i.reads), set(i.writes), i.ops
            if (
                m in ("xor", "sub", "sbb")
                and len(ops) == 2
                and ops[0][0] == x86.X86_OP_REG
                and ops[1][0] == x86.X86_OP_REG
                and ops[0][1]
                and ops[0][1] == ops[1][1]
            ):
                reads = set()  # r = 0 (sbb: r = -CF): no input
            if (
                len(ops) == 2
                and ops[0][0] == x86.X86_OP_REG
                and ops[1][0] == x86.X86_OP_IMM
                and (
                    (m == "or" and ops[1][2] & 0xFFFF == 0xFFFF)
                    or (m == "and" and ops[1][2] == 0)
                )
            ):
                reads = set()  # `or r,-1` / `and r,0`: a constant, no input
            if (
                m == "mov"
                and i.save_slot
                and ops[1][1] in SAVED
                and ops[1][1] not in written
            ):
                reads = set()  # `mov [esp+x], ebx`: VC8 saving a callee-saved register into its frame
            if m == "push" and ops and ops[0][0] == x86.X86_OP_REG:
                # a callee-saved register: a save; a scratch one is VC8's way to reserve 4 bytes of stack (`push ecx`
                # then `fstp [esp]` for a float argument), its value garbage. Neither is an input (precision over
                # recall: a register argument pushed straight on is missed)
                reads = set()
            if m.startswith("ret"):
                reads = set()  # eax at ret is the return value, not an input
            if (m == "lea" and len(ops) == 2 and ops[0][1] and i.nop_lea) or (
                m == "mov" and len(ops) == 2 and ops[0][1] and ops[0][1] == ops[1][1]
            ):
                reads, writes = (
                    set(),
                    set(),
                )  # padding (`lea ecx,[ecx]`, `mov edi,edi`): no read, no write
            entry_live |= reads - written
            for (
                r,
                callee,
            ) in (
                pending
            ):  # pending: (register, the direct callee that should have clobbered it)
                if r in reads:
                    after["%s@0x%08X" % (r, callee)] += 1
            written = written | writes
            pending = frozenset(x for x in pending if x[0] not in writes)
            if m == "call":
                written = written | {"eax", "ecx", "edx"}
                if ops and ops[0][0] == x86.X86_OP_IMM:
                    pending = frozenset({("ecx", ops[0][2]), ("edx", ops[0][2])})
                else:
                    pending = frozenset()
            if m.startswith("ret") or m in ("hlt", "int3", "ud2"):
                break
            if m == "jmp":
                if ops and ops[0][0] == x86.X86_OP_IMM and inside(ops[0][2]):
                    work.append(
                        (ops[0][2], frozenset(written), frozenset(pending))
                    )  # a block start: merged there
                break  # (or a tail call / jump table: this path ends)
            if m.startswith("j") or m in ("loop", "loope", "loopne", "jecxz"):
                if ops and ops[0][0] == x86.X86_OP_IMM and inside(ops[0][2]):
                    work.append((ops[0][2], frozenset(written), frozenset(pending)))
            a = a + i.size
    # the scratch registers the function may change for its caller: written anywhere, or across any call it makes
    clob = set()
    for i in cache.values():
        if i is None:
            continue
        clob |= i.writes & {"eax", "ecx", "edx"}
        if i.mnemonic == "call":
            clob |= {"eax", "ecx", "edx"}
    returns = any(
        i is not None
        and (
            i.mnemonic.startswith("ret")
            or (i.mnemonic == "jmp" and i.ops and i.ops[0][0] != x86.X86_OP_IMM)
        )
        for i in cache.values()
    )
    return entry_live, after, clob, returns


def classify(name, live, callers):
    if re.match(r"(Unwind|Catch|Filter|Finally)@", name or "") or "ebp" in live:
        return "funclet"
    if ASM_NAMES.search(name or ""):
        return "asm"
    odd = live & {"eax", "ebx", "esi", "edi"}
    if odd or ("edx" in live and "ecx" not in live):
        return "custom"
    return "standard"


def job(path):
    try:
        v = json.loads(Path(path).read_text(encoding="utf-8")).get("value")
    except Exception:
        return None
    if not v:
        return None
    addr = int(v["address"], 16)
    ranges = [(int(lo, 16), int(hi, 16)) for lo, hi in v.get("ranges", [])]
    if not ranges:
        return None
    live, after, clob, returns = analyse(addr, ranges)
    callers = [c["address"] for c in v.get("callers", []) if c.get("address")]
    return dict(
        address="0x%08X" % addr,
        name=v.get("name", ""),
        live=sorted(live),
        after=dict(after),
        clobbers=sorted(clob),
        returns=returns,
        callers=callers,
        size=sum(hi - lo + 1 for lo, hi in ranges),
    )


def main():
    ap = argparse.ArgumentParser(
        description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter
    )
    ap.add_argument("--out", default=str(ROOT / "build" / "link" / "conventions.json"))
    ap.add_argument("--jobs", type=int, default=4)
    ap.add_argument("--limit", type=int)
    a = ap.parse_args()
    files = sorted(FACTS.glob("0x*.json"))[: a.limit]
    part = Path(a.out).with_suffix(".partial.jsonl")
    part.parent.mkdir(parents=True, exist_ok=True)
    out, done = [], set()
    if part.exists():
        for ln in part.read_text(encoding="utf-8").splitlines():
            try:
                r = json.loads(ln)
            except ValueError:
                continue
            out.append(r)
            done.add(r["address"])
    files = [f for f in files if f.stem.upper().replace("0X", "0x") not in done]
    print("to scan", len(files), "already", len(done), flush=True)
    with open(part, "a", encoding="utf-8") as fp, ProcessPoolExecutor(a.jobs) as ex:
        for k, r in enumerate(ex.map(job, files, chunksize=50)):
            if r:
                out.append(r)
                fp.write(json.dumps(r) + "\n")
                fp.flush()
            if k % 5000 == 0:
                print("  %d/%d" % (k, len(files)), flush=True)
    t = daodb.table()
    for r in out:
        ad = int(r["address"], 16)
        row = t.get(ad) or {}
        r["libname"] = row.get("name", "")
        r["subsystem"] = daodb.subsystem(ad)
        r["class"] = classify(r["libname"] or r["name"], set(r["live"]), r["callers"])
    Path(a.out).parent.mkdir(parents=True, exist_ok=True)
    Path(a.out).write_text(json.dumps(out), encoding="utf-8")
    c = Counter(r["class"] for r in out)
    print("functions", len(out), dict(c))
    rely = sum(1 for r in out if any(k.startswith("ecx@") for k in r["after"]))
    print("callers reading ecx after a direct call (before rewriting it):", rely)


if __name__ == "__main__":
    main()
