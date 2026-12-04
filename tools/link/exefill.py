"""The custom exe's exe-filled parts: what our objects do not supply yet, taken from the user's own exe at build time and
made relocatable, so that link.exe owns every final address (tools/custom_exe.py; BUILD.md section 6).

Who supplies an exe address range is decided fresh on every build from the measurements (no list is kept by hand):
  source     an annotated function the measuring link finds identical or a registered NONMATCHING (build/link/plain/
             compare.json); a compiler-produced function code_coverage pairs as identical (build/exe/code_pairs.jsonl:
             template instances, deleting destructors, EH funclets and stubs, initializers); a data symbol data_compare
             places with the exe's bytes (build/link/data/items.json: identical, or equal bytes with a relocation it
             cannot name). A reference into such a range binds to our symbol (an external name, a COMDAT's name plus an
             offset, or an alias added to the object for a static);
  library    a C runtime or third-party library function code_coverage pairs as identical, from its library member
             linked as an object (library_sources); the pair checked against the data and code it names
             (check_member_claims); the member's data and other functions bound to the exe's copies (library_fixups);
  exe        everything else in .text, .rdata, .data and .tls: one relocatable piece per maximal range, its pointers
             (the exe's base relocations) and its rel32 calls and jumps leaving the piece (found by recursive
             disassembly with capstone from every known entry) made symbolic, a label __dao_<address> at every address
             something references. Only pieces something live refers to are emitted (roots: our objects' references,
             the entry point, the exports, the TLS and load-configuration directories);
  linker     the import directory, the import address table (a reference to a slot binds to the import library's
             __imp_ symbol), the export and debug directories: link.exe writes its own.
Our definitions whose bytes differ from the exe's (an annotated function 'differs', a data symbol placed with
different bytes) are redirected: the exe's bytes are used and our references go there. The TLS template stays the
exe's (its code addresses thread variables by constant offsets): our thread variables are redirected onto it by the
offsets our matched code proves. The C++ initializer table is the exe's; ours is inserted after the exe's entries for
the initializers whose globals and functions are not already supplied by source (so nothing runs twice).

A source piece and an exe piece never overlap (checked), and every reference from a live exe piece and every
reference our objects make must bind; otherwise the build fails and lists them.
"""

import bisect
import json
import re
import struct
import sys
from collections import Counter, defaultdict
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import data_compare as DC  # noqa: E402
import linklib as L  # noqa: E402
import measure_link as M  # noqa: E402
from coff import Coff, Pe  # noqa: E402  (tools/, on the path through linklib)

DIR32, DIR32NB, SECREL, REL32 = 0x06, 0x07, 0x0B, 0x14
SCN_CODE, SCN_DATA, SCN_BSS, SCN_COMDAT, SCN_REMOVE, SCN_OVFL = (
    0x20,
    0x40,
    0x80,
    0x1000,
    0x800,
    0x01000000,
)
ALIGN16 = 0x00500000
FLAGS = {
    ".text": 0x60000020 | ALIGN16,
    ".rdata": 0x40000040 | ALIGN16,
    ".data": 0xC0000040 | ALIGN16,
    ".bss": 0xC0000080 | ALIGN16,
    ".tls": 0xC0000040 | 0x00100000,
    ".CRT$XCT": 0x40000040 | 0x00300000,
    ".CRT$XCV": 0x40000040 | 0x00300000,
}
PAD = (0xCC, 0x90)
PLACEHOLDER = re.compile(r"(?:^|[?_])(?:DAT|PTR)_[0-9A-Fa-f]{8}(?:@|$)")


def label(addr):
    return "__dao_%08X" % addr


def import_key(dll, i):
    """(dll, imported name or #ordinal) of a pefile import (pefile names some ordinals itself: keep the ordinal)."""
    return dll.lower(), "#%d" % i.ordinal if i.import_by_ordinal else i.name.decode()


# ----------------------------------------------------------------------------------------------- the exe


class Exe:
    """The exe as the generator needs it: sections, base relocations, imports, exports, directories."""

    def __init__(self, path):
        import pefile

        self.path = Path(path)
        self.pe = pefile.PE(str(path), fast_load=True)
        self.img = Pe(path)
        o = self.pe.OPTIONAL_HEADER
        self.base, self.entry, self.header_size = (
            o.ImageBase,
            o.ImageBase + o.AddressOfEntryPoint,
            o.SizeOfHeaders,
        )
        self.sections = {}
        for s in self.pe.sections:
            n = s.Name.rstrip(b"\0").decode()
            lo = self.base + s.VirtualAddress
            self.sections[n] = dict(
                name=n,
                lo=lo,
                hi=lo + s.Misc_VirtualSize,
                raw=lo + min(s.SizeOfRawData, s.Misc_VirtualSize),
            )
        self.relocs = self._relocs()
        self.sites = sorted(self.relocs)
        self.pe.parse_data_directories(directories=[0, 1, 9, 10])
        self.iat, self.imports = {}, []
        for e in getattr(self.pe, "DIRECTORY_ENTRY_IMPORT", []):
            dll = e.dll.decode()
            for i in e.imports:
                key = import_key(dll, i)
                self.iat[i.address] = key
                self.imports.append(key)
        self.exports = {}
        exp = getattr(self.pe, "DIRECTORY_ENTRY_EXPORT", None)
        for e in exp.symbols if exp else []:
            if e.name:
                self.exports[e.name.decode()] = (self.base + e.address, e.ordinal)
        tls = getattr(self.pe, "DIRECTORY_ENTRY_TLS", None)
        self.tls = tls.struct if tls else None
        dd = o.DATA_DIRECTORY
        self.tls_dir = (
            self.base + dd[9].VirtualAddress if dd[9].VirtualAddress else None
        )
        self.load_config = (
            self.base + dd[10].VirtualAddress if dd[10].VirtualAddress else None
        )
        pe2 = pefile.PE(str(path), fast_load=True)
        self.structures = DC.pe_structures(pe2, self.img)

    def _relocs(self):
        dd = self.pe.OPTIONAL_HEADER.DATA_DIRECTORY[5]
        out = {}
        pos, end = (
            self.base + dd.VirtualAddress,
            self.base + dd.VirtualAddress + dd.Size,
        )
        while pos < end:
            page, size = struct.unpack("<II", self.img.read(pos, 8))
            if size < 8:
                break
            for k in range((size - 8) // 2):
                (e,) = struct.unpack("<H", self.img.read(pos + 8 + 2 * k, 2))
                if e >> 12 == 3:
                    site = self.base + page + (e & 0xFFF)
                    out[site] = struct.unpack("<I", self.img.read(site, 4))[0]
                elif e >> 12:
                    raise SystemExit(
                        "exefill: base relocation type %d at 0x%08X is not handled"
                        % (e >> 12, self.base + page)
                    )
            pos += size
        return out

    def section_of(self, a):
        for s in self.sections.values():
            if s["lo"] <= a < s["hi"]:
                return s["name"]
        return None

    def read(self, a, n):
        return self.img.read(a, n)

    def sites_in(self, lo, hi):
        return self.sites[
            bisect.bisect_left(self.sites, lo) : bisect.bisect_left(self.sites, hi)
        ]


class Spans:
    """Disjoint address ranges [lo, hi) with a payload each."""

    def __init__(self):
        self.los, self.items = [], []

    def find(self, a):
        k = bisect.bisect_right(self.los, a) - 1
        if k >= 0 and self.items[k][0] <= a < self.items[k][1]:
            return self.items[k]
        return None

    def overlap(self, lo, hi):
        k = bisect.bisect_right(self.los, lo) - 1
        out = []
        for j in range(max(k, 0), len(self.items)):
            x = self.items[j]
            if x[0] >= hi:
                break
            if x[1] > lo and x[0] < hi:
                out.append(x)
        return out

    def remove(self, lo):
        k = bisect.bisect_left(self.los, lo)
        if k < len(self.los) and self.los[k] == lo:
            del self.los[k]
            del self.items[k]

    def add(self, lo, hi, payload):
        if hi <= lo or self.overlap(lo, hi):
            return False
        k = bisect.bisect_right(self.los, lo)
        self.los.insert(k, lo)
        self.items.insert(k, (lo, hi, payload))
        return True


# ----------------------------------------------------------------------------------------------- our objects

_INDEX_STATE = {"wanted": frozenset()}


def _index_init(wanted):
    _INDEX_STATE["wanted"] = wanted


def _index_job(args):
    """One renamed object (objs2): what the plan needs to name, redirect and patch in it."""
    src, path = args
    try:
        c = Coff(path)
    except Exception as e:  # noqa: BLE001
        return src, dict(error=str(e))
    (symptr,) = struct.unpack_from("<I", c.data, 8)
    secs = c.sections
    ext, undef_dao, statics, sections, undef = [], [], [], {}, {}
    refsec = defaultdict(set)
    for sec in secs[1:]:
        if sec["flags"] & SCN_REMOVE:
            continue
        for _o, j, _t in sec["relocs"]:
            refsec[j].add(sec["index"])
    selection, parent = {}, {}
    for i, s in c.symbols.items():
        k = s["section"]
        if (
            s["storage"] == 3
            and s["value"] == 0
            and 0 < k < len(secs)
            and s["name"] == secs[k]["name"]
            and secs[k]["flags"] & SCN_COMDAT
            and k not in selection
        ):
            aux = symptr + (i + 1) * 18
            selection[k] = c.data[aux + 14]
            parent[k] = struct.unpack_from("<H", c.data, aux + 12)[0]
    for i, s in c.symbols.items():
        k = s["section"]
        if s["storage"] == 2 and k > 0:
            if not secs[k]["flags"] & SCN_REMOVE:
                ext.append((s["name"], k, s["value"]))
        elif (
            s["storage"] == 2
            and k == 0
            and not s["value"]
            and s["name"].startswith("__dao_")
        ):
            undef_dao.append((s["name"], sorted(refsec.get(i, ()))))
        elif (
            s["storage"] == 2
            and k == 0
            and not s["value"]
            and not s["name"].startswith("__imp_")
        ):
            undef.setdefault(s["name"], set()).update(refsec.get(i, ()))
        elif (
            s["storage"] == 3
            and k > 0
            and s["name"] in _INDEX_STATE["wanted"]
            and not secs[k]["flags"] & SCN_REMOVE
        ):
            statics.append((s["name"], k, s["value"]))
    keys = {}
    for name, k, v in ext:
        keys.setdefault(k, (name, v))
    for k in range(1, len(secs)):
        sec = secs[k]
        sections[k] = (
            sec["name"],
            sec["flags"],
            len(sec["data"]),
            selection.get(k, 0),
            keys.get(k),
            parent.get(k),
        )
    # the C++ initializer slots and what their initializers refer to (data symbols: (name, storage, section))
    crt, init_refs = [], {}
    for k in range(1, len(secs)):
        if secs[k]["name"].startswith(".CRT$XC") and not secs[k]["flags"] & SCN_REMOVE:
            targets = [
                c.symbols[i]["name"] for _o, i, t in secs[k]["relocs"] if i in c.symbols
            ]
            crt.append((k, targets))
            for _o, i, _t in secs[k]["relocs"]:
                f = c.symbols.get(i)
                if not f or f["section"] <= 0:
                    continue
                refs = []
                for _o2, j, t2 in secs[f["section"]]["relocs"]:
                    g = c.symbols.get(j)
                    if t2 == DIR32 and g:
                        gs = g["section"]
                        if gs == 0 or (gs > 0 and not secs[gs]["flags"] & SCN_CODE):
                            refs.append((g["name"], g["storage"], gs, g["value"]))
                        elif gs > 0 and (
                            secs[gs]["name"] == ".text$yd"
                            or g["name"].startswith("??__F")
                        ):
                            for _o3, j3, t3 in secs[gs]["relocs"]:
                                g3 = c.symbols.get(j3)
                                if t3 == DIR32 and g3:
                                    gs3 = g3["section"]
                                    if gs3 == 0 or (
                                        gs3 > 0 and not secs[gs3]["flags"] & SCN_CODE
                                    ):
                                        refs.append(
                                            (
                                                g3["name"],
                                                g3["storage"],
                                                gs3,
                                                g3["value"],
                                            )
                                        )
                init_refs[f["name"]] = (f["storage"], f["section"], refs)
    # SECREL references from code to thread variables (.tls sections), with the annotated functions in that code
    secrel = []
    for k in range(1, len(secs)):
        if not secs[k]["flags"] & SCN_CODE:
            continue
        rel = [
            (o, i) for o, i, t in secs[k]["relocs"] if t == SECREL and i in c.symbols
        ]
        rel = [
            (o, i)
            for o, i in rel
            if 0 < c.symbols[i]["section"] < len(secs)
            and secs[c.symbols[i]["section"]]["name"].startswith(".tls")
        ]
        if rel:
            daos = [
                (s["name"], s["value"])
                for s in c.symbols.values()
                if s["section"] == k and s["name"].startswith("__dao_")
            ]
            for o, i in rel:
                (field,) = struct.unpack_from("<I", secs[k]["data"], o)
                secrel.append((k, daos, o, field, c.symbols[i]["name"]))
    tls_defs = [
        (s["name"], s["section"], s["value"])
        for s in c.symbols.values()
        if s["storage"] == 2
        and 0 < s["section"] < len(secs)
        and secs[s["section"]]["name"].startswith(".tls")
    ]
    # the relocations naming those undefined names: where our identical code or data holds them, the exe's bytes there
    # tell their exe address
    undef_relocs = []
    for sec in secs[1:]:
        for o, j, t in sec["relocs"]:
            s = c.symbols.get(j)
            if (
                s
                and s["name"] in undef
                and s["name"] in _INDEX_STATE["wanted"]
                and t in (DIR32, REL32)
                and o + 4 <= len(sec["data"])
            ):
                undef_relocs.append(
                    (
                        s["name"],
                        sec["index"],
                        o,
                        t,
                        struct.unpack_from("<I", sec["data"], o)[0],
                    )
                )
    return src, dict(
        ext=ext,
        undef_dao=undef_dao,
        undef={n: sorted(v) for n, v in undef.items()},
        statics=statics,
        sections=sections,
        crt=crt,
        init_refs=init_refs,
        secrel=secrel,
        tls_defs=tls_defs,
        undef_relocs=undef_relocs,
    )


def index_objects(objs, wanted, jobs):
    """{src: index} for [(src, objs2 path)]."""
    with ProcessPoolExecutor(
        jobs, initializer=_index_init, initargs=(frozenset(wanted),)
    ) as ex:
        return dict(ex.map(_index_job, [(s, str(p)) for s, p in objs], chunksize=32))


class ObjPatch:
    """In-place edits of one plain COFF object: symbols added, renamed, relocations repointed, slots emptied."""

    def __init__(self, path):
        self.path = Path(path)
        self.data = bytearray(self.path.read_bytes())
        d = self.data
        _, self.nsec, _, self.symptr, self.nsym, self.opt, _ = struct.unpack_from(
            "<HHIIIHH", d, 0
        )
        strptr = self.symptr + self.nsym * 18
        (size,) = struct.unpack_from("<I", d, strptr)
        self.strtab = bytearray(d[strptr : strptr + size])
        self.tail = bytes(d[strptr + size :])
        # data after the string table (measure_link.prepare's rewritten .drectve) moves with it on save
        self.tail_start = strptr + size
        self.syms = bytearray(d[self.symptr : strptr])
        self.secs = []
        for k in range(self.nsec):
            h = 20 + self.opt + k * 40
            name = bytes(d[h : h + 8]).rstrip(b"\0").decode("latin-1")
            size, ptr, rptr, nrel, flags = (
                struct.unpack_from("<I", d, h + 16)[0],
                struct.unpack_from("<I", d, h + 20)[0],
                struct.unpack_from("<I", d, h + 24)[0],
                struct.unpack_from("<H", d, h + 32)[0],
                struct.unpack_from("<I", d, h + 36)[0],
            )
            ovfl = bool(flags & SCN_OVFL and nrel == 0xFFFF)
            if ovfl:
                nrel = struct.unpack_from("<I", d, rptr)[0] - 1
            self.secs.append(
                dict(
                    h=h,
                    name=name,
                    size=size,
                    ptr=ptr,
                    rptr=rptr + (10 if ovfl else 0),
                    nrel=nrel,
                    flags=flags,
                )
            )
        if any(
            self.symptr < s["ptr"] < self.tail_start
            or s["nrel"]
            and self.symptr < s["rptr"] < self.tail_start
            for s in self.secs
        ):
            raise ValueError(
                "%s: section data inside the symbol or string table" % path
            )
        self.changed = False

    def _name(self, i):
        raw = bytes(self.syms[i * 18 : i * 18 + 8])
        if raw[:4] == b"\0\0\0\0":
            (o,) = struct.unpack_from("<I", raw, 4)
            return self.strtab[o:].split(b"\0", 1)[0].decode("latin-1")
        return raw.rstrip(b"\0").decode("latin-1")

    def symbols(self):
        """[(index, name, value, section, type, storage)] of the primary records (cached until a symbol changes)."""
        if getattr(self, "_symcache", None) is not None:
            return self._symcache
        out, i = [], 0
        while i < self.nsym:
            value, sec, typ, storage, aux = struct.unpack_from(
                "<IhHBB", self.syms, i * 18 + 8
            )
            out.append((i, self._name(i), value, sec, typ, storage))
            i += 1 + aux
        self._symcache = out
        return out

    def _set_name(self, i, name):
        pos = len(self.strtab)
        self.strtab += name.encode("latin-1") + b"\0"
        struct.pack_into("<II", self.syms, i * 18, 0, pos)
        self._symcache = None
        self.changed = True

    def rename(self, i, name):
        self._set_name(i, name)

    def add(self, name, sec=0, value=0, typ=0, storage=2):
        i = self.nsym
        self.syms += struct.pack("<8sIhHBB", b"", value, sec, typ, storage, 0)
        self.nsym += 1
        self._set_name(i, name)
        return i

    def relocs(self, k):
        s = self.secs[k - 1]
        return [
            (s["rptr"] + 10 * j,)
            + struct.unpack_from("<IIH", self.data, s["rptr"] + 10 * j)
            for j in range(s["nrel"])
        ]

    def repoint(self, old, new, keep=None, delta=0):
        """Every relocation naming symbol old names new instead; keep(section, reloc) may refuse one; delta is added to
        the relocated field. Returns the count."""
        if not hasattr(
            self, "byidx"
        ):  # every relocation by the symbol it names, built once
            self.byidx = defaultdict(list)
            for k in range(1, self.nsec + 1):
                for pos, va, idx, typ in self.relocs(k):
                    self.byidx[idx].append((k, pos, va, typ))
        n, kept = 0, []
        for k, pos, va, typ in self.byidx.pop(old, []):
            if keep and not keep(k, va, typ):
                kept.append((k, pos, va, typ))
                continue
            struct.pack_into("<I", self.data, pos + 4, new)
            if delta:
                f = self.secs[k - 1]["ptr"] + va
                struct.pack_into(
                    "<I",
                    self.data,
                    f,
                    (struct.unpack_from("<I", self.data, f)[0] + delta) & 0xFFFFFFFF,
                )
            self.byidx[new].append((k, pos, va, typ))
            n += 1
        if kept:
            self.byidx[old].extend(kept)
        self.changed = self.changed or n > 0
        return n

    def retarget_range(self, secsym_indices, sec, lo, hi, new):
        """Relocations that name a section symbol of section sec with a DIR32 field inside [lo, hi): to new, field - lo."""
        n = 0
        for k in range(1, self.nsec + 1):
            for pos, va, idx, typ in self.relocs(k):
                if idx not in secsym_indices or typ != DIR32:
                    continue
                f = self.secs[k - 1]["ptr"] + va
                (v,) = struct.unpack_from("<I", self.data, f)
                if lo <= v < hi:
                    struct.pack_into("<I", self.data, pos + 4, new)
                    struct.pack_into("<I", self.data, f, v - lo)
                    n += 1
        self.__dict__.pop("byidx", None)
        self.changed = self.changed or n > 0
        return n

    def empty_slots(self, k):
        """A .CRT$XC* section's pointers become null (no relocations): the initializer table skips them."""
        s = self.secs[k - 1]
        if s["ptr"]:
            self.data[s["ptr"] : s["ptr"] + s["size"]] = bytes(s["size"])
        self.strip_relocs(k)

    def strip_relocs(self, k):
        """Section k keeps no relocations (a definition nothing uses any more: what it referred to need not exist)."""
        s = self.secs[k - 1]
        struct.pack_into("<H", self.data, s["h"] + 32, 0)
        self.__dict__.pop("byidx", None)
        struct.pack_into("<I", self.data, s["h"] + 24, 0)
        struct.pack_into("<I", self.data, s["h"] + 36, s["flags"] & ~SCN_OVFL)
        s["nrel"] = 0
        for i, name, value, sec, _typ, storage in self.symbols():
            if (
                sec == k
                and storage == 3
                and value == 0
                and name == s["name"]
                and self.syms[i * 18 + 17]
            ):
                struct.pack_into("<H", self.syms, (i + 1) * 18 + 4, 0)
        self.changed = True

    def save(self):
        if not self.changed:
            return
        struct.pack_into("<I", self.data, 12, self.nsym)
        struct.pack_into("<I", self.strtab, 0, len(self.strtab))
        delta = self.symptr + len(self.syms) + len(self.strtab) - self.tail_start
        for s in self.secs:
            if s["ptr"] >= self.tail_start:
                struct.pack_into("<I", self.data, s["h"] + 20, s["ptr"] + delta)
            if s["nrel"] and s["rptr"] >= self.tail_start:
                struct.pack_into(
                    "<I",
                    self.data,
                    s["h"] + 24,
                    struct.unpack_from("<I", self.data, s["h"] + 24)[0] + delta,
                )
        self.path.write_bytes(
            bytes(self.data[: self.symptr])
            + bytes(self.syms)
            + bytes(self.strtab)
            + self.tail
        )


def _coff_parse(body):
    """A library member's sections ({name: (raw bytes, flags)}, the first of each name) and symbols
    [(name, section, storage)]."""
    _m, nsec, _t, symptr, nsym, opt, _c = struct.unpack_from("<HHIIIHH", body, 0)
    secs = {}
    for k in range(nsec):
        h = 20 + opt + 40 * k
        name = body[h : h + 8].rstrip(b"\0").decode("latin-1")
        size, ptr = struct.unpack_from("<II", body, h + 16)
        (flags,) = struct.unpack_from("<I", body, h + 36)
        secs.setdefault(name, (body[ptr : ptr + size] if ptr else bytes(size), flags))
    strptr, syms, i = symptr + 18 * nsym, [], 0
    while i < nsym:
        raw = body[symptr + 18 * i : symptr + 18 * i + 8]
        _v, sec, _ty, storage, aux = struct.unpack_from(
            "<IhHBB", body, symptr + 18 * i + 8
        )
        if raw[:4] == b"\0\0\0\0":
            (o,) = struct.unpack_from("<I", raw, 4)
            name = body[strptr + o :].split(b"\0", 1)[0].decode("latin-1")
        else:
            name = raw.rstrip(b"\0").decode("latin-1")
        syms.append((name, sec, storage))
        i += 1 + aux
    return secs, syms


CONSTANT_PREFIXES = ("??_C@", "__real@", "__xmm@")
LINKER_NAMES = {"___ImageBase"}  # names link.exe defines itself


def _member_object(body, stats):
    """A library member as it is linked on its own: its communal variables (a C tentative definition: external, no
    section, its size as the value) made plain references, so the variable is the exe's (bound like any library name)
    and not a second copy the linker would allocate; its debug sections left out (the library's program database is
    not there, and their records would name every variable the member's code only mentions)."""
    data = bytearray(body)
    _m, nsec, _t, symptr, nsym, opt, _c = struct.unpack_from("<HHIIIHH", data, 0)
    for k in range(nsec):
        h = 20 + opt + 40 * k
        if data[h : h + 6] == b".debug":
            struct.pack_into("<I", data, h + 24, 0)
            struct.pack_into("<H", data, h + 32, 0)
            (flags,) = struct.unpack_from("<I", data, h + 36)
            struct.pack_into("<I", data, h + 36, (flags | SCN_REMOVE) & ~SCN_OVFL)
    i = 0
    while i < nsym:
        value, sec, _ty, storage, aux = struct.unpack_from(
            "<IhHBB", data, symptr + 18 * i + 8
        )
        if storage == 2 and sec == 0 and value:
            struct.pack_into("<I", data, symptr + 18 * i + 8, 0)
            stats["library communal variables made references to the exe copy"] += 1
        i += 1 + aux
    return bytes(data)


def _external_definitions(c):
    """(the names a Coff object defines outside COMDATs, {COMDAT name: (selection, bytes, [(offset, symbol, type)])})."""
    (symptr,) = struct.unpack_from("<I", c.data, 8)
    plain, comdats = set(), {}
    for s in c.symbols.values():
        k = s["section"]
        if s["storage"] != 2 or k == 0:
            continue
        if k > 0 and c.sections[k]["flags"] & SCN_REMOVE:
            continue
        if k < 0 or not c.sections[k]["flags"] & SCN_COMDAT:
            plain.add(s["name"])
            continue
        sec = c.sections[k]
        aux = next(
            (
                symptr + (j + 1) * 18
                for j, t in c.symbols.items()
                if t["section"] == k
                and t["storage"] == 3
                and t["value"] == 0
                and t["name"] == sec["name"]
            ),
            None,
        )
        sel = c.data[aux + 14] if aux else 0
        comdats[s["name"]] = (
            sel,
            sec["data"],
            tuple((o, c.symbols[j]["name"], t) for o, j, t in sec["relocs"]),
        )
    return plain, comdats


def _strip_member_comdats(path, c, clash_names):
    """Strip single-external COMDAT sections (and their associative sel==5 sections) for `clash_names` from library
    member `path`, turning each clashing symbol into an undefined external reference so it binds to the already-taken
    definition in our objects. Returns True if all clashing symbols were safely stripped, else False."""
    (symptr,) = struct.unpack_from("<I", c.data, 8)
    (opt,) = struct.unpack_from("<H", c.data, 16)
    assoc_parent = {}
    sec_sym = {}
    for i, s in c.symbols.items():
        k = s["section"]
        if (
            k > 0
            and s["storage"] == 3
            and s["value"] == 0
            and s["name"] == c.sections[k]["name"]
        ):
            sec_sym.setdefault(k, i)
            aux = symptr + (i + 1) * 18
            if c.data[aux + 14] == 5:
                assoc_parent[k] = struct.unpack_from("<H", c.data, aux + 12)[0]
    strip_secs, strip_ext_syms = set(), set()
    for n in clash_names:
        defs = [
            s
            for s in c.symbols.values()
            if s["name"] == n and s["storage"] == 2 and s["section"] > 0
        ]
        if len(defs) != 1 or defs[0]["value"] != 0:
            return False
        k = defs[0]["section"]
        if not c.sections[k]["flags"] & SCN_COMDAT:
            return False
        if any(
            s["section"] == k and s["storage"] == 2 and s["name"] != n
            for s in c.symbols.values()
        ):
            return False
        strip_secs.add(k)
        strip_ext_syms.add(defs[0]["index"])
    changed = True
    while changed:
        changed = False
        for k, par in assoc_parent.items():
            if par in strip_secs and k not in strip_secs:
                strip_secs.add(k)
                changed = True
    if any(
        s["storage"] == 2
        and s["section"] in strip_secs
        and s["index"] not in strip_ext_syms
        for s in c.symbols.values()
    ):
        return False
    for k in range(1, len(c.sections)):
        if k in strip_secs or c.sections[k]["flags"] & SCN_REMOVE:
            continue
        for _o, idx, _t in c.sections[k]["relocs"]:
            rs = c.symbols[idx]
            if rs["section"] in strip_secs and idx not in strip_ext_syms:
                return False
    data = bytearray(c.data)
    # Filter .sxdata (SafeSEH handler symbol-index table) so handlers in removed sections are dropped
    for k in range(1, len(c.sections)):
        sec = c.sections[k]
        if sec["name"] == ".sxdata" and sec["data"]:
            h = 20 + opt + (k - 1) * 40
            sz, ptr = struct.unpack_from("<II", data, h + 16)
            idxs = struct.unpack_from("<%dI" % (sz // 4), data, ptr)
            kept = [
                idx
                for idx in idxs
                if c.symbols.get(idx, {}).get("section", 0) not in strip_secs
            ]
            if len(kept) != len(idxs):
                new_sz = len(kept) * 4
                if kept:
                    data[ptr : ptr + new_sz] = struct.pack("<%dI" % len(kept), *kept)
                    data[ptr + new_sz : ptr + sz] = bytes(sz - new_sz)
                    struct.pack_into("<I", data, h + 16, new_sz)
                else:
                    data[h : h + 8] = b".dao_rm\0"
                    struct.pack_into("<III", data, h + 16, 0, 0, 0)
                    struct.pack_into("<I", data, h + 36, SCN_REMOVE)
                si = sec_sym.get(k)
                if si is not None and data[symptr + si * 18 + 17]:
                    struct.pack_into("<I", data, symptr + (si + 1) * 18, new_sz)
    for k in strip_secs:
        h = 20 + opt + (k - 1) * 40
        data[h : h + 8] = b".dao_rm\0"
        struct.pack_into("<III", data, h + 16, 0, 0, 0)
        struct.pack_into("<H", data, h + 32, 0)
        struct.pack_into("<I", data, h + 36, SCN_REMOVE)
        si = sec_sym.get(k)
        if si is not None and data[symptr + si * 18 + 17]:
            data[symptr + (si + 1) * 18 : symptr + (si + 2) * 18] = bytes(18)
    for idx in strip_ext_syms:
        struct.pack_into("<Ih", data, symptr + idx * 18 + 8, 0, 0)
    Path(path).write_bytes(bytes(data))
    return True


def _coff_full(body):
    """A library member's sections [(name, raw bytes, flags, [(offset, symbol index, type)])] and symbols
    [(name, value, section, storage)] (auxiliary records left out)."""
    _m, nsec, _t, symptr, nsym, opt, _c = struct.unpack_from("<HHIIIHH", body, 0)
    secs = []
    for k in range(nsec):
        h = 20 + opt + 40 * k
        name = body[h : h + 8].rstrip(b"\0").decode("latin-1")
        size, ptr, rptr = struct.unpack_from("<III", body, h + 16)
        (nrel,) = struct.unpack_from("<H", body, h + 32)
        (flags,) = struct.unpack_from("<I", body, h + 36)
        rel = [struct.unpack_from("<IIH", body, rptr + 10 * j) for j in range(nrel)]
        secs.append((name, body[ptr : ptr + size] if ptr else b"", flags, rel))
    strptr, syms, i = symptr + 18 * nsym, [], 0
    while i < nsym:
        raw = body[symptr + 18 * i : symptr + 18 * i + 8]
        value, sec, _ty, storage, aux = struct.unpack_from(
            "<IhHBB", body, symptr + 18 * i + 8
        )
        if raw[:4] == b"\0\0\0\0":
            (o,) = struct.unpack_from("<I", raw, 4)
            name = body[strptr + o :].split(b"\0", 1)[0].decode("latin-1")
        else:
            name = raw.rstrip(b"\0").decode("latin-1")
        syms.append((name, value, sec, storage))
        i += 1 + aux
    return secs, syms


# ----------------------------------------------------------------------------------------------- COFF writer


class Writer:
    """A relocatable object of generated sections: bytes, relocations by symbol name, defined labels."""

    def __init__(self):
        self.sections = []  # dict(name, data|None, size, flags, relocs[(off, name, type)])
        self.defs = []  # (name, section index 1-based, value, type)

    def section(self, name, data, flags, size=None):
        self.sections.append(
            dict(
                name=name,
                data=data,
                size=len(data) if data is not None else size,
                flags=flags,
                relocs=[],
            )
        )
        return len(self.sections)

    def write(self, path):
        names = {}
        order = []
        for n, k, v, t in self.defs:
            if n in names:
                raise ValueError("label defined twice: " + n)
            names[n] = len(order)
            order.append((n, v, k, t, 2))
        for s in self.sections:
            for _o, n, _t in s["relocs"]:
                if n not in names:
                    names[n] = len(order)
                    order.append((n, 0, 0, 0x20 if _t == REL32 else 0, 2))
        strtab = bytearray(4)
        syms = bytearray()
        for n, v, k, t, st in order:
            b = n.encode("latin-1")
            if len(b) <= 8:
                raw = b.ljust(8, b"\0")
            else:
                raw = struct.pack("<II", 0, len(strtab))
                strtab += b + b"\0"
            syms += raw + struct.pack("<IhHBB", v, k, t, st, 0)
        struct.pack_into("<I", strtab, 0, len(strtab))
        nsec = len(self.sections)
        hdr = 20 + 40 * nsec
        body = bytearray()
        heads = bytearray()
        for s in self.sections:
            ptr = 0
            if s["data"] is not None:
                ptr = hdr + len(body)
                body += s["data"]
                if len(body) & 3:
                    body += bytes(4 - (len(body) & 3))
            rptr, nrel, flags = 0, len(s["relocs"]), s["flags"]
            if s["relocs"]:
                rptr = hdr + len(body)
                if nrel >= 0xFFFF:
                    body += struct.pack("<IIH", nrel + 1, 0, 0)
                    flags |= SCN_OVFL
                for o, n, t in s["relocs"]:
                    body += struct.pack("<IIH", o, names[n], t)
            name = s["name"].encode("latin-1")
            if len(name) > 8:
                raise ValueError("section name too long: " + s["name"])
            heads += struct.pack(
                "<8sIIIIIIHHI",
                name,
                0,
                0,
                s["size"],
                ptr,
                rptr,
                0,
                min(nrel + (1 if nrel >= 0xFFFF else 0), 0xFFFF),
                0,
                flags,
            )
        symptr = hdr + len(body)
        out = (
            struct.pack("<HHIIIHH", 0x14C, nsec, 0, symptr, len(order), 0, 0)
            + heads
            + body
            + syms
            + strtab
        )
        Path(path).write_bytes(out)
        return len(order)


# ----------------------------------------------------------------------------------------------- the plan


class Plan:
    """Decides who supplies every exe range, generates the exe pieces, and the patches our objects need."""

    def __init__(self, exe, ctx, compare, pairs, items, inferred, jobs=4, log=print):
        self.exe, self.ctx, self.jobs, self.log = exe, ctx, jobs, log
        self.compare, self.pairs, self.items, self.inferred = (
            compare,
            pairs,
            items,
            inferred,
        )
        self.source = Spans()  # exe ranges our objects supply: payload dict
        self.pieces = Spans()  # exe-filled pieces: payload dict
        self.errors = defaultdict(list)
        self.stats = Counter()
        self.dropped = []  # source claims not taken (overlap with an earlier claim)
        self.ops = defaultdict(list)  # src -> patches
        self.alternates = {}  # name -> target (link /ALTERNATENAME)
        self.redirected = {}  # exe address -> what of ours was redirected there
        self.absolutes = {}  # absolute symbols (constants below the image base)
        self.stripped = (
            set()
        )  # (src, section): redirected definitions, their relocations dropped
        self.source_ranges = None  # [(lo, hi)]: only these exe ranges may be supplied by source (bisection)
        self.new_refs = defaultdict(
            set
        )  # exe address -> objects the patches make refer to it (__dao_ names)
        self.redirected_names = set()
        self.members = []  # library members linked alone (functions the exe does not contain)
        self.member_defs = set()
        self.unbound = defaultdict(list)
        self.table = L.daodb.table()
        # library members linked as objects of ours (library_sources): their src keys, the pair rows' member -> src,
        # the names they hold, their external definitions, the functions they supply as source pieces
        (
            self.lib_srcs,
            self.lib_set,
            self.lib_member,
            self.lib_names,
            self.lib_defined,
        ) = [], set(), {}, set(), set()
        self.member_claims = defaultdict(list)
        self.lib_left, self.lib_data_kept = [], []
        self.member_waiting = []  # library pairs whose place another claim took
        self.lib_same = {}  # (member, our address, exe address) -> size: a library pair the member's bytes prove identical

    # ---------------------------------------------------------------- source pieces
    # aligned 128-bit memory operands: a misaligned address faults at run time
    ALIGNED_SSE = {
        "movaps",
        "movapd",
        "movdqa",
        "movntps",
        "movntpd",
        "movntdq",
        "movntdqa",
        "addps",
        "addpd",
        "subps",
        "subpd",
        "mulps",
        "mulpd",
        "divps",
        "divpd",
        "minps",
        "minpd",
        "maxps",
        "maxpd",
        "andps",
        "andpd",
        "andnps",
        "andnpd",
        "orps",
        "orpd",
        "xorps",
        "xorpd",
        "sqrtps",
        "sqrtpd",
        "unpcklps",
        "unpckhps",
        "unpcklpd",
        "unpckhpd",
        "cmpps",
        "cmppd",
        "haddps",
        "hsubps",
        "addsubps",
        "cvtdq2ps",
        "cvtps2dq",
        "cvttps2dq",
        "pand",
        "pandn",
        "por",
        "pxor",
        "paddb",
        "paddw",
        "paddd",
        "paddq",
        "psubb",
        "psubw",
        "psubd",
        "psubq",
        "pmullw",
        "pmuludq",
        "pcmpeqb",
        "pcmpeqw",
        "pcmpeqd",
        "pcmpgtb",
        "pcmpgtw",
        "pcmpgtd",
        "punpcklbw",
        "punpcklwd",
        "punpckldq",
        "punpckhbw",
        "punpckhwd",
        "punpckhdq",
        "pshufb",
        "pshufd",
        "shufps",
        "shufpd",
        "rsqrtps",
        "rcpps",
        "comiss_",
        "packuswb",
        "packsswb",
        "packssdw",
    }

    def sse_aligned_sites(self):
        """Sorted data addresses the exe's code reaches with an aligned SSE memory operand, directly (the absolute
        displacement of the instruction; an array indexed from it is reached through the same base), through a pointer
        derived from the symbol (a function that passes the address within a few instructions before a call to a
        function whose aligned SSE operands are based on a register, such as a constructor storing matrices with movaps
        [this]), or returned directly in EAX by a callee whose caller reads [eax] with an aligned 128-bit SSE
        instruction."""
        if getattr(self, "_sse_sites", None) is not None:
            return self._sse_sites
        import capstone

        md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
        md.detail = True
        text = self.exe.sections[".text"]
        relocs = self.exe.relocs
        starts = sorted(
            a
            for a, r in self.table.items()
            if r["kind"] == "function" and text["lo"] <= a < text["hi"]
        )
        fend = {
            starts[i]: (starts[i + 1] if i + 1 < len(starts) else text["hi"])
            for i in range(len(starts))
        }
        found, based, calls, ret_callees = (
            set(),
            set(),
            [],
            set(),
        )  # based: functions with an aligned SSE operand on a register
        for lo in starts:
            hi = fend[lo]
            code = self.exe.read(lo, hi - lo)
            recent = []
            last_call = None
            eax_regs = set()
            age = 99
            for ins in md.disasm(code, lo):
                refs = [
                    relocs[x]
                    for x in (
                        ins.address + ins.disp_offset,
                        ins.address + ins.imm_offset,
                    )
                    if (
                        ins.disp_size == 4
                        and x == ins.address + ins.disp_offset
                        or ins.imm_size == 4
                        and x == ins.address + ins.imm_offset
                    )
                    and x in relocs
                    and not text["lo"] <= relocs[x] < text["hi"]
                ]
                recent = (recent + [refs])[-6:]
                if (
                    ins.mnemonic == "call"
                    and ins.operands
                    and ins.operands[0].type == 2
                ):
                    target = ins.operands[0].imm & 0xFFFFFFFF
                    calls.append((target, [t for r in recent for t in r]))
                    last_call = target
                    eax_regs = {capstone.x86.X86_REG_EAX}
                    age = 0
                    continue
                age += 1
                if ins.mnemonic in self.ALIGNED_SSE:
                    for o in ins.operands:
                        if o.type == 3 and o.size == 16:
                            if (
                                o.mem.base
                                not in (
                                    0,
                                    capstone.x86.X86_REG_ESP,
                                    capstone.x86.X86_REG_EBP,
                                )
                                or o.mem.index
                            ):
                                based.add(lo)
                            if (
                                age <= 10
                                and last_call is not None
                                and o.mem.base in eax_regs
                                and (o.mem.disp & 0xF) == 0
                            ):
                                ret_callees.add(last_call)
                            found.update(refs)
                elif (
                    age <= 10
                    and ins.mnemonic == "mov"
                    and len(ins.operands) == 2
                    and ins.operands[0].type == 1
                ):
                    dst = ins.operands[0].reg
                    if ins.operands[1].type == 1 and ins.operands[1].reg in eax_regs:
                        eax_regs.add(dst)
                    else:
                        eax_regs.discard(dst)
        starts_set = set(starts)
        for target, refs in calls:
            if target in based and target in starts_set:
                found.update(refs)
        for fn in sorted(ret_callees):
            if not (text["lo"] <= fn < text["hi"]):
                continue
            hi = min(fend.get(fn, fn + 0x200), fn + 0x400, text["hi"])
            try:
                code = self.exe.read(fn, hi - fn)
            except ValueError:
                continue
            insns = list(md.disasm(code, fn))
            for idx, ins in enumerate(insns):
                if ins.mnemonic == "int3":
                    break
                if (
                    ins.mnemonic == "mov"
                    and len(ins.operands) == 2
                    and ins.operands[0].type == 1
                    and ins.operands[0].reg == capstone.x86.X86_REG_EAX
                    and ins.operands[1].type == 2
                ):
                    ra = ins.address + ins.imm_offset
                    val = relocs.get(ra)
                    if val is None or text["lo"] <= val < text["hi"]:
                        continue
                    # Skip pointer-array s_default fallbacks where [eax] is dereferenced before returning.
                    deref = any(
                        o.type == 3 and o.mem.base == capstone.x86.X86_REG_EAX
                        for nxt in insns[idx + 1 : idx + 4]
                        for o in nxt.operands
                    )
                    if not deref:
                        found.add(val)
        self._sse_sites = sorted(found)
        self.stats["data addresses reached by aligned SSE accesses"] = len(found)
        return self._sse_sites

    def needs_alignment(self, lo, hi):
        sites = self.sse_aligned_sites()
        k = bisect.bisect_left(sites, lo)
        return k < len(sites) and sites[k] < hi

    def cuts_pointer(self, lo, hi):
        """Whether [lo, hi) starts or ends inside one of the exe's relocated pointers (then it is not the exe's object)."""
        return any(s + 4 > lo for s in self.exe.sites_in(lo - 3, lo)) or any(
            s + 4 > hi for s in self.exe.sites_in(hi - 3, hi)
        )

    def allowed(self, a):
        """Whether source may supply exe address a (custom_exe.py build --source-ranges: bisecting a fault)."""
        return self.source_ranges is None or any(
            lo <= a < hi for lo, hi in self.source_ranges
        )

    def claim(self, lo, hi, payload):
        payload["lo"] = lo
        if not self.allowed(lo):
            self.stats[
                "source claims outside --source-ranges (the exe supplies them)"
            ] += 1
            return False
        if self.cuts_pointer(lo, hi):
            self.stats["source claims refused: they cut a pointer of the exe"] += 1
            self.dropped.append(
                dict(
                    address="0x%08X" % lo,
                    size=hi - lo,
                    what=payload["what"],
                    overlaps=["cuts a pointer"],
                )
            )
            return False
        if self.source.add(lo, hi, payload):
            return True
        self.dropped.append(
            dict(
                address="0x%08X" % lo,
                size=hi - lo,
                what=payload["what"],
                overlaps=[
                    "0x%08X %s" % (x[0], x[2]["what"])
                    for x in self.source.overlap(lo, hi)
                ][:3],
            )
        )
        return False

    def anchor(self, src, sec, value):
        """(name, delta) naming offset value of section sec of object src, or None when the section has no external
        and is a COMDAT another object's copy could replace (then an alias would vanish)."""
        info = self.index[src]["sections"].get(sec)
        if info is None:
            return None
        name, flags, size, sel, key, parent = info
        if key:
            return key[0], value - key[1]
        # no external name: only this object refers to the section, so an alias added here stays, unless the section
        # goes with a COMDAT another object's copy can replace (an associative section of a selection-ANY function)
        if sel == 5:
            p = self.index[src]["sections"].get(parent)
            if p is None or (p[3] not in (0, 1) and p[4]):
                return None
        return ("alias", src, sec, value)

    def build_source(self):
        ctx = self.ctx
        defined = ctx["defined_dao"]
        self.index_wanted = set()
        pair_rows = [r for r in self.pairs if r["status"] == "identical"]
        for r in self.pairs:
            if r["status"] != "identical" and r.get("member"):
                size = self.lib_same.get((r["member"].lower(), r["ours"], r["exe"]))
                if size:
                    pair_rows.append(dict(r, status="identical", size=size))
                    self.stats["library pairs identical by the member bytes"] += 1
        for r in pair_rows:
            self.index_wanted.update(r["names"])
        for it in self.items:
            if not it["external"]:
                self.index_wanted.add(it["name"])
        # names no object defines (their references' places are recorded to learn their exe addresses)
        self.index_wanted |= {r for o in ctx["syms"].values() for r in o.refs} - ctx[
            "all_def"
        ]
        self.index_wanted |= self.lib_names
        objs = [(s, ctx["objs2"] / (s + ".obj")) for s in ctx["srcs"] + self.lib_srcs]
        self.log(
            "[exefill] indexing %d objects (%d of them library members)"
            % (len(objs), len(self.lib_srcs))
        )
        self.index = index_objects(objs, self.index_wanted, self.jobs)
        bad = {s: r["error"] for s, r in self.index.items() if "error" in r}
        if bad:
            raise SystemExit("exefill: unreadable objects: %s" % list(bad.items())[:5])
        self.ext_def = defaultdict(list)
        self.static_def = defaultdict(list)
        self.lib_static_def = defaultdict(
            list
        )  # a library member's statics: found only through that member's rows
        self.undef_users = defaultdict(set)
        for s, r in self.index.items():
            for n, k, v in r["ext"]:
                self.ext_def[n].append((s, k, v))
            for n, k, v in r["statics"]:
                (self.lib_static_def if s in self.lib_set else self.static_def)[
                    n
                ].append((s, k, v))
            for n in r["undef"]:
                self.undef_users[n].add(s)
            for n, _secs in r["undef_dao"]:
                self.undef_users[n].add(s)
        # 1. annotated functions: identical or a registered NONMATCHING are ours; anything else is redirected
        seen = set()
        for _src, addr, sym, r in ctx["funcs"]:
            if addr in seen:
                continue
            seen.add(addr)
            name = label(addr)
            if name not in defined:
                continue
            st = (self.compare.get("0x%08X" % addr) or {}).get("status")
            size = M.compared_size(r)
            if st in ("identical", "equivalent") and size:
                self.claim(
                    addr,
                    addr + size,
                    dict(
                        what="annotated " + st,
                        kind="code",
                        anchor=(name, 0),
                        exact=st == "identical",
                        key=("ext", name),
                    ),
                )
                self.stats["source: annotated functions"] += 1
            else:
                self.redirect_ext(
                    name,
                    name,
                    addr,
                    "annotated function %s (%s)" % (sym, st or "not compared"),
                )
        # 2. compiler-produced functions code_coverage pairs as identical; an EH funclet or handler stub only with its
        # function (it lives in that function's section, and only that function's EH table refers to it)
        self._build_call_tables(pair_rows)
        self._build_data_targets()
        coff_cache = {}
        source_names = {
            sym
            for src, addr, sym, r in ctx["funcs"]
            if label(addr) in defined
            and (self.compare.get("0x%08X" % addr) or {}).get("status")
            in ("identical", "equivalent")
        }
        funclet = re.compile(r"^__(?:unwindfunclet|catch|ehhandler)\$(.+?)(?:\$\d+)?$")
        order = {s: i for i, s in enumerate(self.ctx["srcs"])}

        def resolve_row(r, m):
            anc, place = None, None
            if r.get("member"):
                # a library function: only its own member's definition (another member's static may share the name)
                src = self.lib_member.get(r["member"].lower())
                if src is None:
                    self.stats["code pairs: library member not linked"] += 1
                    return None, None
                for n in r["names"]:
                    place = self.member_place(src, n)
                    if place:
                        anc = (
                            (n, 0) if place[3] else self.anchor(src, place[1], place[2])
                        )
                        break
            else:
                for n in r["names"]:
                    anc = self.name_anchor(n)
                    if anc:
                        break
                if not anc and (r["kind"] == "initializer / atexit" or m):
                    # a static COMDAT function every unit that needs it carries (selection any), or the EH funclet of one (an
                    # associative section that stays or goes with its function): the linker keeps the copy of the first
                    # object on its command line, so that one defines the exe's address
                    defs = self.static_def.get(r["names"][0], [])
                    infos = [self.index[s]["sections"].get(k) for s, k, v in defs]
                    ok = bool(defs) and all(
                        i
                        and i[1] & SCN_COMDAT
                        and not i[4]
                        and (i[3] == 5 if m else i[3] == 2)
                        for i in infos
                    )
                    if ok:
                        anc = ("alias",) + tuple(
                            min(defs, key=lambda d: order.get(d[0], 1 << 30))
                        )
                        self.stats[
                            "code pairs: %s named in the first copy"
                            % ("EH funclets" if m else "initializer COMDATs")
                        ] += 1
            if not anc:
                self.stats["code pairs: no nameable definition"] += 1
            return anc, place

        def inline_parent_ok(a, anc):
            # an inline catch block (__catch$... at offset delta > 0 inside its parent's section) may only be claimed
            # when that exact parent function at a - delta is already in source; otherwise a short branch inside the
            # parent crosses the piece boundary into the catch block
            if anc[0] == "alias":
                _, src, sec, val = anc
                if val > 0:
                    p = self.source.find(a - val)
                    return bool(
                        p
                        and p[0] == a - val
                        and p[2]["anchor"] == ("alias", src, sec, 0)
                    )
            elif anc[1] > 0:
                p = self.source.find(a - anc[1])
                return bool(p and p[0] == a - anc[1] and p[2]["anchor"] == (anc[0], 0))
            return True

        for is_funclet in (False, True):
            by_exe = defaultdict(list)
            for r in pair_rows:
                m = funclet.match(r["names"][0])
                if bool(m) != is_funclet:
                    continue
                if m and m.group(1) not in source_names:
                    self.stats[
                        "code pairs: EH funclets of a function the exe supplies"
                    ] += 1
                    continue
                by_exe[int(r["exe"], 16)].append((r, m))
            for a, group in by_exe.items():
                cands = []
                for r, m in group:
                    anc, place = resolve_row(r, m)
                    if not anc:
                        continue
                    if is_funclet and not inline_parent_ok(a, anc):
                        self.stats[
                            "code pairs: EH funclets of a function the exe supplies"
                        ] += 1
                        continue
                    dgood, dbad, dunk = self._dir32_writable_check(
                        a,
                        a + r["size"],
                        place[:3] if place else self._anchor_place(anc),
                        coff_cache,
                    )
                    if dbad or (
                        not place and r["kind"] == "initializer / atexit" and dunk
                    ):
                        self.stats[
                            "code pairs refused: writable DIR32 data target differs or unproven"
                        ] += 1
                        continue
                    cands.append((r, anc, place, dgood))
                if len(cands) > 1:
                    cands.sort(
                        key=lambda item: self._candidate_score(
                            a, item[0], item[1], coff_cache, item[3]
                        )
                    )
                for r, anc, place, _dgood in cands:
                    if self.claim(
                        a,
                        a + r["size"],
                        dict(
                            what="%s %s" % (r["kind"], r["names"][0]),
                            kind="code",
                            anchor=anc,
                            exact=True,
                            key=("pair", r["names"][0]),
                        ),
                    ):
                        source_names.update(r["names"])
                        if place:
                            self.member_claims[place[0]].append(
                                (place[1], place[2], a, a + r["size"], r["names"][0])
                            )
                            self.stats["source: library functions"] += 1
                            self.stats["source: library function bytes"] += r["size"]
                        else:
                            self.stats["source: compiler-produced functions"] += 1
                    elif place:
                        # its place taken by another pair (functions of one shape): tried again once wrong pairs are dropped
                        self.member_waiting.append(
                            (
                                place[0],
                                place[1],
                                place[2],
                                a,
                                a + r["size"],
                                r["names"][0],
                                anc,
                            )
                        )
        # 3. data our objects place at the exe's address; a symbol's extent (to the next symbol of our section) ends
        # where the exe places the next object
        # (a symbol whose own address is proven first; one only its section's layout places takes what is left)
        direct = lambda it: it.get("direct", True)  # noqa: E731
        starts = sorted(
            {
                int(it["address"], 16)
                for it in self.items
                if it.get("address") and direct(it)
            }
        )
        start_set = set(starts)
        for raw_it in sorted(self.items, key=lambda it: not direct(it)):
            it = raw_it
            if (
                not it.get("address")
                or not it["size"]
                or it["section"].startswith((".CRT$", ".tls"))
            ):
                continue
            a = int(it["address"], 16)
            if not direct(it) and a in start_set:
                continue  # a place another symbol's own address proves
            k = bisect.bisect_right(starts, a)
            if k < len(starts) and starts[k] < a + it["size"]:
                it = dict(it, size=starts[k] - a)
                self.stats["data extents clipped at the next placed object"] += 1
            src = it["obj"]
            sym = self.renamed(src, it["name"]) if it["external"] else it["name"]
            fits = not self.cuts_pointer(a, a + it["size"])
            refuse = "" if fits else "cuts a pointer"
            # a placeholder name (DAT_/PTR_<address>): the source does not know the object yet (its type, often a
            # stand-in int for a table or struct, says nothing of its extent): the exe's object supplies it
            # A const scalar (float, int, char, bool, ...) is the exception: its type is its extent, and identical bytes
            # make it the exe's object. Build-generated units (the DLC keys) stay the exe's.
            const_scalar = (
                it["status"] == "identical"
                and re.search(r"@@3(?:[DEFGHIJKMN]|_N)B$", it["name"])
                and not src.replace("\\", "/").startswith("build/")
            )
            if (
                PLACEHOLDER.search(it["name"]) and not const_scalar
            ) or not self.allowed(a):
                if fits:
                    self.stats[
                        "data refused: a placeholder name (the exe object supplies it)"
                    ] += 1
                    refuse = (
                        "a placeholder name: the exe object supplies it"
                        if self.allowed(a)
                        else "outside --source-ranges"
                    )
                fits = False
            # alignment matters only where code relies on it: a symbol the exe's code reaches with an aligned SSE load or
            # store (movaps, movdqa, packed arithmetic with a memory operand) must be at a 16-aligned offset of its
            # section, and the section is then aligned to 16; a __declspec(align) symbol is already at one in ours.
            # The exe's address being 16-aligned by chance asks nothing of ours.
            # and so is writability: what the exe keeps writable (code writes it) must not be read-only in ours
            if self.exe.section_of(a) in (".data", ".tls") and not it[
                "section"
            ].startswith((".data", ".bss", ".tls")):
                if fits:
                    self.stats[
                        "data refused: writable in the exe, read-only in ours"
                    ] += 1
                    refuse = "writable in the exe, read-only in ours"
                fits = False
            raise16 = []
            # (a pointer derived from the symbol counts too, e.g. a global RenderContext whose constructor stores its
            # matrices with movaps [this]: sse_aligned_sites follows the address into the call)
            if (
                a % 16 == 0
                and it["section"].startswith((".data", ".bss", ".rdata"))
                and (self.needs_alignment(a, a + it["size"]))
            ):
                places = (
                    [
                        (s, k, v + it["offset"] - it["value"])
                        for s, k, v in self.ext_def.get(sym, ())
                    ]
                    if it["external"]
                    else [(src, it["idx"], it["offset"])]
                )
                # a section our compiler aligned to 16 starts at a 16-aligned exe address, so a symbol at an unaligned
                # offset of it cannot be at a 16-aligned address there; a section aligned less (a 4-byte symbol ahead of
                # a class-info object, say) was placed where it fell, and the symbol's 16-aligned address is chance
                if any(
                    off % 16 and (self.index[s]["sections"][k][1] >> 20 & 0xF) >= 5
                    for s, k, off in places
                ):
                    if fits:
                        self.stats[
                            "data refused: the exe aligns it to 16, our section offset does not"
                        ] += 1
                        refuse = "the exe aligns it to 16, our offset does not"
                    fits = False
                raise16 = [
                    (s, k)
                    for s, k, off in places
                    if off % 16 == 0
                    and (self.index[s]["sections"][k][1] >> 20 & 0xF) < 5
                ]
            twin = self.source.find(a)
            if (
                twin
                and twin[0] == a
                and it["status"] in ("identical", "unresolved")
                and fits
                and direct(it)
                and it["section"].startswith((".data", ".bss"))
                and it.get("placed_by") not in ("inferred", None)
            ):
                # a second object of ours at the place of one already supplied (one variable defined twice in our
                # source): its references go to the first
                if it["external"]:
                    if sym != twin[2]["anchor"][0]:
                        self.redirect_ext(
                            sym,
                            label(a),
                            a,
                            "duplicate %s (%s)" % (it["name"], twin[2]["what"]),
                        )
                else:
                    self.ops[src].append(
                        (
                            "redirect_static",
                            it["name"],
                            it["idx"],
                            it["value"],
                            it["offset"],
                            it["offset"] + it["size"],
                            a,
                        )
                    )
                    self.new_refs[a].add(src)
                    self.new_refs[a + it["value"] - it["offset"]].add(src)
                    self.redirected[a] = "duplicate %s" % it["name"]
                    self.stats["redirected: duplicate static data"] += 1
                continue
            if not direct(it) and it["status"] != "identical":
                # only its section's layout puts it here (no code proves the address): unless its bytes are the exe's,
                # the place is a guess, and a claim would lay our object over the exe's (a unit's own
                # __bad_alloc_Message over a float constant, say)
                self.stats[
                    "data refused: a layout-only place whose bytes are not the exe's"
                ] += 1
                continue
            if it["status"] in ("identical", "unresolved") and fits:
                anc = self.item_anchor(it, sym)
                if not anc:
                    self.stats["data: no nameable definition"] += 1
                    continue
                key = ("ext", sym) if it["external"] else ("static", src, it["name"])
                place = None if it["external"] else (src, it["idx"], it["offset"])
                if self.claim(
                    a,
                    a + it["size"],
                    dict(
                        what="%s %s" % (it["category"], it["name"]),
                        kind="data",
                        anchor=anc,
                        exact=True,
                        key=key,
                        place=place,
                    ),
                ):
                    self.stats["source: data symbols"] += 1
                    self.stats["source: data bytes"] += it["size"]
                    for s, k in raise16:
                        self.ops[s].append(("align16", k))
                        self.stats[
                            "data sections aligned to 16 as the exe places them"
                        ] += 1
            elif (
                (it["status"] == "differs" or not fits)
                and direct(it)
                and it.get("placed_by") not in ("inferred", None)
            ):
                at = a + it["value"] - it["offset"]
                if it["external"]:
                    self.redirect_ext(
                        sym,
                        label(at),
                        at,
                        "%s %s (differs: %s)"
                        % (
                            it["category"],
                            it["name"],
                            it.get("first", "")[:80] or refuse,
                        ),
                    )
                else:
                    self.ops[src].append(
                        (
                            "redirect_static",
                            it["name"],
                            it["idx"],
                            it["value"],
                            it["offset"],
                            it["offset"] + it["size"],
                            a,
                        )
                    )
                    self.new_refs[a].add(src)
                    self.new_refs[a + it["value"] - it["offset"]].add(src)
                    self.redirected[a] = "%s %s (differs)" % (
                        it["category"],
                        it["name"],
                    )
                    self.stats["redirected: static data"] += 1
        # a claim named through a symbol this plan redirected (the section's first external, say) names it no more:
        # an alias in its object where that holds, else the exe's bytes
        for lo, _hi, pay in list(self.source.items):
            if pay["anchor"][0] in self.redirected_names:
                place = pay.get("place")
                info = self.index[place[0]]["sections"].get(place[1]) if place else None
                if info and not info[1] & SCN_COMDAT:
                    pay["anchor"] = ("alias",) + tuple(place)
                else:
                    self.source.remove(lo)
                    self.stats[
                        "source claims withdrawn: named through a redirected symbol"
                    ] += 1
        self.withdraw_differing_callers()
        # a definition of ours named by its exe address (an annotated function, a global bound by name) that supplies
        # no source piece (its claim overlapped another, or no measurement placed it) is not used: the exe's bytes are
        claimed = {
            pay["anchor"][0]
            for _lo, _hi, pay in self.source.items
            if pay["anchor"][0] != "alias"
        }
        for name in sorted(self.ext_def):
            if (
                re.fullmatch(r"__dao_[0-9A-F]{8}", name)
                and name not in claimed
                and name not in self.redirected_names
            ):
                at = int(name[6:], 16)
                other = self.source.find(at)
                if (
                    other
                    and other[2]["kind"] == "code"
                    and other[2]["anchor"][0] != "alias"
                    and not self.same_body(name, other[2]["anchor"][0])
                ):
                    # another function of ours supplies that address and this one's bytes or references differ:
                    # both bodies stay (ours is reached by its own name), never one in place of the other
                    self.stats[
                        "kept: a body of ours that differs from the one at its address"
                    ] += 1
                    continue
                self.redirect_ext(
                    name, name, at, "definition of ours that supplies no source piece"
                )
        self.covered_keys = {x[2]["key"] for x in self.source.items}

    STRONG_PAIR_HOW = frozenset(
        {
            "learned binding",
            "operand of an identical function",
            "address library (library name)",
            "EH table or vftable of an identical function",
            "map name __dao_<address>",
        }
    )

    def _get_coff(self, src, cache):
        c = cache.get(src)
        if c is None:
            c = Coff(self.ctx["objs2"] / (src + ".obj"))
            cache[src] = c
        return c

    def _build_call_tables(self, pair_rows):
        """Tables for checking whether a REL32 call `(target -> exe t)` matches the exe or reaches a genuinely
        differing copy of ours. Excludes pairs proven identical by member bytes (lib_same), pairs that also have an
        identical pairing at (name, t), COMDAT variants where another object of ours compiles the exact exe bytes
        (exe_copy_in), and functions already identical to another exe copy of the exact same named function."""
        self._ident_nt = {(n, int(r["exe"], 16)) for r in pair_rows for n in r["names"]}
        self._ident_exe_names = defaultdict(set)
        for n, e in self._ident_nt:
            nm = (self.table.get(e) or {}).get("name")
            if nm:
                self._ident_exe_names[n].add(nm)
        self._copy_ok_nt = set()
        self._differing = set()
        self._thunk_cache = {}
        lib_same = set(self.lib_same)
        for r in self.pairs:
            if r["status"] != "differs":
                continue
            if (
                r.get("member")
                and (r["member"].lower(), r["ours"], r["exe"]) in lib_same
            ):
                continue
            e = int(r["exe"], 16)
            exe_nm = (self.table.get(e) or {}).get("name") or ""
            has_copy = bool(r.get("exe_copy_in"))
            for n in r["names"]:
                if (n, e) in self._ident_nt:
                    continue
                if has_copy:
                    self._copy_ok_nt.add((n, e))
                    continue
                if exe_nm and exe_nm in self._ident_exe_names.get(n, ()):
                    self._copy_ok_nt.add((n, e))
                    continue
                self._differing.add((n, e))
        # pure library functions (defined only in linked library members) that library_fixups will redirect to exe t
        self._lib_only_at = defaultdict(set)
        for r in self.pairs:
            if r.get("member"):
                src = self.lib_member.get(r["member"].lower())
                if src:
                    e = int(r["exe"], 16)
                    for n in r["names"]:
                        defs = self.ext_def.get(n, ())
                        if defs and all(s in self.lib_set for s, _k, _v in defs):
                            self._lib_only_at[n].add(e)

    def _resolve_jmp_thunk(self, name, coff_cache):
        """Follow up to 4 hops of 5-byte `jmp rel32` tail-call thunks (`E9 <rel32>`) in our objects so a wrapper thunk
        (e.g. `ECDynArray<T>::~ECDynArray` -> `jmp std::vector<T>::~vector`) is judged by the function it reaches."""
        if name in self._thunk_cache:
            return self._thunk_cache[name]
        cur = name
        seen = set()
        for _ in range(4):
            if cur in seen:
                break
            seen.add(cur)
            defs = self.ext_def.get(cur)
            if not defs:
                break
            src, k, v = defs[0]
            c = self._get_coff(src, coff_cache)
            sec = c.sections[k]
            data = sec["data"]
            nxt = [
                x["value"]
                for x in c.symbols.values()
                if x["section"] == k
                and x["value"] > v
                and x["storage"] in (2, 3)
                and x["type"] == 0x20
            ]
            end = min(nxt) if nxt else len(data)
            while end > v and data[end - 1] in PAD:
                end -= 1
            if end - v != 5 or data[v] != 0xE9:
                break
            rel = next(
                (
                    c.symbols[i]["name"]
                    for o, i, t in sec["relocs"]
                    if o == v + 1 and t == REL32
                ),
                None,
            )
            if not rel:
                break
            cur = rel
        self._thunk_cache[name] = cur
        return cur

    def _anchor_place(self, anc):
        if anc[0] == "alias":
            return tuple(anc[1:4])
        defs = self.ext_def.get(anc[0])
        if not defs:
            return None
        s, k, v = defs[0]
        return s, k, v + anc[1]

    def _is_match(self, name, t):
        if (
            name == label(t)
            or self.alternates.get(name) == label(t)
            or (name, t) in self._ident_nt
        ):
            return True
        there = self.source.find(t)
        if there and there[0] == t and there[2]["anchor"][0] == name:
            return True
        if (name, t) in self._copy_ok_nt:
            return True
        if name in self._lib_only_at and self._lib_only_at[name] == {t}:
            return True
        return False

    def _call_status(self, target, t, coff_cache):
        """'match' | 'differing' | 'unknown' for a REL32 call from our code to `target` where the exe calls `t`."""
        if self._is_match(target, t):
            return "match"
        eff = self._resolve_jmp_thunk(target, coff_cache)
        if eff != target and self._is_match(eff, t):
            return "match"
        if (eff, t) in self._differing or (target, t) in self._differing:
            return "differing"
        return "unknown"

    def _build_data_targets(self):
        """Known exe addresses of data symbols from data_compare (items.json), per-unit learned bindings, and
        inferred_names, used to verify DIR32 writable-data relocations of candidate code claims."""
        self._ext_data_at = defaultdict(set)
        self._static_data_items = defaultdict(list)
        for it in self.items:
            if not it.get("address") or not it["size"]:
                continue
            if not (it.get("direct", True) or it["status"] == "identical"):
                continue
            a = int(it["address"], 16)
            if it["external"]:
                at = (a + it["value"] - it["offset"]) & 0xFFFFFFFF
                self._ext_data_at[it["name"]].add(at)
                sym = self.renamed(it["obj"], it["name"])
                if sym != it["name"]:
                    self._ext_data_at[sym].add(at)
            else:
                self._static_data_items[(it["obj"], it["idx"])].append(
                    (it["offset"], it["offset"] + it["size"], a)
                )
        self._learned_by_src = {
            s: {k: int(v, 16) for k, v in binds.items()}
            for s, binds in self.ctx["learned"].items()
        }
        ext_names = set(self.ext_def) | set(self.undef_users)
        self._learned_ext = defaultdict(set)
        for binds in self._learned_by_src.values():
            for k, a in binds.items():
                if k in ext_names:
                    self._learned_ext[k].add(a)

    def _dir32_writable_check(self, lo, hi, place, coff_cache):
        """Check every DIR32 relocation in candidate `place` claiming exe [lo, hi) whose exe immediate is in a
        writable section (.data / .tls). Returns (good, bad, unknown):
          good     our relocation's known exe address agrees with the exe's immediate;
          bad      our relocation resolves to known exe address(es) that differ from the exe's immediate;
          unknown  the exe immediate is writable data, and our relocation's target has no known exe address."""
        if not place:
            return 0, 0, 0
        src, k, v = place
        c = self._get_coff(src, coff_cache)
        sec = c.sections[k]
        good = bad = unknown = 0
        for o, i, typ in sec["relocs"]:
            off = o - v
            if typ != DIR32 or off < 0 or lo + off + 4 > hi:
                continue
            site = lo + off
            if site not in self.exe.relocs:
                continue
            exe_imm = self.exe.relocs[site]
            if self.exe.section_of(exe_imm) not in (".data", ".tls"):
                continue
            rs = c.symbols[i]
            (add,) = struct.unpack_from("<I", sec["data"], o)
            rn = rs["name"]
            known = set()
            if re.fullmatch(r"__dao_[0-9A-F]{8}", rn):
                known.add((int(rn[6:], 16) + add) & 0xFFFFFFFF)
            elif rs["storage"] == 3:
                off_s = rs["value"] + add
                for it_lo, it_hi, it_exe in self._static_data_items.get(
                    (src, rs["section"]), ()
                ):
                    if it_lo <= off_s < it_hi:
                        known.add((it_exe + (off_s - it_lo)) & 0xFFFFFFFF)
                if not known:
                    la = self._learned_by_src.get(src, {}).get(rn)
                    if la is not None:
                        known.add((la + add) & 0xFFFFFFFF)
            elif rs["storage"] == 2:
                for a in self._ext_data_at.get(rn, ()):
                    known.add((a + add) & 0xFFFFFFFF)
                for a in self._learned_ext.get(rn, ()):
                    known.add((a + add) & 0xFFFFFFFF)
                if rn in self.inferred:
                    known.add((self.inferred[rn] + add) & 0xFFFFFFFF)
            if known:
                if exe_imm in known:
                    good += 1
                else:
                    bad += 1
            else:
                unknown += 1
        return good, bad, unknown

    def _candidate_score(self, lo, r, anc, coff_cache, dgood=0):
        """Score competing identical candidates for exe address `lo`: prefer candidates with zero differing calls,
        more DIR32 writable-data targets and calls matching the exe, and stronger pairing provenance."""
        weak = 0 if any(h in self.STRONG_PAIR_HOW for h in r.get("how", ())) else 1
        place = self._anchor_place(anc)
        if not place:
            return (0, 0, -dgood, 0, weak)
        src, k, v = place
        hi = lo + r["size"]
        c = self._get_coff(src, coff_cache)
        bad = good = 0
        for o, i, typ in c.sections[k]["relocs"]:
            off = o - v
            if typ != REL32 or off < 1 or lo + off + 4 > hi:
                continue
            if self.exe.read(lo + off - 1, 1)[0] not in (0xE8, 0xE9):
                continue
            t = (
                lo + off + 4 + struct.unpack("<i", self.exe.read(lo + off, 4))[0]
            ) & 0xFFFFFFFF
            if lo <= t < hi:
                continue
            st = self._call_status(c.symbols[i]["name"], t, coff_cache)
            if st == "differing":
                bad += 1
            elif st == "match":
                good += 1
        return (bad > 0, bad, -dgood, -good, weak)

    def withdraw_differing_callers(self):
        """A function of ours placed at its exe address whose call reaches a copy of ours that code_coverage finds
        different from the exe function the exe copy's call reaches is not the exe function in behaviour (the comparison
        masks call targets): the exe's copy stays, and the definition is a deliberate fallback (the callee's group is the
        type-confusion batch: fix the callee's declaration). Inline catch blocks and their parent function are withdrawn
        together as one unit so no intra-function short branch crosses a piece boundary."""
        if not self._differing:
            return
        coff_cache = {}
        by_obj = defaultdict(list)
        units = defaultdict(list)  # section-base unit -> [(lo, hi, pay)]
        for lo, hi, pay in self.source.items:
            if pay["kind"] != "code":
                continue
            anc = pay["anchor"]
            if anc[0] == "alias":
                ukey = ("alias", anc[1], anc[2], lo - anc[3])
                place = tuple(anc[1:4])
            elif self.ext_def.get(anc[0]):
                ukey = ("ext", anc[0], lo - anc[1])
                s, k, v = self.ext_def[anc[0]][0]
                place = (s, k, v + anc[1])
            else:
                continue
            units[ukey].append((lo, hi, pay))
            by_obj[place[0]].append((lo, hi, pay, place, ukey))
        withdrawn_units = {}  # ukey -> (lo_trigger, pay_trigger, target, t)
        for src in sorted(by_obj):
            c = self._get_coff(src, coff_cache)
            for lo, hi, pay, place, ukey in by_obj[src]:
                if ukey in withdrawn_units:
                    continue
                hit = self.withdraw_one(c, lo, hi, pay, place, coff_cache)
                if hit:
                    withdrawn_units[ukey] = (lo, pay, hit[0], hit[1])
        if not withdrawn_units:
            return
        removed_los = set()
        removed_names = set()
        ann_sym = {label(addr): sym for _src, addr, sym, _r in self.ctx["funcs"]}
        for ukey, (_tlo, _tpay, target, t) in withdrawn_units.items():
            members = sorted(units[ukey], key=lambda x: x[0])
            base_lo = members[0][0]
            for lo, _hi, pay in members:
                if lo in removed_los:
                    continue
                removed_los.add(lo)
                self.source.remove(lo)
                if lo == base_lo:
                    anc_name = pay["anchor"][0]
                    what = (
                        ("annotated %s" % ann_sym[anc_name])
                        if anc_name in ann_sym
                        else pay["what"]
                    )
                    reason = "%s (calls a differing copy of ours: %s at exe 0x%08X)" % (
                        what[:60],
                        target[:60],
                        t,
                    )
                    if (
                        anc_name != "alias"
                        and pay["anchor"][1] == 0
                        and re.fullmatch(r"__dao_[0-9A-F]{8}", anc_name)
                        and int(anc_name[6:], 16) == lo
                        and anc_name not in self.redirected_names
                    ):
                        self.redirect_ext(anc_name, anc_name, lo, reason)
                    else:
                        self.redirected[lo] = reason
                self.stats[
                    "source withdrawn: calls a differing copy of ours where the exe calls its own"
                ] += 1
                if pay["key"][0] == "pair":
                    removed_names.add(pay["key"][1])
                if pay["anchor"][0] != "alias":
                    removed_names.add(pay["anchor"][0])
                    if pay["anchor"][0] in ann_sym:
                        removed_names.add(ann_sym[pay["anchor"][0]])
        # also withdraw EH funclets/handlers belonging to a withdrawn function that has no remaining source piece
        still_names = {
            pay["key"][1]
            for _lo, _hi, pay in self.source.items
            if pay["key"][0] == "pair"
        }
        still_names |= {
            pay["anchor"][0]
            for _lo, _hi, pay in self.source.items
            if pay["anchor"][0] != "alias"
        }
        still_names |= {
            ann_sym[pay["anchor"][0]]
            for _lo, _hi, pay in self.source.items
            if pay["anchor"][0] in ann_sym
        }
        gone_names = removed_names - still_names
        if gone_names:
            funclet = re.compile(
                r"^__(?:unwindfunclet|catch|ehhandler)\$(.+?)(?:\$\d+)?$"
            )
            for lo, _hi, pay in list(self.source.items):
                if pay["kind"] == "code" and pay["key"][0] == "pair":
                    m = funclet.match(pay["key"][1])
                    if m and m.group(1) in gone_names:
                        removed_los.add(lo)
                        self.source.remove(lo)
                        self.stats[
                            "source withdrawn: EH funclet of withdrawn function"
                        ] += 1
        # keep member_claims consistent with self.source
        if removed_los:
            for src, claims in list(self.member_claims.items()):
                kept = [cl for cl in claims if cl[2] not in removed_los]
                if len(kept) != len(claims):
                    self.member_claims[src] = kept

    def withdraw_one(self, c, lo, hi, pay, place, coff_cache):
        _src, k, v = place
        relocs = sorted(
            (o - v, t, c.symbols[i]["name"])
            for o, i, t in c.sections[k]["relocs"]
            if o >= v
        )
        for off, typ, target in relocs:
            if typ != 0x14 or off < 1 or lo + off + 4 > hi:
                continue
            if self.exe.read(lo + off - 1, 1)[0] not in (0xE8, 0xE9):
                continue
            t = (
                lo + off + 4 + struct.unpack("<i", self.exe.read(lo + off, 4))[0]
            ) & 0xFFFFFFFF
            if lo <= t < hi:
                continue
            if self._call_status(target, t, coff_cache) == "differing":
                return target, t
        return None

    def body(self, name):
        """(bytes, [(offset, type, target name)]) of the section defining external name in our renamed objects (its
        first definition), or None."""
        defs = self.ext_def.get(name)
        if not defs:
            return None
        src, k, v = defs[0]
        c = Coff(self.ctx["objs2"] / (src + ".obj"))
        sec = c.sections[k]
        return sec["data"][v:], sorted(
            (o - v, t, c.symbols[i]["name"]) for o, i, t in sec["relocs"] if o >= v
        )

    def same_body(self, a, b):
        """Whether two of our functions are one body as the linker's /OPT:ICF compares them: equal bytes, relocations
        of the same types at the same places naming the same symbols."""
        x, y = self.body(a), self.body(b)
        return x is not None and x == y

    def member_place(self, src, n):
        """(src, section, value, external) of name n defined in library member src, or None."""
        ext = [(s, k, v) for s, k, v in self.ext_def.get(n, ()) if s == src]
        if len(ext) == 1:
            return ext[0] + (True,)
        st = [(s, k, v) for s, k, v in self.lib_static_def.get(n, ()) if s == src]
        return st[0] + (False,) if len(st) == 1 else None

    def renamed(self, src, name):
        a = self.ctx["annotated_by_src"].get(src, {}).get(name)
        return L.dao(a) if a else name

    def name_anchor(self, n):
        if n in self.ext_def:
            return (n, 0)
        defs = self.static_def.get(n, [])
        if not defs:
            return None
        ancs = {self.anchor(s, k, v) for s, k, v in defs}
        if len(ancs) == 1:
            return next(iter(ancs))
        return None

    def item_anchor(self, it, sym):
        src = it["obj"]
        if it["external"]:
            if sym not in self.ext_def:
                return None
            return (sym, it["offset"] - it["value"])
        hit = [
            (s, k, v)
            for s, k, v in self.static_def.get(it["name"], [])
            if s == src and k == it["idx"]
        ]
        if len(hit) != 1:
            return None
        anc = self.anchor(src, it["idx"], it["offset"])
        return anc

    def redirect_ext(self, name, target, addr, why):
        """Our definitions of name are not used: renamed away in every defining object, their own references and every
        other reference go to target (the exe's bytes at addr)."""
        for s, k, _v in self.ext_def.get(name, []):
            self.ops[s].append(("redirect_ext", name, target))
            secs = self.index[s]["sections"]
            if secs[k][1] & SCN_COMDAT:
                self.stripped.add((s, k))
                # its associative sections (EH funclets in .text$x, EH tables) go with it
                for j, info in secs.items():
                    if info[3] == 5 and info[5] == k:
                        self.stripped.add((s, j))
                        self.ops[s].append(("strip", j))
        if name != target:
            self.alternates[name] = target
            # every reference by the name (a weak external's default too) to the exe's symbol
            for s in self.undef_users.get(name, ()):
                self.ops[s].append(("rename_undef", name, target))
        if target.startswith("__dao_"):
            users = {
                s for s, k, v in self.ext_def.get(name, [])
            } | self.undef_users.get(name, set())
            self.new_refs[int(target[6:], 16)].update(users)
        self.redirected_names.add(name)
        self.redirected[addr] = why
        self.stats["redirected: " + why.split(" ")[0]] += 1

    # ---------------------------------------------------------------- library members
    def library_sources(self):
        """The C runtime and third-party library members that hold a function code_coverage pairs as identical (its
        row names the member the measuring link linked): written to objs2/lib/<library>/<member>.obj and linked as
        objects of ours, so those functions are the library's code, not the exe's (library_fixups binds the rest of
        each member to the exe). A member stays in the library (its code the exe's) when a name it defines is defined
        by one of our objects, an import library or an earlier member, unless as a COMDAT of the same bytes and
        relocations (the copy the link takes) or a constant named by its content; or when it holds thread data or TLS
        callbacks (the exe's TLS template and directory are kept). Run before build_source."""
        want, other = defaultdict(set), defaultdict(list)
        for r in self.pairs:
            if r.get("member"):
                want[r["member"].lower()].update(r["names"])
                if r["status"] != "identical":
                    other[r["member"].lower()].append(r)
        identical = {
            r["member"].lower()
            for r in self.pairs
            if r.get("member") and r["status"] == "identical"
        }
        libs = [L.CRT_LIB / "libcmt.lib", L.CRT_LIB / "libcpmt.lib"] + [
            L.third_party_dir() / n for n in L.THIRD_PARTY_LIBS
        ]
        taken = set(self.ctx["all_def"]) | set(self.ctx["libsyms"])
        shared, first, copies = {}, {}, {}
        for s in self.ctx["srcs"]:
            for n in self.ctx["syms"][s].defined:
                first.setdefault(n, s)

        def our_copy(n):
            s = first.get(n)
            if s is None:
                return None
            if s not in copies:
                copies[s] = _external_definitions(
                    Coff(L.LINK / "plain" / "objs" / (s + ".obj"))
                )[1]
            return copies[s].get(n)

        for lib in libs:
            stem = lib.stem.lower()
            if not lib.exists() or not any(k.startswith(stem + ":") for k in want):
                continue
            chosen = {}
            for m, body, _syms in L.read_archive(lib, long_names=True):
                base = m.rstrip("/").replace("\\", "/").rsplit("/", 1)[-1]
                key = "%s:%s" % (stem, base.lower())
                names = want.get(key)
                if (
                    not names
                    or body[:4] == b"\0\0\xff\xff"
                    or struct.unpack_from("<H", body, 0)[0] != 0x14C
                ):
                    continue
                secs, symbols = _coff_parse(body)
                # one basename, several members (the C runtime's directories): the one defining the pair's names
                hit = len(names & {n for n, sec, st in symbols if sec > 0})
                if hit > chosen.get(key, (0,))[0]:
                    chosen[key] = (hit, base, body, secs, symbols)
            for key, (_hit, base, body, secs, symbols) in sorted(chosen.items()):
                if any(s.startswith((".tls", ".CRT$XL")) for s in secs):
                    self.stats[
                        "library members left out: thread data or TLS callbacks"
                    ] += 1
                    continue
                src = "lib/%s/%s" % (stem, re.sub(r"\.obj$", "", base, flags=re.I))
                path = self.ctx["objs2"] / (src + ".obj")
                path.parent.mkdir(parents=True, exist_ok=True)
                path.write_bytes(_member_object(body, self.stats))
                c = Coff(path)
                # a pair the listing comparison calls different (a function that runs on into the next object, a
                # switch table its disassembly reads as code): the same when the member's bytes, its relocated fields
                # left out, are the exe's over the function's whole extent
                same = {}
                for r in other.get(key, ()):
                    for n in r["names"]:
                        d = [
                            x
                            for x in c.symbols.values()
                            if x["name"] == n
                            and x["section"] > 0
                            and x["storage"] in (2, 3)
                        ]
                        if len(d) == 1:
                            size = self.member_bytes_equal(c, d[0], int(r["exe"], 16))
                            if size:
                                same[(r["ours"], r["exe"])] = size
                            break
                if key not in identical and not same:
                    path.unlink()
                    continue
                plain, comdats = _external_definitions(c)
                # a name defined twice: only a COMDAT whose copy the link takes (our first object's, an earlier
                # member's) has the same bytes and relocations (the names they bind may differ: our headers declare
                # some library members under other types; each binds to its exe place), a constant whose name is its
                # content, or a standard library template or inline (one source, the VC8 headers; the library's copy
                # built with other flags). Otherwise, if every clash is an isolated COMDAT (e.g. tinyxml.obj's
                # ~TiXmlDocument without <new> vs our engine objects' copy, or ezlcd methods overridden in
                # src/ThirdParty_LogitechLCD/), strip those COMDAT sections so the member's other identical functions
                # still link cleanly.
                for n in set(comdats) & set(self.ctx["all_def"]) - set(shared):
                    shared[n] = our_copy(n)

                def shape(sig):
                    return sig and (sig[0], sig[1], [(o, t) for o, _n, t in sig[2]])

                clash = sorted(
                    n
                    for n in plain | set(comdats)
                    if n in taken
                    and not (
                        n in comdats
                        and (
                            shape(shared.get(n)) == shape(comdats[n])
                            or n.startswith(CONSTANT_PREFIXES)
                            or "@std@@" in n
                        )
                    )
                )
                if clash:
                    if not (set(clash) & plain) and _strip_member_comdats(
                        path, c, clash
                    ):
                        self.stats["library member clashing COMDATs stripped"] += len(
                            clash
                        )
                        c = Coff(path)
                        plain, comdats = _external_definitions(c)
                        same = {
                            (r["ours"], r["exe"]): size
                            for r in other.get(key, ())
                            for n in r["names"][:1]
                            for d in (
                                [
                                    x
                                    for x in c.symbols.values()
                                    if x["name"] == n
                                    and x["section"] > 0
                                    and x["storage"] in (2, 3)
                                    and not c.sections[x["section"]]["flags"]
                                    & SCN_REMOVE
                                ],
                            )
                            if len(d) == 1
                            for size in (
                                self.member_bytes_equal(c, d[0], int(r["exe"], 16)),
                            )
                            if size
                        }
                    else:
                        path.unlink()
                        self.stats[
                            "library members left out: a name another object defines"
                        ] += 1
                        self.lib_left.append("%s (%s)" % (key, ", ".join(clash[:3])))
                        continue
                for n, sig in comdats.items():
                    shared.setdefault(n, sig)
                taken |= plain | set(comdats)
                self.lib_srcs.append(src)
                self.lib_member[key] = src
                for (u, a), size in same.items():
                    self.lib_same[(key, u, a)] = size
                self.lib_names |= {n for n, sec, st in symbols}
                self.lib_defined |= (
                    plain
                    | set(comdats)
                    | {n for n, sec, st in symbols if st == 2 and sec == -1}
                )
        self.lib_set = set(self.lib_srcs)
        self.stats["library members linked as objects"] = len(self.lib_srcs)
        return self.lib_srcs

    def member_bytes_equal(self, c, sym, a):
        """The extent of function sym of Coff c (to the next function of its section, or the section end) when its
        bytes, relocated fields left out, are the exe's at a; else None."""
        k, v = sym["section"], sym["value"]
        sec = c.sections[k]
        if not sec["flags"] & SCN_CODE:
            return None
        nxt = [
            x["value"]
            for x in c.symbols.values()
            if x["section"] == k
            and x["value"] > v
            and x["storage"] in (2, 3)
            and x["type"] == 0x20
        ]
        end = min(nxt) if nxt else len(sec["data"])
        if end <= v or self.exe.section_of(a) != ".text":
            return None
        ours = bytearray(sec["data"][v:end])
        try:
            theirs = bytearray(self.exe.read(a, end - v))
        except (ValueError, IndexError):
            return None
        for o, _j, _t in sec["relocs"]:
            for i in range(max(o - v, 0), min(o - v + 4, end - v)):
                ours[i] = theirs[i] = 0
        return end - v if ours == theirs else None

    def check_member_claims(self, coffs, starts):
        """Drops the library functions whose pair is not the exe's function: code_coverage compares listings with the
        addresses masked, so a function can pair with another of the same shape (a run of enum-to-string switches)
        that names other data. A claim stands when every object its identical code names is the exe's there: a
        constant (read-only, no relocations) by its bytes at the exe address the code holds; other data by the place
        most claims prove (a strict majority); a function of the member that supplies a source piece by that piece's
        address. EH funclets go with their function. A dropped function is paired again by content: the exe places
        that hold its bytes (relocated fields left out), the one place whose references pass the same test. Repeated
        until nothing changes. Returns {(src, name)} dropped and not paired again."""
        funclet = re.compile(r"^__(?:unwindfunclet|catch|ehhandler)\$(.+?)(?:\$\d+)?$")
        dropped = {}
        for _round in range(12):
            at_of, majority, ext_data = self._claim_state(coffs, starts)
            bad = {
                (src, ci)
                for src, c in coffs.items()
                for ci, cl in enumerate(self.member_claims.get(src, ()))
                if self._claim_faults(src, c, cl, at_of, majority, starts, ext_data)
            }
            gone = {(src, self.member_claims[src][ci][4]) for src, ci in bad}
            for src, claims in self.member_claims.items():
                for ci, (_k, _v, _lo, _hi, n) in enumerate(claims):
                    m = funclet.match(n)
                    if m and (src, m.group(1)) in gone | set(dropped):
                        bad.add((src, ci))
            for src, ci in sorted(bad, reverse=True):
                k, v, lo, hi, n = self.member_claims[src].pop(ci)
                self.source.remove(lo)
                if not funclet.match(n):
                    dropped[(src, n)] = (k, v)
                self.stats[
                    "library functions dropped: their pair names other data or code"
                ] += 1
                self.stats["source: library functions"] -= 1
                self.stats["source: library function bytes"] -= hi - lo
            if bad:
                continue
            if not self._pair_again(coffs, starts, dropped):
                break
        self.covered_keys = {x[2]["key"] for x in self.source.items}
        return set(dropped)

    def _claim_state(self, coffs, starts):
        """({(src, symbol index): exe addresses of its claims}, {(src, data section, object start): the majority place
        of that writable or relocated object, or None}, {external data symbol name: (src, section, item, value)})."""
        at_of, votes = defaultdict(set), defaultdict(Counter)
        ext_data = {}
        for src, c in coffs.items():
            for sym in c.symbols.values():
                if (
                    sym["storage"] == 2
                    and sym["section"] > 0
                    and self._variable(c.sections[sym["section"]])
                ):
                    m, item, _end, _off = self._ref_item(src, c, sym, 0, starts)
                    ext_data.setdefault(sym["name"], (src, m, item, sym["value"]))
        for src, c in coffs.items():
            places = defaultdict(set)
            for k, v, lo, _hi, _n in self.member_claims.get(src, ()):
                places[(k, v)].add(lo)
            for sym in c.symbols.values():
                if (sym["section"], sym["value"]) in places:
                    at_of[(src, sym["index"])] |= places[(sym["section"], sym["value"])]
            for cl in self.member_claims.get(src, ()):
                for s, t, d, f, _site in self._claim_refs(c, cl, ext_data):
                    if s["section"] > 0:
                        m, item, end, off = self._ref_item(src, c, s, f, starts)
                        if t == DIR32 and self._variable(c.sections[m]):
                            votes[(src, m, item)][(d - off + item) & 0xFFFFFFFF] += 1
                    elif t == DIR32 and s["name"] in ext_data:
                        dsrc, dm, ditem, dval = ext_data[s["name"]]
                        off = dval + f
                        votes[(dsrc, dm, ditem)][(d - off + ditem) & 0xFFFFFFFF] += 1
        majority = {}
        for key, cnt in votes.items():
            (b, k), *rest = cnt.most_common()
            majority[key] = b if k > sum(x for _, x in rest) else None
        return at_of, majority, ext_data

    @staticmethod
    def _variable(sec):
        """A data section whose place matters (writable, zero-fill, or holding addresses), not a constant."""
        return not sec["flags"] & SCN_CODE and bool(
            sec["relocs"] or sec["flags"] & (0x80000000 | SCN_BSS)
        )

    @staticmethod
    def _ref_item(src, c, s, f, starts):
        """(section, object start, object end, offset) of what a relocation naming symbol s with field f addresses:
        the named object (a section symbol: the object holding the offset), in the member's layout."""
        m = s["section"]
        st = starts.get((src, m), [])
        off = s["value"] + f
        item = (
            s["value"]
            if s["name"] != c.sections[m]["name"]
            else (st[bisect.bisect_right(st, off) - 1] if st and st[0] <= off else 0)
        )
        i = bisect.bisect_right(st, item)
        end = st[i] if i < len(st) else len(c.sections[m]["data"])
        return m, item, end, off

    def _claim_refs(self, c, claim, ext_data=None):
        """(symbol, type, exe dword, our field, exe site) for each relocation of a claimed function that names a
        symbol the member defines (or, when ext_data is given, a writable/relocated external data symbol defined by
        another linked library member)."""
        k, v, lo, hi, _n = claim
        sec = c.sections[k]
        for o, j, t in sec["relocs"]:
            s = c.symbols.get(j)
            if (
                not (v <= o and o + 4 <= v + hi - lo)
                or not s
                or t not in (DIR32, REL32)
            ):
                continue
            if s["section"] <= 0 and not (
                ext_data and t == DIR32 and s["name"] in ext_data
            ):
                continue
            site = lo + o - v
            (d,) = struct.unpack("<I", self.exe.read(site, 4))
            (f,) = struct.unpack_from("<I", sec["data"], o)
            yield s, t, d, f, site

    def _claim_faults(self, src, c, claim, at_of, majority, starts, ext_data=None):
        """Whether a claimed function names something the exe's code at that place does not: a member function
        another place than its piece's, a variable another place than most claims prove, a constant other bytes (an
        address past the object, such as an end pointer, is only placed with it)."""
        for s, t, d, f, site in self._claim_refs(c, claim, ext_data):
            if s["section"] <= 0:
                if t == DIR32 and ext_data and s["name"] in ext_data:
                    dsrc, dm, ditem, dval = ext_data[s["name"]]
                    off = dval + f
                    key = (dsrc, dm, ditem)
                    if (
                        key in majority
                        and majority[key] != (d - off + ditem) & 0xFFFFFFFF
                    ):
                        return True
                continue
            m = s["section"]
            ms = c.sections[m]
            if ms["flags"] & SCN_CODE:
                want = at_of.get((src, s["index"]))
                if (
                    want
                    and (d - f if t == DIR32 else d + site + 4 - f) & 0xFFFFFFFF
                    not in want
                ):
                    return True
                continue
            if t != DIR32:
                continue
            m, item, end, off = self._ref_item(src, c, s, f, starts)
            if self._variable(ms):
                key = (src, m, item)
                if key in majority and majority[key] != (d - off + item) & 0xFFFFFFFF:
                    return True
                continue
            if not item <= off < end:
                continue
            end = min(end, off + 64)
            try:
                if self.exe.read(d, end - off) != ms["data"][off:end]:
                    return True
            except (ValueError, IndexError):
                return True
        return False

    def _pair_again(self, coffs, starts, dropped):
        """Each dropped function at the one exe place that holds its bytes (relocated fields left out) and whose
        references pass the claim test, outside every source piece. Returns how many were paired again."""
        text = self.exe.sections[".text"]
        if not hasattr(self, "_text_bytes"):
            self._text_bytes = self.exe.read(text["lo"], text["hi"] - text["lo"])
        at_of, majority, ext_data = self._claim_state(coffs, starts)
        added = 0
        for x in list(self.member_waiting):
            src, k, v, lo, hi, n, anc = x
            if (
                src not in coffs
                or self.source.overlap(lo, hi)
                or self._claim_faults(
                    src,
                    coffs[src],
                    (k, v, lo, hi, n),
                    at_of,
                    majority,
                    starts,
                    ext_data,
                )
            ):
                continue
            if self.claim(
                lo,
                hi,
                dict(
                    what="library %s" % n,
                    kind="code",
                    anchor=anc,
                    exact=True,
                    key=("pair", n),
                ),
            ):
                self.member_waiting.remove(x)
                self.member_claims[src].append((k, v, lo, hi, n))
                dropped.pop((src, n), None)
                added += 1
                self.stats[
                    "library functions paired again (the place of a wrong pair freed)"
                ] += 1
                self.stats["source: library functions"] += 1
                self.stats["source: library function bytes"] += hi - lo
        for (src, n), (k, v) in sorted(dropped.items()):
            c = coffs[src]
            sec = c.sections[k]
            nxt = [
                x["value"]
                for x in c.symbols.values()
                if x["section"] == k
                and x["value"] > v
                and x["storage"] in (2, 3)
                and x["type"] == 0x20
            ]
            end = min(nxt) if nxt else len(sec["data"])
            if end - v < 16:
                continue
            mask = set()
            for o, _j, _t in sec["relocs"]:
                mask.update(range(o - v, o - v + 4))
            raw = sec["data"][v:end]
            pat = b"".join(
                b"." if i in mask else re.escape(raw[i : i + 1])
                for i in range(len(raw))
            )
            hits = []
            for mt in re.finditer(pat, self._text_bytes, re.S):
                a = text["lo"] + mt.start()
                if self.source.overlap(a, a + end - v):
                    continue
                if not self._claim_faults(
                    src, c, (k, v, a, a + end - v, n), at_of, majority, starts, ext_data
                ):
                    hits.append(a)
                if len(hits) > 1:
                    break
            if len(hits) != 1:
                continue
            a = hits[0]
            anc = (
                (n, 0)
                if self.member_place(src, n) and self.member_place(src, n)[3]
                else self.anchor(src, k, v)
            )
            if anc and self.claim(
                a,
                a + end - v,
                dict(
                    what="library %s" % n,
                    kind="code",
                    anchor=anc,
                    exact=True,
                    key=("pair", n),
                ),
            ):
                self.member_claims[src].append((k, v, a, a + end - v, n))
                del dropped[(src, n)]
                added += 1
                self.stats["library functions paired again by content"] += 1
                self.stats["source: library functions"] += 1
                self.stats["source: library function bytes"] += end - v
        return added

    def library_fixups(self):
        """A linked library member's data and the functions of it that supply no source piece are the exe's: one copy
        (the exe's initialisation, heap and locale state). A data section's place in the exe is proven by the exe's
        dword under each relocation of identical code that names it (the member's own source pieces, and for an
        external name every identical piece of ours, learn_from_pieces, and the measuring link's learned bindings);
        where every proof agrees, its references go to the exe's copy and the section keeps no relocations. A
        function the exe has elsewhere (code_coverage's pair of it, any status, or the place the identical code
        calls) is redirected there. The member's C initializer and terminator slots are emptied (the exe's tables run
        them). Run after build_source."""
        exe = self.exe
        pair_at = defaultdict(set)
        for r in self.pairs:
            src = self.lib_member.get((r.get("member") or "").lower())
            if src:
                for n in r["names"]:
                    pair_at[(src, n)].add(int(r["exe"], 16))
        coffs = {src: Coff(self.ctx["objs2"] / (src + ".obj")) for src in self.lib_srcs}
        # per data section: the exe address of the section (sec_votes) and of each named object in it (item_votes:
        # where the exe orders a section's objects otherwise, each object found on its own)
        sec_votes, sym_votes, item_votes = (
            defaultdict(Counter),
            defaultdict(Counter),
            defaultdict(Counter),
        )
        starts = {}
        for src, c in coffs.items():
            for s in c.symbols.values():
                if (
                    s["section"] > 0
                    and s["storage"] in (2, 3, 6)
                    and s["name"] != c.sections[s["section"]]["name"]
                ):
                    starts.setdefault((src, s["section"]), set()).add(s["value"])
        starts = {k: sorted(v) for k, v in starts.items()}
        mispaired = self.check_member_claims(coffs, starts)

        def vote(src, m, off, a, k=1, item=None):
            """Object offset off of data section m is at exe address a (item: the object it addresses)."""
            sec_votes[(src, m)][(a - off) & 0xFFFFFFFF] += k
            if item is None:
                st = starts.get((src, m), [0])
                i = bisect.bisect_right(st, off) - 1
                item = st[i] if i >= 0 else 0
            item_votes[(src, m, item)][(a - off + item) & 0xFFFFFFFF] += k

        for src, c in coffs.items():
            for claim in self.member_claims.get(src, ()):
                for s, t, d, f, site in self._claim_refs(c, claim):
                    if c.sections[s["section"]]["flags"] & SCN_CODE:
                        sym_votes[(src, s["index"])][
                            (d - f if t == DIR32 else d + site + 4 - f) & 0xFFFFFFFF
                        ] += 1
                    elif t == DIR32:
                        m, item, _end, off = self._ref_item(src, c, s, f, starts)
                        vote(src, m, off, d, item=item)
        # an external data name: every identical piece that refers to it, and the measuring link's bindings
        data_ext = {
            s["name"]: (src, s["section"], s["value"])
            for src, c in coffs.items()
            for s in c.symbols.values()
            if s["storage"] == 2
            and s["section"] > 0
            and not c.sections[s["section"]]["flags"] & SCN_CODE
        }
        for n, cnt in self.learn_from_pieces(set(data_ext)).items():
            src, m, value = data_ext[n]
            for a, k in cnt.items():
                vote(src, m, value, a, k)
        for binds in self.ctx["learned"].values():
            for n, a in binds.items():
                if n in data_ext:
                    src, m, value = data_ext[n]
                    vote(src, m, value, int(a, 16))
        # a section no identical code refers to: its names' exe addresses by exe_addresses' other proofs
        rest = {
            n for n, (src, m, value) in data_ext.items() if (src, m) not in sec_votes
        }
        for n, a in self.exe_addresses(rest, rest, Counter()).items():
            src, m, value = data_ext[n]
            vote(src, m, value, a)
        # 1-hop propagation from proven read-only relocated .rdata tables (e.g. libjpeg's jpeg_std_message_table,
        # CRT string tables) to unrelocated .rdata sections of the same member
        for (src, m), cnt in list(sec_votes.items()):
            if len(cnt) != 1:
                continue
            c = coffs[src]
            sec = c.sections[m]
            if (
                sec["flags"]
                & (SCN_CODE | SCN_BSS | SCN_REMOVE | 0x02000000 | 0x80000000)
                or not sec["relocs"]
            ):
                continue
            baddr = next(iter(cnt))
            sz = len(sec["data"])
            if (
                not sz
                or exe.section_of(baddr) != ".rdata"
                or exe.section_of(baddr + sz - 1) != ".rdata"
            ):
                continue
            try:
                eb = bytearray(exe.read(baddr, sz))
            except (ValueError, IndexError):
                continue
            ob = bytearray(sec["data"])
            for o, _j, _t in sec["relocs"]:
                for k2 in range(o, min(o + 4, sz)):
                    eb[k2] = ob[k2] = 0
            if eb != ob:
                continue
            for o, j, t in sec["relocs"]:
                if t != DIR32 or (baddr + o) not in exe.relocs:
                    continue
                s = c.symbols.get(j)
                if not s or s["section"] <= 0 or (src, s["section"]) in sec_votes:
                    continue
                ts = c.sections[s["section"]]
                if ts["flags"] & (
                    SCN_CODE | SCN_BSS | SCN_REMOVE | 0x02000000 | 0x80000000
                ):
                    continue
                (f_add,) = struct.unpack_from("<I", sec["data"], o)
                tm, item, _end, off = self._ref_item(src, c, s, f_add, starts)
                if 0 <= off < len(ts["data"]):
                    vote(src, tm, off, exe.relocs[baddr + o], item=item)
        # names a source piece is anchored at, or one of our objects defines too (a shared constant): not redirected
        ours = {
            n
            for n, defs in self.ext_def.items()
            if any(d[0] not in self.lib_set for d in defs)
        }
        keep = ours | {pay["anchor"][0] for _lo, _hi, pay in self.source.items}
        linker_spans = [
            (a, a + n)
            for a, n, _k, w in exe.structures
            if w in ("iat", "import", "export", "debug")
        ]

        def try_claim_lib_rdata(src, c, m, sec, syms, off, size, base):
            """Claim a proven, byte-identical, unrelocated read-only .rdata section or object from a linked library
            member as a source piece so the custom exe uses the library's own constant tables and strings."""
            if size <= 0 or off < 0 or off + size > len(sec["data"]):
                return False
            if sec["flags"] & (SCN_CODE | SCN_BSS | 0x80000000):
                return False
            if (
                exe.section_of(base) != ".rdata"
                or exe.section_of(base + size - 1) != ".rdata"
            ):
                return False
            if any(a < base + size and base < b for a, b in linker_spans):
                return False
            if any(
                off <= o < off + size for o, _j, _t in sec["relocs"]
            ) or exe.sites_in(base, base + size):
                return False
            if any(
                s["storage"] == 2
                and off <= s["value"] < off + size
                and s["name"] in self.redirected_names
                for s in syms
            ):
                return False
            try:
                if exe.read(base, size) != sec["data"][off : off + size]:
                    return False
            except (ValueError, IndexError):
                return False
            raise16 = False
            if base % 16 == 0 and self.needs_alignment(base, base + size):
                if off % 16 != 0:
                    return False
                if (sec["flags"] >> 20 & 0xF) < 5:
                    raise16 = True
            anc = self.anchor(src, m, off)
            if not anc or (sec["flags"] & SCN_COMDAT and anc[0] == "alias"):
                return False
            name_hint = next(
                (
                    s["name"]
                    for s in syms
                    if s["value"] == off and s["name"] != sec["name"]
                ),
                sec["name"],
            )
            pay = dict(
                what="library rdata %s" % name_hint,
                kind="data",
                anchor=anc,
                exact=True,
                key=("lib_rdata", src, m, off),
            )
            if not self.claim(base, base + size, pay):
                return False
            self.anchor_name(pay)
            if raise16:
                self.ops[src].append(("align16", m))
                self.stats["data sections aligned to 16 as the exe places them"] += 1
            for s in syms:
                if s["storage"] == 2 and off <= s["value"] < off + size:
                    keep.add(s["name"])
            self.stats["source: library rdata pieces"] += 1
            self.stats["source: library rdata bytes"] += size
            return True

        for src, c in coffs.items():
            claimed = {(k, v) for k, v, lo, hi, _n in self.member_claims.get(src, ())}
            ops = []
            for m in range(1, len(c.sections)):
                sec = c.sections[m]
                syms = [s for s in c.symbols.values() if s["section"] == m]
                if sec["name"].startswith(".CRT$X"):
                    self.ops[src].append(("empty_slots", m))
                    self.stripped.add((src, m))
                    continue
                if sec["flags"] & (SCN_REMOVE | 0x02000000) or sec["name"].startswith(
                    (".debug", ".drectve")
                ):
                    continue
                if sec["flags"] & SCN_CODE:
                    for s in syms:
                        if s["storage"] not in (2, 3) or (m, s["value"]) in claimed:
                            continue
                        secsym = s["storage"] == 3 and s["name"] == sec["name"]
                        if secsym and any(k == m for k, v in claimed):
                            continue
                        at, votes = (
                            pair_at.get((src, s["name"]), set()),
                            sym_votes.get((src, s["index"])),
                        )
                        if (src, s["name"]) in mispaired:
                            at = set()
                        a = (
                            next(iter(at))
                            if len(at) == 1
                            else next(iter(votes))
                            if votes and len(votes) == 1
                            else None
                        )
                        if a is None or exe.section_of(a) != ".text":
                            if not secsym:
                                self.stats[
                                    "library functions kept ours (no exe place known)"
                                ] += 1
                            continue
                        if s["storage"] == 2:
                            if s["name"] not in keep:
                                self.redirect_ext(
                                    s["name"],
                                    label(a),
                                    a,
                                    "library function %s (no identical pair)"
                                    % s["name"],
                                )
                            continue
                        ops.append((s["index"], a))
                        if not secsym:
                            self.stats[
                                "library static functions redirected to the exe"
                            ] += 1
                        if sec["flags"] & SCN_COMDAT and s["value"] == 0 and not secsym:
                            self.stripped.add((src, m))
                            self.ops[src].append(("strip", m))
                    continue
                votes = sec_votes.get((src, m))
                if not votes:
                    if sec["flags"] & 0x80000000 and any(
                        s["storage"] == 2 for s in syms
                    ):
                        self.stats[
                            "library writable data kept ours (no identical code proves its place)"
                        ] += 1
                        self.lib_data_kept.append(
                            "%s %s"
                            % (src, [s["name"] for s in syms if s["storage"] == 2][:3])
                        )
                    continue
                if any(s["storage"] == 2 and s["name"] in keep for s in syms):
                    self.stats[
                        "library data sections kept: a name our objects define too"
                    ] += 1
                    continue
                if len(votes) != 1 or exe.section_of(next(iter(votes))) is None:
                    # the exe orders the section's objects otherwise: each object its proven place
                    st = starts.get((src, m), [])
                    for i, item in enumerate(st):
                        iv = item_votes.get((src, m, item))
                        if (
                            not iv
                            or len(iv) != 1
                            or exe.section_of(next(iter(iv))) is None
                        ):
                            self.stats[
                                "library data objects kept ours (no single proven place)"
                            ] += 1
                            self.lib_data_kept.append(
                                "%s section %d %s +%d: %s"
                                % (
                                    src,
                                    m,
                                    sec["name"],
                                    item,
                                    sorted("0x%08X" % a for a in iv or ())[:4],
                                )
                            )
                            continue
                        a = next(iter(iv))
                        end_raw = st[i + 1] if i + 1 < len(st) else len(sec["data"])
                        if try_claim_lib_rdata(
                            src, c, m, sec, syms, item, end_raw - item, a
                        ):
                            continue
                        for s in syms:
                            if s["value"] == item and s["storage"] == 2:
                                self.redirect_ext(
                                    s["name"],
                                    label(a),
                                    a,
                                    "library data %s" % s["name"],
                                )
                            elif (
                                s["value"] == item
                                and s["storage"] in (3, 6)
                                and s["name"] != sec["name"]
                            ):
                                ops.append((s["index"], a))
                        end = (
                            st[i + 1]
                            if i + 1 < len(st)
                            else len(sec["data"]) or 1 << 30
                        )
                        self.ops[src].append(("retarget", m, item, end, a))
                        self.new_refs[a].add(src)
                        self.stats["library data objects onto the exe copy"] += 1
                    continue
                base = next(iter(votes))
                if try_claim_lib_rdata(src, c, m, sec, syms, 0, len(sec["data"]), base):
                    continue
                for s in syms:
                    if s["storage"] == 2:
                        self.redirect_ext(
                            s["name"],
                            label(base + s["value"]),
                            base + s["value"],
                            "library data %s" % s["name"],
                        )
                    elif s["storage"] in (3, 6):
                        ops.append((s["index"], base + s["value"]))
                self.stripped.add((src, m))
                self.ops[src].append(("strip", m))
                self.stats["library data sections onto the exe's copy"] += 1
            if ops:
                self.ops[src].append(("redirect_symbols", ops))
                for _i, a in ops:
                    self.new_refs[a].add(src)
        self.library_liveness(coffs)

    def library_liveness(self, coffs):
        """A member section nothing live reaches keeps no relocations, so what only it names need not exist: live are
        the sections of the member functions that supply source pieces, the sections defining a name one of our
        objects refers to (outside its dropped definitions), and what live member sections name."""
        defs = defaultdict(list)
        for src, c in coffs.items():
            for s in c.symbols.values():
                if s["storage"] == 2 and s["section"] > 0:
                    defs[s["name"]].append((src, s["section"]))
        done = {x for x in self.stripped if x[0] in self.lib_set}
        todo = [
            (src, k)
            for src in coffs
            for k, v, lo, hi, n in self.member_claims.get(src, ())
        ]
        for n, places in defs.items():
            if n in self.redirected_names:
                continue
            if any(
                s2 not in self.lib_set
                and any(
                    (s2, k) not in self.stripped
                    for k in self.index[s2]["undef"].get(n, ())
                )
                for s2 in self.undef_users.get(n, ())
            ):
                todo += places
        live = set()
        while todo:
            x = todo.pop()
            if x in live or x in done:
                continue
            live.add(x)
            src, m = x
            c = coffs[src]
            for _o, j, _t in c.sections[m]["relocs"]:
                s = c.symbols.get(j)
                if not s:
                    continue
                if s["section"] > 0:
                    todo.append((src, s["section"]))
                elif s["storage"] == 2 and s["name"] not in self.redirected_names:
                    todo += defs.get(s["name"], ())
        for src, c in coffs.items():
            for m in range(1, len(c.sections)):
                sec = c.sections[m]
                if (
                    (src, m) in live
                    or (src, m) in done
                    or not sec["relocs"]
                    or sec["flags"] & (SCN_REMOVE | 0x02000000)
                    or sec["name"].startswith((".debug", ".drectve"))
                ):
                    continue
                self.stripped.add((src, m))
                self.ops[src].append(("strip", m))
                self.stats[
                    "library member sections nothing live reaches (no relocations kept)"
                ] += 1

    # ---------------------------------------------------------------- exe pieces
    def build_pieces(self):
        exe = self.exe
        linker = Spans()
        merged = []
        for a, n, _kind, what in sorted(
            x for x in exe.structures if x[3] in ("iat", "import", "export", "debug")
        ):
            if merged and a <= merged[-1][1]:
                merged[-1][1] = max(merged[-1][1], a + n)
                if what not in merged[-1][2]:
                    merged[-1][2].append(what)
            else:
                merged.append([a, a + n, [what]])
        for a, b, what in merged:
            linker.add(a, b, "/".join(what))
        self.linker = linker
        for x in linker.items:
            for y in self.source.overlap(x[0], x[1]):
                self.errors["a source piece overlaps a linker structure"].append(
                    "0x%08X %s / %s" % (y[0], y[2]["what"], x[2])
                )
        self.crt_cut = self.crt_bounds()
        pid = 0
        for sname in (".text", ".rdata", ".data", ".tls"):
            s = exe.sections.get(sname)
            if not s:
                continue
            cuts = [s["lo"], s["hi"]]
            if sname == ".data" and s["lo"] < s["raw"] < s["hi"]:
                cuts.append(s["raw"])
            if sname == ".rdata" and self.crt_cut:
                cuts += list(self.crt_cut)
            for x in self.source.overlap(s["lo"], s["hi"]) + linker.overlap(
                s["lo"], s["hi"]
            ):
                cuts += [max(x[0], s["lo"]), min(x[1], s["hi"])]
            cuts = sorted(set(cuts))
            for lo, hi in zip(cuts, cuts[1:], strict=False):
                if self.source.find(lo) or linker.find(lo):
                    continue
                if sname == ".text":
                    kind = ".text"
                elif sname == ".data":
                    kind = ".bss" if lo >= s["raw"] else ".data"
                elif sname == ".tls":
                    kind = ".tls"
                elif self.crt_cut and self.crt_cut[0] <= lo < self.crt_cut[1]:
                    kind = ".CRT$XCT"
                elif self.crt_cut and lo == self.crt_cut[1]:
                    kind = ".CRT$XCV"
                else:
                    kind = ".rdata"
                pid += 1
                self.pieces.add(
                    lo,
                    hi,
                    dict(
                        id=pid,
                        lo=lo,
                        hi=hi,
                        sec=kind,
                        refs=[],
                        rel32=[],
                        tail=None,
                        live=False,
                    ),
                )
        for x in self.pieces.items:
            if self.source.overlap(x[0], x[1]):
                self.errors["a source piece and an exe piece overlap"].append(
                    "0x%08X" % x[0]
                )
        self.stats["exe pieces"] = len(self.pieces.items)

    def crt_bounds(self):
        """(__xc_a, __xc_z): the C++ initializer table _cinit walks, read off the exe's code: of the .rdata addresses
        _cinit's code names, the two that are not the C initializer table it passes to _initterm_e."""
        import capstone

        t = self.table
        init_e = [a for a, r in t.items() if r.get("name") == "_initterm_e"]
        cinit = [a for a, r in t.items() if r.get("name") == "_cinit"]
        if len(init_e) != 1 or len(cinit) != 1:
            return None
        md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
        md.detail = True
        rd = self.exe.sections[".rdata"]
        seen, pushes, c_table = [], [], set()
        for i in md.disasm(self.exe.read(cinit[0], 0x100), cinit[0]):
            imm = [o.imm & 0xFFFFFFFF for o in i.operands if o.type == 2]
            if i.mnemonic == "call":
                if imm and imm[0] == init_e[0]:
                    c_table.update(pushes[-2:])
                pushes = []
                continue
            if (
                i.mnemonic in ("push", "mov")
                and imm
                and rd["lo"] <= imm[0] < rd["hi"]
                and (i.address + i.imm_offset) in self.exe.relocs
            ):
                (pushes if i.mnemonic == "push" else seen).append(imm[0])
            if i.mnemonic == "ret":
                break
        # VC8 inlines _initterm for the C++ table: its bounds are loaded into two registers (mov reg, imm)
        rest = sorted(set(seen) - c_table)
        return tuple(rest) if len(rest) == 2 else None

    # ---------------------------------------------------------------- references
    def resolve(self, a):
        """('label', piece) | ('bind', name, delta) | ('error', why)."""
        p = self.pieces.find(a)
        if p:
            return ("label", p[2])
        s = self.source.find(a)
        if s:
            lo, hi, pay = s
            if a != lo and not pay["exact"]:
                return (
                    "error",
                    "inside a source function whose bytes differ (%s)" % pay["what"],
                )
            name, d = self.anchor_name(pay)
            return ("bind", name, d + a - lo)
        if a in self.exe.iat:
            imp = self.imp_names.get(self.exe.iat[a])
            return (
                ("bind", imp, 0)
                if imp
                else (
                    "error",
                    "an import no import library provides: %s!%s" % self.exe.iat[a],
                )
            )
        if self.exe.base <= a < self.exe.base + self.exe.header_size:
            return ("bind", "___ImageBase", a - self.exe.base)
        if (
            a < self.exe.base
        ):  # a constant the C runtime defines as an absolute symbol (__tls_array: fs:[2Ch])
            self.absolutes["__daoabs_%08X" % a] = a
            return ("bind", "__daoabs_%08X" % a, 0)
        lk = self.linker.find(a)
        if lk:
            return ("error", "inside the linker-made %s" % lk[2])
        p = self.pieces.find(a - 1)
        if p and p[1] == a:
            return ("label", p[2])
        return (
            "error",
            "not in any piece (%s)" % (self.exe.section_of(a) or "outside the image"),
        )

    def anchor_name(self, pay):
        anc = pay["anchor"]
        if anc[0] == "alias":
            _, src, sec, value = anc
            name = label(pay["lo"])
            if not pay.get("alias_added"):
                self.ops[src].append(("alias", name, sec, value))
                pay["alias_added"] = True
            pay["anchor"] = (name, 0)
            return name, 0
        return anc

    # ---------------------------------------------------------------- code
    def decode(self):
        import capstone

        md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
        md.detail = True
        exe = self.exe
        text = exe.sections[".text"]
        is_text = lambda v: text["lo"] <= v < text["hi"]  # noqa: E731
        seeds = set()
        for a, r in self.table.items():
            if r["kind"] == "function" and is_text(a):
                seeds.add(a)
        for site, t in exe.relocs.items():
            if is_text(t) and not is_text(site):
                seeds.add(t)
        seeds.add(exe.entry)
        seeds |= {a for a, _ in exe.exports.values()}
        seeds |= {int(n[6:], 16) for n in self.ctx["gaps"]}
        sites = set(exe.relocs)
        decoded = {}
        self.decoded = decoded
        todo = [a for a in seeds if is_text(a)]
        conflicts = []
        while todo:
            a0 = todo.pop()
            pc = self.pieces.find(a0)
            if not pc or pc[2]["sec"] != ".text":
                continue
            lo, hi, piece = pc
            if exe.read(a0, 1)[0] == 0xCC:
                continue
            a = a0
            while lo <= a < hi and a not in decoded:
                chunk = exe.read(a, min(16, hi - a))
                ins = next(md.disasm(chunk, a, count=1), None)
                if ins is None:
                    conflicts.append((a, "undecodable"))
                    break
                end = a + ins.size
                bad = [
                    s
                    for s in range(a - 3, end)
                    if s in sites
                    and s + 4 > a
                    and not (
                        (ins.disp_size == 4 and s == a + ins.disp_offset)
                        or (ins.imm_size == 4 and s == a + ins.imm_offset)
                    )
                ]
                if bad or end > hi:
                    conflicts.append(
                        (
                            a,
                            "crosses a base relocation"
                            if bad
                            else "crosses the piece end",
                        )
                    )
                    break
                decoded[a] = ins.size
                g = ins.groups
                term = False
                if (
                    7 in g and ins.operands and ins.operands[0].type == 2
                ):  # relative branch
                    t = ins.operands[0].imm & 0xFFFFFFFF
                    if lo <= t < hi:
                        todo.append(t)
                    elif ins.imm_size == 4:
                        piece["rel32"].append((a + ins.imm_offset, t))
                        if is_text(t):
                            todo.append(t)
                    else:
                        piece.setdefault("short_out", []).append((a, t))
                    term = ins.mnemonic == "jmp"
                elif 3 in g or ins.mnemonic in ("int3", "hlt", "ud2"):
                    term = True
                elif ins.mnemonic == "jmp":
                    term = True
                    if ins.disp_size == 4 and a + ins.disp_offset in sites:
                        tab = exe.relocs[a + ins.disp_offset]
                        k = 0
                        while tab + 4 * k in sites and is_text(exe.relocs[tab + 4 * k]):
                            todo.append(exe.relocs[tab + 4 * k])
                            k += 1
                if (
                    ins.imm_size == 4
                    and a + ins.imm_offset in sites
                    and is_text(exe.relocs[a + ins.imm_offset])
                ):
                    todo.append(exe.relocs[a + ins.imm_offset])
                a = end
                if term:
                    break
                if a == hi:
                    piece["tail"] = hi
        self.conflicts = conflicts
        self.stats["decoded instructions"] = len(decoded)

    # ---------------------------------------------------------------- liveness
    def needed_gaps(self):
        """{__dao_ name: objects} our objects refer to by a relocation outside the redirected definitions (whose
        relocations are dropped) and no object defines."""
        out = defaultdict(set)
        defined = set(self.ext_def)
        for src, r in self.index.items():
            for n, secs in r["undef_dao"]:
                if n not in defined and any(
                    (src, k) not in self.stripped for k in secs
                ):
                    out[n].add(src)
        return out

    def roots(self):
        out = [(int(n[6:], 16), "our reference %s" % n) for n in self.needed_gaps()]
        out += [
            (int(t[6:], 16), "alternate name " + n)
            for n, t in self.alternates.items()
            if re.fullmatch(r"__dao_[0-9A-F]{8}", t)
        ]
        out += [(a, "redirected " + w) for a, w in self.redirected.items()]
        out += [(a, "export " + n) for n, (a, _o) in self.exe.exports.items()]
        out.append((self.exe.entry, "entry point"))
        if self.exe.tls_dir:
            out.append((self.exe.tls_dir, "TLS directory"))
        if self.exe.load_config:
            out.append((self.exe.load_config, "load configuration"))
        out += [(a, "a reference our patched objects make") for a in self.new_refs]
        return out

    def learn_from_pieces(self, names):
        """{name: Counter(exe address)} for undefined names our source pieces refer to: under a piece (identical bytes)
        the exe's dword at the same place is the address plus the addend (DIR32), or relative to the next instruction
        (REL32)."""
        refs = [
            (src, n, k, o, t, f)
            for src, r in self.index.items()
            for n, k, o, t, f in r["undef_relocs"]
            if n in names
        ]
        need = {(src, k) for src, n, k, o, t, f in refs}
        places = defaultdict(list)
        for lo, hi, pay in self.source.items:
            if not pay["exact"]:
                continue
            anc = pay["anchor"]
            if anc[0] == "alias":
                if (anc[1], anc[2]) in need:
                    places[(anc[1], anc[2])].append((anc[3], anc[3] + hi - lo, lo))
                continue
            name, d = anc
            for s, k, v in self.ext_def.get(name, ()):
                if (s, k) in need:
                    places[(s, k)].append((v + d, v + d + hi - lo, lo))
        out = defaultdict(Counter)
        for src, n, k, o, t, f in refs:
            for a, b, elo in places.get((src, k), ()):
                if a <= o and o + 4 <= b:
                    site = elo + o - a
                    (v,) = struct.unpack("<I", self.exe.read(site, 4))
                    out[n][
                        (v - f if t == DIR32 else v + site + 4 - f) & 0xFFFFFFFF
                    ] += 1
        return out

    def find_in_libraries(self, names):
        """{name: exe address} for names a C runtime or third-party library member defines, where that member's
        section (its relocated fields masked) occurs exactly once in the exe's section of that kind."""
        if not names:
            return {}
        libs = [L.CRT_LIB / "libcmt.lib", L.CRT_LIB / "libcpmt.lib"] + [
            L.third_party_dir() / n for n in L.THIRD_PARTY_LIBS
        ]
        want, out = set(names), {}
        text = self.exe.sections[".text"]
        rdata, data = self.exe.sections[".rdata"], self.exe.sections[".data"]
        hay = {
            "code": (text["lo"], self.exe.read(text["lo"], text["hi"] - text["lo"])),
            "rdata": (
                rdata["lo"],
                self.exe.read(rdata["lo"], rdata["hi"] - rdata["lo"]),
            ),
            "data": (data["lo"], self.exe.read(data["lo"], data["raw"] - data["lo"])),
        }
        for lib in libs:
            if not want or not lib.exists():
                continue
            for _m, body, syms in L.read_archive(lib):
                hit = want & set(syms)
                if not hit or body[:4] == b"\0\0\xff\xff":
                    continue
                secs, symbols = _coff_full(body)
                for n in hit:
                    d = next(
                        (
                            (v, k)
                            for nm, v, k, st in symbols
                            if nm == n and st == 2 and k > 0
                        ),
                        None,
                    )
                    if d is None:
                        continue
                    v, k = d
                    name, raw, flags, relocs = secs[k - 1]
                    if not raw or flags & SCN_BSS:
                        continue
                    mask = set()
                    for o, _i, _t in relocs:
                        mask.update(range(o, o + 4))
                    pat = b"".join(
                        b"." if i in mask else re.escape(raw[i : i + 1])
                        for i in range(len(raw))
                    )
                    kind = (
                        "code"
                        if flags & SCN_CODE
                        else "data"
                        if flags & 0x80000000
                        else "rdata"
                    )
                    lo, buf = hay[kind]
                    found = [m.start() for m in re.finditer(pat, buf, re.S)][:2]
                    if len(found) == 1:
                        out[n] = lo + found[0] + v
                        want.discard(n)
        return out

    def exe_addresses(self, names, used, how):
        """{name: exe address} by the first proof that holds: the learned bindings (strict majority), the exe's bytes
        under our identical code or data, data_compare's inferred names, code_coverage's identical pairs (several
        copies: the first), the address library's unique name, a library member's bytes found once in the exe."""
        in_image = lambda a: self.exe.section_of(a) is not None  # noqa: E731
        votes = defaultdict(Counter)
        for binds in self.ctx["learned"].values():
            for n, a in binds.items():
                if n in names and in_image(int(a, 16)):
                    votes[n][int(a, 16)] += 1
        pair_at = defaultdict(set)
        for r in self.pairs:
            if r["status"] == "identical":
                for n in r["names"]:
                    if n in names:
                        pair_at[n].add(int(r["exe"], 16))
        exact = M.exact_addresses(
            names - set(votes) - set(self.inferred) - set(pair_at)
        )
        proven = self.learn_from_pieces(names)
        bound = {}
        for n in names:
            c = votes.get(n)
            if c:
                (a, k), *rest = c.most_common()
                if k > sum(v for _, v in rest):
                    bound[n] = a
                    how["learned"] += 1
                    continue
            c = proven.get(n)
            if c and len(c) == 1 and in_image(next(iter(c))):
                bound[n], _ = (
                    next(iter(c)),
                    how.update(
                        ["proven by the exe bytes under our identical code or data"]
                    ),
                )
            elif n in self.inferred and in_image(self.inferred[n]):
                bound[n], _ = self.inferred[n], how.update(["inferred from data"])
            elif pair_at.get(n):
                bound[n], _ = (
                    min(pair_at[n]),
                    how.update(
                        [
                            "identical pair"
                            if len(pair_at[n]) == 1
                            else "identical pair, first of %d" % len(pair_at[n])
                        ]
                    ),
                )
            elif n in exact and in_image(exact[n]):
                bound[n], _ = exact[n], how.update(["address library name"])
        for n, a in self.find_in_libraries(
            sorted(n for n in names if n not in bound and n in used)
        ).items():
            bound[n], _ = (
                a,
                how.update(["found by content in the exe (library member)"]),
            )
        return bound

    def library_members(self, names, defined):
        """Each name's defining member of the C runtime or third-party libraries, written to outdir/libmembers with its
        other external definitions renamed private (__daolib_<n>_<name>), for the link. Returns the names those members
        refer to and do not define."""
        libs = [L.CRT_LIB / "libcmt.lib", L.CRT_LIB / "libcpmt.lib"] + [
            L.third_party_dir() / n for n in L.THIRD_PARTY_LIBS
        ]
        outdir = self.ctx["outdir"] / "libmembers"
        outdir.mkdir(parents=True, exist_ok=True)
        want, refs = set(names), set()
        for lib in libs:
            if not want or not lib.exists():
                continue
            for m, body, syms in L.read_archive(lib):
                hit = want & set(syms)
                if not hit or body[:4] == b"\0\0\xff\xff":
                    continue
                path = outdir / (
                    "%s_%s.obj"
                    % (lib.stem, re.sub(r"\W", "_", m.strip("/")) or "member")
                )
                path.write_bytes(_member_object(body, self.stats))
                p = ObjPatch(path)
                for i, name, value, sec, _typ, storage in p.symbols():
                    if storage == 2 and sec > 0 and name not in hit:
                        p.rename(i, "__daolib_%d_%s" % (len(self.members), name))
                    elif storage == 2 and sec == 0 and not value:
                        refs.add(name)
                p.save()
                self.members.append(
                    dict(path=path, library=lib.name, member=m, provides=sorted(hit))
                )
                self.member_defs.update(hit)
                want -= hit
        self.stats["library members linked alone (the exe lacks them)"] = len(
            self.members
        )
        return refs

    def library_names(self, skip=()):
        """Names our renamed objects still refer to that no object and no import library defines: the C runtime's and
        the third-party libraries' functions and data, which the exe supplies (and a few names of ours the measuring
        binding left alone). Each is bound to the exe address our matched code proves (the learned bindings, by strict
        majority), else data_compare's inferred names, else code_coverage's identical pairs, else the address
        library's unique name; then like any reference: an alternate name onto the label or our symbol there, or the
        references moved onto our symbol with the offset. A name no relocation uses (a marker such as __fltused) is
        defined as an absolute 0. Returns {name: address}."""
        users, used = defaultdict(set), set()
        for src, r in self.index.items():
            for n, secs in r["undef"].items():
                users[n].add(src)
                if any((src, k) not in self.stripped for k in secs):
                    used.add(n)
        names = (
            set(users)
            - set(self.ext_def)
            - self.ctx["libsyms"]
            - self.lib_defined
            - set(skip)
            - LINKER_NAMES
        )
        names -= {
            f.split(":", 1)[1].split("=", 1)[0]
            for f in self.ctx["alt"]
            if f.startswith("/ALTERNATENAME:")
        }
        names = {n for n in names if not re.fullmatch(r"__dao_[0-9A-F]{8}", n)}
        how = Counter()
        bound = self.exe_addresses(names, used, how)
        # what is left: our function that refers to it is not used: the exe's copy of that function (code_coverage
        # pairs it, whatever its status) replaces it
        left = sorted(n for n in names if n not in bound and n in used)
        pair_any = defaultdict(set)
        for r in self.pairs:
            for x in r["names"]:
                pair_any[x].add(int(r["exe"], 16))
        for n in [n for n in left if n not in bound]:
            for src in sorted(users[n]):
                for k in self.index[src]["undef"].get(n, ()):
                    key = self.index[src]["sections"][k][4]
                    at = pair_any.get(key[0]) if key else None
                    if (src, k) in self.stripped or not at or len(at) != 1:
                        continue
                    a = next(iter(at))
                    self.redirect_ext(
                        key[0],
                        label(a),
                        a,
                        "function %s (it calls %s, which nothing supplies)"
                        % (key[0], n),
                    )
            if all(
                (s, k) in self.stripped
                for s in users[n]
                for k in self.index[s]["undef"].get(n, ())
            ):
                used.discard(n)
                how["only in our functions replaced by the exe's"] += 1
        # last: a library function the exe does not contain at all (its callers there inlined the path that calls it),
        # linked alone from the toolchain's library member, every other definition of that member made private; what
        # it refers to is bound like the rest (to the exe)
        left = sorted(n for n in names if n not in bound and n in used)
        defined = set(self.ext_def) | self.ctx["libsyms"]
        for _round in range(4):
            new = self.library_members(left, defined)
            more = sorted(
                n for n in new - defined - set(bound) - set(self.alternates) - names
            )
            if not more:
                break
            names |= set(more)
            used |= set(more)
            bound.update(self.exe_addresses(set(more), set(more), how))
            left = [n for n in more if n not in bound]
        for n in sorted(names):
            if n in self.member_defs:
                continue
            if n not in bound:
                if n in used:
                    self.unbound[
                        "a name no object, library or exe address supplies"
                    ].append(n)
                else:
                    self.absolutes[n] = 0
                    how["marker (no relocation uses it): absolute 0"] += 1
                continue
            r = self.resolve(bound[n])
            if r[0] == "label":
                self.alternates[n] = label(bound[n])
            elif r[0] == "error":
                self.unbound[r[1]].append("%s (0x%08X)" % (n, bound[n]))
            elif r[2] == 0:
                self.alternates[n] = r[1]
            else:
                for src in users[n]:
                    self.ops[src].append(("rebase", n, r[1], r[2]))
        self.stats.update({"library names: " + k: v for k, v in how.items()})
        return bound

    def liveness(self):
        exe = self.exe
        todo = list(self.roots())
        while todo:
            a, why = todo.pop()
            r = self.resolve(a)
            if r[0] == "error":
                self.unbound[r[1]].append("0x%08X (%s)" % (a, why))
                continue
            if r[0] != "label":
                continue
            p = r[1]
            p.setdefault("labels", set()).add(a)
            if p["live"]:
                continue
            p["live"] = True
            todo.extend(
                (exe.relocs[site], "pointer at 0x%08X" % site)
                for site in exe.sites_in(p["lo"], p["hi"])
            )
            todo.extend((t, "rel32 at 0x%08X" % site) for site, t in p["rel32"])
            if p["tail"]:
                todo.append((p["tail"], "falls through at 0x%08X" % p["hi"]))
        live = [x[2] for x in self.pieces.items if x[2]["live"]]
        for p in live:
            for site in exe.sites_in(p["lo"] - 3, p["lo"]):
                if site + 4 > p["lo"]:
                    self.unbound["a pointer crosses the piece start"].append(
                        "0x%08X" % site
                    )
            for site in exe.sites_in(p["hi"] - 3, p["hi"]):
                if site + 4 > p["hi"]:
                    self.unbound["a pointer crosses the piece end"].append(
                        "0x%08X" % site
                    )
            for a, t in p.get("short_out", ()):
                self.unbound["a short branch leaves the piece"].append(
                    "0x%08X -> 0x%08X" % (a, t)
                )
            if p["sec"] == ".bss" and exe.sites_in(p["lo"], p["hi"]):
                self.unbound["a pointer in zero-fill"].append("0x%08X" % p["lo"])
        for a, why in self.conflicts:
            p = self.pieces.find(a)
            if p and p[2]["live"]:
                self.stats["decoding stopped in live code (%s)" % why] += 1
        self.live = live
        self.stats["live exe pieces"] = len(live)
        self.stats["dead exe pieces"] = len(self.pieces.items) - len(live)

    # ---------------------------------------------------------------- thread variables and initializers
    def thread_variables(self):
        """Our thread variables onto the exe's TLS template, at the offsets our matched annotated code proves."""
        exe = self.exe
        if not exe.tls:
            return
        start = exe.tls.StartAddressOfRawData
        votes = defaultdict(Counter)
        for src, r in self.index.items():
            for _k, daos, off, field, name in r["secrel"]:
                for dn, dv in daos:
                    addr = int(dn[6:], 16)
                    st = (self.compare.get("0x%08X" % addr) or {}).get("status")
                    if st != "identical" or dv > off:
                        continue
                    nxt = [v for n, v in daos if v > dv]
                    if nxt and off >= min(nxt):
                        continue
                    (v,) = struct.unpack("<I", exe.read(addr + off - dv, 4))
                    votes[(src, name)][(start + v - field) & 0xFFFFFFFF] += 1
        # one variable in two of our units (an anonymous namespace in each part of one original file): the place the
        # other's code proves
        anon = lambda n: re.sub(r"\?A0x[0-9a-f]{8}@", "?A@", n)  # noqa: E731
        by_name = defaultdict(Counter)
        for (_src, name), c in votes.items():
            by_name[anon(name)].update(c)
        for src, r in self.index.items():
            for name, _sec, _value in r["tls_defs"]:
                c = votes.get((src, name)) or by_name.get(anon(name))
                if not c or len(c) != 1:
                    self.errors[
                        "a thread variable of ours with no proven place in the exe TLS template"
                    ].append("%s %s" % (src, name))
                    continue
                at = next(iter(c))
                self.ops[src].append(("secrel", name, at))
                self.new_refs[at].add(src)
                self.stats["thread variables redirected onto the exe template"] += 1

    def initializers(self):
        """Our C++ initializer slots: emptied when the exe's table already runs that initializer or initializes its
        globals (a source piece supplies them or the exe's initializer table already builds/destroys them); the rest
        stay and run after the exe's own entries."""
        keep = drop = 0
        pair_names = {
            x[2]["key"][1] for x in self.source.items if x[2]["key"][0] == "pair"
        }
        # Collect exe writable-data addresses constructed or atexit-destroyed by the exe's own .CRT$XCU table.
        exe_init_globals = set()
        if self.crt_cut:
            dsec = self.exe.sections[".data"]
            tsec = self.exe.sections[".text"]
            dlo, dhi = dsec["lo"], dsec["hi"]
            tlo, thi = tsec["lo"], tsec["hi"]
            for slot in range(self.crt_cut[0], self.crt_cut[1], 4):
                fn = self.exe.relocs.get(slot)
                if not fn or not (tlo <= fn < thi):
                    continue
                hi = min(thi, fn + 0x100)
                stubs = []
                for site in self.exe.sites_in(fn, hi):
                    tgt = self.exe.relocs[site]
                    if dlo <= tgt < dhi:
                        exe_init_globals.add(tgt)
                    elif tlo <= tgt < thi and tgt != fn:
                        stubs.append(tgt)
                for st_va in stubs:
                    for site in self.exe.sites_in(st_va, min(thi, st_va + 0x80)):
                        tgt = self.exe.relocs[site]
                        if dlo <= tgt < dhi:
                            exe_init_globals.add(tgt)
        for src, r in self.index.items():
            if (
                src in self.lib_set
            ):  # a library member's slots: emptied by library_fixups
                continue
            for k, targets in r["crt"]:
                covered = False
                for f in targets:
                    st, fsec, refs = r["init_refs"].get(f, (None, None, []))
                    if f in pair_names or ("ext", f) in self.covered_keys:
                        covered = True
                    for n, _storage, _sec, _value in refs:
                        if (
                            ("ext", n) in self.covered_keys
                            or ("static", src, n) in self.covered_keys
                            or n in self.redirected_names
                        ):
                            covered = True
                        elif n.startswith("__dao_") and len(n) == 14:
                            try:
                                if int(n[6:], 16) in exe_init_globals:
                                    covered = True
                            except ValueError:
                                pass
                if covered:
                    self.ops[src].append(("empty_slots", k))
                    drop += 1
                else:
                    keep += 1
        self.stats["our initializer slots kept (run after the exe table)"] = keep
        self.stats[
            "our initializer slots emptied (the exe table initializes those)"
        ] = drop
        if keep and not self.crt_cut:
            self.errors[
                "our initializers need the exe initializer table, which was not found"
            ].append("%d slots" % keep)

    # ---------------------------------------------------------------- imports
    def import_names(self, libs):
        """(dll, import name or #ordinal) -> the __imp_ symbol of the import libraries linked."""
        out = {}
        for lib in libs:
            try:
                members = L.read_archive(lib)
            except Exception:  # noqa: BLE001
                continue
            # long-format members (older import libraries: ws2_32's ordinals, dinput8): the lookup entry's ordinal or
            # hint/name, the DLL named by the import descriptor member they refer to
            dlls, longs = {}, []
            for _n, body, _syms in members:
                if len(body) < 20 or body[:4] == b"\0\0\xff\xff":
                    continue
                secs, syms = _coff_parse(body)
                for name, sec, _storage in syms:
                    if (
                        name.startswith("__IMPORT_DESCRIPTOR_")
                        and sec > 0
                        and ".idata$7" in secs
                    ):
                        dlls[name] = (
                            secs[".idata$7"][0]
                            .split(b"\0", 1)[0]
                            .decode("latin-1")
                            .lower()
                        )
                imps = [n for n, sec, st in syms if n.startswith("__imp_") and sec > 0]
                desc = [
                    n
                    for n, sec, st in syms
                    if n.startswith("__IMPORT_DESCRIPTOR_") and sec == 0
                ]
                if imps and desc and ".idata$4" in secs:
                    longs.append((imps[0], desc[0], secs))
            for imp, desc, secs in longs:
                (v,) = struct.unpack_from("<I", secs[".idata$4"][0].ljust(4, b"\0"))
                if v & 0x80000000:
                    key = "#%d" % (v & 0xFFFF)
                elif ".idata$6" in secs:
                    key = secs[".idata$6"][0][2:].split(b"\0", 1)[0].decode("latin-1")
                else:
                    continue
                if desc in dlls:
                    out.setdefault((dlls[desc], key), imp)
            for _n, body, _syms in members:
                if len(body) < 20 or body[:4] != b"\0\0\xff\xff":
                    continue
                _v, _m, _t, size, hint, typ = struct.unpack_from("<HHIIHH", body, 4)
                sym, dll = body[20 : 20 + size].split(b"\0")[:2]
                sym, dll = sym.decode("latin-1"), dll.decode("latin-1").lower()
                nt = (typ >> 2) & 7
                if nt == 0:
                    key = "#%d" % hint
                elif nt == 1:
                    key = sym
                elif nt == 2:
                    key = sym[1:] if sym[:1] in "?@_" else sym
                else:
                    key = (sym[1:] if sym[:1] in "?@_" else sym).split("@")[0]
                out.setdefault((dll, key), "__imp_" + sym)
        self.imp_names = out
        return out

    # ---------------------------------------------------------------- our references
    def our_references(self):
        """Our objects' __dao_ references to exe addresses: a label, or our own symbol (an alternate name, or the
        reference moved onto the anchor with the offset added)."""
        users = self.needed_gaps()
        for n in sorted(users):
            a = int(n[6:], 16)
            r = self.resolve(a)
            if r[0] == "label":
                continue
            if r[0] == "error":
                self.unbound[r[1]].append("0x%08X (our reference %s)" % (a, n))
                continue
            _, name, d = r
            if d == 0:
                if name != n:
                    self.alternates[n] = name
            else:
                for src in users.get(n, ()):
                    self.ops[src].append(("rebase", n, name, d))
                self.stats[
                    "our references moved onto a source symbol with an offset"
                ] += 1
        # the references the patches add (redirected definitions, thread variables): as the gaps
        for a, srcs in sorted(self.new_refs.items()):
            n = label(a)
            if n in users:
                continue
            r = self.resolve(a)
            if r[0] == "label":
                continue
            if r[0] == "error":
                self.unbound[r[1]].append("0x%08X (a redirected reference)" % a)
            elif r[2] == 0:
                if r[1] != n:
                    self.alternates[n] = r[1]
            else:
                for src in srcs:
                    self.ops[src].append(("rebase", n, r[1], r[2]))
        # alternate names onto an address (library names, redirected definitions): straight to the final symbol
        for n, t in sorted(self.alternates.items()):
            if not re.fullmatch(r"__dao_[0-9A-F]{8}", t):
                continue
            r = self.resolve(int(t[6:], 16))
            if r[0] == "label":
                continue
            if r[0] == "error":
                self.unbound[r[1]].append("%s -> %s" % (n, t))
                continue
            if r[2]:
                # onto the inside of a source symbol: the references move onto it with the offset added
                del self.alternates[n]
                for src in self.undef_users.get(n, ()):
                    self.ops[src].append(("rebase", n, r[1], r[2]))
                continue
            if r[1] != n:
                self.alternates[n] = r[1]
            else:
                del self.alternates[n]

    # ---------------------------------------------------------------- output
    def alternate_flags(self, extra=()):
        """/ALTERNATENAME directives: ours and the given ones (name, target), each straight to its final symbol (link.exe
        does not follow one alternate name to another)."""

        def final(t):
            for _ in range(16):
                if t not in self.alternates:
                    return t
                t = self.alternates[t]
            raise SystemExit("exefill: an alternate-name cycle at %s" % t)

        pairs = dict(extra)
        pairs.update(self.alternates)
        return [
            "/ALTERNATENAME:%s=%s" % (n, final(t))
            for n, t in sorted(pairs.items())
            if final(t) != n
        ]

    def apply_patches(self):
        """The planned edits, object by object (objs2 is rewritten by every build: no edit outlives it)."""
        n = Counter()
        for serial, (src, ops) in enumerate(sorted(self.ops.items())):
            p = ObjPatch(self.ctx["objs2"] / (src + ".obj"))
            syms = p.symbols()
            by_name = defaultdict(list)
            for i, name, value, sec, typ, storage in syms:
                by_name[name].append((i, value, sec, typ, storage))
            for op in ops:
                kind = op[0]
                if kind == "alias":
                    _, name, sec, value = op
                    code = p.secs[sec - 1]["flags"] & SCN_CODE
                    p.add(name, sec, value, 0x20 if code else 0)
                elif kind == "redirect_ext":
                    _, name, target = op
                    new = None
                    for i, _value, sec, _typ, storage in by_name.get(name, []):
                        if sec > 0 and storage == 2:
                            if new is None:
                                new = p.add(target)
                            p.repoint(i, new)
                            # unique: two objects' copies of a redirected definition, or two definitions of one object
                            # redirected to one place, never clash
                            p.rename(
                                i,
                                "__daoold_%d_%d_%s"
                                % (
                                    serial,
                                    i,
                                    target[6:]
                                    if target.startswith("__dao_")
                                    else target,
                                ),
                            )
                            if p.secs[sec - 1]["flags"] & SCN_COMDAT:
                                p.strip_relocs(sec)
                elif kind == "redirect_static":
                    _, name, sec, value, lo, hi, a = op
                    hit = [
                        i
                        for i, v, s, t, st in by_name.get(name, [])
                        if s == sec and st == 3
                    ]
                    new = p.add(label(a + value - lo))
                    for i in hit:
                        p.repoint(i, new)
                    secsyms = {
                        i
                        for i, nm, v, s, t, st in syms
                        if s == sec
                        and st == 3
                        and v == 0
                        and nm == p.secs[sec - 1]["name"]
                    }
                    if secsyms:
                        p.retarget_range(secsyms, sec, lo, hi, p.add(label(a)))
                elif kind == "secrel":
                    _, name, at = op
                    new = p.add(label(at))
                    for i, _value, sec, _typ, _storage in by_name.get(name, []):
                        if sec > 0:
                            p.repoint(i, new)
                elif kind == "rebase":
                    _, old, anchor, d = op
                    for i, name, _value, sec, _typ, storage in p.symbols():
                        if name == old and sec == 0 and storage == 2:
                            p.rename(i, anchor)
                            p.repoint(i, i, delta=d)
                elif kind == "redirect_symbols":
                    for i, a in op[1]:
                        p.repoint(i, p.add(label(a)))
                elif kind == "retarget":
                    _, sec, lo, hi, a = op
                    secsyms = {
                        i
                        for i, nm, v, s, t, st in syms
                        if s == sec
                        and st == 3
                        and v == 0
                        and nm == p.secs[sec - 1]["name"]
                    }
                    p.retarget_range(secsyms, sec, lo, hi, p.add(label(a)))
                elif kind == "empty_slots":
                    p.empty_slots(op[1])
                elif kind == "strip":
                    p.strip_relocs(op[1])
                elif kind == "align16":
                    s = p.secs[op[1] - 1]
                    s["flags"] = (s["flags"] & ~0x00F00000) | ALIGN16
                    struct.pack_into("<I", p.data, s["h"] + 36, s["flags"])
                    p.changed = True
                elif kind == "rename_undef":
                    _, old, new = op
                    for i, _value, sec, _typ, storage in by_name.get(old, []):
                        if sec == 0 and storage == 2:
                            p.rename(i, new)
                n[kind] += 1
            if any(
                op[0]
                in (
                    "redirect_ext",
                    "strip",
                    "empty_slots",
                    "redirect_symbols",
                    "retarget",
                )
                for op in ops
            ):
                # an external only the dropped relocations named: the placeholder measure_link.prepare uses for the same
                # case (rewrite: externals left unreferenced by dropped copies), defined as 0 by the constants object
                used = {
                    idx
                    for k in range(1, p.nsec + 1)
                    for _pos, _va, idx, _t in p.relocs(k)
                }
                for i, name, value, sec, _typ, storage in p.symbols():
                    if (
                        storage == 2
                        and sec == 0
                        and not value
                        and i not in used
                        and name != "__dao_unreferenced"
                    ):
                        p.rename(i, "__dao_unreferenced")
                        n["externals left unreferenced"] += 1
                self.absolutes["__dao_unreferenced"] = 0
            p.save()
        self.stats.update({"patch: " + k: v for k, v in n.items()})

    def write_objects(self, outdir, extra_labels):
        """The live exe pieces as objects (up to 20,000 sections each): bytes, DIR32 at every base relocation, REL32 at
        every branch leaving the piece, a jmp where code falls off the piece's end, a label at every address something
        refers to (and the extra names: entry point, TLS and load-configuration directories)."""
        exe = self.exe
        outdir.mkdir(parents=True, exist_ok=True)
        for old in outdir.glob("exefill_*.obj"):
            old.unlink()
        extra = defaultdict(list)
        for name, a in extra_labels.items():
            extra[a].append(name)
        live = sorted(self.live, key=lambda p: (p["sec"] != ".tls", p["lo"]))
        paths, w, nsym = [], None, 0
        self.placed = {}
        for p in live:
            if w is None or len(w.sections) >= 20000:
                if w is not None:
                    paths.append(outdir / ("exefill_%02d.obj" % len(paths)))
                    nsym += w.write(paths[-1])
                w = Writer()
            lo, hi, sec = p["lo"], p["hi"], p["sec"]
            bias = 0 if sec in (".tls", ".CRT$XCT", ".CRT$XCV") else lo & 15
            if sec == ".bss":
                k = w.section(".bss", None, FLAGS[".bss"], size=bias + hi - lo)
            else:
                fill = b"\xcc" if sec == ".text" else b"\0"
                data = bytearray(fill * bias) + bytearray(exe.read(lo, hi - lo))
                if sec == ".text" and p["tail"]:
                    data += b"\xe9\0\0\0\0"
                k = w.section(sec, data, FLAGS[sec])
            relocs = w.sections[k - 1]["relocs"]
            for site in exe.sites_in(lo, hi):
                r = self.resolve(exe.relocs[site])
                if r[0] == "error":
                    continue
                name, d = (
                    (label(exe.relocs[site]), 0) if r[0] == "label" else (r[1], r[2])
                )
                struct.pack_into(
                    "<I", w.sections[k - 1]["data"], bias + site - lo, d & 0xFFFFFFFF
                )
                relocs.append((bias + site - lo, name, DIR32))
            for site, t in p["rel32"]:
                r = self.resolve(t)
                if r[0] == "error":
                    continue
                name, d = (label(t), 0) if r[0] == "label" else (r[1], r[2])
                struct.pack_into(
                    "<I", w.sections[k - 1]["data"], bias + site - lo, d & 0xFFFFFFFF
                )
                relocs.append((bias + site - lo, name, REL32))
            if sec == ".text" and p["tail"]:
                r = self.resolve(p["tail"])
                if r[0] != "error":
                    name, d = (label(p["tail"]), 0) if r[0] == "label" else (r[1], r[2])
                    off = bias + hi - lo + 1
                    struct.pack_into(
                        "<I", w.sections[k - 1]["data"], off, d & 0xFFFFFFFF
                    )
                    relocs.append((off, name, REL32))
            for a in sorted(p.get("labels", ())):
                typ = 0x20 if sec == ".text" else 0
                w.defs.append((label(a), k, bias + a - lo, typ))
                for n in extra.get(a, ()):
                    w.defs.append((n, k, bias + a - lo, typ))
            self.placed[p["id"]] = (lo, hi, sec, bias)
        if w is not None and w.sections:
            paths.append(outdir / ("exefill_%02d.obj" % len(paths)))
            nsym += w.write(paths[-1])
        self.stats["exe-filled objects"] = len(paths)
        self.stats["exe-filled symbols"] = nsym
        return paths

    # ---------------------------------------------------------------- report
    def coverage(self):
        """Bytes and function counts from source vs from the exe per section, and the exe-filled ranges by owner."""
        exe, tab = self.exe, self.table
        subs = L.daodb.subsystems()
        fstarts = sorted(a for a, r in tab.items() if r["kind"] == "function")
        out = dict(sections={}, functions={}, exe_filled=[])
        for sname, s in exe.sections.items():
            if sname not in (".text", ".rdata", ".data", ".tls"):
                continue
            c = Counter()
            for lo, hi, _pay in self.source.overlap(s["lo"], s["hi"]):
                c["source"] += min(hi, s["hi"]) - max(lo, s["lo"])
            for lo, hi, _what in self.linker.overlap(s["lo"], s["hi"]):
                c["linker-made"] += min(hi, s["hi"]) - max(lo, s["lo"])
            for lo, hi, p in self.pieces.overlap(s["lo"], s["hi"]):
                c[
                    "exe-filled (needed)"
                    if p["live"]
                    else "exe-filled (not needed: nothing refers to it)"
                ] += hi - lo
            c["total"] = s["hi"] - s["lo"]
            out["sections"][sname] = dict(c)
        fc = Counter()
        for a in fstarts:
            if not exe.sections[".text"]["lo"] <= a < exe.sections[".text"]["hi"]:
                continue
            if self.source.find(a):
                fc["source"] += 1
            else:
                p = self.pieces.find(a)
                fc[
                    "exe-filled (needed)"
                    if p and p[2]["live"]
                    else "exe-filled (not needed)"
                ] += 1
        out["functions"] = dict(fc)
        for p in sorted(self.live, key=lambda p: p["lo"]):
            owners = Counter()
            names = []
            k = bisect.bisect_left(fstarts, p["lo"])
            while k < len(fstarts) and fstarts[k] < p["hi"]:
                r = tab[fstarts[k]]
                owners[subs.get(r["id"], ("unknown",))[0]] += 1
                if len(names) < 6:
                    names.append(r["name"] or "FUN_%08X" % fstarts[k])
                k += 1
            if not owners:
                r = tab.get(p["lo"])
                owners[subs.get(r["id"], ("unknown",))[0] if r else "unnamed"] += 1
                names = [r["name"]] if r and r["name"] else []
            out["exe_filled"].append(
                dict(
                    address="0x%08X" % p["lo"],
                    size=p["hi"] - p["lo"],
                    section=p["sec"],
                    owner=", ".join("%s %d" % kv for kv in owners.most_common(3)),
                    functions=names,
                    redirected=self.redirected.get(p["lo"]),
                )
            )
        out["redirected"] = {
            "0x%08X" % a: w for a, w in sorted(self.redirected.items())
        }
        # deliberate fallbacks: definitions of ours the build does not use, the exe's object at that address instead,
        # by reason (each is a source fix to make: the right type, size, alignment, one definition, the right bytes)
        reasons = defaultdict(list)
        for a, w in sorted(self.redirected.items()):
            m = re.search(r"\(([^()]*)\)\s*$", w)
            why = m.group(1) if m else w
            why = (
                re.sub(r"^differs: .+", "its bytes differ from the exe's", why)
                or "its bytes differ from the exe's"
            )
            reasons[why.split(":")[0][:80]].append("0x%08X %s" % (a, w[:120]))
        out["fallbacks_to_exe"] = {
            k: dict(count=len(v), items=v[:300])
            for k, v in sorted(reasons.items(), key=lambda kv: -len(kv[1]))
        }
        out["fallbacks_library_members"] = [
            dict(m, path=str(m["path"])) for m in self.members
        ]
        out["source_claims_dropped"] = self.dropped[:500]
        out["source_claims_dropped_count"] = len(self.dropped)
        return out


def load_measurements():
    """The measuring link's comparison, code_coverage's pairs, data_compare's items and inferred names."""
    root = L.ROOT
    paths = dict(
        compare=L.LINK / "plain" / "compare.json",
        pairs=root / "build" / "exe" / "code_pairs.jsonl",
        items=L.LINK / "data" / "items.json",
        inferred=L.LINK / "data" / "inferred_names.json",
    )
    missing = [str(p) for p in paths.values() if not p.exists()]
    if missing:
        raise SystemExit(
            "exefill: measurements missing (run tools/custom_exe.py extract): %s"
            % missing
        )
    manifest = L.LINK / "plain" / "manifest.json"
    stale = [
        str(p) for p in paths.values() if p.stat().st_mtime < manifest.stat().st_mtime
    ]
    if stale:
        raise SystemExit(
            "exefill: measurements older than the objects (run tools/custom_exe.py extract): %s"
            % stale
        )
    pairs = [
        json.loads(line)
        for line in paths["pairs"].read_text(encoding="utf-8").splitlines()
        if line.strip()
    ]
    return (
        json.loads(paths["compare"].read_text(encoding="utf-8")),
        pairs,
        json.loads(paths["items"].read_text(encoding="utf-8")),
        {
            n: int(a, 16)
            for n, a in json.loads(
                paths["inferred"].read_text(encoding="utf-8")
            ).items()
        },
    )
