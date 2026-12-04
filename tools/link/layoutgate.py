"""Run-time gates for the custom exe: class layouts, vftables and the static initialization order, against the exe.

daocheck and the measuring link compare code with address fields set aside, so matched code can still be wrong at run
time: a vftable slot is a relocation, a class's size or member offset only shows where some code uses it, and the order
of the C++ initializers is the linker's. The custom exe (tools/custom_exe.py: our objects plus exe-filled pieces, every
address the linker's) runs all of it together and crashes on such errors. These three whole-program gates measure them
from the plan the custom exe links (custom_exe.make_plan, as tools/link/codegate.py) and keep them from getting worse:

  layout     every class our objects instantiate (a constructor or vftable of ours, or an allocation in our code) or
             exe-filled code touches (a method of the class among the live exe pieces): its header measured by VC8
             (header_measure.analyze on the defining header, cached by the content of every file it includes) and
             compared with the exe's facts by header_compare's own rules (exe_facts, compare_declaration): a
             contradiction in size, minimum size, field offset or width, base offset or element stride is an error.
             Also every allocation in our objects (alloc_index's scan run on each object with its relocations applied:
             `push N; call operator new` and the constructor or vftable the pointer reaches) and every deleting
             destructor of ours that frees a size: a size the exe's evidence (header_gen Evidence.sizes) does not
             have, or (without exe evidence) two sizes among our objects for one class, is an error.
  vftables   every vftable our objects emit, matched to the exe's table by its RTTI (type descriptor name and vptr
             offset of the complete object locator) or by the address our matched code binds it to: each slot's
             target, resolved to an exe address through the address bindings (the __dao_ names, the annotated
             functions, every object's learned bindings, the alias table, code_coverage's pairs), must be the
             function the exe's table holds there; a slot whose target cannot be resolved is compared by name. A
             different slot count, a wrong or unverified target, and copies of one vftable that differ between our
             objects are errors.
  initorder  the custom exe's C++ initializer order: the exe's table (as exefill keeps it), then our initializer slots
             that stay, in link order. For each initializer the global it constructs (the first global its own code
             refers to) and the globals its code reaches through calls (three calls deep, our code by its
             relocations, exe-filled code by disassembly); a global read before the initializer that constructs it
             runs is an error unless the exe runs the two in the same order. An exe initializer whose slot now runs
             our code constructing another copy than the exe's is an error too (the exe's copy is never built).
             And the object each exe initializer constructs (`mov ecx, <global>; call <constructor>`: the address,
             the constructor's class and its sizeof) against our definition bound to that address
             (constructed_object, also called by the custom exe's audits through initializer_objects): it starts
             elsewhere (inside another object of ours), is a function-local static (built on first use, not at
             startup), has fewer bytes than the class, is aligned less than a class with __m128 members needs, or
             one of our initializers that still runs builds it again; 'no counterpart' (the exe's copy) is listed.

Outputs build/exe/layoutgate.json and gate_layout.tsv, gate_vftables.tsv, gate_initorder.tsv (one row per finding;
`--tsv-dir DIR` also writes the three lists there). The plan needs the measurements of `custom_exe.py extract`.

usage: python tools/link/layoutgate.py [--gates layout,vftables,initorder] [--jobs 8] [--tsv-dir DIR]
       python tools/link/layoutgate.py --check        exit 1 when any gate has more errors than
                                                       dev/layoutgate-baseline.json or an error not listed there
       python tools/link/layoutgate.py --update       write the baseline (refused while --check fails, unless --force)
"""

import argparse
import bisect
import hashlib
import json
import os
import re
import struct
import sys
import time
from collections import Counter, defaultdict
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parent.parent
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(ROOT / "tools"))
BASELINE = ROOT / "dev" / "layoutgate-baseline.json"
OUTDIR = ROOT / "build" / "exe"
CACHE = OUTDIR / "layoutgate-probes.json"
GATES = ("layout", "vftables", "initorder")
DIR32, REL32 = 0x06, 0x14
SCN_CODE, SCN_WRITE = 0x20, 0x80000000
LAYOUT_KINDS = (
    "size",
    "minimum size",
    "field offset",
    "field width",
    "base offset",
    "element stride",
)
NO_WINDOW_LOW = 0x08000000 | 0x00004000


def _undecorate(sym):
    import linklib as L

    return L.undecorate(sym) or sym


def dword(pe, a):
    return struct.unpack("<I", pe.read(a, 4))[0]


def cstring(pe, a, n=512):
    try:
        return pe.read(a, n).split(b"\0", 1)[0].decode("latin-1")
    except ValueError:
        return ""


# ----------------------------------------------------------------------------------------------- names and addresses


class Names:
    """Exe addresses for the names our objects use, through the bindings the custom exe links by: __dao_ names, the
    annotated functions and bound globals (own_addr), every object's learned bindings (when they agree), the alias
    table, and code_coverage's pairs of our unannotated definitions (identical pairs first)."""

    def __init__(self, plan, ctx):
        import daodb

        self.plan, self.ctx = plan, ctx
        self.table = daodb.table()
        self.learned = defaultdict(set)
        for b in ctx["learned"].values():
            for n, a in b.items():
                self.learned[n].add(int(a, 16))
        self.paired = defaultdict(lambda: [set(), set()])
        for r in plan.pairs:
            for n in r["names"]:
                self.paired[n][0 if r["status"] == "identical" else 1].add(
                    int(r["exe"], 16)
                )
        self.by_lib_name = defaultdict(set)
        for a, r in self.table.items():
            if r["kind"] == "function" and r["name"]:
                self.by_lib_name[r["name"]].add(a)

    def address(self, name):
        """(exe address or None, how)."""
        if name.startswith("__dao_"):
            return int(name[6:], 16), "bound"
        a = self.ctx["own_addr"].get(name)
        if a:
            return int(a, 16), "annotated"
        s = self.learned.get(name)
        if s and len(s) == 1:
            return next(iter(s)), "learned"
        al = self.ctx["aliases"].get(name)
        if al and al.get("address"):
            return int(al["address"], 16), "alias table"
        same, diff = self.paired.get(name, (set(), set()))
        for s, how in ((same, "identical pair"), (diff, "pair (differs)")):
            if len(s) == 1:
                return next(iter(s)), how
        q = qualified(name)
        hits = self.by_lib_name.get(q, set()) if q else set()
        if len(hits) == 1:
            return next(iter(hits)), "library name"
        return None, "unresolved"

    def name_at(self, a):
        r = self.table.get(a)
        return (r or {}).get("name") or ""


def qualified(sym):
    """The qualified name of a decorated symbol as the address library spells it ('_purecall' for '__purecall')."""
    if not sym.startswith("?"):
        return sym[1:] if sym.startswith("_") else sym
    return _undecorate(sym)


def same_name(ours, lib):
    """Whether our decorated name and the address library's name are the same function (by qualified name; the two
    deleting destructors are one slot)."""
    if not lib:
        return False
    q = qualified(ours)

    def norm(s):
        return re.sub(
            r"\s+",
            "",
            s.replace("`vector deleting destructor'", "`scalar deleting destructor'"),
        )

    return norm(q) == norm(lib)


# ----------------------------------------------------------------------------------------------- objects laid out


class Laid:
    """One object's sections laid out at fixed addresses with its relocations applied, so that code scanners written
    for an image (alloc_index.Code) run on it: section k at BASE + its offset; a symbol of another section at its
    address; every other symbol at its own synthetic address above EXTERN."""

    BASE, EXTERN = 0x10000000, 0x70000000

    def __init__(self, path):
        from coff import Coff

        c = self.coff = Coff(path)
        self.sec_addr, buf, off = {}, bytearray(), 0
        for s in c.sections[1:]:
            off = (off + 15) & ~15
            self.sec_addr[s["index"]] = self.BASE + off
            buf.extend(bytes(off - len(buf)))
            buf.extend(s["data"])
            off += len(s["data"])
        self.ext_addr, self.name_of = {}, {}
        for i, sym in c.symbols.items():
            a = self.addr(i)
            if a is not None:
                self.name_of.setdefault(a, sym["name"])
        for s in c.sections[1:]:
            base = self.sec_addr[s["index"]] - self.BASE
            for o, j, t in s["relocs"]:
                if j not in c.symbols or base + o + 4 > len(buf):
                    continue
                tgt = self.addr(j)
                if t == REL32:
                    site = self.BASE + base + o
                    v = struct.unpack_from("<i", buf, base + o)[0]
                    struct.pack_into(
                        "<I", buf, base + o, (tgt - (site + 4) + v) & 0xFFFFFFFF
                    )
                elif t == DIR32:
                    v = struct.unpack_from("<I", buf, base + o)[0]
                    struct.pack_into("<I", buf, base + o, (tgt + v) & 0xFFFFFFFF)
        self.text = bytes(buf)

    def addr(self, i):
        sym = self.coff.symbols[i]
        if sym["section"] > 0 and sym["storage"] in (2, 3):
            return self.sec_addr[sym["section"]] + sym["value"]
        if sym["section"] > 0:
            return None
        n = sym["name"]
        if n not in self.ext_addr:
            self.ext_addr[n] = self.EXTERN + 16 * len(self.ext_addr)
            self.name_of[self.ext_addr[n]] = n
        return self.ext_addr[n]

    def code_ranges(self):
        out = []
        for s in self.coff.sections[1:]:
            if s["flags"] & SCN_CODE and s["data"]:
                lo = self.sec_addr[s["index"]] - self.BASE
                out.append((lo, lo + len(s["data"])))
        return out

    def function_at(self, a):
        """The name of the function whose section holds address a."""
        best = None
        for s in self.coff.sections[1:]:
            lo = self.sec_addr[s["index"]]
            if lo <= a < lo + len(s["data"]):
                for sym in self.coff.section_symbols(s["index"]):
                    v = lo + sym["value"]
                    if (
                        v <= a
                        and (best is None or v > best[0])
                        and not sym["name"].startswith(("$", "."))
                    ):
                        best = (v, sym["name"])
        return best[1] if best else ""


def class_of_function(name, table):
    """The class a constructor (or scalar deleting destructor) symbol belongs to, or ''."""
    from classview import split_owner

    if name.startswith("__dao_"):
        lib = table.get(int(name[6:], 16), {}).get("name") or ""
        owner, method = split_owner(lib)
    else:
        owner, method = split_owner(_undecorate(name))
    short = owner.rsplit("::", 1)[-1].split("<")[0]
    if owner and (
        method == short
        or method.startswith(short + "<")
        or "deleting destructor" in method
    ):
        return owner
    return ""


def class_of_vftable(name, exe_tables, primary_known=False):
    if name.startswith("__dao_"):
        t = exe_tables.get(int(name[6:], 16))
        return t[0] if t and t[1] == 0 else ""
    if not name.startswith("??_7"):
        return ""
    if not primary_known and ("6B@" not in name or name.endswith("@@@")):
        return ""  # a secondary table ({for `Base'}) is not the complete object's unless stored at [obj+0]
    u = _undecorate(name)
    return u.split("::`vftable'", 1)[0].strip()


def _alloc_job(args):
    """Allocations and freed sizes in one object: [(class, size, how, function)]."""
    src, path, allocators, vt_names, exe_tables = args
    import alloc_index as A
    import daodb

    table = daodb.table()
    try:
        lay = Laid(path)
    except Exception as e:  # noqa: BLE001
        return src, [], str(e)
    alloc_addrs = {a for a, n in lay.name_of.items() if n in allocators}
    if not alloc_addrs and not any(n.startswith("??_G") for n in lay.name_of.values()):
        return src, [], None
    vt_addrs = {
        a for a, n in lay.name_of.items() if n.startswith("??_7") or n in vt_names
    }
    code = A.Code(lay.text, Laid.BASE, lambda v: v in vt_addrs)
    out = []
    idx = code.scan(alloc_addrs, lay.code_ranges())
    for vt, sites in idx["vft"].items():
        cls = class_of_vftable(lay.name_of.get(vt, ""), exe_tables, primary_known=True)
        for cva, n, ctor in sites:
            if not cls and ctor is not None:
                cls = class_of_function(lay.name_of.get(ctor, ""), table)
            if cls:
                out.append((cls, n, "allocation", lay.function_at(cva)))
    for ctor, sites in idx["ctor_novt"].items():
        cls = class_of_function(lay.name_of.get(ctor, ""), table)
        for cva, n in sites:
            if cls:
                out.append((cls, n, "allocation", lay.function_at(cva)))
    for i, sym in lay.coff.symbols.items():
        if sym["name"].startswith("??_G") and sym["section"] > 0:
            a = lay.addr(i)
            for n in code.freed_sizes([a]):
                cls = class_of_function(sym["name"], table)
                if cls:
                    out.append((cls, n, "deleting destructor frees", sym["name"]))
    return src, out, None


# ----------------------------------------------------------------------------------------------- gate 1: layout


def header_definitions():
    """{qualified class name: [header path relative to the repository]} of include/."""
    import header_spans

    out = defaultdict(list)
    for p in sorted((ROOT / "include").rglob("*.h")):
        s = p.read_text(encoding="utf-8", errors="replace")
        for name, _lo, _hi in header_spans.class_spans(s):
            out[name].append(p.relative_to(ROOT).as_posix())
    return out


def _digest(paths):
    h = hashlib.sha1()
    for p in paths:
        try:
            h.update(p.encode() + b"\0" + (ROOT / p).read_bytes())
        except OSError:
            h.update(p.encode() + b"\0missing")
    return h.hexdigest()


def _probe_job(args):
    header, wanted, work = args
    import header_measure

    os.environ.setdefault("DAO_CHECK_WORK", work)
    r = header_measure.analyze(header, set(wanted), Path(work))
    return header, sorted(wanted), r


def probe_headers(wanted_by_header, jobs, log):
    """{header: analyze() result} for the headers, from the cache when every file the header includes is unchanged."""
    cache = {}
    if CACHE.exists():
        try:
            cache = json.loads(CACHE.read_text(encoding="utf-8"))
        except ValueError:
            cache = {}
    out, todo = {}, []
    for h, wanted in sorted(wanted_by_header.items()):
        c = cache.get(h)
        if (
            c
            and c["wanted"] == sorted(wanted)
            and c["digest"] == _digest(c["result"]["deps"] or [h])
        ):
            out[h] = c["result"]
        else:
            todo.append(h)
    log(
        "[layout] %d headers measured by VC8 (%d from the cache)"
        % (len(todo), len(out))
    )
    work = ROOT / "build" / "layoutgate-work"
    work.mkdir(parents=True, exist_ok=True)
    if todo:
        with ProcessPoolExecutor(jobs) as ex:
            for h, wanted, r in ex.map(
                _probe_job,
                [(h, sorted(wanted_by_header[h]), str(work)) for h in todo],
                chunksize=1,
            ):
                out[h] = r
                cache[h] = dict(
                    wanted=wanted, digest=_digest(r["deps"] or [h]), result=r
                )
        CACHE.write_text(json.dumps(cache), encoding="utf-8")
    return out


def layout_gate(plan, ctx, names, jobs, log):
    import header_compare as HC
    import header_gen
    from classview import split_owner

    t0 = time.time()
    e = header_gen.exe_evidence()
    table = names.table
    exe_tables = {a: v for a, v in e.tables.items()}
    # our allocations and deleting destructors (scan raw objs so defined ??_7 vftables aren't hidden as __daovt_*)
    import linklib as L

    raw_objs = L.LINK / "plain" / "objs"
    allocators = {"??2@YAPAXI@Z", "??_U@YAPAXI@Z"} | {
        "__dao_%08X" % a for a in (0x00413660, 0x00419220)
    }
    for a in (0x00413660, 0x00419220):
        allocators |= ctx["bound_names"].get(a, set())
    allocators |= {
        n
        for n, s in names.learned.items()
        if s & {0x00413660, 0x00419220} and len(s) == 1
    }
    vt_names = {"__dao_%08X" % a for a in exe_tables}
    jobs_args = [
        (
            s,
            str(
                (raw_objs / (s + ".obj"))
                if (raw_objs / (s + ".obj")).exists()
                else (ctx["objs2"] / (s + ".obj"))
            ),
            allocators,
            vt_names,
            exe_tables,
        )
        for s in ctx["srcs"]
    ]
    ours = defaultdict(list)
    with ProcessPoolExecutor(jobs) as ex:
        for src, rows, _err in ex.map(_alloc_job, jobs_args, chunksize=16):
            for cls, n, how, fn in rows:
                ours[cls].append((n, how, src, fn))
    log(
        "[layout] our allocations and deleting destructors: %d classes (%d s)"
        % (len(ours), time.time() - t0)
    )
    # the classes in scope
    scope = defaultdict(set)
    for cls in ours:
        scope[cls].add("our code allocates it")
    for n in ctx["all_def"]:
        if n.startswith("??0"):
            c = class_of_function(n, table)
            if c:
                scope[c].add("our objects define its constructor")
        elif n.startswith("??_7"):
            c = class_of_vftable(n, exe_tables)
            if c:
                scope[c].add("our objects emit its vftable")
    live_text = sorted((p["lo"], p["hi"]) for p in plan.live if p["sec"] == ".text")
    los = [x[0] for x in live_text]

    def exe_filled(a):
        k = bisect.bisect_right(los, a) - 1
        return k >= 0 and live_text[k][0] <= a < live_text[k][1]

    for a, r in table.items():
        if r["kind"] == "function" and r["name"] and exe_filled(a):
            owner, _m = split_owner(r["name"])
            if owner and (
                owner in e.rtti
                or owner in e.structs
                or owner in e.methods
                and _m != owner
            ):
                scope[owner].add("exe-filled code (its methods)")
    defs = header_definitions()
    wanted_by_header = defaultdict(set)
    headless = 0
    for cls in scope:
        if "<" in cls or cls == "Stub" or cls.startswith(("std::", "stdext::")):
            continue
        hs = defs.get(cls, [])
        if len(hs) == 1:
            wanted_by_header[hs[0]].add(cls)
        else:
            headless += 1
    probes = probe_headers(wanted_by_header, jobs, log)
    layouts, failed = {}, {}
    for h, r in probes.items():
        if r.get("error"):
            failed[h] = r["error"]
        for lay in r.get("layouts", ()):
            n = lay["name"]
            if n in wanted_by_header[h] and (n not in layouts or lay["file"] == h):
                layouts[n] = lay
    log(
        "[layout] %d classes in scope; %d measured from %d headers (%d headers failed, %d classes without one header)"
        % (len(scope), len(layouts), len(probes), len(failed), headless)
    )
    rows = []
    no_impact = lambda _f: 0  # noqa: E731

    def evidence_text(ev):
        if isinstance(ev, dict):
            return "; ".join("%s: %s" % kv for kv in list(ev.items())[:3])
        return "; ".join(str(x) for x in list(ev)[:3])

    def filled_reader(ev):
        text = evidence_text(ev) if not isinstance(ev, list) else " ".join(map(str, ev))
        return any(
            exe_filled(int(h, 16)) for h in re.findall(r"0x([0-9a-fA-F]{6,8})\b", text)
        )

    for cls in sorted(layouts):
        lay = layouts[cls]
        try:
            fs = list(HC.bounded_facts(HC.exe_facts(e, cls, {})))
            got = list(HC.compare_declaration(e, cls, fs, lay, no_impact))
        except Exception as ex:  # noqa: BLE001
            rows.append(
                dict(
                    cls=cls,
                    kind="not comparable",
                    subject="",
                    ours="",
                    exe="",
                    where=lay.get("file", ""),
                    detail="%s: %s" % (type(ex).__name__, ex),
                    error=False,
                )
            )
            continue
        seen = set()
        for r in got:
            if r["verdict"] != "contradicts" or r["kind"] not in LAYOUT_KINDS:
                continue
            key = (r["kind"], r["subject"], str(r["header_value"]), str(r["exe_value"]))
            if key in seen:
                continue
            seen.add(key)
            rows.append(
                dict(
                    cls=cls,
                    kind=r["kind"],
                    subject=r["subject"] or "",
                    ours=r["header_value"],
                    exe=r["exe_value"],
                    where="%s:%s" % (r["header"], r["line"]),
                    detail=(
                        "exe-filled code reads it; "
                        if filled_reader(r["evidence"])
                        else ""
                    )
                    + evidence_text(r["evidence"])[:200],
                    error=True,
                )
            )
    # our code's sizes against the exe's
    for cls, sites in sorted(ours.items()):
        exe_sizes = set(e.sizes(cls).values()) if "<" not in cls else set()
        by_size = defaultdict(list)
        for n, how, src, fn in sites:
            by_size[n].append("%s in %s (%s)" % (how, _undecorate(fn)[:80], src))
        if exe_sizes:
            for n, where in sorted(by_size.items()):
                if n not in exe_sizes:
                    rows.append(
                        dict(
                            cls=cls,
                            kind="our code's size",
                            subject="sizeof",
                            ours=n,
                            exe=sorted(exe_sizes),
                            where="; ".join(where[:2])[:300],
                            detail="exe: " + "; ".join(list(e.sizes(cls))[:2])[:200],
                            error=True,
                        )
                    )
        elif len(by_size) > 1:
            rows.append(
                dict(
                    cls=cls,
                    kind="our objects disagree",
                    subject="sizeof",
                    ours=sorted(by_size),
                    exe="",
                    where="; ".join(v[0] for v in by_size.values())[:300],
                    detail="",
                    error=True,
                )
            )
    for h, err in sorted(failed.items()):
        rows.append(
            dict(
                cls=", ".join(sorted(wanted_by_header[h]))[:200],
                kind="header not measured",
                subject="",
                ours="",
                exe="",
                where=h,
                detail=err,
                error=False,
            )
        )
    info = dict(
        scope=len(scope),
        measured=len(layouts),
        headers=len(probes),
        headers_failed=len(failed),
        classes_without_one_header=headless,
        our_allocation_classes=len(ours),
        seconds=round(time.time() - t0),
    )
    return rows, info


# ----------------------------------------------------------------------------------------------- gate 2: vftables


def exe_vftables(pe):
    """({(type descriptor name, vptr offset, cd offset): exe vftable address}, {address: (class, offset, [slot
    function addresses])}) from the exe's RTTI records."""
    import header_gen

    e = header_gen.exe_evidence()
    by_key, tables = {}, {}
    for name, v in e.records.items():
        for t in v["vftables"]:
            a = int(t["address"], 16)
            slots = [
                int(s["function"], 16)
                for s in sorted(t["slots"], key=lambda s: s["slot"])
            ]
            tables[a] = (name, t["offset"], slots)
            try:
                col = dword(pe, a - 4)
                key = (
                    cstring(pe, dword(pe, col + 12) + 8),
                    dword(pe, col + 4),
                    dword(pe, col + 8),
                )
            except ValueError:
                continue
            by_key.setdefault(key, a)
    return by_key, tables


def _td_name(sym):
    """'.?AVFoo@@' from '??_R0?AVFoo@@@8'."""
    if sym.startswith("??_R0") and sym.endswith("@8"):
        return "." + sym[5:-2]
    return None


def _vft_job(args):
    """Every vftable one object emits: [(name, key or None, bound COL/TD address info, [slot target names])]."""
    src, path = args
    from coff import Coff

    c = Coff(path)
    out = []
    for sym in c.symbols.values():
        if not (
            sym["name"].startswith("??_7")
            and sym["section"] > 0
            and sym["storage"] == 2
        ):
            continue
        sec = c.sections[sym["section"]]
        rel = {o: c.symbols[j]["name"] for o, j, _t in sec["relocs"] if j in c.symbols}
        v = sym["value"]
        n = (len(sec["data"]) - v) // 4
        slots = [rel.get(v + 4 * k) for k in range(n)]
        col, key = rel.get(v - 4), None
        if col and not col.startswith("__dao_"):
            d = c.defined(col)
            if d:
                cs = c.sections[d["section"]]
                crel = {
                    o: c.symbols[j]["name"]
                    for o, j, _t in cs["relocs"]
                    if j in c.symbols
                }
                off, cd = struct.unpack_from("<II", cs["data"], d["value"] + 4)
                td = crel.get(d["value"] + 12)
                key = (td, off, cd)
        out.append((sym["name"], col, key, slots))
    return src, out


_CMP = []


def same_code(sym, x):
    """Whether our definition of sym, in the measuring link's image, compares identical with the exe's function at x
    (linklib.Comparer, the measuring link's own comparison): an unannotated function of ours that code_coverage did
    not pair with this address (several instances folded to one exe body)."""
    import daodb
    import linklib as L

    if not _CMP:
        d = L.LINK / "plain"
        _CMP.append(
            L.Comparer(d / "measure.exe", d / "measure.map")
            if (d / "measure.exe").exists()
            else None
        )
    size = daodb.extent(x)
    if not _CMP[0] or not size:
        return False
    return _CMP[0].compare(sym, x, size)[0] == "identical"


def vftable_gate(plan, ctx, names, jobs, log):
    from coff import Pe
    import daodb

    t0 = time.time()
    pe = Pe(daodb.EXE)
    by_key, tables = exe_vftables(pe)
    copies = defaultdict(list)  # vftable name -> [(src, col, key, slots)]
    with ProcessPoolExecutor(jobs) as ex:
        for src, vts in ex.map(
            _vft_job,
            [(s, str(ctx["objs2"] / (s + ".obj"))) for s in ctx["srcs"]],
            chunksize=32,
        ):
            for name, col, key, slots in vts:
                copies[name].append((src, col, key, slots))
    rows, stats = [], Counter()
    redirected = {a for a, w in plan.redirected.items()}
    for vname in sorted(copies):
        src, col, key, slots = copies[vname][0]
        cls = _undecorate(vname)
        # the exe table: the address our matched code binds the name to, else the RTTI key
        target = None
        bound, _h = names.address(vname)
        if bound in tables:
            target = bound
        else:
            k = None
            if col and col.startswith("__dao_"):
                ca = int(col[6:], 16)
                try:
                    k = (
                        cstring(pe, dword(pe, ca + 12) + 8),
                        dword(pe, ca + 4),
                        dword(pe, ca + 8),
                    )
                except ValueError:
                    k = None
            elif key:
                td, off, cd = key
                tdn = (
                    _td_name(td)
                    if td and not td.startswith("__dao_")
                    else (cstring(pe, int(td[6:], 16) + 8) if td else None)
                )
                k = (tdn, off, cd) if tdn else None
            if k in by_key:
                target = by_key[k]
        if target is None:
            stats["no exe vftable"] += 1
            rows.append(
                dict(
                    cls=cls,
                    kind="no exe vftable",
                    slot="",
                    ours=len(slots),
                    exe="",
                    our_target=vname,
                    exe_target="",
                    where=src,
                    detail="",
                    error=False,
                )
            )
            continue
        stats["compared"] += 1
        exe_cls, exe_off, exe_slots = tables[target]
        tag = (
            " (redirected: the custom exe uses the exe's table)"
            if target in redirected
            else ""
        )
        resolved = [names.address(s) if s else (None, "no relocation") for s in slots]
        # copies of this vftable in other objects with other targets
        first = tuple(a for a, _ in resolved)
        variants = defaultdict(list)
        for s2, _c, _k, sl in copies[vname][1:]:
            v = tuple(names.address(x)[0] if x else None for x in sl)
            if len(v) != len(first) or any(
                x is not None and y is not None and x != y
                for x, y in zip(v, first, strict=True)
            ):
                variants[v].append(s2)
        if variants:
            other = list(variants.items())
            rows.append(
                dict(
                    cls=cls,
                    kind="copies differ",
                    slot="",
                    ours=len(slots),
                    exe=len(exe_slots),
                    our_target=vname,
                    exe_target="0x%08X" % target,
                    where=src,
                    detail="%d other copies differ, e.g. %s"
                    % (sum(len(ss) for _, ss in other), ", ".join(other[0][1][:3])),
                    error=True,
                )
            )
        if len(slots) != len(exe_slots):
            rows.append(
                dict(
                    cls=cls,
                    kind="slot count",
                    slot="",
                    ours=len(slots),
                    exe=len(exe_slots),
                    our_target=vname,
                    exe_target="0x%08X %s" % (target, exe_cls),
                    where=src,
                    detail=(
                        "missing slots"
                        if len(slots) < len(exe_slots)
                        else "extra slots"
                    )
                    + tag,
                    error=True,
                )
            )
        for k, (s, (a, h)) in enumerate(zip(slots, resolved, strict=True)):
            if k >= len(exe_slots):
                break
            x = exe_slots[k]
            lib = names.name_at(x)
            if a == x:
                stats["slot ok"] += 1
                continue
            if a is None and s and same_name(s, lib):
                stats["slot ok by name (unbound)"] += 1
                continue
            if s and h not in ("bound", "annotated", "learned") and same_code(s, x):
                stats["slot ok (identical code, unpaired)"] += 1
                continue
            if a is not None:
                kind = "wrong target"
                ours = "%s = 0x%08X %s (%s)" % (
                    qualified(s)[:100],
                    a,
                    names.name_at(a)[:60],
                    h,
                )
            else:
                kind = "unverified target"
                ours = "%s (%s)" % (qualified(s or "")[:100], h)
            stats[kind] += 1
            rows.append(
                dict(
                    cls=cls,
                    kind=kind,
                    slot=k,
                    ours=ours,
                    exe="0x%08X %s" % (x, lib[:100]),
                    our_target=s or "",
                    exe_target="0x%08X" % target,
                    where=src,
                    detail=tag.strip(),
                    error=True,
                )
            )
    info = dict(vftables=len(copies), seconds=round(time.time() - t0), **stats)
    log(
        "[vftables] %d vftables of ours: %s (%d s)"
        % (len(copies), dict(stats), time.time() - t0)
    )
    return rows, info


# ----------------------------------------------------------------------------------------------- gate 3: init order


class Reach:
    """What code reaches, in the custom exe's terms: a global is ('ours', name) for a definition of ours (an exe
    address a source piece supplies binds to it) or ('exe', address) for the exe-filled global holding it; code is
    ('ours', src, section) or ('exe', function address)."""

    def __init__(self, plan, ctx, pe):
        import capstone
        import daodb

        self.plan, self.ctx, self.pe = plan, ctx, pe
        self.md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
        self.md.detail = True
        self.table = daodb.table()
        self.data_starts = sorted(
            a for a, r in self.table.items() if r["kind"] != "function"
        )
        self.fn_starts = sorted(
            a for a, r in self.table.items() if r["kind"] == "function"
        )
        self.objs, self.memo, self.starts = {}, {}, {}
        # names exefill adds to our objects for a source piece without an external name (an alias of a section)
        self.alias = {
            op[1]: (src, op[2], op[3])
            for src, ops in plan.ops.items()
            for op in ops
            if op[0] == "alias"
        }
        self.exe = plan.exe
        text = self.exe.sections[".text"]
        self.text = (text["lo"], text["hi"])

    def coff(self, src):
        if src not in self.objs:
            from coff import Coff

            self.objs[src] = Coff(self.ctx["objs2"] / (src + ".obj"))
        return self.objs[src]

    def function_name(self, node):
        """The name of our function in a code section."""
        named = [
            x["name"]
            for x in self.coff(node[1]).section_symbols(node[2])
            if x["value"] == 0 and not x["name"].startswith((".", "$"))
        ]
        return named[0] if named else "%s section %d" % node[1:]

    def is_code_addr(self, a):
        return self.text[0] <= a < self.text[1]

    def exe_identity(self, a):
        """The identity of exe address a (code, or the writable global holding it; constants are left out)."""
        if not self.is_code_addr(a) and self.exe.section_of(a) not in (".data", ".tls"):
            return (None, None)
        r = self.plan.resolve(a)
        if r[0] == "bind":
            name, d = r[1], r[2]
            hits = (
                [self.alias[name]]
                if name in self.alias
                else self.plan.ext_def.get(name)
            )
            if hits and self.is_code_addr(a):
                s, k, _v = hits[0]
                return ("code", ("ours", s, k))
            if self.is_code_addr(a):
                return ("code", ("name", name))
            piece = self.plan.source.find(a)
            if piece and piece[2].get(
                "place"
            ):  # where the plan places one of our globals (a static has no name)
                s, k, v = piece[2]["place"]
                return ("data", ("ours", self.locate(s, k, v + a - piece[0])))
            if hits:
                s, k, v = hits[0]
                return ("data", ("ours", self.locate(s, k, v + d)))
            return ("data", ("ours", name))
        if r[0] == "label":
            if self.is_code_addr(a):
                return ("code", ("exe", a))
            k = bisect.bisect_right(self.data_starts, a) - 1
            return ("data", ("exe", self.data_starts[k] if k >= 0 else a))
        return (None, None)

    def where(self, a):
        """(object, section, offset) holding exe address a among our placed definitions, or None."""
        r = self.plan.resolve(a)
        if r[0] != "bind":
            return None
        piece = self.plan.source.find(a)
        if piece and piece[2].get("place"):
            s, k, v = piece[2]["place"]
            return (s, k, v + a - piece[0])
        name = r[1]
        hits = [self.alias[name]] if name in self.alias else self.plan.ext_def.get(name)
        if hits:
            s, k, v = hits[0]
            return (s, k, v + r[2])
        return None

    def symbol_size(self, src, k, v):
        """Bytes from our symbol at offset v of section k to the next symbol there (or the section's end)."""
        self.locate(src, k, v)
        st = self.starts[(src, k)]
        i = bisect.bisect_right(st, v)
        end = st[i] if i < len(st) else len(self.coff(src).sections[k]["data"])
        return end - v

    def locate(self, src, k, off):
        """A global of ours by where it is: (object, section, offset of the symbol holding offset off)."""
        key = (src, k)
        if key not in self.starts:
            self.starts[key] = sorted(
                {
                    x["value"]
                    for x in self.coff(src).section_symbols(k)
                    if not x["name"].startswith(".")
                }
                | {0}
            )
        st = self.starts[key]
        return (src, k, st[max(0, bisect.bisect_right(st, off) - 1)])

    def name_identity(self, src, c, j):
        """The identity of symbol j of object src."""
        sym = c.symbols[j]
        n = sym["name"]
        t = self.plan.alternates.get(n, "") if sym["storage"] == 2 else ""
        if t.startswith(
            "__dao_"
        ):  # exefill redirected our definition: every reference goes to the exe's copy
            n = t
        if n.startswith("__dao_"):
            return self.exe_identity(int(n[6:], 16))
        k = sym["section"]
        if k > 0:
            code = bool(c.sections[k]["flags"] & SCN_CODE)
            if code:
                return ("code", ("ours", src, k))
            if not c.sections[k]["flags"] & SCN_WRITE:
                return (None, None)
            return ("data", ("ours", self.locate(src, k, sym["value"])))
        hits = self.plan.ext_def.get(n)
        if hits:
            s, k2, v = hits[0]
            flags = self.coff(s).sections[k2]["flags"]
            if flags & SCN_CODE:
                return ("code", ("ours", s, k2))
            return (
                ("data", ("ours", self.locate(s, k2, v)))
                if flags & SCN_WRITE
                else (None, None)
            )
        return ("data", ("ours", n)) if not n.startswith("__imp_") else (None, None)

    def global_name(self, loc):
        """The name of a global of ours given by location (its first symbol there)."""
        if isinstance(loc, str):
            return loc, None
        src, k, v = loc
        named = [
            x["name"]
            for x in self.coff(src).section_symbols(k)
            if x["value"] == v and not x["name"].startswith(".")
        ]
        named.sort(key=lambda n: n.startswith("__dao_"))
        return (named[0] if named else "section %d+0x%x" % (k, v)), src

    def body(self, node):
        """(calls, globals in order) of one piece of code."""
        if node in self.memo:
            return self.memo[node]
        calls, data = [], []
        if node[0] == "ours":
            _, src, k = node
            c = self.coff(src)
            for _o, j, t in sorted(c.sections[k]["relocs"]):
                if j not in c.symbols or t not in (DIR32, REL32):
                    continue
                kind, ident = self.name_identity(src, c, j)
                if kind == "code" and ident != node:
                    calls.append(ident)
                elif kind == "data":
                    data.append(ident)
        elif node[0] == "exe":
            a = node[1]
            k = bisect.bisect_right(self.fn_starts, a)
            end = self.fn_starts[k] if k < len(self.fn_starts) else a + 0x400
            end = min(end, a + 0x2000)
            try:
                code = self.exe.read(a, end - a)
            except Exception:  # noqa: BLE001
                code = b""
            for ins in self.md.disasm(code, a):
                if (
                    ins.mnemonic == "call"
                    and ins.operands
                    and ins.operands[0].type == 2
                ):
                    kind, ident = self.exe_identity(ins.operands[0].imm & 0xFFFFFFFF)
                    if kind == "code":
                        calls.append(ident)
                for off, size in (
                    (ins.disp_offset, ins.disp_size),
                    (ins.imm_offset, ins.imm_size),
                ):
                    site = ins.address + off
                    if size == 4 and site in self.exe.relocs:
                        tgt = self.exe.relocs[site]
                        if not self.is_code_addr(tgt):
                            kind, ident = self.exe_identity(tgt)
                            if kind == "data":
                                data.append(ident)
                if ins.mnemonic in ("ret", "jmp") and ins.address >= a:
                    if (
                        ins.mnemonic == "ret"
                        or ins.operands
                        and ins.operands[0].type != 2
                    ):
                        break
        self.memo[node] = (calls, data)
        return calls, data

    def reach(self, node, depth=3):
        """The globals node's code and the code it calls (depth calls deep) refer to."""
        seen, out, level = {node}, [], [node]
        for _ in range(depth + 1):
            nxt = []
            for n in level:
                calls, data = self.body(n)
                out.extend(data)
                for cl in calls:
                    if cl not in seen and cl[0] in ("ours", "exe"):
                        seen.add(cl)
                        nxt.append(cl)
            level = nxt
        return out


def initorder_gate(plan, ctx, names, jobs, log):
    from coff import Pe
    import daodb

    t0 = time.time()
    pe = Pe(daodb.EXE)
    R = Reach(plan, ctx, pe)
    if not plan.crt_cut:
        return [
            dict(
                reader="",
                kind="no exe initializer table",
                glob="",
                constructor="",
                reader_pos="",
                constructor_pos="",
                exe_order="",
                detail="",
                error=True,
            )
        ], {}
    lo, hi = plan.crt_cut
    seq = []  # (label, code node, exe address or None (the exe table's own slot), exe index)
    exe_index = {}
    for k in range((hi - lo) // 4):
        a = dword(pe, lo + 4 * k)
        if not a:
            continue
        exe_index.setdefault(a, len(exe_index))
        kind, node = R.exe_identity(a)
        what = names.name_at(a)
        if node and node[0] == "ours":
            what = "ours: " + _undecorate(R.function_name(node))[:120]
        seq.append(("0x%08X %s" % (a, what), node if kind == "code" else None, a))
    n_exe = len(seq)
    our_kept = []
    for i, src in enumerate(ctx["srcs"]):
        r = plan.index.get(src) or {}
        emptied = {op[1] for op in plan.ops.get(src, ()) if op[0] == "empty_slots"}
        c = None
        for k, targets in r.get("crt", ()):
            if k in emptied:
                continue
            c = c or R.coff(src)
            sname = c.sections[k]["name"]
            for f in targets:
                d = c.defined(f) or next(
                    (s for s in c.by_name.get(f, []) if s["section"] > 0), None
                )
                if d:
                    our_kept.append(
                        (
                            sname,
                            i,
                            k,
                            "%s (%s)" % (_undecorate(f)[:120], src),
                            ("ours", src, d["section"]),
                            f,
                        )
                    )
    our_kept.sort(key=lambda x: (x[0], x[1], x[2]))
    for _s, _i, _k, label, node, f in our_kept:
        a, _h = names.address(f)
        seq.append((label, node, a if a in exe_index else None))
    log(
        "[initorder] %d initializers: %d from the exe table, %d of ours after it"
        % (len(seq), n_exe, len(our_kept))
    )
    # what each constructs (its own first global) and reaches
    constructed, reads = {}, {}
    for pos, (_label, node, _a) in enumerate(seq):
        if node is None or node[0] not in ("ours", "exe"):
            continue
        _calls, data = R.body(node)
        if data:
            constructed.setdefault(data[0], pos)
        reads[pos] = (data[0] if data else None, R.reach(node))
    rows, stats = [], Counter()
    for pos, (own, reached) in sorted(reads.items()):
        for g in dict.fromkeys(reached):
            cpos = constructed.get(g)
            if g == own or cpos is None or cpos <= pos:
                continue
            ra, ca = seq[pos][2], seq[cpos][2]
            if ra is not None and ca is not None and exe_index[ra] < exe_index[ca]:
                stats["read before construction, as in the exe"] += 1
                continue
            stats["read before construction"] += 1
            rows.append(
                dict(
                    reader=seq[pos][0],
                    kind="read before construction",
                    glob=fmt_ident(g, names, R),
                    constructor=seq[cpos][0],
                    reader_pos=pos,
                    constructor_pos=cpos,
                    exe_order="%s / %s"
                    % (exe_index.get(ra, "-"), exe_index.get(ca, "-")),
                    detail="",
                    error=True,
                )
            )
    # exe slots that now run our initializer: does it construct the copy the exe's builds?
    for pos in range(n_exe):
        label, node, a = seq[pos]
        if not node or node[0] != "ours":
            continue
        exe_first = R.body(("exe", a))[1][:1]
        ours_first = R.body(node)[1][:1]
        if exe_first and ours_first and exe_first != ours_first:
            stats["constructs another copy"] += 1
            rows.append(
                dict(
                    reader=label,
                    kind="constructs another copy",
                    glob=fmt_ident(ours_first[0], names, R),
                    constructor=fmt_ident(exe_first[0], names, R),
                    reader_pos=pos,
                    constructor_pos="",
                    exe_order=exe_index.get(a, "-"),
                    detail="the exe's initializer builds the second; the custom exe never does",
                    error=True,
                )
            )
    # the object each exe initializer constructs against our definition bound to its address
    ours_build = {
        R.body(node)[1][0] for _s, _i, _k, _l, node, _f in our_kept if R.body(node)[1]
    }
    for pos in range(n_exe):
        a = seq[pos][2]
        for o in constructed_object(R, names, a, ours_build):
            stats[o["kind"]] += 1
            rows.append(
                dict(
                    kind="initializer object: " + o["kind"],
                    reader=seq[pos][0],
                    reader_pos=pos,
                    glob="0x%08X %s (exe) = %s (ours%s)"
                    % (
                        o["object"],
                        names.name_at(o["object"]),
                        _undecorate(o["ours"] or "-")[:120],
                        ", " + o["src"] if o["src"] else "",
                    ),
                    constructor="%s, sizeof %s; ours 0x%X bytes"
                    % (
                        o["cls"],
                        "0x%X" % o["sizeof"] if o["sizeof"] else "?",
                        o["extent"] or 0,
                    ),
                    constructor_pos="",
                    exe_order=exe_index.get(a, "-"),
                    detail=o["detail"],
                    error=o["kind"] != "no counterpart",
                )
            )
    info = dict(
        initializers=len(seq),
        exe_table=n_exe,
        ours_after=len(our_kept),
        seconds=round(time.time() - t0),
        **stats,
    )
    log("[initorder] %s (%d s)" % (dict(stats), time.time() - t0))
    return rows, info


_CLASS_SIZES = {}


def measured_layouts():
    """{class: VC8 layout} from the layout gate's header cache (build/exe/layoutgate-probes.json)."""
    if "_full" not in _CLASS_SIZES:
        full = {}
        if CACHE.exists():
            for v in json.loads(CACHE.read_text(encoding="utf-8")).values():
                for lay in v["result"].get("layouts", ()):
                    full.setdefault(lay["name"], lay)
        _CLASS_SIZES["_full"] = full
    return _CLASS_SIZES["_full"]


def class_size(cls):
    """sizeof a class: the exe's exact evidence (header_gen Evidence.sizes) when it has one value, else the size VC8
    measured for its header in the layout gate's cache, else None."""
    if cls not in _CLASS_SIZES:
        import header_gen

        got = (
            set(header_gen.exe_evidence().sizes(cls).values())
            if "<" not in cls
            else set()
        )
        lay = measured_layouts().get(cls)
        _CLASS_SIZES[cls] = (
            next(iter(got)) if len(got) == 1 else (lay["size"] if lay else None)
        )
    return _CLASS_SIZES[cls]


LOCAL_STATIC = re.compile(
    r"^\?[^@]+@\?(?:\d|[A-P]+@)\?\?"
)  # ?name@?1??Function@@... or ?name@?BL@??Function@@...: a function-local static
KINDS = (
    "starts elsewhere",
    "function-local static",
    "smaller than the class",
    "misaligned",
    "constructed twice",
    "no counterpart",
)


def needs16(cls):
    """Whether VC8 aligns the class to 16 (an __m128 member or base, as measured for its header)."""
    lay = measured_layouts().get(cls)
    return bool(lay) and any(
        "__m128" in (f.get("type") or "") or "align(16)" in (f.get("type") or "")
        for f in lay["fields"] + lay.get("inherited", [])
    )


def constructed_object(R, names, a, ours_build=()):
    """The object exe initializer a constructs (`mov ecx, <writable global>; call <constructor>`) against our
    definition bound to that address, as [dict(init, object, cls, sizeof, ours, src, extent, kind, detail)] with kind:
      starts elsewhere        our definition holding the address starts before it (it is part of another object);
      function-local static   ours is a static inside a function: built on first use, the exe builds it at startup;
      smaller than the class  our definition there has fewer bytes than the constructor's class;
      misaligned              the class needs 16-byte alignment (__m128) and our section is aligned less;
      constructed twice       one of our initializers that still runs (exefill keeps its slot) builds it again;
      no counterpart          no definition of ours is bound there (the exe's copy is used; listed, not an error).
    ours_build: the identities (Reach) our kept initializers construct. Nothing for an initializer of another shape."""
    from classview import split_owner

    try:
        code = R.exe.read(a, 0x40)
    except Exception:  # noqa: BLE001
        return []
    obj = ctor = None
    for ins in R.md.disasm(code, a):
        if (
            ins.mnemonic == "mov"
            and ins.op_str.startswith("ecx, 0x")
            and ins.imm_size == 4
            and ins.address + ins.imm_offset in R.exe.relocs
        ):
            t = R.exe.relocs[ins.address + ins.imm_offset]
            obj = t if R.exe.section_of(t) in (".data", ".tls") else None
        elif ins.mnemonic == "call":
            if obj is not None and ins.operands and ins.operands[0].type == 2:
                ctor = ins.operands[0].imm & 0xFFFFFFFF
            break
        elif ins.mnemonic in ("ret", "jmp"):
            break
    if ctor is None:
        return []
    owner, method = split_owner(names.name_at(ctor))
    short = owner.rsplit("::", 1)[-1].split("<")[0]
    if not owner or method != short:
        return []
    need = class_size(owner)
    row = dict(
        init=a,
        object=obj,
        cls=owner,
        sizeof=need,
        ours=None,
        src=None,
        extent=None,
        kind="",
        detail="",
    )
    r = R.plan.resolve(obj)
    if r[0] != "bind":
        return [
            dict(
                row, kind="no counterpart", detail="the exe-filled copy is constructed"
            )
        ]
    kind, ident = R.exe_identity(obj)
    if ident and ident[0] == "ours":
        row["ours"], row["src"] = R.global_name(ident[1])
    else:
        row["ours"] = r[1]
    at = R.where(obj)  # (object, section, offset) of the address in our objects
    size = inner = None
    if at and ident and ident[0] == "ours" and not isinstance(ident[1], str):
        size = R.symbol_size(*ident[1])
        inner = at[2] - ident[1][2]
    row["extent"] = size
    out = []
    if inner and need and size is not None and inner + need > size:
        out.append(
            dict(
                row,
                kind="starts elsewhere",
                detail="inside our %s at +0x%X: 0x%X bytes do not fit its 0x%X"
                % (_undecorate(row["ours"] or "")[:80], inner, need, size),
            )
        )
    if not inner and LOCAL_STATIC.match(row["ours"] or ""):
        out.append(
            dict(
                row,
                kind="function-local static",
                detail="built on first use; the exe builds it at startup: %s"
                % qualified(row["ours"])[:120],
            )
        )
    if not inner and need and size is not None and size < need:
        out.append(
            dict(
                row,
                kind="smaller than the class",
                detail="ours (%s) is 0x%X bytes, the class 0x%X"
                % (_undecorate_full(row["ours"])[:100], size, need),
            )
        )
    if (
        ident
        and ident[0] == "ours"
        and not isinstance(ident[1], str)
        and needs16(owner)
    ):
        src, k, _v = ident[1]
        al = (R.coff(src).sections[k]["flags"] >> 20) & 0xF
        if al and (1 << (al - 1)) < 16:
            out.append(
                dict(
                    row,
                    kind="misaligned",
                    detail="our section is %d-aligned, the class needs 16"
                    % (1 << (al - 1)),
                )
            )
    if ident in ours_build:
        out.append(
            dict(
                row,
                kind="constructed twice",
                detail="one of our initializers that still runs builds it too",
            )
        )
    return out


def initializer_objects(plan, ctx, exe=None):
    """constructed_object for every initializer of the exe's table, from exefill's plan alone (exe_audit calls it):
    the rows of all kinds, 'no counterpart' included."""
    from coff import Pe
    import daodb

    names = Names(plan, ctx)
    R = Reach(plan, ctx, Pe(daodb.EXE))
    if not plan.crt_cut:
        return []
    lo, hi = plan.crt_cut
    kept = set()
    for src in ctx["srcs"]:
        r = plan.index.get(src) or {}
        emptied = {op[1] for op in plan.ops.get(src, ()) if op[0] == "empty_slots"}
        for k, targets in r.get("crt", ()):
            if k in emptied:
                continue
            c = R.coff(src)
            for f in targets:
                d = c.defined(f) or next(
                    (x for x in c.by_name.get(f, []) if x["section"] > 0), None
                )
                if d:
                    first = R.body(("ours", src, d["section"]))[1]
                    if first:
                        kept.add(first[0])
    out = []
    for k in range((hi - lo) // 4):
        a = struct.unpack("<I", R.exe.read(lo + 4 * k, 4))[0]
        if a:
            out += constructed_object(R, names, a, kept)
    return out


def _undecorate_full(sym):
    import linklib as L

    return (L.undecorate(sym, 0) or sym) if sym.startswith("?") else sym


def fmt_ident(g, names, R=None):
    if g[0] == "exe":
        return "0x%08X %s (exe-filled)" % (g[1], names.name_at(g[1]))
    n, src = R.global_name(g[1]) if R else (g[1], None)
    if n.startswith("__dao_"):
        return "0x%s %s (ours%s)" % (
            n[6:],
            names.name_at(int(n[6:], 16)),
            ", " + src if src else "",
        )
    return "%s (ours%s)" % (_undecorate(n)[:140], ", " + src if src else "")


# ----------------------------------------------------------------------------------------------- driver

COLUMNS = dict(
    layout=("cls", "kind", "subject", "ours", "exe", "where", "detail"),
    vftables=(
        "cls",
        "kind",
        "slot",
        "ours",
        "exe",
        "our_target",
        "exe_target",
        "where",
        "detail",
    ),
    initorder=(
        "kind",
        "reader",
        "glob",
        "constructor",
        "reader_pos",
        "constructor_pos",
        "exe_order",
        "detail",
    ),
)


def row_key(gate, r):
    """A stable identity of an error for the baseline."""
    if gate == "layout":
        return "|".join(str(r[k]) for k in ("cls", "kind", "subject"))
    if gate == "vftables":
        return (
            "|".join(
                str(r[k])
                for k in (
                    "our_target"
                    if r["kind"] in ("wrong target", "unverified target")
                    else "cls",
                    "kind",
                    "slot",
                )
            )
            + "|"
            + r["cls"]
        )
    return "|".join(str(r[k]) for k in ("kind", "reader", "glob"))


def write_tsv(path, gate, rows):
    cols = COLUMNS[gate]
    with open(path, "w", encoding="utf-8", newline="") as f:
        f.write("\t".join(("error",) + cols) + "\n")
        for r in rows:
            f.write(
                "\t".join(
                    ["yes" if r["error"] else "no"]
                    + [
                        str(r.get(c, "")).replace("\t", " ").replace("\n", " ")
                        for c in cols
                    ]
                )
                + "\n"
            )


def measure(gates, jobs, tsv_dir=None):
    t0 = time.time()
    import custom_exe

    plan, ctx = custom_exe.make_plan(jobs)[:2]
    if plan.errors or plan.unbound:
        print(
            "[layoutgate] note: the plan does not bind everything (%s); measuring anyway"
            % (
                {
                    k: len(v)
                    for k, v in list(plan.errors.items()) + list(plan.unbound.items())
                }
            ),
            flush=True,
        )
    names = Names(plan, ctx)
    log = lambda s: print(s, flush=True)  # noqa: E731
    run = dict(layout=layout_gate, vftables=vftable_gate, initorder=initorder_gate)
    out = {}
    OUTDIR.mkdir(parents=True, exist_ok=True)
    for g in gates:
        rows, info = run[g](plan, ctx, names, jobs, log)
        errs = [r for r in rows if r["error"]]
        out[g] = dict(
            errors=len(errs),
            by_kind=dict(sorted(Counter(r["kind"] for r in errs).items())),
            classes=len({r.get("cls") for r in errs}) if g != "initorder" else None,
            info=info,
            keys=sorted({row_key(g, r) for r in errs}),
            listed=dict(
                sorted(Counter(r["kind"] for r in rows if not r["error"]).items())
            ),
        )
        write_tsv(OUTDIR / ("gate_%s.tsv" % g), g, rows)
        if tsv_dir:
            Path(tsv_dir).mkdir(parents=True, exist_ok=True)
            write_tsv(Path(tsv_dir) / ("gate_%s.tsv" % g), g, rows)
    summary = {g: {k: v for k, v in d.items() if k != "keys"} for g, d in out.items()}
    (OUTDIR / "layoutgate.json").write_text(
        json.dumps(dict(summary, seconds=round(time.time() - t0)), indent=1),
        encoding="utf-8",
    )
    return out, time.time() - t0


def summarize(cur):
    for g, d in cur.items():
        print(
            "%-10s %6d errors %s%s"
            % (
                g,
                d["errors"],
                d["by_kind"],
                " in %d classes" % d["classes"] if d.get("classes") is not None else "",
            )
        )
        if d["listed"]:
            print("%-10s listed, not errors: %s" % ("", d["listed"]))


def check(cur, base):
    bad = []
    for g, d in cur.items():
        b = base.get(g)
        if b is None:
            continue
        new = sorted(set(d["keys"]) - set(b["keys"]))
        if d["errors"] > b["errors"] or new:
            bad.append(
                "%s: errors %d -> %d, %d not in the baseline"
                % (g, b["errors"], d["errors"], len(new))
            )
            bad += ["    new: %s" % k[:200] for k in new[:30]]
    return bad


def main():
    ap = argparse.ArgumentParser(
        description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter
    )
    ap.add_argument(
        "--gates", default=",".join(GATES), help="comma-separated: " + ", ".join(GATES)
    )
    ap.add_argument(
        "--check",
        action="store_true",
        help="fail (exit 1) when a gate got worse than the baseline",
    )
    ap.add_argument(
        "--update",
        action="store_true",
        help="write the baseline from the current numbers",
    )
    ap.add_argument(
        "--force",
        action="store_true",
        help="with --update: write even when --check would fail",
    )
    ap.add_argument("--jobs", type=int, default=8)
    ap.add_argument(
        "--tsv-dir", default=None, help="also write the three lists into this directory"
    )
    a = ap.parse_args()
    gates = [g for g in a.gates.split(",") if g]
    if any(g not in GATES for g in gates):
        ap.error("unknown gate in %s" % a.gates)
    cur, secs = measure(gates, a.jobs, a.tsv_dir)
    summarize(cur)
    print("(%d s; build/exe/layoutgate.json, gate_*.tsv)" % secs)
    base = (
        json.loads(BASELINE.read_text(encoding="utf-8")) if BASELINE.exists() else None
    )
    bad = check(cur, base) if base else []
    if a.check:
        if not base:
            raise SystemExit("layoutgate: no baseline (%s); run --update" % BASELINE)
        if bad:
            print("layoutgate: WORSE than the baseline:")
            print("\n".join("  " + b for b in bad))
            sys.exit(1)
        print("layoutgate: ok (nothing worse than the baseline)")
    if a.update:
        if bad and not a.force:
            print("layoutgate: not updating, worse than the baseline:")
            print("\n".join("  " + b for b in bad))
            sys.exit(1)
        new = dict(base or {})
        for g, d in cur.items():
            new[g] = dict(errors=d["errors"], by_kind=d["by_kind"], keys=d["keys"])
        BASELINE.write_text(
            json.dumps(new, indent=1, sort_keys=True) + "\n", encoding="utf-8"
        )
        print("layoutgate: baseline written to %s" % BASELINE)


if __name__ == "__main__":
    main()
