"""Data measurement: how much of the exe's .rdata and .data our plain objects reproduce byte for byte.

Part 1 (our objects). Every data section of every plain object (build/link/plain/objs: string literals, __real/__xmm
constants, vftables, RTTI, EH and throw tables, initialized globals and statics, .bss, .CRT$X* initializer tables) is
placed at an exe address and compared with the exe's bytes:
  - placement: a section's base follows from any symbol it defines whose exe address is known. Known addresses, in
    order: the object's annotated functions (manifest results), the object's learned bindings (what its matched code
    proves), the learned bindings of all objects (majority, for external and COMDAT names), measure_link's data binding
    (bind_data: unique address-library names) and the address library's vftables (linklib.vftable_map).
  - the absolute references of every per-file matched function (string and float literals, statics: the checker
    verifies literals by content and does not record them) are learned from the exe's bytes at the function.
  - relocations are compared by target: the exe dword must be the exe address of the same symbol (plus the addend),
    in the same kind of section (code or data) as the symbol's own. A target with no known address is learned from a
    section that is otherwise identical (non-relocated bytes equal, every known relocation equal) when every such
    section agrees (matched code outranks data); this repeats to a fixed point, so a vftable bound by code proves its
    COL, the COL its type descriptor and hierarchy, and so on. Relocations: proven (target known from code or the
    address library), inferred (learned from data, consistent everywhere), mismatch, unresolved/contested.
  - a symbol of a non-COMDAT section that has its own exe address is compared there (and counted when that is not
    where the section's layout puts it); a .CRT$X* initializer slot is placed where the exe holds the same pointers.
  - each symbol's extent: from its offset to the next symbol in its section (the first symbol also owns the bytes
    before it, e.g. a vftable's COL slot), the section's size for the last. COMDAT copies count once; the category
    table counts an exe place once (functions the original folded share their tables).
  Status per symbol: identical | differs | unresolved (bytes equal, a relocation target unknown or contested) |
  unbound (no exe address).
Part 2 (the exe). Every byte of .rdata and .data gets a kind (PE directories, RTTI from the type descriptors, vftables
after their COL slot, EH FuncInfo trees, throw info, CRT initializer tables, strings, ours, zero) and an owner (ours
identical / differs / unresolved; a global our matched code references that no object or library defines; else the
subsystem of the code that references it through a base relocation: CRT, prebuilt library, compiler/linker, engine;
else unknown). Coverage = bytes our objects reproduce identically / section bytes.

Outputs build/link/data/{items.json, summary.json, inventory.json, defined_nowhere.json}; prints the tables.
usage: python tools/link/data_compare.py [--jobs 12] [--only REGEX] [--list N]
"""

import argparse
import bisect
import json
import re
import struct
import sys
import time
from collections import Counter, defaultdict
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import linklib as L  # noqa: E402
import measure_link as M  # noqa: E402
from coff import Coff, Pe  # noqa: E402  (tools/, on the path through linklib)

OUT = L.LINK / "data"
DIR32, DIR32NB, REL32 = 0x06, 0x07, 0x14
PADBYTE, CALLOP, JMPOP = bytes([0xCC]), bytes([0xE8]), bytes([0xE9])
SKIP_FLAGS = 0x200 | 0x800  # LNK_INFO (.drectve, .sxdata), LNK_REMOVE (.debug$*)


# ----------------------------------------------------------------------------------------------- categories


def category(name, secname, bss):
    """What a data symbol is, from its name (and section)."""
    if secname.startswith(".CRT$X"):
        return "CRT initializer table"
    if name.startswith("??_C@_0"):
        return "string"
    if name.startswith("??_C@_1"):
        return "wide string"
    if name.startswith(("__real@", "__xmm@")):
        return "float constant"
    if name.startswith("??_7"):
        return "vftable"
    if name.startswith("??_8"):
        return "vbtable"
    for k, v in (
        ("??_R0", "RTTI type descriptor"),
        ("??_R1", "RTTI base class descriptor"),
        ("??_R2", "RTTI base class array"),
        ("??_R3", "RTTI hierarchy descriptor"),
        ("??_R4", "RTTI complete object locator"),
    ):
        if name.startswith(k):
            return v
    if (
        name.startswith(
            ("__ehfuncinfo$", "__unwindtable$", "__tryblocktable$", "__catchsym$")
        )
        or secname == ".xdata$x"
        and not name.startswith(("__TI", "__CTA", "__CT"))
    ):
        return "EH table"
    if name.startswith(("__TI", "__CTA", "__CT")):
        return "throw info"
    if re.match(r"\?\$S\d+@", name) or "$S" in name and bss:
        return "static guard (bss)"
    if bss:
        return "global/static (bss)"
    return "initialized global/static"


# ----------------------------------------------------------------------------------------------- object reading


def _extract(args):
    """One object: its data sections (bytes, relocations by target key, symbols) and its code sections' symbols."""
    src, path = args
    try:
        c = Coff(path)
        osyms = L.object_symbols(path)
    except Exception as e:  # noqa: BLE001
        return src, None, None, None, str(e)
    secs = c.sections
    comdat_name, static_name = {}, {}
    for s in (
        c.symbols.values()
    ):  # a COMDAT is named by its first external, else its first named static
        k = s["section"]
        if k > 0 and secs[k]["flags"] & 0x1000 and not _is_secsym(s, secs):
            if s["storage"] == 2:
                comdat_name.setdefault(k, s["name"])
            elif not s["name"].startswith(
                "$"
            ):  # $LN labels repeat in every function: not a name
                static_name.setdefault(k, s["name"])
    for k, n in static_name.items():
        comdat_name.setdefault(k, n)

    def seckey(k):
        if secs[k]["flags"] & 0x1000 and k in comdat_name:
            return ("C", comdat_name[k])
        return ("S", src, k)

    def target(idx):
        s = c.symbols.get(idx)
        if s is None:
            return ("?", "")
        if s["section"] > 0:
            return (
                "D",
                seckey(s["section"]),
                s["value"],
                s["name"] if s["storage"] == 2 else None,
            )
        if s["section"] == 0 and s["storage"] in (2, 105):
            w = s.get("weak_default")
            wn = c.symbols[w]["name"] if w is not None and w in c.symbols else None
            return ("N", s["name"], wn)
        return ("?", s["name"])

    data, code = [], []
    for sec in secs[1:]:
        f = sec["flags"]
        if f & SKIP_FLAGS or sec["name"].startswith((".debug", ".drectve")):
            continue
        syms = [
            (s["name"], s["value"], s["storage"])
            for s in c.section_symbols(sec["index"])
            if not _is_secsym(s, secs)
        ]
        key = seckey(sec["index"])
        if f & 0x20:
            # absolute references from code (string and float literals, statics): learned where the code matched
            rel = [
                (off, typ, target(idx), struct.unpack_from("<I", sec["data"], off)[0])
                for off, idx, typ in sec["relocs"]
                if typ == DIR32 and off + 4 <= len(sec["data"])
            ]
            code.append((key, syms, rel))
            continue
        if not f & 0xC0:
            continue
        rel = []
        for off, idx, typ in sec["relocs"]:
            addend = (
                struct.unpack_from("<I", sec["data"], off)[0]
                if off + 4 <= len(sec["data"])
                else 0
            )
            rel.append((off, typ, target(idx), addend))
        data.append(
            dict(
                key=key,
                src=src,
                idx=sec["index"],
                sec=sec["name"],
                flags=f,
                bss=bool(f & 0x80),
                comdat=bool(f & 0x1000),
                data=sec["data"],
                relocs=rel,
                syms=syms,
            )
        )
    # common symbols: uninitialized globals the linker places in .bss
    data.extend(
        dict(
            key=("C", s["name"]),
            src=src,
            idx=0,
            sec=".bss(common)",
            flags=0x80,
            bss=True,
            comdat=True,
            data=bytes(s["value"]),
            relocs=[],
            syms=[(s["name"], 0, 2)],
        )
        for s in c.symbols.values()
        if s["storage"] == 2 and s["section"] == 0 and s["value"]
    )
    return src, data, code, osyms, None


def _is_secsym(s, secs):
    return (
        s["storage"] == 3
        and s["value"] == 0
        and s["section"] > 0
        and s["name"] == secs[s["section"]]["name"]
    )


# ----------------------------------------------------------------------------------------------- comparison


class Space:
    """Bindings (name -> exe address, with their source), section bases, and the exe."""

    def __init__(self, pe):
        self.pe = pe
        self.base_addr = pe.base
        self.name = {}  # global name -> (address, how)
        self.local = {}  # (src, name) -> (address, how): statics of non-COMDAT sections
        self.base = {}  # seckey -> (address, how)
        self.defsite = {}  # external name -> (seckey, value)
        self.section_syms = defaultdict(list)  # seckey -> [(name, value, storage)]
        self.contested = set()  # keys learned two ways
        self.seckind = {}  # seckey -> 'code' | 'data'
        self.layout_conflicts = Counter()
        self.copies = None  # code_coverage.CopyMap, when the code pairs exist
        self._same = {}
        self._starts = None

    def in_image(self, a):
        return self.pe.section_of(a) is not None

    def addr_of_name(self, name, weak=None):
        if name in self.name:
            return self.name[name]
        d = self.defsite.get(name)
        if d and d[0] in self.base:
            b, how = self.base[d[0]]
            return b + d[1], how
        if weak:
            return self.addr_of_name(weak)
        return None

    def resolve(self, t):
        """(address, how) of a relocation target, or None."""
        if t[0] == "D":
            _, key, value, ext = t
            if key in self.base:
                b, how = self.base[key]
                return b + value, how
            if ext:
                return self.addr_of_name(ext)
            return None
        if t[0] == "N":
            return self.addr_of_name(t[1], t[2])
        return None

    def infer_key(self, t, addr):
        """(key, value) to learn from an exe dword for an unresolved target."""
        if t[0] == "D":
            return ("base", t[1]), addr - t[2]
        if t[0] == "N":
            d = self.defsite.get(t[1])
            if d:
                return ("base", d[0]), addr - d[1]
            return ("name", t[1]), addr
        return None, None

    def kind_ok(self, t, addr):
        """Whether an address is in the kind of section (code or data) the target's own section is."""
        key = (
            t[1]
            if t[0] == "D"
            else self.defsite.get(t[1], (None,))[0]
            if t[0] == "N"
            else None
        )
        want = self.seckind.get(key)
        sec = self.pe.section_of(addr)
        if sec is None:
            return False
        return want is None or (sec == ".text") == (want == "code")

    def same_code(self, a, b):
        """Whether two exe addresses hold the same function body (an identical-code fold the original linker made: a vftable
        slot points at the one it kept, ours at another with the same bytes)."""
        if (
            a == b
            or self.pe.section_of(a) != ".text"
            or self.pe.section_of(b) != ".text"
        ):
            return False
        key = (min(a, b), max(a, b))
        if key not in self._same:
            self._same[key] = self._same_code(a, b)
        return self._same[key]

    def _same_code(self, a, b):
        if self._starts is None:
            tab = L.daodb.table()
            self._starts = sorted(
                ad for ad, r in tab.items() if r["kind"] == "function"
            )
        ends = []
        for x in (a, b):
            i = bisect.bisect_right(self._starts, x)
            if i == 0 or self._starts[i - 1] != x or i >= len(self._starts):
                return False
            ends.append(self._starts[i] - x)
        n = ends[0]
        if n != ends[1] or n > 64:
            return False
        try:
            ba, bb = (
                self.pe.read(a, n).rstrip(PADBYTE),
                self.pe.read(b, n).rstrip(PADBYTE),
            )
        except ValueError:
            return False
        return ba == bb and len(ba) > 0 and CALLOP not in ba and JMPOP not in ba

    def derive_bases(self):
        """Section bases from the symbols they define. Returns the number of new bases."""
        new = 0
        for key, syms in self.section_syms.items():
            if key in self.base:
                continue
            cands = Counter()
            hows = {}
            for name, value, storage in syms:
                hit = (
                    self.local.get((key[1], name))
                    if key[0] == "S" and storage != 2
                    else None
                )
                if hit is None and (storage == 2 or key[0] == "C"):
                    hit = self.name.get(name)
                if hit:
                    cands[hit[0] - value] += 1
                    hows.setdefault(hit[0] - value, hit[1])
            if cands:
                b, n = cands.most_common(1)[0]
                if len(cands) > 1:
                    self.layout_conflicts[key] = len(cands)
                self.base[key] = (b, hows[b])
                new += 1
        return new


def is_empty_literal(t):
    """1 for the empty narrow string literal, 2 for the empty wide one, else 0: their mangled names carry the length."""
    name = t[1] if t[0] == "N" else t[3] if t[0] == "D" else None
    return (
        (1 if name.startswith("??_C@_00") else 2 if name.startswith("??_C@_11") else 0)
        if name
        else 0
    )


def empty_string_at(pe, a, wide):
    """Whether the exe holds an empty string (a NUL, or a wide NUL) at address a in a read-only section."""
    if pe.section_of(a) != ".rdata":
        return False
    try:
        return pe.read(a, 2 if wide else 1) == bytes(2 if wide else 1)
    except ValueError:
        return False


def retarget_eh(sp, units, pe):
    """A function of ours the exe holds in several copies, one of them with its bytes (code_coverage's CopyMap), but whose
    learned address is another copy: its EH tables are the identical copy's, not the learned one's. The tables are found
    from that copy's FuncInfo (its handler stub) by walking our tables' relocations over the exe's pointers; the sections
    of the tables, funclets and catch blocks (and the names they define) then bind there. Returns the number of
    functions moved."""
    import code_coverage as CC

    unit_of = {u["key"]: u for u in units}
    root_of = "__ehfuncinfo$"
    moved, why = 0, Counter()
    for fname, members in sp.copies.by_name.items():
        rootkey = ("C", root_of + fname)
        if rootkey not in unit_of:
            why["no table"] += 1
            continue
        fi = {
            c: f
            for c, f in ((c, CC.eh_funcinfo(pe.read, c)) for c in sorted(members))
            if f
        }
        if not fi:
            why["no funcinfo"] += 1
            continue
        cur = sp.name.get(root_of + fname)
        learned = sp.name.get(fname)
        if cur and cur[0] in fi.values() and (not learned or learned[0] in members):
            why["already"] += 1
            continue
        copy = sp.copies.chosen(fi)
        roff = next(
            (v for n, v, _ in unit_of[rootkey]["syms"] if n == root_of + fname), 0
        )
        base = {
            rootkey: fi[copy] - roff,
            ("C", fname): copy,
        }  # section key -> exe address of its start
        todo, ok = [rootkey], True
        while todo and ok:
            key = todo.pop()
            for off, typ, t, addend in unit_of[key]["relocs"]:
                if typ != DIR32 or t[0] != "D" or t[1][0] != "C":
                    continue
                tk, toff = t[1], t[2]
                if not (
                    tk[1] == fname or (tk[1].startswith("__") and "$" + fname in tk[1])
                ):
                    continue
                try:
                    ev = struct.unpack("<I", pe.read(base[key] + off, 4))[0]
                except ValueError:
                    ok = False
                    break
                addr = (ev - addend - toff) & 0xFFFFFFFF
                if tk in base:
                    ok = base[tk] == addr
                    if not ok:
                        break
                else:
                    base[tk] = addr
                    if tk in unit_of:
                        todo.append(tk)
        why["walked ok" if ok else "walk failed"] += 1
        if ok:
            for k, b in base.items():
                sp.base[k] = (b, "another exe copy of the function")
                for n, v, _ in sp.section_syms.get(k, ()):
                    sp.name[n] = (b + v, "another exe copy of the function")
            moved += 1
    print("[data] EH retarget: %s" % dict(why), flush=True)
    return moved


def compare_unit(sp, u, base):
    """Compare one data section placed at base. Returns dict(diffs=[offsets of differing non-relocated bytes],
    relocs=[(off, status, how, exe value, expected, target)], inferred=[(key, value)], exe=bytes)."""
    d = u["data"]
    try:
        exe = sp.pe.read(base, len(d)) if d else b""
    except ValueError:
        return dict(
            diffs=list(range(len(d))), relocs=[], inferred=[], exe=b"", outside=True
        )
    mask = bytearray(len(d))
    relocs, inferred, inferred_at = [], [], []
    for off, typ, t, addend in u["relocs"]:
        w = 4 if typ in (DIR32, DIR32NB, REL32) else 2 if typ == 0x0A else 4
        mask[off : off + w] = b"\1" * min(w, len(d) - off)
        if typ not in (DIR32, DIR32NB, REL32) or off + 4 > len(exe):
            relocs.append((off, "other type", None, None, None, t))
            continue
        ev = struct.unpack_from("<I", exe, off)[0]
        r = sp.resolve(t)
        if typ == DIR32:
            implied = (ev - addend) & 0xFFFFFFFF
        elif typ == DIR32NB:
            implied = (ev - addend + sp.base_addr) & 0xFFFFFFFF
        else:
            implied = (ev - addend + base + off + 4) & 0xFFFFFFFF
        if (
            typ == DIR32
            and is_empty_literal(t)
            and empty_string_at(sp.pe, implied, is_empty_literal(t) == 2)
        ):
            # an empty string literal: string pooling gives each object its own empty string, and the exe's pointers go
            # to whichever pooled copy it kept; ours comes from source, so any empty string at the target matches
            relocs.append((off, "match", "empty string literal", ev, implied, t))
            continue
        if r is None:
            k, v = sp.infer_key(t, implied)
            if k is not None and k in sp.contested:
                relocs.append((off, "contested", None, ev, None, t))
            elif k is not None and sp.kind_ok(t, implied):
                relocs.append((off, "unresolved", None, ev, None, t))
                inferred.append((k, v))
                inferred_at.append((off, k, v))
            else:
                relocs.append(
                    (
                        off,
                        "mismatch",
                        "not in the image"
                        if not sp.in_image(implied)
                        else "in the wrong kind of section",
                        ev,
                        None,
                        t,
                    )
                )
            continue
        a, how = r
        status = (
            "match"
            if a == implied
            or sp.same_code(a, implied)
            or (sp.copies and sp.copies.equivalent(a, implied))
            else "mismatch"
        )
        relocs.append((off, status, how, ev, a, t))
    diffs = [i for i in range(len(d)) if not mask[i] and d[i] != exe[i]]
    return dict(
        diffs=diffs,
        relocs=relocs,
        inferred=inferred,
        inferred_at=inferred_at,
        exe=exe,
        outside=False,
    )


def _symbol_inferences(sp, u):
    """(key, value) learned from the symbols of a non-COMDAT section that have an exe address of their own and compare
    clean over their own bytes (bytes equal, every relocation either matching or unresolved and unambiguous)."""
    out = []
    syms = sorted(u["syms"], key=lambda s: s[1])
    for i, (n, v, st) in enumerate(syms):
        own = sp.local.get((u["src"], n)) if st != 2 else sp.name.get(n)
        if not own:
            continue
        lo = 0 if i == 0 else v
        nxt = next((s[1] for s in syms[i + 1 :] if s[1] > v), len(u["data"]))
        if i + 1 < len(syms) and syms[i + 1][1] == v:
            nxt = v
        hi = max(lo, nxt)
        r = compare_unit(sp, u, own[0] - v)
        if r["outside"] or any(lo <= o < hi for o in r["diffs"]):
            continue
        rel = [x for x in r["relocs"] if lo <= x[0] < hi]
        if any(x[1] in ("mismatch", "contested", "other type") for x in rel):
            continue
        out += [(k, val) for off, k, val in r["inferred_at"] if lo <= off < hi]
    return out


def tname(t):
    if t[0] == "D":
        return t[3] or "%s+%d" % (t[1][1] if t[1][0] == "C" else t[1][2], t[2])
    return t[1]


# ----------------------------------------------------------------------------------------------- part 1


def load_objects(srcs, jobs):
    objdir = L.LINK / "plain" / "objs"
    out = {}
    with ProcessPoolExecutor(jobs) as ex:
        for src, data, code, osyms, err in ex.map(
            _extract, [(s, str(objdir / (s + ".obj"))) for s in srcs], chunksize=16
        ):
            out[src] = (data, code, osyms, err)
    return out


def measure_objects(a):
    t0 = time.time()
    plain = M.load_manifest("plain")
    srcs = sorted(
        s
        for s, r in plain.items()
        if r.get("ok")
        and (not a.only or re.search(a.only, s))
        and (L.LINK / "plain" / "objs" / (s + ".obj")).exists()
    )
    objs = load_objects(srcs, a.jobs)
    print("[data] %d objects read (%d s)" % (len(objs), time.time() - t0), flush=True)
    pe = Pe(L.daodb.EXE)
    sp = Space(pe)
    import code_coverage as CC

    sp.copies = CC.copy_map()  # the exe's copies of one function (its code pairs): a pointer into any of them matches

    # sections, definitions, COMDAT copies
    units, seen, copies, code_units = [], {}, Counter(), []
    variants = defaultdict(set)
    static_nc = (
        set()
    )  # (src, name) of statics in non-COMDAT sections: bindings stay per object
    for src in srcs:
        data, code, osyms, err = objs[src]
        if data is None:
            continue
        for key, syms, rel in code:
            if key[0] == "C" and key in sp.section_syms:
                continue
            sp.section_syms[key] = syms
            sp.seckind[key] = "code"
            code_units.append((src, key, syms, rel))
            for n, v, st in syms:
                if st == 2:
                    sp.defsite.setdefault(n, (key, v))
                elif key[0] == "S":
                    static_nc.add((src, n))
        for u in data:
            key = u["key"]
            sig = (u["data"], tuple((o, ty, _sig(t)) for o, ty, t, _ in u["relocs"]))
            if key[0] == "C" and key in seen:
                copies[key] += 1
                if sig != seen[key]:
                    variants[key].add(src)
                continue
            seen[key] = sig
            units.append(u)
            sp.section_syms[key] = u["syms"]
            sp.seckind[key] = "data"
            for n, v, st in u["syms"]:
                if st == 2:
                    sp.defsite.setdefault(n, (key, v))
                elif key[0] == "S":
                    static_nc.add((src, n))

    # proven bindings: annotated, learned (own object first, then majority), bind_data, address-library vftables
    funcs = M.annotated_functions(plain)
    annotated_by_src, at_addr = {}, {}
    for src, addr, sym, _r in funcs:
        annotated_by_src.setdefault(src, {})[sym] = "0x%08X" % addr
        at_addr.setdefault(addr, sym)
    votes = defaultdict(Counter)
    for src in srcs:
        for n, ad in annotated_by_src.get(src, {}).items():
            if (src, n) in static_nc:
                sp.local[(src, n)] = (int(ad, 16), "annotated")
            else:
                votes[n][(int(ad, 16), "annotated")] += 1000
        for r in plain[src].get("results") or []:
            for n, ad in (r.get("learned") or {}).items():
                if (src, n) in static_nc:
                    sp.local.setdefault((src, n), (int(ad, 16), "learned"))
                else:
                    votes[n][(int(ad, 16), "learned")] += 1
    learned_conflicts = 0
    for n, c in votes.items():
        by_addr = Counter()
        for (ad, _how), k in c.items():
            by_addr[ad] += k
        if len(by_addr) > 1:
            learned_conflicts += 1
        best = by_addr.most_common(1)[0][0]
        how = "annotated" if (best, "annotated") in c else "learned"
        sp.name[n] = (best, how)
    libs, syslibs, _ = L.libraries()
    libsyms = L.library_symbols(libs, syslibs)
    syms = {s: objs[s][2] for s in srcs if objs[s][2] is not None}
    ann_copy = {k: dict(v) for k, v in annotated_by_src.items()}
    for n, ad in M.bind_data(syms, ann_copy, libsyms, at_addr).items():
        sp.name.setdefault(n, (int(ad, 16), "address library global"))
    all_def = {n for o in syms.values() for n in o.defined}
    vft, _ = L.vftable_map({n for n in all_def if n.startswith("??_7")})
    for n, ad in vft.items():
        sp.name.setdefault(n, (int(ad, 16), "address library vftable"))
    # dynamic initializers code_coverage pairs as identical (the previous run's pairs): their exe address is proven by the
    # pairing, so their references (string and vftable literals) are learned from the exe's bytes like a matched function's
    init_names = set()
    pairs_file = L.LINK.parent / "exe" / "code_pairs.jsonl"
    if pairs_file.exists():
        at = defaultdict(set)
        for line in pairs_file.read_text(encoding="utf-8").splitlines():
            if '"initializer / atexit"' not in line:
                continue
            r = json.loads(line)
            if r.get("status") == "identical":
                for n in r["names"]:
                    at[n].add(int(r["exe"], 16))
        for n, ads in at.items():
            if len(ads) == 1:
                init_names.add(n)
                sp.name.setdefault(n, (next(iter(ads)), "code pair"))
    proven_names = len(sp.name)
    if sp.copies:
        print(
            "[data] %d EH table families moved onto the copy of their function that is ours"
            % retarget_eh(sp, units, pe),
            flush=True,
        )
    # code sections whose function matched per file: their absolute references are proven by the exe's bytes
    matched = {
        (src, r["symbol"])
        for src, addr, sym, r in funcs
        if r.get("match") or r.get("byte_diffs") == 0
    }
    code_units = [
        (key, rel)
        for src, key, syms, rel in code_units
        if rel and any((src, n) in matched or n in init_names for n, v, st in syms)
    ]
    print(
        "[data] %d data sections (%d COMDAT copies folded, %d with differing copies); %d names bound before data "
        "(%d learned names voted two ways)"
        % (
            len(units),
            sum(copies.values()),
            len(variants),
            proven_names,
            learned_conflicts,
        ),
        flush=True,
    )

    # fixed point: place, compare, learn from clean sections
    rounds = 0
    while True:
        rounds += 1
        sp.derive_bases()
        cands, code_cands = defaultdict(set), defaultdict(set)
        for key, rel in code_units:
            b = sp.base.get(key)
            if b is None:
                continue
            for off, _typ, t, addend in rel:
                if sp.resolve(t) is not None:
                    continue
                try:
                    ev = struct.unpack("<I", pe.read(b[0] + off, 4))[0]
                except ValueError:
                    continue
                k, v = sp.infer_key(t, (ev - addend) & 0xFFFFFFFF)
                if (
                    k is not None
                    and k not in sp.contested
                    and sp.kind_ok(t, (ev - addend) & 0xFFFFFFFF)
                ):
                    code_cands[k].add(v)
        for u in units:
            b = sp.base.get(u["key"])
            if b is None:
                continue
            r = compare_unit(sp, u, b[0])
            if (
                r["outside"]
                or r["diffs"]
                or any(x[1] in ("mismatch", "contested") for x in r["relocs"])
            ):
                # a section that is not clean as a whole (its layout differs from the exe's, a neighbour differs): the
                # symbols with an exe address of their own that are clean in themselves still prove their pointers
                if u["key"][0] == "S":
                    for k, v in _symbol_inferences(sp, u):
                        cands[k].add(v)
                continue
            for k, v in r["inferred"]:
                cands[k].add(v)
        new = 0
        from_code = set(code_cands)
        cands.update(
            code_cands
        )  # matched code outranks data: a data guess never contests it
        for k, vs in cands.items():
            if len(vs) > 1:
                sp.contested.add(k)
                continue
            v = next(iter(vs))
            how = "matched code" if k in from_code else "inferred"
            if k[0] == "base" and k[1] not in sp.base:
                sp.base[k[1]] = (v, how)
                new += 1
            elif k[0] == "name" and k[1] not in sp.name:
                sp.name[k[1]] = (v, how)
                new += 1
        print(
            "[data] round %d: %d targets learned from data" % (rounds, new), flush=True
        )
        if not new or rounds > 40:
            break
    sp.derive_bases()
    # initializer tables (.CRT$XC*): nothing names a slot; place one where the exe holds the same function pointers
    rd = next(x for x in pe.sections if x[0] == ".rdata")
    rbytes = pe.read(pe.base + rd[1], rd[2])
    for u in units:
        if not u["sec"].startswith(".CRT$X") or u["key"] in sp.base or not u["relocs"]:
            continue
        want = bytearray(u["data"])
        ok = True
        for off, typ, t, addend in u["relocs"]:
            r = sp.resolve(t)
            if r is None or typ != DIR32:
                ok = False
                break
            struct.pack_into("<I", want, off, (r[0] + addend) & 0xFFFFFFFF)
        hits = (
            [
                m.start()
                for m in re.finditer(re.escape(bytes(want)), rbytes)
                if m.start() % 4 == 0
            ]
            if ok
            else []
        )
        if len(hits) == 1:
            sp.base[u["key"]] = (
                pe.base + rd[1] + hits[0],
                "content (initializer slot)",
            )

    # final: per symbol
    items, placed = [], []
    rev = defaultdict(list)
    for n, (ad, _) in sp.name.items():
        rev[ad].append(n)
    tab = L.daodb.table()
    layout_moved = 0
    for u in units:
        b = sp.base.get(u["key"])
        syms = sorted(u["syms"], key=lambda s: s[1])
        if not syms:
            syms = [(("%s#%d" % (u["sec"], u["idx"])), 0, 3)]
        r0 = compare_unit(sp, u, b[0]) if b else None
        bounds = []
        for i, (n, v, st) in enumerate(syms):
            lo = 0 if i == 0 else v
            nxt = next((s[1] for s in syms[i + 1 :] if s[1] > v), len(u["data"]))
            if i + 1 < len(syms) and syms[i + 1][1] == v:
                nxt = v  # an alias at the same offset: the last name owns the bytes
            bounds.append((n, st, lo, max(lo, nxt), v))
        for n, st, lo, hi_init, v in bounds:
            hi = hi_init
            cat = category(n, u["sec"], u["bss"])
            it = dict(
                name=n,
                obj=u["src"],
                section=u["sec"],
                idx=u["idx"],
                offset=lo,
                value=v,
                category=cat,
                size=hi - lo,
                external=st == 2,
                copies=1 + copies.get(u["key"], 0),
                copies_differ=len(variants.get(u["key"], ())),
            )
            r, bb = r0, b
            # direct: the symbol's own address is proven (a COMDAT is placed by its own name); otherwise only its
            # section's layout places it, next to a neighbour that is
            it["direct"] = u["key"][0] == "C"
            if u["key"][0] == "S":
                # a symbol of a non-COMDAT section with its own exe address: compared there; the section's layout
                # (the order and padding of the unit's globals) differs from the exe's when that is not base + offset
                own = sp.local.get((u["src"], n)) if st != 2 else sp.name.get(n)
                it["direct"] = bool(own)
                if own and (b is None or own[0] != b[0] + v):
                    bb = (own[0] - v, own[1])
                    r = compare_unit(sp, u, bb[0])
                    if b is not None:
                        it["layout"] = (
                            "section layout differs: the exe has it at %+d from our place"
                            % (own[0] - b[0] - v)
                        )
                        layout_moved += 1
            if r is None:
                it.update(status="unbound")
                items.append(it)
                continue
            b2 = bb
            addr = b2[0] + lo
            it.update(address="0x%08X" % addr, placed_by=b2[1])
            if r["outside"]:
                it.update(status="differs", first="outside the exe image")
                items.append(it)
                continue
            dif = [o for o in r["diffs"] if lo <= o < hi]
            if dif and not u["bss"]:
                # the extent runs to the next symbol or the section's end, so it can include the compiler's alignment
                # padding (zeros) where the exe has its next object: when every difference lies in that trailing zero run
                # (shorter than the section's alignment), the symbol ends before it
                tz = len(u["data"][lo:hi]) - len(u["data"][lo:hi].rstrip(b"\x00"))
                pad = min(tz, max(0, (1 << max(0, (u["flags"] >> 20 & 0xF) - 1)) - 1))
                if pad and all(o >= hi - pad for o in dif):
                    hi -= pad
                    dif = []
                    it["size"] = hi - lo
                    it["trimmed_padding"] = pad
            rel = [x for x in r["relocs"] if lo <= x[0] < hi]
            bad = [x for x in rel if x[1] in ("mismatch", "other type")]
            unres = [x for x in rel if x[1] in ("unresolved", "contested")]
            it["relocs"] = dict(
                Counter(
                    "proven"
                    if x[1] == "match" and x[2] != "inferred"
                    else "inferred"
                    if x[1] == "match"
                    else x[1]
                    for x in rel
                )
            )
            if dif or bad:
                it["status"] = "differs"
                first = []
                if dif:
                    o = dif[0]
                    first.append(
                        "byte +%d: exe %s, ours %s"
                        % (
                            o - lo,
                            r["exe"][o : o + 8].hex(),
                            u["data"][o : o + 8].hex(),
                        )
                    )
                    if (
                        cat in ("string", "RTTI type descriptor")
                        or cat == "wide string"
                    ):
                        first.append(
                            "exe %r, ours %r"
                            % (
                                _text(r["exe"][lo:hi], cat),
                                _text(u["data"][lo:hi], cat),
                            )
                        )
                if bad:
                    off, _, how, ev, exp, t = bad[0]
                    en = rev.get(ev, []) if ev is not None else []
                    lib = tab.get(ev, {}).get("name") if ev is not None else None
                    first.append(
                        "reloc +%d -> %s: exe 0x%08X (%s), ours 0x%s (%s)"
                        % (
                            off - lo,
                            tname(t),
                            ev or 0,
                            (en[0] if en else lib or "?"),
                            "%08X" % exp if exp is not None else "?",
                            how,
                        )
                    )
                it["first"] = "; ".join(first)
                it["bad"] = [
                    "+%d -> %s: exe 0x%08X (%s), ours 0x%s (%s)"
                    % (
                        o2 - lo,
                        tname(t2),
                        ev2 or 0,
                        (
                            rev.get(ev2, [None])[0]
                            if ev2 is not None and rev.get(ev2)
                            else tab.get(ev2, {}).get("name")
                            if ev2 is not None
                            else None
                        )
                        or "?",
                        "%08X" % exp2 if exp2 is not None else "?",
                        how2,
                    )
                    for o2, _, how2, ev2, exp2, t2 in bad
                ]
            elif unres:
                it["status"] = "unresolved"
                it["first"] = "reloc +%d -> %s: %s" % (
                    unres[0][0] - lo,
                    tname(unres[0][5]),
                    unres[0][1],
                )
            else:
                it["status"] = "identical"
                it["proven"] = (
                    not any(x[1] == "match" and x[2] == "inferred" for x in rel)
                    and b2[1] != "inferred"
                )
            items.append(it)
            placed.append((addr, hi - lo, it["status"], cat))
    meta = dict(
        objects=len(srcs),
        sections=len(units),
        comdat_copies_folded=sum(copies.values()),
        comdats_with_differing_copies=len(variants),
        names_bound_before_data=proven_names,
        learned_names_voted_two_ways=learned_conflicts,
        rounds=rounds,
        learned_from_data=sum(
            1
            for v in list(sp.name.values()) + list(sp.base.values())
            if v[1] == "inferred"
        ),
        learned_from_code=sum(
            1
            for v in list(sp.name.values()) + list(sp.base.values())
            if v[1] == "matched code"
        ),
        contested_targets=len(sp.contested),
        sections_with_layout_conflict=len(sp.layout_conflicts),
        symbols_placed_apart_from_their_section=layout_moved,
        seconds=round(time.time() - t0),
    )
    # globals our matched code references at an exe address that no object (and no library) defines
    defined_any = {n for syms in sp.section_syms.values() for n, _, _ in syms}
    undefined = {}
    for n, c in votes.items():
        ad = c.most_common(1)[0][0][0]
        if (
            n not in defined_any
            and n not in libsyms
            and not n.startswith("__imp_")
            and pe.section_of(ad) in (".rdata", ".data")
        ):
            undefined.setdefault(ad, n)
    meta["referenced_globals_defined_nowhere"] = len(undefined)
    # names whose exe address only the data proves (a vftable slot, a throw info's copy constructor and destructor):
    # tools/link/layout.py orders those functions at their exe address
    inferred = {n: v[0] for n, v in sp.name.items() if v[1] == "inferred"}
    for n, (key, value) in sp.defsite.items():
        b = sp.base.get(key)
        if b and b[1] == "inferred" and sp.seckind.get(key) == "code":
            inferred.setdefault(n, b[0] + value)
    meta["_inferred_names"] = {n: "0x%08X" % a for n, a in inferred.items()}
    return items, placed, meta, undefined


def _sig(t):
    return (
        t if t[0] != "D" or t[1][0] == "C" else ("D", ("S",), t[2], t[3])
    )  # object-local keys: compare by shape


def _text(b, cat):
    if cat == "wide string":
        return b.decode("utf-16-le", "replace").split("\0")[0][:60]
    if cat == "RTTI type descriptor":
        b = b[8:]
    return b.split(b"\0")[0][:60].decode("latin-1")


# ----------------------------------------------------------------------------------------------- part 2

KINDS = [
    "unknown",
    "PE: import directory/IAT",
    "PE: export directory",
    "PE: debug/TLS/load config",
    "RTTI",
    "vftable",
    "EH table",
    "throw info",
    "CRT initializer table",
    "float constant",
    "string",
    "wide string",
    "other data (ours)",
    "zero fill (no raw data)",
    "zero bytes",
    "code pointer table",
]
OWNERS = [
    "unknown",
    "ours identical",
    "ours differs",
    "ours unresolved",
    "PE structure",
    "CRT",
    "prebuilt library",
    "compiler/linker",
    "engine (not ours)",
    "ours: referenced, defined nowhere",
    "alignment padding",
]
PREBUILT = (
    "ThirdParty:libjpeg",
    "ThirdParty:expat",
    "ThirdParty:zlib",
    "ThirdParty:TinyXML",
    "ThirdParty:LogitechLCD",
    "ThirdParty:NVAPI",
    "ThirdParty:PhysX",
    "ThirdParty:ATL",
    "ThirdParty:AMDMultiGPU",
    "ThirdParty:SpeedTree",
)
CAT_KIND = {
    "string": "string",
    "wide string": "wide string",
    "float constant": "float constant",
    "vftable": "vftable",
    "vbtable": "vftable",
    "EH table": "EH table",
    "throw info": "throw info",
    "CRT initializer table": "CRT initializer table",
}


class Map:
    def __init__(self, lo, size):
        self.lo, self.size = lo, size
        self.kind = bytearray(size)
        self.owner = bytearray(size)

    def set(self, arr, a, n, code, force=False):
        s, e = max(a - self.lo, 0), min(a - self.lo + n, self.size)
        if s >= e:
            return 0
        if force:
            arr[s:e] = bytes([code]) * (e - s)
            return e - s
        seg = arr[s:e]
        arr[s:e] = bytes(x or code for x in seg)
        return seg.count(0)


def pe_structures(pe, img):
    """The exe's PE directory structures in .rdata/.data: [(address, size, inventory kind, what)]. what: 'iat', 'import'
    (descriptors, lookup tables, hint/name entries, DLL names), 'export', 'debug' (directory and its data): what the
    linker writes; 'tls', 'tls callbacks', 'tls index', 'load config', 'safeseh': the C runtime's own data the
    directories point at. pe: pefile.PE (fast_load), img: coff.Pe of the same file."""
    base = pe.OPTIONAL_HEADER.ImageBase
    dd = pe.OPTIONAL_HEADER.DATA_DIRECTORY
    imp, dbg, rt = (
        "PE: import directory/IAT",
        "PE: debug/TLS/load config",
        "PE: export directory",
    )
    out = [
        (base + dd[12].VirtualAddress, dd[12].Size, imp, "iat"),
        (base + dd[1].VirtualAddress, dd[1].Size, imp, "import"),
        (base + dd[0].VirtualAddress, dd[0].Size, rt, "export"),
    ]

    def dw(addr):
        return struct.unpack("<I", img.read(addr, 4))[0]

    pe.parse_data_directories(directories=[1, 6, 9, 10])
    for e in getattr(pe, "DIRECTORY_ENTRY_IMPORT", []):
        d = e.struct
        out.append((base + d.Name, len(e.dll) + 1, imp, "import"))
        out.append(
            (base + d.OriginalFirstThunk, 4 * (len(e.imports) + 1), imp, "import")
        )
        for k in range(len(e.imports)):  # the lookup table's hint/name entries
            hn = dw(base + d.OriginalFirstThunk + 4 * k)
            if hn and not hn & 0x80000000:
                nl = img.read(base + hn + 2, 256).index(b"\0")
                out.append((base + hn, 2 + nl + 1 + (nl + 1) % 2, imp, "import"))
    out.append((base + dd[6].VirtualAddress, dd[6].Size, dbg, "debug"))
    out.extend(
        (base + d.struct.AddressOfRawData, d.struct.SizeOfData, dbg, "debug")
        for d in getattr(pe, "DIRECTORY_ENTRY_DEBUG", [])
    )
    out.append((base + dd[9].VirtualAddress, dd[9].Size, dbg, "tls"))
    out.append((base + dd[10].VirtualAddress, dd[10].Size, dbg, "load config"))
    lc = getattr(pe, "DIRECTORY_ENTRY_LOAD_CONFIG", None)
    if lc is not None and getattr(lc.struct, "SEHandlerTable", 0):
        out.append(
            (lc.struct.SEHandlerTable, 4 * lc.struct.SEHandlerCount, dbg, "safeseh")
        )
    tls = getattr(pe, "DIRECTORY_ENTRY_TLS", None)
    if tls is not None and tls.struct.AddressOfCallBacks:
        p = tls.struct.AddressOfCallBacks
        k = 0
        while dw(p + 4 * k):
            k += 1
        out.append((p, 4 * (k + 1), dbg, "tls callbacks"))
        out.append((tls.struct.AddressOfIndex, 4, dbg, "tls index"))
    return [r for r in out if r[1] > 0]


def inventory(placed, undefined):
    import pefile

    exe = L.daodb.EXE
    pe = pefile.PE(str(exe), fast_load=True)
    base = pe.OPTIONAL_HEADER.ImageBase
    img = Pe(exe)
    secs = {
        s.Name.rstrip(b"\0").decode(): (
            base + s.VirtualAddress,
            s.Misc_VirtualSize,
            s.SizeOfRawData,
        )
        for s in pe.sections
    }
    maps = {n: Map(secs[n][0], secs[n][1]) for n in (".rdata", ".data")}
    raw = {n: img.read(secs[n][0], secs[n][1]) for n in maps}
    text_lo, text_n = secs[".text"][0], secs[".text"][1]
    K = {k: i for i, k in enumerate(KINDS)}
    OWN = {k: i for i, k in enumerate(OWNERS)}

    def which(addr):
        for n, m in maps.items():
            if m.lo <= addr < m.lo + m.size:
                return n
        return None

    def dw(addr):
        n = which(addr)
        if n is None or addr + 4 > maps[n].lo + maps[n].size:
            return None
        return struct.unpack_from("<I", raw[n], addr - maps[n].lo)[0]

    def mark(addr, size, kind, owner="PE structure"):
        n = which(addr)
        if n:
            maps[n].set(maps[n].kind, addr, size, K[kind])
            if owner:
                maps[n].set(maps[n].owner, addr, size, OWN[owner])

    is_text = lambda v: text_lo <= v < text_lo + text_n  # noqa: E731

    # PE directories
    for addr, size, kind, _ in pe_structures(pe, img):
        mark(addr, size, kind)

    # ours
    for addr, size, status, _cat in placed:
        n = which(addr)
        if not n:
            continue
        own = {
            "identical": "ours identical",
            "differs": "ours differs",
            "unresolved": "ours unresolved",
        }[status]
        maps[n].set(maps[n].owner, addr, size, OWN[own])

    # RTTI: type descriptors (type_info vftable + spare + name), then COL, CHD, BCA, BCD
    dm = maps[".data"]
    tv = Counter()
    for m in re.finditer(rb"\.\?A[VUW]", raw[".data"]):
        if m.start() % 4 == 0 and m.start() >= 8:
            tv[struct.unpack_from("<I", raw[".data"], m.start() - 8)[0]] += 1
    tiv = tv.most_common(1)[0][0]
    tds = {}
    for m in re.finditer(rb"\.\?A", raw[".data"]):
        o = m.start()
        if (
            o % 4 == 0
            and o >= 8
            and struct.unpack_from("<I", raw[".data"], o - 8)[0] == tiv
        ):
            end = raw[".data"].index(b"\0", o)
            tds[dm.lo + o - 8] = end + 1 - (o - 8)
    for t, n in tds.items():
        mark(t, n, "RTTI", None)
    rd = maps[".rdata"]
    cols, chds, bcds = set(), set(), set()
    for o in range(0, rd.size - 20, 4):
        sig, off, cd, td, chd = struct.unpack_from("<5I", raw[".rdata"], o)
        if sig == 0 and td in tds and rd.lo <= chd < rd.lo + rd.size:
            cols.add(rd.lo + o)
            chds.add(chd)
    for o in range(0, rd.size - 28, 4):
        td, nc, md, pd, vd, attr, chd = struct.unpack_from("<7I", raw[".rdata"], o)
        if td in tds and nc < 256 and chd in chds:
            bcds.add(rd.lo + o)
    for c in cols:
        mark(c, 20, "RTTI", None)
    for c in sorted(chds):
        sig, attr, nb, bca = (dw(c + 4 * k) for k in range(4))
        if None in (sig, attr, nb, bca) or nb > 512:
            continue
        mark(c, 16, "RTTI", None)
        mark(bca, 4 * nb + 1, "RTTI", None)
        for k in range(nb):
            b = dw(bca + 4 * k)
            if b:
                bcds.add(b)
    for b in bcds:
        mark(b, 28, "RTTI", None)

    # vftables: a COL slot followed by code pointers
    colset = cols
    nvft = 0
    for o in range(0, rd.size - 8, 4):
        v = struct.unpack_from("<I", raw[".rdata"], o)[0]
        if v in colset and is_text(struct.unpack_from("<I", raw[".rdata"], o + 4)[0]):
            k = o + 4
            while (
                k + 4 <= rd.size
                and is_text(struct.unpack_from("<I", raw[".rdata"], k)[0])
                and not rd.kind[k]
                and struct.unpack_from("<I", raw[".rdata"], k)[0] not in colset
            ):
                k += 4
            mark(rd.lo + o, k - o, "vftable", None)
            nvft += 1

    # EH: FuncInfo trees (magic 0x19930520..22)
    nfi = 0
    for o in range(0, rd.size - 36, 4):
        magic = struct.unpack_from("<I", raw[".rdata"], o)[0]
        if magic not in (0x19930520, 0x19930521, 0x19930522):
            continue
        f = struct.unpack_from("<8I", raw[".rdata"], o + 4)
        ms, pum, ntry, ptry, nip, pip = f[:6]
        if (
            ms > 100000
            or ntry > 10000
            or (pum and which(pum) is None)
            or (ptry and which(ptry) is None)
        ):
            continue
        nfi += 1
        fi = rd.lo + o
        mark(
            fi,
            {0x19930520: 28, 0x19930521: 32, 0x19930522: 36}[magic],
            "EH table",
            None,
        )
        if pum:
            mark(pum, 8 * ms, "EH table", None)
        if ptry:
            mark(ptry, 20 * ntry, "EH table", None)
            for k in range(ntry):
                nc, ph = dw(ptry + 20 * k + 12), dw(ptry + 20 * k + 16)
                if nc and ph and nc < 1000:
                    mark(ph, 16 * nc, "EH table", None)
        if pip and nip < 100000:
            mark(pip, 8 * nip, "EH table", None)
        if magic >= 0x19930521 and f[6] and which(f[6]):
            mark(f[6], 8, "EH table", None)
    # throw info: CT {props, TD, PMD, size, copy}, CTA {n, CT...}, TI {attr, unwind, 0, CTA}
    cts, ctas = set(), set()
    for o in range(0, rd.size - 28, 4):
        props, td, md, pd, vd, sz, cp = struct.unpack_from("<7I", raw[".rdata"], o)
        if (
            props < 16
            and td in tds
            and (cp == 0 or is_text(cp))
            and sz < 0x100000
            and not rd.kind[o]
        ):
            cts.add(rd.lo + o)
    for o in range(0, rd.size - 8, 4):
        n = struct.unpack_from("<I", raw[".rdata"], o)[0]
        if (
            0 < n < 64
            and o + 4 + 4 * n <= rd.size
            and all(
                x in cts for x in struct.unpack_from("<%dI" % n, raw[".rdata"], o + 4)
            )
        ):
            ctas.add(rd.lo + o)
            mark(rd.lo + o, 4 + 4 * n, "throw info", None)
    for c in cts:
        mark(c, 28, "throw info", None)
    for o in range(0, rd.size - 16, 4):
        at, un, fc, cta = struct.unpack_from("<4I", raw[".rdata"], o)
        if at < 16 and fc == 0 and cta in ctas and (un == 0 or is_text(un)):
            mark(rd.lo + o, 16, "throw info", None)

    # CRT initializer tables: runs of pointers to Compiler:DynamicInit/AtexitDtors functions (with zero terminators)
    tab = L.daodb.table()
    subs = L.daodb.subsystems()
    fstarts = sorted(ad for ad, r in tab.items() if r["kind"] == "function")
    fsub = [subs.get(tab[ad]["id"], ("unknown",))[0] for ad in fstarts]
    init = {
        ad
        for ad, s in zip(fstarts, fsub, strict=True)
        if s.startswith("Compiler:DynamicInit")
    }
    for o in range(0, rd.size - 4, 4):
        if struct.unpack_from("<I", raw[".rdata"], o)[0] in init:
            mark(rd.lo + o, 4, "CRT initializer table", None)

    # ours, where nothing above told the kind; then strings in what is left (4-aligned starts)
    for addr, size, _status, cat in placed:
        mark(
            addr,
            size,
            CAT_KIND.get(
                cat, "RTTI" if cat.startswith("RTTI") else "other data (ours)"
            ),
            None,
        )
    for n, m in maps.items():
        b = raw[n]
        for x in re.finditer(rb"[\x20-\x7e\t\r\n]{4,}\x00", b):
            o = x.start() + (-x.start()) % 4
            if o < x.end() - 4 and not any(m.kind[o : x.end()]):
                e = x.end()
                pad = (-e) % 4
                if not b[e : e + pad].strip(b"\0"):
                    e += pad
                m.set(m.kind, m.lo + o, e - o, K["string"])
        for x in re.finditer(rb"(?:[\x20-\x7e\t\r\n]\x00){3,}\x00\x00", b):
            o = x.start() + x.start() % 2
            if not any(m.kind[o : x.end()]):
                m.set(m.kind, m.lo + o, x.end() - o, K["wide string"])

    # owners of the rest: the subsystem of the code that references each address (base relocations in .text)
    refs = defaultdict(set)
    drefs = defaultdict(
        set
    )  # target -> locations in .rdata/.data that hold a pointer to it
    rel = pe.OPTIONAL_HEADER.DATA_DIRECTORY[5]
    rbytes = pe.get_data(rel.VirtualAddress, rel.Size)
    p = 0
    while p + 8 <= len(rbytes):
        page, blk = struct.unpack_from("<II", rbytes, p)
        if blk < 8:
            break
        for k in range((blk - 8) // 2):
            e = struct.unpack_from("<H", rbytes, p + 8 + 2 * k)[0]
            if e >> 12 != 3:
                continue
            loc = base + page + (e & 0xFFF)
            if not (is_text(loc) or which(loc)):
                continue
            v = struct.unpack_from("<I", img.read(loc, 4))[0]
            if which(v):
                if not is_text(loc):
                    drefs[v].add(loc)
                    continue
                i = bisect.bisect_right(fstarts, loc) - 1
                s = fsub[i] if i >= 0 else "unknown"
                refs[v].add(s)
        p += blk

    def group(ss):
        g = set()
        for s in ss:
            if s == "ThirdParty:CRT":
                g.add("CRT")
            elif s in PREBUILT:
                g.add("prebuilt library")
            elif s.startswith(("Compiler", "Linker")):
                g.add("compiler/linker")
            elif s != "unknown":
                g.add("engine (not ours)")
        if "engine (not ours)" in g:
            return "engine (not ours)"
        return sorted(g)[0] if g else None

    targets = sorted(refs)
    # globals our code uses but no object defines: from their address to the next referenced or placed address
    bounds = sorted(set(targets) | {a for a, *_ in placed} | set(undefined))
    for ad in sorted(undefined):
        n = which(ad)
        if not n:
            continue
        m = maps[n]
        k = bisect.bisect_right(bounds, ad)
        end = min(bounds[k] if k < len(bounds) else m.lo + m.size, m.lo + m.size)
        s0 = ad - m.lo
        e = s0
        while e < end - m.lo and m.owner[e] == 0:
            e += 1
        m.set(m.owner, ad, e - s0, OWN["ours: referenced, defined nowhere"])
    alltargets = sorted(set(targets) | set(drefs))

    def extent(v):
        """The bytes from v up to the next referenced address, the next kind change or the next told owner."""
        m = maps[which(v)]
        k = bisect.bisect_right(alltargets, v)
        end = min(
            alltargets[k] if k < len(alltargets) else m.lo + m.size, m.lo + m.size
        )
        s = v - m.lo
        e = s + 1
        while e < end - m.lo and (m.kind[e] == m.kind[s]) and m.owner[e] == 0:
            e += 1
        return m, s, e - s

    for v in targets:
        g = group(refs[v])
        if g:
            m, s, n = extent(v)
            m.set(m.owner, v, n, OWN[g])
    how = Counter()  # attributed bytes by method (.rdata, .data)

    # pointers held in data: the target belongs to whoever owns the table that points at it (to a fixed point)
    OURS = {OWN["ours identical"], OWN["ours differs"], OWN["ours unresolved"]}
    for _ in range(8):
        changed = 0
        for v in sorted(drefs):
            m = maps[which(v)]
            if m.owner[v - m.lo]:
                continue
            owners = Counter()
            for loc in drefs[v]:
                mm = maps[which(loc)]
                oc = mm.owner[loc - mm.lo]
                if oc and oc != OWN["PE structure"]:
                    owners[
                        OWN["ours: referenced, defined nowhere"] if oc in OURS else oc
                    ] += 1
            if owners:
                m2, s, n = extent(v)
                changed += m2.set(m2.owner, v, n, owners.most_common(1)[0][0])
                how["pointed at from a table whose owner is told" + " " + which(v)] += n
        if not changed:
            break

    # tables of code pointers (switch jump tables, function pointer arrays): the subsystem of the code they point at
    for n, m in maps.items():
        o = 0
        while o + 4 <= m.size:
            v = struct.unpack_from("<I", raw[n], o)[0]
            if m.owner[o] or not is_text(v) or v % 4 and False:
                o += 4
                continue
            j = o
            tg = []
            while j + 4 <= m.size and not m.owner[j]:
                w = struct.unpack_from("<I", raw[n], j)[0]
                if not is_text(w):
                    break
                tg.append(w)
                j += 4
            if len(tg) >= 2 or (tg and not refs.get(m.lo + o)):
                gs = Counter()
                for w in tg:
                    i = bisect.bisect_right(fstarts, w) - 1
                    if i >= 0:
                        gs[group({fsub[i]}) or "unknown"] += 1
                top = gs.most_common(1)[0][0] if gs else "unknown"
                if top != "unknown":
                    if not any(m.kind[o:j]):
                        m.set(m.kind, m.lo + o, j - o, K["code pointer table"])
                    m.set(m.owner, m.lo + o, j - o, OWN[top])
                    how[
                        "code pointer table: owner is the subsystem of the code pointed at "
                        + n
                    ] += j - o
            o = max(j, o + 4)
    # what is left lies between told things: a table longer than its first reference reaches, padding, a lookup table
    # next to the jump table that uses it. Between two things of the same foreign owner it is that owner's; after a
    # foreign thing it continues it (an alignment gap or tail); next to ours it stays unknown.
    FOREIGN = {
        OWN[x]
        for x in ("CRT", "prebuilt library", "compiler/linker", "engine (not ours)")
    }
    for n, m in maps.items():
        i = 0
        while i < m.size:
            if m.owner[i]:
                i += 1
                continue
            j = i
            while j < m.size and not m.owner[j]:
                j += 1
            before = m.owner[i - 1] if i else 0
            after = m.owner[j] if j < m.size else 0
            pick = None
            if before == after and before in FOREIGN:
                pick = before
                how["between two things of one foreign owner " + n] += j - i
            elif (
                before in FOREIGN
                and after not in OURS
                and after != OWN["ours: referenced, defined nowhere"]
            ):
                pick = before
                how["continues the foreign thing before it " + n] += j - i
            if pick:
                m.owner[i:j] = bytes([pick]) * (j - i)
            i = j

    # zero runs of up to 15 bytes with something told on both sides: alignment between objects (the linker produces
    # them from the sections' alignment; reproduced when the neighbours are)
    for n, m in maps.items():
        i = 0
        while i < m.size:
            if m.owner[i]:
                i += 1
                continue
            j = i
            while j < m.size and not m.owner[j]:
                j += 1
            if j - i <= 15 and i and j < m.size and not any(raw[n][i:j]):
                m.owner[i:j] = bytes([OWN["alignment padding"]]) * (j - i)
                how[
                    "zero run of up to 15 bytes between told things (alignment padding) "
                    + n
                ] += j - i
            i = j

    # zero fill past the raw data, zero runs
    for n, m in maps.items():
        rawn = secs[n][2]
        if rawn < m.size:
            m.set(m.kind, m.lo + rawn, m.size - rawn, K["zero fill (no raw data)"])
        for x in re.finditer(rb"\x00+", raw[n][: min(rawn, m.size)]):
            if not any(m.kind[x.start() : x.end()]):
                m.set(m.kind, m.lo + x.start(), x.end() - x.start(), K["zero bytes"])
    inventory.state = dict(
        maps=maps, raw=raw, KINDS=KINDS, OWNERS=OWNERS, tds=tds, cols=cols
    )  # for tools that look at ranges
    out = {}
    for n, m in maps.items():
        tabk = defaultdict(Counter)
        for kc, oc in zip(m.kind, m.owner, strict=True):
            tabk[KINDS[kc]][OWNERS[oc]] += 1
        out[n] = dict(
            start="0x%08X" % m.lo,
            size=m.size,
            raw=secs[n][2],
            kinds={
                k: dict(v)
                for k, v in sorted(tabk.items(), key=lambda kv: -sum(kv[1].values()))
            },
            identical=sum(1 for oc in m.owner if oc == OWN["ours identical"]),
            largest_untold=_untold_runs(m, raw[n], tab),
        )
    out["attributed_by"] = dict(how)
    out["exe_counts"] = dict(
        type_descriptors=len(tds),
        complete_object_locators=len(cols),
        hierarchy_descriptors=len(chds),
        base_class_descriptors=len(bcds),
        vftables=nvft,
        funcinfos=nfi,
        catchable_types=len(cts),
        catchable_type_arrays=len(ctas),
    )
    return out


def _untold_runs(m, b, tab, n=15):
    """The longest runs whose kind and owner are both unknown, with the nearest address-library name before them."""
    runs, i = [], 0
    while i < m.size:
        if m.kind[i] or m.owner[i]:
            i += 1
            continue
        j = i
        while j < m.size and not m.kind[j] and not m.owner[j]:
            j += 1
        runs.append((j - i, i))
        i = j
    named = sorted(a for a in tab if m.lo <= a < m.lo + m.size and tab[a]["name"])
    out = []
    for size, i in sorted(runs, reverse=True)[:n]:
        k = bisect.bisect_right(named, m.lo + i) - 1
        near = "%s at 0x%08X" % (tab[named[k]]["name"], named[k]) if k >= 0 else ""
        out.append(
            dict(
                address="0x%08X" % (m.lo + i),
                size=size,
                starts=b[i : i + 16].hex(),
                named_before=near,
            )
        )
    return out


# ----------------------------------------------------------------------------------------------- report


def report(items, meta, inv, nlist):
    per = defaultdict(Counter)
    byt = defaultdict(Counter)
    seen = set()
    for it in items:
        # once per exe place (functions the original folded share their tables), else once per name
        if it.get("address"):
            k = ("@", it["address"], it["size"], it["category"])
        else:
            k = (it["name"], None if it["external"] else it["obj"])
        if k in seen:
            continue
        seen.add(k)
        c = it["category"]
        per[c][it["status"]] += 1
        byt[c][it["status"]] += it["size"]
        if it["status"] == "identical" and it.get("proven"):
            per[c]["identical (proven)"] += 1
            byt[c]["identical (proven)"] += it["size"]
    rows = []
    cols = ("identical", "differs", "unresolved", "unbound")
    print(
        "\n%-34s %8s %10s | %s | %s"
        % (
            "category",
            "count",
            "bytes",
            "  ".join("%-18s" % c for c in cols),
            "identical, all relocations proven",
        )
    )
    tot, totb = Counter(), Counter()
    for c in sorted(per, key=lambda c: -sum(byt[c][s] for s in cols)):
        n, b = sum(per[c][s] for s in cols), sum(byt[c][s] for s in cols)
        tot.update({s: per[c][s] for s in cols + ("identical (proven)",)})
        totb.update({s: byt[c][s] for s in cols + ("identical (proven)",)})
        print(
            "%-34s %8d %10d | %s | %7d %10d"
            % (
                c,
                n,
                b,
                "  ".join("%7d %10d" % (per[c][s], byt[c][s]) for s in cols),
                per[c]["identical (proven)"],
                byt[c]["identical (proven)"],
            )
        )
        rows.append(
            dict(
                category=c,
                count=n,
                bytes=b,
                **{s: per[c][s] for s in cols},
                **{s + "_bytes": byt[c][s] for s in cols},
                identical_proven=per[c]["identical (proven)"],
                identical_proven_bytes=byt[c]["identical (proven)"],
            )
        )
    print(
        "%-34s %8d %10d | %s | %7d %10d"
        % (
            "total",
            sum(tot[s] for s in cols),
            sum(totb[s] for s in cols),
            "  ".join("%7d %10d" % (tot[s], totb[s]) for s in cols),
            tot["identical (proven)"],
            totb["identical (proven)"],
        )
    )
    for n in (".rdata", ".data"):
        s = inv[n]
        print(
            "\n%s: %d bytes (%d raw); ours identical %d = %.2f%% (of raw: %.2f%%)"
            % (
                n,
                s["size"],
                s["raw"],
                s["identical"],
                100 * s["identical"] / s["size"],
                100 * s["identical"] / max(1, min(s["raw"], s["size"])),
            )
        )
        for k, own in s["kinds"].items():
            print(
                "  %-28s %9d  %s"
                % (
                    k,
                    sum(own.values()),
                    ", ".join(
                        "%s %d" % kv
                        for kv in sorted(own.items(), key=lambda kv: -kv[1])
                    ),
                )
            )
    print("\nowners found beyond the base-relocation targets of .text (bytes):")
    for k, v in sorted(inv["attributed_by"].items(), key=lambda kv: -kv[1]):
        print("  %-90s %9d" % (k, v))
    print("\nexe structures:", inv["exe_counts"])
    diff = [it for it in items if it["status"] == "differs"]
    diff.sort(key=lambda it: (it["category"], -it["size"]))
    for it in diff[:nlist]:
        print(
            "  %s %-30s %s %s"
            % (
                it.get("address"),
                it["category"][:30],
                it["name"][:70],
                it.get("first", "")[:160],
            )
        )
    return rows


def main():
    ap = argparse.ArgumentParser(
        description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter
    )
    ap.add_argument("--jobs", type=int, default=12)
    ap.add_argument("--only", help="a regex on src paths (for trials)")
    ap.add_argument("--list", type=int, default=40, help="differing items to print")
    a = ap.parse_args()
    items, placed, meta, undefined = measure_objects(a)
    inv = inventory(placed, undefined)
    OUT.mkdir(parents=True, exist_ok=True)
    inferred = meta.pop("_inferred_names")
    rows = report(items, meta, inv, a.list)
    (OUT / "inferred_names.json").write_text(
        json.dumps(inferred, indent=0), encoding="utf-8"
    )
    (OUT / "items.json").write_text(json.dumps(items, indent=0), encoding="utf-8")
    (OUT / "inventory.json").write_text(json.dumps(inv, indent=1), encoding="utf-8")
    (OUT / "defined_nowhere.json").write_text(
        json.dumps({"0x%08X" % k: v for k, v in sorted(undefined.items())}, indent=0),
        encoding="utf-8",
    )
    (OUT / "summary.json").write_text(
        json.dumps(
            dict(
                meta=meta,
                categories=rows,
                sections={
                    n: dict(
                        size=inv[n]["size"],
                        raw=inv[n]["raw"],
                        identical=inv[n]["identical"],
                    )
                    for n in (".rdata", ".data")
                },
            ),
            indent=1,
        ),
        encoding="utf-8",
    )
    print("\n[data] %s" % json.dumps(meta))


if __name__ == "__main__":
    main()
