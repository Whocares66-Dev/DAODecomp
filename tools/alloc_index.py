"""Index of the exe's heap allocations and what they become, by data flow (capstone).

For every `call ALLOCATOR` in .text: the size (the last `push imm` before the call, found by a disassembly that syncs to
the call), then a forward trace of the returned pointer through register moves: the first call that receives it as `this`
(ecx) is its constructor, and the last vftable stored at offset 0 through it (an inlined constructor) is its class's.
A constructor's own final `[this+0]` vftable store is traced the same way from its entry.

Result (cached in build/out/alloc_index.pkl, keyed by the exe's size and mtime): the allocation sites by constructor and
by final vftable; allocations(), constructor_allocations() and freed_sizes() are what the header tools ask.
usage: python alloc_index.py [vftable_hex ...]   (build, then print the sizes for the given vftables)"""

import collections
import os
import pickle
import struct
import sys

import capstone
import daodb
from capstone import x86

_HT = os.environ.get(
    "DAO_HEADERTOOLS",
    os.path.dirname(os.path.abspath(globals().get("__file__") or "tools/x.py")),
)

EXE = daodb.EXE
ALLOCATORS = {0x00413660, 0x00419220}
CACHE = os.path.join(daodb.REPO, "build", "out", "alloc_index.pkl")

exe = open(EXE, "rb").read()
_pe = struct.unpack_from("<I", exe, 0x3C)[0]
_nsec = struct.unpack_from("<H", exe, _pe + 6)[0]
_opt = struct.unpack_from("<H", exe, _pe + 20)[0]
BASE = struct.unpack_from("<I", exe, _pe + 52)[0]
SECS = []
for _i in range(_nsec):
    _o = _pe + 24 + _opt + 40 * _i
    _name = exe[_o : _o + 8].rstrip(b"\0")
    _vsz, _va, _rsz, _raw = struct.unpack_from("<IIII", exe, _o + 8)
    SECS.append((_name, BASE + _va, _vsz, _raw, _rsz))
TEXT = [s for s in SECS if s[0] == b".text"][0]
T0, TSZ, TRAW = TEXT[1], TEXT[2], TEXT[3]
text = exe[TRAW : TRAW + TSZ]

md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
md.detail = True


def file_off(va):
    for _n, s, vsz, raw, rsz in SECS:
        if s <= va < s + min(vsz, rsz):
            return raw + va - s
    return None


def is_vftable(v):
    """a COL pointer just before v, in a data section, whose COL starts with signature 0"""
    if T0 <= v < T0 + TSZ:
        return False
    o = file_off(v - 4)
    if o is None:
        return False
    col = struct.unpack_from("<I", exe, o)[0]
    oc = file_off(col)
    return (
        oc is not None
        and exe[oc : oc + 4] == b"\0\0\0\0"
        and T0 <= struct.unpack_from("<I", exe, file_off(v) or 0)[0] < T0 + TSZ
    )


class Code:
    """A view of x86 code the scan runs on: the exe's .text (the module default), or another image such as an object
    file laid out with its relocations applied (tools/link/layoutgate.py). text holds the bytes from address base on;
    is_vftable(v) tells whether a constant is a vftable's address."""

    def __init__(self, text, base, is_vftable):
        self.text, self.base, self.size, self.is_vftable = (
            text,
            base,
            len(text),
            is_vftable,
        )
        self._ctor_vt = {}

    def insns(self, va, n):
        o = va - self.base
        if not 0 <= o < self.size:
            return []
        return list(md.disasm(self.text[o : o + n * 8], va, n))

    def size_before(self, call_va):
        """the last push imm before the call, from a disassembly that lands exactly on the call"""
        for back in range(32, 0, -1):
            start = call_va - back
            o = start - self.base
            if o < 0:
                continue
            last = None
            ok = False
            for ins in md.disasm(self.text[o : o + back + 5], start):
                if ins.address == call_va:
                    ok = True
                    break
                if ins.address > call_va:
                    break
                if (
                    ins.mnemonic == "push"
                    and ins.operands
                    and ins.operands[0].type == x86.X86_OP_IMM
                ):
                    last = ins.operands[0].imm & 0xFFFFFFFF
                elif ins.mnemonic in ("call", "ret", "jmp"):
                    last = None
            if ok and last is not None:
                return last
        return None

    def trace(self, start_va, obj_regs, limit=60, want_call=True):
        """follow obj (in obj_regs) forward from start_va along the fallthrough path.
        Returns (first call target receiving obj in ecx or None, last vftable stored at [obj+0] or None)."""
        regs = set(obj_regs)
        last_vt = None
        first = None
        vt_after = None
        finishing = False
        for ins in self.insns(start_va, limit):
            m = ins.mnemonic
            ops = ins.operands
            if finishing:
                # An inlined base constructor can call a method before the derived
                # vftable store. Follow only contiguous immediate field stores
                # through a surviving alias (e.g. GFxLog at 0x0091593A).
                if not (
                    m == "mov"
                    and len(ops) == 2
                    and ops[0].type == x86.X86_OP_MEM
                    and ops[1].type == x86.X86_OP_IMM
                    and reg(ins, ops[0].mem.base) in regs
                    and not ops[0].mem.index
                    and ops[0].mem.disp >= 0
                ):
                    break
            if m in ("ret", "jmp", "int3"):
                break
            if m == "call":
                if want_call and "ecx" in regs:
                    if not ops or ops[0].type != x86.X86_OP_IMM:
                        break
                    if first is None:
                        first = ops[0].imm & 0xFFFFFFFF
                    elif vt_after is not None:
                        finishing = True
                    else:
                        break
                regs -= {"eax", "ecx", "edx"}
                if not regs:
                    break
                continue
            if m == "mov" and len(ops) == 2:
                d, s = ops
                if d.type == x86.X86_OP_MEM and s.type == x86.X86_OP_IMM:
                    b = d.mem.base
                    if (
                        b
                        and reg(ins, b) in regs
                        and d.mem.index == 0
                        and d.mem.disp == 0
                        and self.is_vftable(s.imm & 0xFFFFFFFF)
                    ):
                        last_vt = s.imm & 0xFFFFFFFF
                        if first is not None:
                            vt_after = last_vt
                    continue
                if d.type == x86.X86_OP_REG:
                    dn = reg(ins, d.reg)
                    if s.type == x86.X86_OP_REG and reg(ins, s.reg) in regs:
                        regs.add(dn)
                    else:
                        regs.discard(dn)
                    continue
                continue
            if (
                ops
                and ops[0].type == x86.X86_OP_REG
                and m not in ("test", "cmp", "push")
            ):
                regs.discard(reg(ins, ops[0].reg))
                if not regs:
                    break
        if want_call:
            return first, last_vt, vt_after
        return None, last_vt

    def ctor_final_vt(self, fva):
        if fva not in self._ctor_vt:
            self._ctor_vt[fva] = self.trace(fva, {"ecx"}, limit=120, want_call=False)[1]
        return self._ctor_vt[fva]

    def scan(self, allocators, ranges=None):
        """{'ctor': {ctor: [(alloc call, size)]}, 'vft': {vftable: [(alloc call, size, ctor or None)]},
        'ctor_novt': {ctor: [(alloc call, size)]}}: every allocation with its traced constructor and final vftable
        (ranges: the (lo, hi) offsets of text holding code; default all of it)"""
        by_ctor = collections.defaultdict(list)
        by_vft = collections.defaultdict(list)
        by_ctor_novt = collections.defaultdict(list)
        text = self.text
        for lo, hi in ranges or [(0, self.size)]:
            i = text.find(b"\xe8", lo, hi)
            while i >= 0:
                if i + 5 <= hi:
                    tgt = (
                        self.base + i + 5 + struct.unpack_from("<i", text, i + 1)[0]
                    ) & 0xFFFFFFFF
                    if tgt in allocators:
                        cva = self.base + i
                        n = self.size_before(cva)
                        if n is not None and 0 < n < 0x100000:
                            ctor, vt_any, vt_after = self.trace(cva + 5, {"eax"})
                            vt = vt_after
                            if ctor is not None:
                                by_ctor[ctor].append((cva, n))
                                if vt is None:
                                    vt = self.ctor_final_vt(ctor)
                            if vt is None:
                                vt = vt_any
                            if vt is not None:
                                by_vft[vt].append((cva, n, ctor))
                            elif ctor is not None:
                                by_ctor_novt[ctor].append((cva, n))
                i = text.find(b"\xe8", i + 1, hi)
        return dict(ctor=dict(by_ctor), vft=dict(by_vft), ctor_novt=dict(by_ctor_novt))

    def freed_sizes(self, functions):
        """sizes freed by scalar deleting destructors (their addresses): `test byte [esp+8],1` then
        `push N; push esi; call F` (allocators that take the size, e.g. FaceFX's FxFree)."""
        out = collections.Counter()
        for va in functions:
            o = va - self.base
            if not 0 <= o < self.size:
                continue
            code = self.text[o : o + 80]
            if bytes([0xF6, 0x44, 0x24, 0x08, 0x01]) not in code:
                continue
            for k in range(len(code) - 8):
                if code[k] == 0x6A and code[k + 2] == 0x56 and code[k + 3] == 0xE8:
                    out[code[k + 1]] += 1
                elif code[k] == 0x68 and code[k + 5] == 0x56 and code[k + 6] == 0xE8:
                    out[struct.unpack_from("<I", code, k + 1)[0]] += 1
        return out


REGNAME = {}


def reg(ins, r):
    return ins.reg_name(r)


_EXE = Code(text, T0, is_vftable)


def insns(va, n):
    return _EXE.insns(va, n)


def size_before(call_va):
    """the last push imm before the call, from a disassembly that lands exactly on the call"""
    return _EXE.size_before(call_va)


def trace(start_va, obj_regs, limit=60, want_call=True):
    return _EXE.trace(start_va, obj_regs, limit, want_call)


def ctor_final_vt(fva):
    return _EXE.ctor_final_vt(fva)


def build():
    """{'ctor': {ctor: [(alloc call, size)]}, 'vft': {vftable: [(alloc call, size, ctor or None)]},
    'ctor_novt': {ctor: [(alloc call, size)]}}: every allocation with its traced constructor and final vftable"""
    return _EXE.scan(ALLOCATORS)


def load():
    st = os.stat(EXE)
    key = (st.st_size, int(st.st_mtime), 7)
    try:
        with open(CACHE, "rb") as f:
            k, data = pickle.load(f)
        if k == key:
            return data
    except Exception:
        pass
    data = build()
    os.makedirs(os.path.dirname(CACHE), exist_ok=True)
    with open(CACHE, "wb") as f:
        pickle.dump((key, data), f)
    return data


_STATE = {"index": None}


def _get_index():
    if _STATE["index"] is None:
        _STATE["index"] = load()
    return _STATE["index"]


def allocations(vftable=None, ctors=()):
    """The one finder of what the exe allocates for a class: [(alloc call, size, ctor)] of the allocations traced to the
    class's vftable; for a class without one, of those that reach its constructors and never get a vftable.
    (alloc_index, not classcheck's per-caller scan: it also follows an inlined constructor to its vftable.)"""
    idx = _get_index()
    if vftable is not None:
        return list(idx["vft"].get(vftable, ()))
    return [(c, n, k) for k in ctors for c, n in idx["ctor_novt"].get(k, ())]


def constructor_allocations(ctors):
    """[(alloc call, size, ctor)] of the allocations whose returned pointer first reaches one of the constructors"""
    idx = _get_index()
    return [(c, n, k) for k in ctors for c, n in idx["ctor"].get(k, ())]


def final_vftables():
    """{alloc call: the vftable the allocated object ends up with} of the allocations whose final vftable was traced
    (an object allocated for a derived class reaches the base's constructor first: the vftable tells it apart)"""
    idx = _get_index()
    return {c: vt for vt, sites in idx["vft"].items() for c, _n, _k in sites}


def freed_sizes(slots):
    """sizes freed by a scalar deleting destructor among the vftable's slots: `test byte [esp+8],1` then
    `push N; push esi; call F` (allocators that take the size, e.g. FaceFX's FxFree)."""
    return _EXE.freed_sizes((slots or [])[:6])


if __name__ == "__main__":
    idx = load()
    print(
        "allocations resolved: %d constructors, %d vftables"
        % (len(idx["ctor"]), len(idx["vft"]))
    )
    for a in sys.argv[1:]:
        v = int(a, 16)
        print(
            hex(v),
            dict(collections.Counter(n for _, n, _ in allocations(v))),
            "as ctor:",
            dict(collections.Counter(n for _, n, _ in constructor_allocations([v]))),
        )
