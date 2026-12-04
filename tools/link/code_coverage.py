"""Everything in .text the measuring link emits besides the annotated functions, compared with the exe; then the whole
.text picture.

measure_link.py compares the annotated functions. This tool takes every other function in the linked image
(build/link/plain/measure.exe + measure.map): template instances, deleting destructors, EH funclets and handler stubs,
thunks, initializers, CRT and prebuilt-library functions. It pairs each with its exe address and compares the two with
linklib's Comparer (same masking: absolute addresses and outside call targets).

Where a pair's exe address comes from (all of them tried):
  - the map name __dao_<address> (an annotated function, or a library name measure_link aliased to an address);
  - the checker's learned bindings (manifest.json results[].learned): symbol -> exe address, proven by matched code;
  - the address library by name (linklib.alias_table: FUN_/DAT_ placeholders, unique last-two-components names); an
    ambiguous name's candidates are each compared and kept only where identical;
  - propagation from identical pairs: the absolute operands and call targets of two identical functions are paired
    position by position (a call to our template instance at the place the exe calls its own pairs the two); an EH
    handler stub's __ehfuncinfo pairs the unwind funclets and catch blocks (the funclets of a function belong to it,
    as in daocheck's aux rule); our template vftables pair their slots with the exe's;
  - adjacency: a piece that runs on into the next one with no padding (assembler CRT, funclet runs) pairs the next;
  - references: an exe function with no counterpart yet whose absolute operands and call targets are exactly ours,
    mapped to the exe (paired code and data, learned data names, the exe addresses the link bound ours to);
  - dynamic initializers: the initializer and the atexit stub it registers pair as one unit (both identical), the
    string literals it pushes compared by content, candidates indexed by size and operands and capped.
A pair is identical when the instruction listings agree (Comparer.compare_at, our size: up to our next symbol, int3
padding trimmed) and the exe's function ends there too (padding, or a known function start, follows). For a pair that
differs, every object of ours that defines the same function is checked: does another object's copy have the exe's
bytes (the link took one object's copy of a shared COMDAT function, the exe another's)?

The .text picture is per exe byte: identical annotated / identical other / NONMATCHING / differs / exe functions with no
counterpart in our image (by kind) / int3 and nop padding / switch tables (dwords the exe relocates) / the rest.

Outputs build/exe/code_coverage.json (numbers, per library, per category, samples), code_pairs.jsonl (every pair; a
C runtime or third-party library function's row names its library member), and caches manifest-extract.json,
exe-functions.json. identical_names() gives the identical pairs as {name: exe address} (tools/link/layout.py orders
the final link's COMDATs by them).
usage: python tools/link/code_coverage.py [--link-dir build/link/plain] [--manifest build/link/plain/manifest.json]
                                        [--out build/exe] [--samples 12] [--jobs 12]
"""

import argparse
import bisect
import json
import re
import struct
import sys
import time
from collections import Counter, defaultdict, deque
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import libmembers  # noqa: E402
import linklib as L  # noqa: E402
import measure_link  # noqa: E402

daodb = L.daodb
EH_MAGIC = (0x19930520, 0x19930521, 0x19930522)
PAD = (0xCC, 0x90)
LIB_GROUPS = {"libcmt": "CRT", "libcpmt": "CRT"}
THIRD = {
    "nxustream2-2.8.1-O2Ob1": "NXU (PhysX NxuStream2 + its TinyXML)",
    "expat-1.95.7-wchar-dtd-ns-O2Ob1": "expat",
    "libjpeg-6b-jmemnobs-O2Ob1": "libjpeg",
    "ezlcd-g15ping-O2": "ezlcd (LogitechLCD)",
    "ezlcd-g15ping-O2Ob1": "ezlcd (LogitechLCD)",
    "zlib-1.2.3-O2Ob1": "zlib",
    "tinyxml-2.5.3-nostl-O2Ob1": "TinyXML",
}


def _plain(name):
    return (
        re.sub(r"\x08(?:struct|class|const)\s+", "", re.sub(r"\s+", "", name or ""))
        .replace("std::", "")
        .replace("ECBase::", "")
    )


def _first_arg(name):
    i = name.find("<")
    if i < 0:
        return ""
    depth = 0
    for j in range(i, len(name)):
        ch = name[j]
        if ch == "<":
            depth += 1
        elif ch == ">":
            depth -= 1
            if depth == 0:
                return (
                    name[i + 1 : j].split(",")[0]
                    if "<" not in name[i + 1 : j].split(",")[0]
                    else name[i + 1 : j]
                )
        elif ch == "," and depth == 1:
            return name[i + 1 : j]
    return name[i + 1 :]


def instance_agrees(ours_sym, exe_name):
    """Whether the address library's name for an exe function is the same template instance as our symbol. A name with
    no template arguments (ours or theirs) is not an instance name: nothing to refuse. The ambiguous last-two-components
    match of the address library pairs vector<A>::empty with vector<B>::empty; only the instance name proves a pair."""
    ours = _plain(L.undecorate(ours_sym) or "")
    exe = _plain(exe_name)
    if "<" not in ours or "<" not in exe or re.search(r"\?|Elem\d+|FUN_|DAT_", exe):
        return True  # not an instance name (the library marks unknown types with ? and ElemN)
    if ours_sym.startswith("??__F") and "dynamicatexitdestructorfor" in exe:
        return _first_arg(ours) == _first_arg(exe)
    if ours_sym.startswith("??__E") and "dynamicinitializerfor" in exe:
        return _first_arg(ours) == _first_arg(exe)
    return (
        _first_arg(ours) == _first_arg(exe)
        and ours.rsplit("::", 1)[-1] == exe.rsplit("::", 1)[-1]
    )


def read_abs_code(path, exe):
    """Absolute code symbols (0000:XXXXXXXX <absolute>) in the map: VC8 link.exe resolves REL32 calls/jumps to an
    absolute symbol of value V to ImageBase + V rather than V."""
    out = set()
    for line in Path(path).read_text(errors="replace").splitlines():
        p = line.split()
        if (
            len(p) >= 4
            and re.fullmatch(r"0000:[0-9a-f]{8}", p[0])
            and re.fullmatch(r"[0-9a-f]{8}", p[2])
        ):
            a = int(p[2], 16)
            if exe.in_text(a):
                out.add(a)
    return out


def read_map_rows(path):
    """[(section, name, address, is_function, origin, member)] for the map's public and static symbols in the image
    (absolute symbols and COMDATs the linker discarded, listed at section offset fffff000, left out). origin: 'src' for
    one of our objects, else the library's name (the Lib:Object column's library); member: the Lib:Object column."""
    rows = []
    for line in Path(path).read_text(errors="replace").splitlines():
        p = line.split()
        if (
            len(p) < 4
            or not re.fullmatch(r"000[1-9]:[0-9a-f]{8}", p[0])
            or not re.fullmatch(r"[0-9a-f]{8}", p[2])
        ):
            continue
        if p[0].endswith("fffff000"):
            continue
        obj = p[-1]
        origin = (
            obj.split(":", 1)[0]
            if ":" in obj
            else ("src" if obj.endswith(".obj") else obj)
        )
        rows.append((int(p[0][:4]), p[1], int(p[2], 16), "f" in p[3:-1], origin, obj))
    return rows


def kind_of(names, origin):
    """The category of a non-annotated function of ours, by its names and where it came from."""
    if origin in LIB_GROUPS:
        return "CRT"
    if origin in THIRD:
        return "library: " + THIRD[origin]
    if origin != "src":
        return "import thunk / SDK library (%s)" % origin
    n = names[0]
    if any(x.startswith(("__unwindfunclet$", "__catch$")) for x in names):
        return "EH funclet"
    if any(x.startswith("__ehhandler$") for x in names):
        return "EH handler stub"
    if any(x.startswith(("??_G", "??_E")) for x in names):
        return "deleting destructor"
    if (
        any(x.startswith(("??__E", "??__F", "_$E", "$E")) for x in names)
        or "dynamic initializer" in n
    ):
        return "initializer / atexit"
    if any(
        x.startswith("??_9") or re.match(r"\?[^@]+@.*@@[GOW][0-9A-P]", x) for x in names
    ):
        return "thunk (vcall / adjustor)"
    if any("?$" in x or x.startswith("??$") for x in names):
        return "template instance"
    if any(x.startswith("?") for x in names):
        return "other C++ function"
    return "other C function"


def exe_kind(addr, name):
    """The category of an exe function with no counterpart (the address library's subsystem and name)."""
    sub = daodb.subsystem(addr)
    if sub.startswith(("ThirdParty:", "Compiler:", "Linker:")):
        return sub.rstrip(":")
    if re.search(
        r"Unwind@|Catch@|`.*'|\$|thunk|deleting|dynamic initializer|atexit", name or ""
    ):
        return "compiler-generated"
    if (name or "").startswith(("std::", "stdext::")) or re.match(
        r"^[^(]*<", name or ""
    ):
        return "template instance"
    if not name or name.startswith("FUN_"):
        return "unnamed"
    return "named engine function"


def manifest_extract(src, out):
    """{'learned': {symbol: [exe addresses]}, 'annotated': {address: size}, 'at_addr': {address: symbol}}, cached by
    the manifest's size and mtime (the manifest is ~700 MB)."""
    st = src.stat()
    key = "%d:%d" % (st.st_size, st.st_mtime_ns)
    cache = out / "manifest-extract.json"
    if cache.exists():
        c = json.loads(cache.read_text(encoding="utf-8"))
        if c.get("key") == key:
            return c
    plain = json.loads(src.read_text(encoding="utf-8"))
    learned, annotated, at_addr = defaultdict(set), {}, {}
    for row in plain.values():
        if not row.get("ok"):
            continue
        for r in row.get("results") or []:
            for k, v in (r.get("learned") or {}).items():
                learned[k].add(int(v, 16))
            if r.get("symbol") and r.get("address", "?") != "?":
                a = int(r["address"], 16)
                annotated["0x%08X" % a] = measure_link.compared_size(r)
                at_addr.setdefault("0x%08X" % a, r["symbol"])
    c = dict(
        key=key,
        learned={k: sorted(v) for k, v in learned.items()},
        annotated=annotated,
        at_addr=at_addr,
    )
    out.mkdir(parents=True, exist_ok=True)
    cache.write_text(json.dumps(c), encoding="utf-8")
    return c


def exe_functions(out):
    """{address: [[lo, hi_exclusive], ...]}: Ghidra's ranges of every function the address library has, cached."""
    tab = daodb.table()
    key = "%d" % (daodb.ADDRLIB / "data" / "addresses.csv").stat().st_mtime_ns
    cache = out / "exe-functions.json"
    if cache.exists():
        c = json.loads(cache.read_text(encoding="utf-8"))
        if c.get("key") == key:
            return {int(k): v for k, v in c["ranges"].items()}
    ranges = {}
    for a, r in tab.items():
        if r["kind"] != "function":
            continue
        v = daodb.facts(a)
        rr = [[int(lo, 16), int(hi, 16) + 1] for lo, hi in (v or {}).get("ranges", [])]
        ranges[a] = rr
    cache.write_text(
        json.dumps(dict(key=key, ranges={str(k): v for k, v in ranges.items()})),
        encoding="utf-8",
    )
    return ranges


class Image:
    """Section bounds and dword reads for one PE (via the Comparer's pefile objects)."""

    def __init__(self, pe):
        self.pe = pe
        self.base = pe.OPTIONAL_HEADER.ImageBase
        self.secs = {
            s.Name.rstrip(b"\0").decode(): (
                self.base + s.VirtualAddress,
                self.base + s.VirtualAddress + max(s.Misc_VirtualSize, s.SizeOfRawData),
            )
            for s in pe.sections
        }
        t = next(s for s in pe.sections if s.Name.startswith(b".text"))
        self.text = (
            self.base + t.VirtualAddress,
            self.base + t.VirtualAddress + t.Misc_VirtualSize,
        )

    def in_text(self, a):
        return self.text[0] <= a < self.text[1]

    def in_data(self, a):
        return any(
            lo <= a < hi
            for n, (lo, hi) in self.secs.items()
            if n in (".rdata", ".data")
        )

    def dwords(self, a, n):
        try:
            b = self.pe.get_data(a - self.base, 4 * n)
        except Exception:  # noqa: BLE001
            return None
        return list(struct.unpack("<%dI" % n, b)) if len(b) == 4 * n else None


class Coverage:
    def __init__(self, link_dir, out, samples, jobs=8):
        import capstone

        self.link_dir = Path(link_dir)
        self.out, self.samples, self.jobs = out, samples, jobs
        self.cmp = L.Comparer(
            self.link_dir / "measure.exe", self.link_dir / "measure.map"
        )
        self.md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
        self.ours, self.exe = Image(self.cmp.ours), Image(self.cmp.exe)
        rows = read_map_rows(self.link_dir / "measure.map")
        self.abs_code = read_abs_code(self.link_dir / "measure.map", self.exe)
        self.names = defaultdict(list)  # our address -> [names]
        self.origin = {}
        self.member = {}  # our address -> 'library:member.obj' of a C runtime or third-party library function
        self.import_thunks = set()
        self.data_names = {}
        for _sec, n, a, _f, origin, obj in rows:
            if self.ours.in_text(a):
                self.names[a].append(n)
                self.origin.setdefault(a, origin)
                if origin in LIB_GROUPS or origin in THIRD:
                    self.member.setdefault(a, obj)
                elif origin != "src" and obj.lower().endswith(".dll"):
                    if self.cmp._read(self.cmp.ours, a, 2) == b"\xff\x25":
                        self.import_thunks.add(a)
            else:
                self.data_names.setdefault(a, n)
        if self.import_thunks:
            # an import thunk is always 6 bytes (`jmp dword ptr [__imp_...]`); unnamed library data in .text (e.g.
            # dinput8's static data formats) can follow immediately with no map symbol, so bound each thunk in cmp.addrs
            extra = {a + 6 for a in self.import_thunks} - set(self.cmp.addrs)
            if extra:
                self.cmp.addrs = sorted(set(self.cmp.addrs) | extra)
        self.starts = sorted(self.names)
        self.data_starts = sorted(self.data_names)
        self.start_set = set(self.starts)
        self.data_map = {}  # our data address -> the exe's, from identical functions' operands

    # ---- sizes and the exe's end -------------------------------------------------------------------------------
    def our_size(self, a):
        if a in self.import_thunks:
            return 6
        k = bisect.bisect_right(self.starts, a)
        nxt = self.starts[k] if k < len(self.starts) else self.ours.text[1]
        n = min(nxt - a, 1 << 20)
        b = self.cmp._read(self.cmp.ours, a, n)
        while n and b[n - 1] == 0xCC:
            n -= 1
        return n

    def exe_ends(self, v, size):
        """The exe's function ends at v+size too: int3/nop padding or a known function start follows."""
        e = v + size
        if e in self.exe_starts:
            return True
        b = self.cmp._read(self.cmp.exe, e, 16)
        k = 0
        while k < len(b) and b[k] in PAD:
            k += 1
        return k > 0 and (k == len(b) or (e + k) % 16 == 0 or e + k in self.exe_starts)

    # ---- propagation ------------------------------------------------------------------------------------------
    def operand_pairs(self, u, v, size):
        """(our value, exe value) for the absolute operands and branch targets two identical listings hold at the
        same places."""
        ob, eb = (
            self.cmp._read(self.cmp.ours, u, size),
            self.cmp._read(self.cmp.exe, v, size),
        )
        for x, y in zip(self.md.disasm(ob, u), self.md.disasm(eb, v), strict=False):
            if x.mnemonic != y.mnemonic:
                break
            xs, ys = (
                re.findall(r"0x[0-9a-f]+", x.op_str),
                re.findall(r"0x[0-9a-f]+", y.op_str),
            )
            if len(xs) != len(ys):
                continue
            for p_s, q_s in zip(xs, ys, strict=True):
                p, q = int(p_s, 16), int(q_s, 16)
                if p != q and p >= 0x10000:
                    yield p, q

    def data_pairs(self, d, e):
        """Code pairs a paired data address gives: an EH FuncInfo's unwind actions and catch handlers, or the slots of
        a vftable of ours (a template class's, which the link keeps)."""
        o, x = self.ours.dwords(d, 5), self.exe.dwords(e, 5)
        if not o or not x:
            return
        if o[0] in EH_MAGIC and x[0] in EH_MAGIC:
            if o[1] == x[1] and 0 < o[1] < 4096:
                ou, xu = (
                    self.ours.dwords(o[2], 2 * o[1]),
                    self.exe.dwords(x[2], 2 * x[1]),
                )
                if ou and xu:
                    for k in range(o[1]):
                        yield ou[2 * k + 1], xu[2 * k + 1]
            if o[3] == x[3] and 0 < o[3] < 1024:
                ot, xt = (
                    self.ours.dwords(o[4], 5 * o[3]),
                    self.exe.dwords(x[4], 5 * x[3]),
                )
                if ot and xt:
                    for k in range(o[3]):
                        n = ot[5 * k + 3]
                        if n != xt[5 * k + 3] or not 0 < n < 256:
                            continue
                        oh, xh = (
                            self.ours.dwords(ot[5 * k + 4], 4 * n),
                            self.exe.dwords(xt[5 * k + 4], 4 * n),
                        )
                        if oh and xh:
                            for h in range(n):
                                yield oh[4 * h + 3], xh[4 * h + 3]
            return
        name = self.data_names.get(d, "")
        if name.startswith("??_7"):
            k = bisect.bisect_right(self.data_starts, d)
            n = ((self.data_starts[k] if k < len(self.data_starts) else d + 4) - d) // 4
            o, x = self.ours.dwords(d, n), self.exe.dwords(e, n)
            for p, q in zip(o or [], x or [], strict=False):
                if not (self.ours.in_text(p) and self.exe.in_text(q)):
                    break
                yield p, q

    def abs_target(self, tu):
        """When tu is a REL32 call/jmp target in our image resolved against an absolute gap symbol (ImageBase + exe),
        return the exe address; else None."""
        v = (tu - self.ours.base) & 0xFFFFFFFF
        return v if v in self.abs_code else None

    def propagate(self, u, v, size):
        for p, q in self.operand_pairs(u, v, size):
            if self.abs_target(p) == q:
                continue  # REL32 to an absolute gap symbol (already bound to q; may collide with a .text start)
            if p in self.start_set and self.exe.in_text(q):
                yield p, q, "operand of an identical function"
            elif self.ours.in_data(p) and self.exe.in_data(q):
                self.data_map.setdefault(p, q)
                for r, s in self.data_pairs(p, q):
                    if r in self.start_set and self.exe.in_text(s):
                        yield r, s, "EH table or vftable of an identical function"

    def operands(self, pe, a, size, with_rel=False):
        """The absolute operands and branch targets outside [a, a+size) of the code at a, in order."""
        out = []
        for i in self.md.disasm(self.cmp._read(pe, a, size), a):
            is_rel = (
                i.mnemonic in ("call", "jmp")
                and re.fullmatch(r"0x[0-9a-f]+", i.op_str) is not None
            )
            for x_s in re.findall(r"0x[0-9a-f]+", i.op_str):
                x = int(x_s, 16)
                if x >= 0x10000 and not a <= x < a + size:
                    out.append((x, is_rel) if with_rel else x)
        return out

    def to_exe(self, p, code_map, learned, is_rel=False):
        """Our operand value as the exe's address, or None. Our image's code starts and data are ours; any other value
        is an absolute symbol the link bound to the exe's address (the gap object)."""
        if p in self.start_set:
            got = code_map.get(p)
            if got is not None:
                return got
            return self.abs_target(p) if is_rel else None
        if is_rel:
            ab = self.abs_target(p)
            if ab is not None:
                return ab
        if self.ours.in_data(p):
            if p in self.data_map:
                return self.data_map[p]
            k = bisect.bisect_right(self.data_starts, p) - 1
            if k < 0:
                return None
            d = self.data_starts[k]
            got = learned.get(self.data_names[d], ())
            return got[0] + (p - d) if len(got) == 1 else None
        if self.ours.in_text(p) and not self.exe.in_text(p) and not self.exe.in_data(p):
            return None
        return p

    def fingerprint_pass(self, ann_at, results, learned, annotated, status_of, queue):
        """Pair the functions left by their references; returns how many pairs it queued."""
        code_map = {}
        for (u, v), r in results.items():
            if r["status"] == "identical":
                code_map[u] = v if code_map.get(u, v) == v else None
        code_map.update(ann_at)
        done_exe = {v for (u, v), r in results.items() if r["status"] == "identical"}
        done_exe |= {v for v, st in status_of.items() if st == "identical"}
        index = defaultdict(list)
        for a in self.exe_ranges:
            if a in done_exe or not self.exe.in_text(a):
                continue
            n = daodb.extent(a)
            if n:
                fp = tuple(self.operands(self.cmp.exe, a, n))
                if fp:
                    index[fp].append(a)
        for a, n in getattr(self, "extra_exe_starts", {}).items():
            if a in done_exe or not n:
                continue
            fp = tuple(self.operands(self.cmp.exe, a, n))
            if fp:
                index[fp].append(a)
        paired_ours = {
            u for (u, v), r in results.items() if r["status"] == "identical"
        } | set(ann_at)
        new, unmatched = 0, {}
        for u in self.starts:
            if u in paired_ours:
                continue
            size = self.our_size(u)
            ops = (
                [
                    self.to_exe(p, code_map, learned, is_rel=rel)
                    for p, rel in self.operands(self.cmp.ours, u, size, with_rel=True)
                ]
                if size
                else []
            )
            if not ops or None in ops:
                continue
            fp = tuple(ops)
            cands = index.get(fp, [])
            hits = []
            for v in cands:
                if (u, v) in results:
                    continue
                st, det = self.cmp.compare_at(u, v, size)
                if st == "identical" and self.exe_ends(v, size):
                    hits.append(v)
            for v in hits:
                queue.append(
                    (u, v, "same references (exe function with no counterpart)")
                )
                new += 1
            if not hits and cands:
                unmatched.setdefault(fp, []).append((u, size))
        # one of ours and one exe function with the same references, and the bytes differ: the same function
        for fp, ours in unmatched.items():
            cands = index[fp]
            if len(ours) == 1 and len(cands) == 1 and ours[0][0] not in paired_ours:
                (u, size), v = ours[0], cands[0]
                if (u, v) in results:
                    continue
                st, det = self.cmp.compare_at(u, v, size)
                if st == "identical":
                    st, det = (
                        "differs",
                        "the exe's function continues past ours (%d bytes)" % size,
                    )
                results[(u, v)] = dict(
                    status=st,
                    detail=det,
                    size=size,
                    how={
                        "same references, one each (exe function with no counterpart)"
                    },
                )
        return new

    # ---- dynamic initializers, paired with the atexit stub each registers ------------------------------------------
    INIT_CAP = 8

    def init_key(self, pe, img, a, size, code_map, learned):
        """For a dynamic initializer (it ends `push <its atexit stub>; call atexit; pop ecx; ret`): (key, stub) or None.
        The key is the size and the operands in order: the stub's own address is a marker (it pairs once the
        initializer does), a pushed .rdata literal is its content (a string constant has no mapping, only its
        bytes), any other operand is as in fingerprint_pass (None for a value not mapped yet: a wildcard)."""
        ins = list(self.md.disasm(self.cmp._read(pe, a, size), a))
        if len(ins) < 4 or [i.mnemonic for i in ins[-4:]] != [
            "push",
            "call",
            "pop",
            "ret",
        ]:
            return None
        if not re.fullmatch(r"0x[0-9a-f]+", ins[-4].op_str):
            return None
        stub = int(ins[-4].op_str, 16)
        if not img.in_text(stub):
            return None
        rd = img.secs.get(".rdata", (0, 0))
        key = [size]
        for k, i in enumerate(ins):
            for x_s in re.findall(r"0x[0-9a-f]+", i.op_str):
                x = int(x_s, 16)
                if x < 0x10000 or a <= x < a + size:
                    continue
                if k == len(ins) - 4:
                    key.append("stub")
                elif i.mnemonic == "push" and rd[0] <= x < rd[1]:
                    key.append(("lit", self.literal(img, x)))
                elif pe is self.cmp.exe:
                    key.append(x)
                else:
                    is_rel = (
                        i.mnemonic in ("call", "jmp")
                        and re.fullmatch(r"0x[0-9a-f]+", i.op_str) is not None
                    )
                    key.append(self.to_exe(x, code_map, learned, is_rel=is_rel))
        return tuple(key), stub

    @staticmethod
    def literal(img, a):
        """The string constant at a: wide up to its 0000 terminator, else narrow up to its 00."""
        try:
            b = img.pe.get_data(a - img.base, 512)
        except Exception:  # noqa: BLE001
            return None
        if len(b) > 1 and b[0] and not b[1]:
            n = next(
                (j for j in range(0, len(b) - 1, 2) if b[j : j + 2] == b"\x00\x00"),
                len(b),
            )
            return b[:n]
        n = b.find(b"\x00")
        return b[: n if n >= 0 else len(b)]

    def initializer_pass(self, ann_at, results, learned, status_of, queue):
        """Pair the initializers fingerprint_pass cannot (its atexit stub address and string literals have no mapping)
        by size, the operands as in init_key and the stub's identical bytes: the initializer and the stub it
        registers are one unit. Candidates per key are capped, and a key with unmapped operands must be unique."""
        code_map = {}
        for (u, v), r in results.items():
            if r["status"] == "identical":
                code_map[u] = v if code_map.get(u, v) == v else None
        code_map.update(ann_at)
        done_exe = {
            v for (u, v), r in results.items() if r["status"] == "identical"
        } | {v for v, st in status_of.items() if st == "identical"}
        paired = {
            u for (u, v), r in results.items() if r["status"] == "identical"
        } | set(ann_at)
        index = defaultdict(list)
        for a in self.exe_ranges:
            if a in done_exe or not self.exe.in_text(a):
                continue
            n = daodb.extent(a)
            if n and n <= 512:
                got = self.init_key(self.cmp.exe, self.exe, a, n, code_map, learned)
                if got:
                    index[got[0]].append((a, got[1]))
        new = 0
        for u in self.starts:
            if u in paired or not any(
                x.startswith(("??__E", "_$E", "$E")) for x in self.names[u]
            ):
                continue
            size = self.our_size(u)
            got = (
                self.init_key(self.cmp.ours, self.ours, u, size, code_map, learned)
                if 0 < size <= 512
                else None
            )
            if not got:
                continue
            key, stub = got
            cands = index.get(key, [])
            if not cands or len(cands) > self.INIT_CAP:
                continue
            ssize = self.our_size(stub)
            hits = []
            for v, vstub in cands:
                if (u, v) in results:
                    continue
                st, det = self.cmp.compare_at(u, v, size)
                if st != "identical" or not self.exe_ends(v, size):
                    continue
                st, det = (
                    self.cmp.compare_at(stub, vstub, ssize)
                    if ssize
                    else ("differs", "")
                )
                if st == "identical" and self.exe_ends(vstub, ssize):
                    hits.append(v)
            if len(hits) == 1 or (hits and None not in key):
                for v in hits:
                    queue.append((u, v, "dynamic initializer and its atexit stub"))
                    new += 1
        return new

    def third_party_range_pass(self, ann_at, results, status_of, queue):
        """Pair uncovered third-party library functions (e.g. static function-table targets like zlib's _deflate_fast or
        helpers called only by differing functions like NXU's TiXmlBase::GetEntity) when their bytes match a unique
        uncovered exe function inside that library's known .text range (libmembers.RANGES)."""
        ident_of = defaultdict(set)
        for (u, v), r in results.items():
            if r["status"] == "identical":
                ident_of[u].add(v)
        done_exe = {v for vs in ident_of.values() for v in vs} | {
            v for v, st in status_of.items() if st == "identical"
        }
        by_stem = defaultdict(lambda: defaultdict(list))
        for stem, (lo, hi) in libmembers.RANGES.items():
            if stem in ("libcmt", "libcpmt"):
                continue
            for v in self.exe_ranges:
                if lo <= v < hi and v not in done_exe:
                    b0 = self.cmp._read(self.cmp.exe, v, 1)
                    if b0:
                        by_stem[stem][b0[0]].append(v)
        new = 0
        for u in self.starts:
            origin = self.origin.get(u)
            if origin not in THIRD or u in ann_at:
                continue
            stem = origin.split("-", 1)[0].lower()
            lo, hi = libmembers.RANGES.get(stem, (0, 0))
            if any(lo <= v < hi for v in ident_of.get(u, ())):
                continue
            size = self.our_size(u)
            if size < 16:
                continue
            b0 = self.cmp._read(self.cmp.ours, u, 1)
            if not b0:
                continue
            hits = []
            for v in by_stem.get(stem, {}).get(b0[0], ()):
                if (u, v) in results:
                    continue
                st, _det = self.cmp.compare_at(u, v, size)
                if st == "identical" and self.exe_ends(v, size):
                    hits.append(v)
                    if len(hits) > 1:
                        break
            if len(hits) == 1:
                queue.append((u, hits[0], "library range content match"))
                new += 1
        return new

    # ---- another exe copy of the same code ---------------------------------------------------------------------
    COPY_CAP = 256

    def exe_text_index(self):
        """(numpy bytes of the exe's .text padded for window reads, numpy array of the offsets a function can start at:
        16-aligned places and the known function starts)."""
        if getattr(self, "_text_index", None) is None:
            import numpy as np

            lo, hi = self.exe.text
            raw = self.cmp._read(self.cmp.exe, lo, hi - lo)
            arr = np.frombuffer(raw + bytes([0xCC]) * 4096, dtype=np.uint8)
            # where a function can start: a known function start, or a 16-aligned place after padding that no known
            # function covers (an aligned place inside a function is not a start)
            inside = sorted((a, b) for rs in self.exe_ranges.values() for a, b in rs)
            los = [a for a, _ in inside]

            def covered(addr):
                k = bisect.bisect_right(los, addr) - 1
                return k >= 0 and inside[k][0] < addr < inside[k][1]

            starts = {a - lo for a in self.exe_starts if lo <= a < hi}
            for a in range(lo - lo % 16 + (16 if lo % 16 else 0), hi, 16):
                if raw[a - lo - 1] in PAD and not covered(a):
                    starts.add(a - lo)
            self._text_index = (arr, np.array(sorted(starts), dtype=np.int64), lo)
        return self._text_index

    def exe_copies_of(self, code, relocs):
        """Exe addresses holding these bytes (the relocated fields, 4 bytes each, not compared) as a whole function: the
        exe compiles one template instance into many objects, and the link kept one copy of each; ours may be the
        bytes of another."""
        arr, starts, lo = self.exe_text_index()
        n = len(code)
        if n < 2:
            return []
        masked = bytearray(n)
        for o in relocs:
            masked[o : o + 4] = bytes([1]) * min(4, n - o)
        fixed = [i for i in range(n) if not masked[i]]
        if len(fixed) < 2:
            return []
        cand = starts
        for i in fixed[:12]:
            cand = cand[arr[cand + i] == code[i]]
            if not len(cand):
                return []
        out = []
        for c in cand.tolist():
            window = arr[c : c + n]
            if len(window) < n:
                continue
            raw = window.tobytes()
            if all(raw[i] == code[i] for i in fixed) and self.exe_ends(lo + c, n):
                out.append(lo + c)
                if len(out) >= self.COPY_CAP:
                    break
        return out

    def load_obj_copies(self):
        """{name: [(code, relocation offsets)]}: the distinct bytes each non-annotated function of ours has across the
        objects that define it."""
        from concurrent.futures import ProcessPoolExecutor

        names = {
            n
            for a in self.starts
            if self.origin.get(a) == "src"
            for n in self.names[a]
            if not n.startswith("__dao_")
        }
        objs = _active_objs(self.link_dir)
        copies = defaultdict(dict)
        with ProcessPoolExecutor(
            self.jobs, initializer=_init_copies, initargs=(names,)
        ) as ex:
            for got in ex.map(_copies_job, objs, chunksize=16):
                for name, code, relocs in got:
                    copies[name][(code, tuple(relocs))] = None
        return {n: list(v) for n, v in copies.items()}

    def copy_pass(self, ann_at, results, queue):
        """Pair a function of ours whose exe counterpart differs with every exe function that has its bytes (any one of
        the exe's copies of the instance): identical to any copy is identical. Returns the pairs queued."""
        if getattr(self, "_obj_copies", None) is None:
            t0 = time.time()
            self._obj_copies = self.load_obj_copies()
            print(
                "[coverage] %d functions with their bytes from the objects (%d s)"
                % (len(self._obj_copies), time.time() - t0),
                flush=True,
            )
            self._copy_done = set()
        paired = {
            u for (u, v), r in results.items() if r["status"] == "identical"
        } | set(ann_at)
        new = 0
        for u in sorted(
            {u for (u, v), r in results.items() if r["status"] == "differs"}
        ):
            if u in paired or u in self._copy_done or self.origin.get(u) != "src":
                continue
            if kind_of(self.names[u], "src") == "initializer / atexit":
                continue
            self._copy_done.add(u)
            seen = set()
            for n in self.names[u]:
                for code, relocs in self._obj_copies.get(n, ()):
                    for v in self.exe_copies_of(code, relocs):
                        if v not in seen and (u, v) not in results:
                            seen.add(v)
                            queue.append((u, v, "another exe copy of the same code"))
                            new += 1
        print(
            "[coverage] %d pairs to other exe copies of differing functions" % new,
            flush=True,
        )
        return new

    def branch_targets(self, pe, a, size):
        """[(offset, target)] of the call and jump instructions at a that leave [a, a+size)."""
        out = []
        for i in self.md.disasm(self.cmp._read(pe, a, size), a):
            if i.mnemonic in ("call", "jmp") and re.fullmatch(r"0x[0-9a-f]+", i.op_str):
                t = int(i.op_str, 16)
                if not a <= t < a + size:
                    out.append((i.address - a, t))
        return out

    def verify_copy_pairs(self, ann_at, results):
        """A pair to another exe copy, or to an exe function the address library names as another template instance
        (the same bytes serve many element types), compared the bytes with the calls masked; it stands only where every
        call leaving the function goes to the function the exe's copy calls (a paired function, or one of its copies):
        the exe's copy of a small function may call an import thunk where ours calls its own helper. Pairs failing are
        marked differs."""
        dropped = 0
        for _ in range(6):
            sets = defaultdict(set)
            for (u, v), r in results.items():
                if r["status"] == "identical":
                    sets[u].add(v)
            for u, v in ann_at.items():
                sets[u].add(v)
            bad = []
            for (u, v), r in results.items():
                if r["status"] != "identical":
                    continue
                if r["how"] != {
                    "another exe copy of the same code"
                } and instance_agrees(
                    self.names[u][0], (daodb.table().get(v) or {}).get("name")
                ):
                    continue  # proven by the instance name, or by its own evidence
                # an inline catch block (`__catch$...`) splits a function in the map into contiguous pieces that
                # already paired identically at the same offset; a jump over the catch block to the function's own
                # continuation is an intra-function jump, not a call to another function
                span = r["size"]
                while (u + span, v + span) in results and results[(u + span, v + span)][
                    "status"
                ] == "identical":
                    if not any(
                        n.startswith("__catch$") for n in self.names.get(u + span, ())
                    ):
                        break
                    span += results[(u + span, v + span)]["size"]
                ours, theirs = (
                    self.branch_targets(self.cmp.ours, u, r["size"]),
                    self.branch_targets(self.cmp.exe, v, r["size"]),
                )
                ok = len(ours) == len(theirs)
                for (oo, tu), (eo, te) in zip(ours, theirs, strict=True) if ok else ():
                    if oo != eo:
                        ok = False
                        break
                    if u <= tu < u + span and (tu - u) == (te - v):
                        continue
                    if te not in sets.get(tu, ()) and self.abs_target(tu) != te:
                        ok = False
                        break
                if not ok:
                    bad.append((u, v))
            for key in bad:
                results[key].update(
                    status="differs",
                    detail="a call goes to a function other than the exe copy's",
                )
            dropped += len(bad)
            if not bad:
                break
        print(
            "[coverage] %d pairs to exe functions of another instance or another copy dropped: their calls differ from the exe copy's"
            % dropped,
            flush=True,
        )

    # ---- the run ----------------------------------------------------------------------------------------------
    def run(self, link_dir, manifest):
        t0 = time.time()
        man = manifest_extract(manifest, self.out)
        learned = {k: v for k, v in man["learned"].items()}
        annotated = {int(k, 16): v for k, v in man["annotated"].items()}
        compare = json.loads((link_dir / "compare.json").read_text(encoding="utf-8"))
        status_of = {int(k, 16): v["status"] for k, v in compare.items()}
        self.exe_ranges = exe_functions(self.out)
        self.exe_starts = set(self.exe_ranges)
        # 5-byte `jmp rel32` thunks (e.g. _wtoi -> _wtol, __ftime64 -> __ftime64_s) can target a CRT function that
        # Ghidra omitted from addresses.csv (merging it into the preceding function); record those targets as valid
        # function starts so exe_ends() and fingerprint_pass() see both the preceding function's end and the target.
        self.extra_exe_starts = {}
        lo_t, hi_t = self.exe.text
        for a in sorted(self.exe_starts):
            if not (lo_t <= a < hi_t - 5):
                continue
            b = self.cmp._read(self.cmp.exe, a, 6)
            if (
                len(b) >= 5
                and b[0] == 0xE9
                and ((a + 5) in self.exe_starts or (len(b) == 6 and b[5] in PAD))
            ):
                tgt = (a + 5 + struct.unpack_from("<i", b, 1)[0]) & 0xFFFFFFFF
                if lo_t <= tgt < hi_t and tgt not in self.exe_starts:
                    self.extra_exe_starts[tgt] = 0
        if self.extra_exe_starts:
            self.exe_starts |= set(self.extra_exe_starts)
            all_s = sorted(self.exe_starts)
            for tgt in list(self.extra_exe_starts):
                k = bisect.bisect_right(all_s, tgt)
                nxt = all_s[k] if k < len(all_s) else hi_t
                n = min(nxt - tgt, 1 << 16)
                buf = self.cmp._read(self.cmp.exe, tgt, n)
                while n and buf[n - 1] in PAD:
                    n -= 1
                self.extra_exe_starts[tgt] = n
        print(
            "[coverage] %d code symbols at %d addresses in our image; %d learned names; %d exe functions (%d s)"
            % (
                sum(len(v) for v in self.names.values()),
                len(self.starts),
                len(learned),
                len(self.exe_ranges),
                time.time() - t0,
            ),
            flush=True,
        )

        # annotated functions: the measuring link's results; their identical pairs seed the propagation
        ann_at = {}  # our address -> exe address
        for a, ns in self.names.items():
            for n in ns:
                m = re.fullmatch(r"__dao_([0-9A-F]{8})", n)
                if m and int(m.group(1), 16) in status_of:
                    ann_at[a] = int(m.group(1), 16)
        others = [a for a in self.starts if a not in ann_at]
        at_addr = {int(k, 16): v for k, v in man["at_addr"].items()}
        unnamed = {
            n
            for a in others
            for n in self.names[a]
            if n not in learned and not n.startswith("__dao_")
        }
        aliases, how = L.alias_table(unnamed, at_addr, allow_template_strip=True)
        print(
            "[coverage] %d annotated in the map, %d other code addresses; alias table on %d names: %s"
            % (len(ann_at), len(others), len(unnamed), dict(how)),
            flush=True,
        )

        seeds, tries = (
            [],
            [],
        )  # tries: an ambiguous name's candidates, kept only where the bytes are identical
        for a in others:
            for n in self.names[a]:
                m = re.fullmatch(r"__dao_([0-9A-F]{8})", n)
                if m:
                    seeds.append((a, int(m.group(1), 16), "map name __dao_<address>"))
                seeds.extend((a, v, "learned binding") for v in learned.get(n, ()))
                al = aliases.get(n)
                if al and al["address"]:
                    seeds.append(
                        (a, int(al["address"], 16), "address library (%s)" % al["how"])
                    )
                elif al and len(al.get("candidates", ())) <= 64:
                    tries.extend((a, int(c, 16)) for c in al.get("candidates", ()))
        queue = deque((a, v, how) for a, v, how in seeds if self.exe.in_text(v))
        for a, v in ann_at.items():
            if status_of[v] == "identical" and annotated.get(v):
                for p, q, how in self.propagate(a, v, annotated[v]):
                    queue.append((p, q, how))
        results = {}  # (ours, exe) -> dict
        adjacent = {}  # (ours, exe) identical but the exe continues: identical if the next pieces pair too

        def queue_contiguous_member(u, v, size):
            # Contiguous symbols in the same library member with zero padding between them (e.g. assembler CRT
            # entry points such as 87triga:__fFATN2 -> __rtpiby2, 87disp:__rtnospopde -> __rtzeropop, or
            # ftime64:__ftime64_s -> __ftime64): queue the next symbol when its bytes also match at v + size.
            u2, v2 = u + size, v + size
            if (
                u in self.member
                and self.member.get(u2) == self.member[u]
                and u2 in self.start_set
                and (u2, v2) not in results
                and self.exe.in_text(v2)
            ):
                sz2 = self.our_size(u2)
                if sz2 and self.cmp.compare_at(u2, v2, sz2)[0] == "identical":
                    queue.append((u2, v2, "adjacent in same library member"))

        def drain():
            while queue:
                u, v, how = queue.popleft()
                if (u, v) in results or u in ann_at:
                    if (u, v) in results:
                        results[(u, v)]["how"].add(how)
                    continue
                size = self.our_size(u)
                if not size:
                    results[(u, v)] = dict(
                        status="empty",
                        detail="no bytes before the next symbol",
                        how={how},
                        size=0,
                    )
                    continue
                st, det = self.cmp.compare_at(u, v, size)
                if st == "identical" and not self.exe_ends(v, size):
                    st, det = (
                        "differs",
                        "the exe's function continues past ours (%d bytes)" % size,
                    )
                    if u + size in self.start_set:
                        # ours runs on too, with no padding (assembler CRT, a funclet run): pair the next pieces
                        adjacent[(u, v)] = (u + size, v + size)
                        queue.append((u + size, v + size, "adjacent to a paired piece"))
                results[(u, v)] = dict(status=st, detail=det, how={how}, size=size)
                if st == "identical":
                    for p, q, h in self.propagate(u, v, size):
                        if (p, q) not in results:
                            queue.append((p, q, h))
                    queue_contiguous_member(u, v, size)
                elif v in self.exe_starts and self.exe.in_text(v):
                    # If a seed paired our function with a 5-byte `jmp rel32` wrapper thunk (e.g. __ftime64 ->
                    # __ftime64_s), try the thunk's direct target when its bytes match our function identically.
                    b = self.cmp._read(self.cmp.exe, v, 5)
                    if len(b) == 5 and b[0] == 0xE9:
                        tgt = (v + 5 + struct.unpack_from("<i", b, 1)[0]) & 0xFFFFFFFF
                        if (
                            tgt in self.extra_exe_starts
                            and (u, tgt) not in results
                            and self.cmp.compare_at(u, tgt, size)[0] == "identical"
                            and self.exe_ends(tgt, size)
                        ):
                            queue.append(
                                (u, tgt, "target of jmp thunk at paired exe address")
                            )

        drain()
        # an ambiguous address-library name: every candidate tried, the identical ones kept (and propagated)
        tab = daodb.table()
        tried = 0
        for u, v in tries:
            if (u, v) in results or u in ann_at or not self.exe.in_text(v):
                continue
            if self.origin.get(u) in THIRD:
                en = (tab.get(v) or {}).get("name") or ""
                if (
                    en
                    and "::Print" in en
                    and ("NXU::" in en) != any("@NXU@@" in n for n in self.names[u])
                ):
                    continue
            size = self.our_size(u)
            if not size:
                continue
            tried += 1
            st, det = self.cmp.compare_at(u, v, size)
            if st == "identical" and self.exe_ends(v, size):
                queue.append(
                    (u, v, "address library (ambiguous name, identical candidate)")
                )
        drain()
        changed = True
        while (
            changed
        ):  # pieces that run on into the next one: identical when the next one is
            changed = False
            for (u, v), nxt in list(adjacent.items()):
                r = results.get(nxt)
                if r and r["status"] == "identical":
                    results[(u, v)].update(
                        status="identical",
                        detail="runs on into the next piece, also identical",
                    )
                    del adjacent[(u, v)]
                    changed = True
                    for p, q, h in self.propagate(u, v, results[(u, v)]["size"]):
                        if (p, q) not in results:
                            queue.append((p, q, h))
                    queue_contiguous_member(u, v, results[(u, v)]["size"])
            drain()
        # the rest by what they reference: an exe function with no counterpart yet whose absolute operands and call
        # targets are exactly ours, mapped to the exe (paired code, paired or learned data, the exe's own addresses
        # our references were bound to)
        found = 0
        for _rnd in range(4):
            new = self.fingerprint_pass(
                ann_at, results, learned, annotated, status_of, queue
            )
            drain()
            new += self.copy_pass(ann_at, results, queue)
            drain()
            new += self.initializer_pass(ann_at, results, learned, status_of, queue)
            drain()
            new += self.third_party_range_pass(ann_at, results, status_of, queue)
            drain()
            found += new
            if not new:
                break
        self.verify_copy_pairs(ann_at, results)
        print(
            "[coverage] %d pairs compared, %d ambiguous-name candidates tried, %d pairs by references (%d s)"
            % (len(results), tried, found, time.time() - t0),
            flush=True,
        )
        return self.report(ann_at, status_of, annotated, compare, others, results, t0)

    def report(self, ann_at, status_of, annotated, compare, others, results, t0):
        by_ours = defaultdict(list)
        for (u, v), r in results.items():
            by_ours[u].append((v, r))
        # ---- our side: each non-annotated function, by kind and by library ----
        per_kind = defaultdict(Counter)
        per_kind_bytes = defaultdict(Counter)
        samples = defaultdict(list)
        why_differs = Counter()
        copies = comdat_copies(self, results, self.jobs)
        copy_cause = defaultdict(Counter)
        lines = []
        for u in others:
            names = self.names[u]
            k = kind_of(names, self.origin[u])
            size = self.our_size(u)
            got = by_ours.get(u, [])
            if not got:
                s = "no exe address"
            elif any(r["status"] == "identical" for _, r in got):
                s = "identical"
            else:
                s = "differs"
                d = got[0][1]["detail"]
                why_differs[
                    re.sub(
                        r"instruction \d+ of \d+: ",
                        "",
                        re.sub(r"0x[0-9a-f]+|\d+", "N", d),
                    )[:90]
                ] += 1
                if self.origin[u] == "src":
                    hit = [copies.get((u, v), ([], 0)) for v, _ in got]
                    if any(h for h, _ in hit):
                        copy_cause[k]["another object's copy is the exe's"] += 1
                    elif max(n for _, n in hit) > 1:
                        copy_cause[k]["several objects' copies, none the exe's"] += 1
                    else:
                        copy_cause[k]["one object defines it"] += 1
            per_kind[k][s] += 1
            per_kind_bytes[k][s] += size
            if s != "identical" and len(samples[(k, s)]) < self.samples:
                samples[(k, s)].append(
                    "%08x %s%s"
                    % (
                        u,
                        names[0][:110],
                        (" -> exe %08x: %s" % (got[0][0], got[0][1]["detail"][:100]))
                        if got
                        else "",
                    )
                )
            for v, r in got:
                row = dict(
                    ours="0x%08x" % u,
                    exe="0x%08x" % v,
                    names=names,
                    kind=k,
                    status=r["status"],
                    detail=r["detail"],
                    size=r["size"],
                    how=sorted(r["how"]),
                )
                if (u, v) in copies:
                    row["exe_copy_in"], row["objects_defining"] = copies[(u, v)]
                if u in self.member:
                    row["member"] = self.member[u]
                lines.append(json.dumps(row))
        (self.out / "code_pairs.jsonl").write_text(
            "\n".join(lines) + "\n", encoding="utf-8"
        )

        # ---- the exe's .text, byte by byte ----
        lo, hi = self.exe.text
        exe_text = self.cmp._read(self.cmp.exe, lo, hi - lo)
        CAT = [
            "unattributed",
            "identical annotated",
            "identical other",
            "NONMATCHING (equivalent)",
            "differs annotated",
            "differs other",
            "exe function, no counterpart",
            "padding (int3/nop)",
            "switch tables",
            "switch index bytes",
        ]
        cov = bytearray(hi - lo)

        def paint(a, n, c, over=()):
            for i in range(max(a, lo) - lo, min(a + n, hi) - lo):
                if cov[i] in over or cov[i] == 0:
                    cov[i] = c

        for (
            v,
            st,
        ) in status_of.items():  # identical first: they win over a differing second pairing of the same bytes
            if st == "identical" and annotated.get(v):
                paint(v, annotated[v], 1)
        for (_u, v), r in results.items():
            if r["status"] == "identical":
                paint(v, r["size"], 2)
        for v, st in status_of.items():
            if st != "identical":
                paint(
                    v,
                    annotated.get(v) or daodb.extent(v) or 0,
                    3 if st == "equivalent" else 4,
                )
        for (_u, v), r in results.items():
            if r["status"] != "identical":
                paint(v, r["size"] or daodb.extent(v) or 0, 5)
        exe_missing = defaultdict(Counter)
        exe_missing_samples = defaultdict(list)
        tab = daodb.table()
        for a, rr in sorted(self.exe_ranges.items()):
            for r_lo, r_hi in rr:
                before = cov[max(r_lo, lo) - lo : min(r_hi, hi) - lo].count(0)
                if not before:
                    continue
                paint(r_lo, r_hi - r_lo, 6)
                k = exe_kind(a, tab[a]["name"])
                exe_missing[k]["bytes"] += before
                if r_lo == a:
                    exe_missing[k]["functions"] += 1
                    if len(exe_missing_samples[k]) < self.samples:
                        exe_missing_samples[k].append(
                            "%08x %s" % (a, (tab[a]["name"] or "")[:100])
                        )
        # every exe function by kind, by what covers its first byte
        state = {
            1: "identical",
            2: "identical",
            3: "NONMATCHING",
            4: "differs",
            5: "differs",
            6: "no counterpart",
        }
        exe_by_kind = defaultdict(Counter)
        for a in self.exe_ranges:
            if lo <= a < hi:
                k = exe_kind(a, tab[a]["name"])
                if a in status_of:
                    k = "annotated"
                exe_by_kind[k][state.get(cov[a - lo], "other")] += 1
        # switch tables: runs of two or more dwords the exe relocates that point into .text, wherever they are
        relocs = self.exe_relocs()
        rset = set(relocs)
        tables = Counter()
        for r in relocs:
            if lo <= r < hi - 3 and (r + 4 in rset or r - 4 in rset):
                (val,) = struct.unpack_from("<I", exe_text, r - lo)
                if lo <= val < hi:
                    tables[CAT[cov[r - lo]]] += 4
        for r in relocs:
            if lo <= r < hi - 3 and all(cov[r - lo + i] == 0 for i in range(4)):
                (val,) = struct.unpack_from("<I", exe_text, r - lo)
                if lo <= val < hi:
                    for i in range(4):
                        cov[r - lo + i] = 8
        i = 0
        n = len(cov)
        while i < n:  # padding runs, and the index bytes right after a switch table
            if cov[i] == 0:
                j = i
                while j < n and cov[j] == 0:
                    j += 1
                run = exe_text[i:j]
                if all(b in PAD for b in run):
                    cov[i:j] = bytes([7]) * (j - i)
                elif i > 0 and cov[i - 1] == 8:
                    # trailing padding of the run is padding, the rest index bytes
                    k = j
                    while k > i and exe_text[k - 1] in PAD:
                        k -= 1
                    cov[i:k] = bytes([9]) * (k - i)
                    cov[k:j] = bytes([7]) * (j - k)
                else:
                    # leading/trailing padding of an unattributed run
                    a2 = i
                    while a2 < j and exe_text[a2] in PAD:
                        a2 += 1
                    b2 = j
                    while b2 > a2 and exe_text[b2 - 1] in PAD:
                        b2 -= 1
                    cov[i:a2] = bytes([7]) * (a2 - i)
                    cov[b2:j] = bytes([7]) * (j - b2)
                i = j
            else:
                i += 1
        counts = Counter(cov)
        picture = {CAT[c]: counts.get(c, 0) for c in range(len(CAT))}
        unattr_runs = []
        i = 0
        while i < n and len(unattr_runs) < self.samples * 4:
            if cov[i] == 0:
                j = i
                while j < n and cov[j] == 0:
                    j += 1
                unattr_runs.append("%08x +%d" % (lo + i, j - i))
                i = j
            else:
                i += 1

        # ---- our .text bytes ----
        our_bytes = Counter()
        for a in self.starts:
            sz = self.our_size(a)
            if a in ann_at:
                our_bytes["annotated: " + status_of[ann_at[a]]] += sz
        for c in per_kind_bytes.values():
            for s, b in c.items():
                our_bytes["other: " + s] += b
        our_bytes["padding / between symbols"] = (
            self.ours.text[1] - self.ours.text[0]
        ) - sum(our_bytes.values())

        summary = dict(
            when=time.strftime("%Y-%m-%d %H:%M"),
            image=str(self.cmp.ours.__dict__.get("name", "")),
            exe_text=dict(
                start="0x%08x" % lo,
                size=hi - lo,
                picture=picture,
                percent={k: round(100 * v / (hi - lo), 2) for k, v in picture.items()},
            ),
            exe_functions_by_kind={
                k: dict(v)
                for k, v in sorted(
                    exe_by_kind.items(), key=lambda kv: -sum(kv[1].values())
                )
            },
            switch_table_bytes_by_where=dict(tables),
            exe_no_counterpart_by_kind={
                k: dict(v)
                for k, v in sorted(exe_missing.items(), key=lambda kv: -kv[1]["bytes"])
            },
            ours_other_by_kind={
                k: dict(per_kind[k], bytes=dict(per_kind_bytes[k]))
                for k in sorted(per_kind)
            },
            our_text_bytes=dict(our_bytes),
            our_text_size=self.ours.text[1] - self.ours.text[0],
            annotated=dict(Counter(status_of.values())),
            pairs=dict(Counter(r["status"] for r in results.values())),
            pair_sources=dict(Counter(h for r in results.values() for h in r["how"])),
            differs_top=dict(why_differs.most_common(25)),
            differs_comdat_copies={k: dict(v) for k, v in sorted(copy_cause.items())},
            samples={"%s | %s" % k: v for k, v in sorted(samples.items())},
            exe_no_counterpart_samples=dict(exe_missing_samples),
            unattributed_runs=unattr_runs,
            seconds=round(time.time() - t0),
        )
        (self.out / "code_coverage.json").write_text(
            json.dumps(summary, indent=1), encoding="utf-8"
        )
        return summary

    def exe_relocs(self):
        import pefile

        pe = pefile.PE(str(daodb.EXE), fast_load=True)
        pe.parse_data_directories(
            directories=[pefile.DIRECTORY_ENTRY["IMAGE_DIRECTORY_ENTRY_BASERELOC"]]
        )
        base = pe.OPTIONAL_HEADER.ImageBase
        return sorted(
            base + e.rva
            for b in getattr(pe, "DIRECTORY_ENTRY_BASERELOC", [])
            for e in b.entries
            if e.type == 3
        )


_COPIES_STATE = {"wanted": set()}


def _init_copies(names):
    _COPIES_STATE["wanted"] = names


def _copies_job(path):
    """[(name, code bytes, relocation offsets)] for every wanted function this object defines (its own copy)."""
    from coff import Coff

    try:
        c = Coff(path)
    except Exception:  # noqa: BLE001
        return []
    out = []
    for name in _COPIES_STATE["wanted"] & c.by_name.keys():
        for sym in c.by_name[name]:
            sec = sym["section"]
            if sec <= 0 or not c.sections[sec]["flags"] & 0x20:
                continue
            nxt = [
                x["value"]
                for x in c.section_symbols(sec)
                if x["value"] > sym["value"] and (x["type"] & 0x20)
            ]
            start, end = sym["value"], min(nxt) if nxt else len(c.sections[sec]["data"])
            out.append(
                (
                    name,
                    c.sections[sec]["data"][start:end],
                    [
                        o - start
                        for o, _, _ in c.sections[sec]["relocs"]
                        if start <= o < end
                    ],
                )
            )
            break
    return out


def _active_objs(link_dir):
    """Active rewritten objects in link_dir/objs2, restricted to the current link's link.rsp when present so stale
    objects left behind from deleted/consolidated TUs are never scanned."""
    objs2 = (link_dir / "objs2").resolve()
    rsp = link_dir / "link.rsp"
    if rsp.exists():
        found = []
        for raw in rsp.read_text(encoding="utf-8", errors="replace").splitlines():
            s = raw.strip().strip('"')
            if not s.lower().endswith(".obj"):
                continue
            p = Path(s)
            try:
                p.resolve().relative_to(objs2)
            except ValueError:
                continue
            if p.exists():
                found.append(p)
        if found:
            return sorted(set(found))
    return sorted((link_dir / "objs2").rglob("*.obj"))


def comdat_copies(cov, results, jobs):
    """For each differing pair, whether another of our objects compiles the same function to the exe's bytes
    (relocated fields masked): the link took one object's copy of a shared (COMDAT) function, and the exe another's.
    Returns {(ours, exe): [matching object names]} and the number of objects defining each name."""
    from concurrent.futures import ProcessPoolExecutor

    differing = {
        (u, v)
        for (u, v), r in results.items()
        if r["status"] == "differs" and cov.origin.get(u) == "src"
    }
    names = {
        n for u, _ in differing for n in cov.names[u] if not n.startswith("__dao_")
    }
    objs = _active_objs(cov.link_dir)
    copies = defaultdict(list)
    with ProcessPoolExecutor(jobs, initializer=_init_copies, initargs=(names,)) as ex:
        for path, got in zip(
            objs, ex.map(_copies_job, objs, chunksize=16), strict=True
        ):
            for name, code, relocs in got:
                copies[name].append((path.name, code, relocs))
    out = {}
    for u, v in differing:
        hits = set()
        for n in cov.names[u]:
            for obj, code, relocs in copies.get(n, ()):
                exe = bytearray(cov.cmp._read(cov.cmp.exe, v, len(code)))
                mine = bytearray(code)
                for o in relocs:
                    exe[o : o + 4] = mine[o : o + 4] = b"\0\0\0\0"
                if exe == mine and cov.exe_ends(v, len(code)):
                    hits.add(obj)
        out[(u, v)] = (
            sorted(hits),
            max((len(copies.get(n, ())) for n in cov.names[u]), default=0),
        )
    return out


def eh_funcinfo(read, v):
    """The exe address of the EH FuncInfo of the function at v, or None. read(address, n) gives the exe's bytes. A function
    with an exception handler starts `push <handler stub>; mov eax, fs:[0]`, and the stub (after its security-cookie
    check) is `mov eax, <FuncInfo>; jmp ___CxxFrameHandler3`."""
    try:
        code = read(v, 32)
    except ValueError:
        return None
    k = code.find(b"\x68")
    while 0 <= k <= len(code) - 11:
        if code[k + 5 : k + 11] == b"\x64\xa1\x00\x00\x00\x00":
            stub = struct.unpack_from("<I", code, k + 1)[0]
            try:
                b = read(stub, 40)
                for i in range(len(b) - 5):
                    if (
                        b[i] == 0xB8 and b[i + 5] == 0xE9
                    ):  # mov eax, <FuncInfo>; jmp ___CxxFrameHandler3
                        fi = struct.unpack_from("<I", b, i + 1)[0]
                        if struct.unpack("<I", read(fi, 4))[0] in EH_MAGIC:
                            return fi
                        break
            except ValueError:
                return None
        k = code.find(b"\x68", k + 1)
    return None


class CopyMap:
    """The exe's copies of one function: every exe address whose code is identical to the same function of ours (the exe
    compiles a template instance into many objects; a pair of ours with any copy is identical). equivalent(a, b) is
    whether two exe addresses are the same place in two copies, for a data comparison whose pointers go into whichever
    copy the exe's table belongs to (an EH table into its function's catch handlers)."""

    def __init__(self, pairs_path):
        groups = defaultdict(dict)
        names = {}
        with open(pairs_path, encoding="utf-8") as f:
            for line in f:
                if '"identical"' not in line:
                    continue
                r = json.loads(line)
                if r["status"] == "identical":
                    groups[r["ours"]][int(r["exe"], 16)] = r["size"]
                    names[r["ours"]] = r["names"]
        self.of = {}  # exe start -> (the group's exe starts, size)
        self.by_name = {}  # a function of ours (a name) -> the exe addresses of its identical copies
        for u, g in groups.items():
            members = frozenset(g)
            for n in names[u]:
                self.by_name[n] = members
            if len(g) > 1:
                for a, n in g.items():
                    self.of[a] = (members, n)
        self.starts = sorted(self.of)

    def locate(self, a):
        """(start, group, size) of the copy group's function holding address a, or None."""
        k = bisect.bisect_right(self.starts, a) - 1
        if k >= 0:
            s = self.starts[k]
            members, n = self.of[s]
            if a < s + n:
                return s, members, n
        return None

    def equivalent(self, a, b):
        hit = self.locate(a)
        return bool(hit) and b - (a - hit[0]) in hit[1] and a != b

    @staticmethod
    def chosen(members, usable=lambda a: True):
        """The copy that stands for the function: the lowest exe address that is usable."""
        return next((a for a in sorted(members) if usable(a)), None)

    def copies_of(self, a):
        """The addresses that are a's place in every copy of its function (a itself included)."""
        hit = self.locate(a)
        return [m + (a - hit[0]) for m in sorted(hit[1])] if hit else [a]


def copy_map(out=None):
    """The CopyMap of build/exe/code_pairs.jsonl, or None when the pairing has not run."""
    path = Path(out or L.ROOT / "build" / "exe") / "code_pairs.jsonl"
    return CopyMap(path) if path.exists() else None


def identical_names(link_dir=None, out=None, jobs=8):
    """{name: exe address} for every function of ours (not annotated) the pairing above finds identical to the exe's
    code (or another object's copy of it is), whatever proved the pair (learned binding, address library, propagation,
    adjacency, references), when the name's identical pairs agree on one address. Read from out/code_pairs.jsonl; the pairing runs first when that is
    missing or older than the measuring link's map. Used by tools/link/layout.py for the final link's /ORDER."""
    link_dir = Path(link_dir or L.LINK / "plain")
    out = Path(out or L.ROOT / "build" / "exe")
    pairs, mp = out / "code_pairs.jsonl", link_dir / "measure.map"
    if not mp.exists():
        return {}
    if not pairs.exists() or pairs.stat().st_mtime < mp.stat().st_mtime:
        print(
            "[coverage] %s is missing or older than %s: pairing again" % (pairs, mp),
            flush=True,
        )
        out.mkdir(parents=True, exist_ok=True)
        Coverage(link_dir, out, 12, jobs).run(link_dir, link_dir / "manifest.json")
    got = defaultdict(set)
    with open(pairs, encoding="utf-8") as f:
        for line in f:
            if '"identical"' not in line and '"exe_copy_in": ["' not in line:
                continue
            r = json.loads(line)
            # a differing pair where another object's copy has the exe's bytes (comdat_copies) counts too: the
            # final link can keep that copy (tools/link/layout.py kept_copies)
            if r["status"] == "identical" or r.get("exe_copy_in"):
                for n in r["names"]:
                    got[n].add(int(r["exe"], 16))
    return {n: next(iter(a)) for n, a in got.items() if len(a) == 1}


def main():
    ap = argparse.ArgumentParser(
        description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter
    )
    ap.add_argument("--link-dir", default=str(L.LINK / "plain"))
    ap.add_argument(
        "--manifest",
        default=str(L.LINK / "plain" / "manifest.json"),
        help="the checker results of the objects linked (build_objs.py)",
    )
    ap.add_argument("--out", default=str(L.ROOT / "build" / "exe"))
    ap.add_argument("--samples", type=int, default=12)
    ap.add_argument("--jobs", type=int, default=12)
    a = ap.parse_args()
    out = Path(a.out)
    out.mkdir(parents=True, exist_ok=True)
    s = Coverage(Path(a.link_dir), out, a.samples, a.jobs).run(
        Path(a.link_dir), Path(a.manifest)
    )
    tot = s["exe_text"]["size"]
    print("exe .text %d bytes:" % tot)
    for k, v in s["exe_text"]["picture"].items():
        print("  %9d %6.2f%%  %s" % (v, 100 * v / tot, k))
    print("our other functions by kind (count by status):")
    for k, v in s["ours_other_by_kind"].items():
        print("  %-45s %s" % (k, {x: y for x, y in v.items() if x != "bytes"}))
    print("exe functions by kind (by what covers the first byte):")
    for k, v in s["exe_functions_by_kind"].items():
        print("  %-35s %s" % (k, v))
    print(
        "differing functions of ours: does another object compile the exe's bytes? %s"
        % s["differs_comdat_copies"]
    )
    print(
        "switch tables (bytes, by where they fall): %s"
        % s["switch_table_bytes_by_where"]
    )
    print("exe functions with no counterpart, by kind:")
    for k, v in s["exe_no_counterpart_by_kind"].items():
        print("  %-35s %s" % (k, v))
    print("(%d s; build/exe/code_coverage.json, code_pairs.jsonl)" % s["seconds"])


if __name__ == "__main__":
    main()
