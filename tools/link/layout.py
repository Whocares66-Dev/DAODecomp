"""Layout: our objects in the exe's object order, and how many functions and data items land at their exe addresses.

VC8's link lays .text out by section group (.text, then .text$x unwind funclets, .text$yc dynamic initialisers,
.text$yd atexit destructors), inside a group by module (objects in command-line order, then library members in the
order they are pulled), inside a module by section order; a COMDAT shared by several objects is placed with the first
object that defines it. The exe used no /ORDER file (its first function, 0x00401000, is the first object's first
function). So the original object order is the order of the exe's objects by address, and ours is approximated by
sorting our objects by their lowest annotated address (tools/tu_map.py proposes the original objects; the link-order
manifest says which of our files make each one).

  order        none: the link's own order (sorted paths); tu_map: objects sorted by their lowest annotated address
               in the exe's .text (objects without an annotated function at the end); tu_map+comdat: the same plus
               an /ORDER file with every external .text COMDAT of our objects in exe order (an annotated function, or
               a COMDAT whose exe address our matched code proves or tools/link/code_coverage.py pairs with identical
               exe code, at that address; what /OPT:ICF folds, together; any other COMDAT after all of them), so that
               files sharing one original object interleave as the exe does. Static functions cannot be named in /ORDER (link.exe places unlisted COMDATs after the
               listed ones, in object order), nor names longer than 2047 characters (link.exe 8.0 crashes).
  measure      from the link's map: annotated functions at their exact exe address, the first divergence, runs of
               one constant displacement, order breaks (same file / across files), tools/tu_map.py objects with one
               displacement, and at every change of displacement between two functions in order what moved it (the
               first one's extent, the code between them: exe functions ours lacks or has elsewhere, our functions the
               exe lacks or has elsewhere, by kind); data items (tools/link/data_compare.py's placements) the same way.
  manifest     the link-order manifest (link-order.json): tu_map's original objects in exe order with the src files
               whose annotated functions each holds, and what linking our files as objects costs.
  exe data     (exe_data_order) whether the exe's own data follows its object order: per data kind, the share of
               items whose first referring function's tu_map object rises with the item's address.

Used by tools/link/pure_link.py --order; on its own it re-measures an existing map:
usage: python tools/link/layout.py [--map build/pure-exe/DAOrigins.map] [--out build/pure-exe/layout.json] [--manifest]
"""

import argparse
import bisect
import collections
import functools
import hashlib
import json
import re
import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import linklib as L  # noqa: E402

daodb = L.daodb
TU_MAP = L.ROOT / "build" / "tu" / "map.json"
IMAGE_SCN_LNK_COMDAT = 0x1000
IMAGE_SYM_CLASS_WEAK_EXTERNAL = 105
RUN_MIN = 16  # a run of one displacement this long counts as placed relative to its neighbours
ORDER_NAME_MAX = 2047  # link.exe 8.0 crashes (LNK1000 in IMAGE::BuildImage) on an /ORDER name longer than this


# ---------------------------------------------------------------------------------------------------------------- exe
def exe_text():
    """The exe's .text as the link made it: function starts (sorted), bucket of each, and the group starts:
    text_x (.text$x: after the last import thunk), init (.text$yc: the first dynamic initialiser), crt (the C runtime's
    first member: the start of the first run of 50 C runtime functions)."""
    t, subs = daodb.table(), daodb.subsystems()
    import pefile

    pe = pefile.PE(str(daodb.EXE), fast_load=True)
    base = pe.OPTIONAL_HEADER.ImageBase
    sec = next(s for s in pe.sections if s.Name.rstrip(b"\0") == b".text")
    lo, hi = base + sec.VirtualAddress, base + sec.VirtualAddress + sec.Misc_VirtualSize
    fns = sorted(a for a, r in t.items() if r["kind"] == "function" and lo <= a < hi)
    bucket = {a: subs.get(t[a]["id"], ("unknown",))[0] for a in fns}
    thunks = [a for a in fns if bucket[a] == "Linker:ImportThunk"]
    text_x = (max(thunks) + 6 + 15) & ~15
    init = min(a for a in fns if bucket[a] == "Compiler:DynamicInit")
    crt, run = None, 0
    for a in fns:
        run = run + 1 if bucket[a] == "ThirdParty:CRT" else 0
        if run == 50:
            crt = fns[fns.index(a) - 49]
            break
    return dict(
        lo=lo,
        hi=hi,
        fns=fns,
        bucket=bucket,
        names={a: t[a]["name"] for a in fns},
        text_x=text_x,
        init=init,
        crt=crt,
    )


def exe_modules(ex, min_fns=8):
    """The exe's .text as a sequence of regions: runs of one kind (engine, a library's bucket, import thunks) of at
    least min_fns functions; STL/ATL/compiler code joins the run it sits in."""
    out = []
    for a in ex["fns"]:
        b = ex["bucket"][a]
        if (
            b.startswith(("ThirdParty:STL", "ThirdParty:ATL", "Compiler:EHFunclets"))
            or b == "Compiler"
        ):
            b = None
        elif not b.startswith(("ThirdParty:", "Linker:", "Compiler:")):
            b = "engine"
        if b is None or (out and out[-1]["kind"] == b):
            if out:
                out[-1]["end"], out[-1]["n"] = a, out[-1]["n"] + 1
            continue
        out.append(dict(kind=b, start=a, end=a, n=1))
    merged = []
    for r in out:
        if merged and (r["n"] < min_fns or merged[-1]["kind"] == r["kind"]):
            merged[-1]["end"], merged[-1]["n"] = r["end"], merged[-1]["n"] + r["n"]
            merged[-1].setdefault("inside", collections.Counter())[r["kind"]] += r["n"]
        else:
            merged.append(dict(r))
    for r in merged:
        r["group"] = (
            ".text$x"
            if r["start"] >= ex["text_x"] and r["start"] < ex["init"]
            else ".text$yc/yd"
            if r["start"] >= ex["init"]
            else ".text"
        )
        r["start"], r["end"] = "0x%08X" % r["start"], "0x%08X" % r["end"]
        if "inside" in r:
            r["inside"] = dict(r["inside"].most_common(6))
    return merged


# -------------------------------------------------------------------------------------------------------------- order
def smart_object_keys(srcs, funcs, ex):
    """src -> primary TU cluster start address in main .text (else lowest annotated address).
    Prevents a single misplaced early header-inline COMDAT (e.g. std::bad_alloc or an inline
    getter) from dragging a large TU and all its .rdata/.data/.bss to 0x0040xxxx."""
    by_main = collections.defaultdict(list)
    by_other = {}
    for src, addr, _sym, _r in funcs:
        if addr < ex["text_x"]:
            by_main[src].append(addr)
        else:
            if src not in by_other or addr < by_other[src]:
                by_other[src] = addr
    out = {}
    for s in srcs:
        addrs = sorted(by_main.get(s, ()))
        if addrs:
            if addrs[-1] - addrs[0] <= 0x8000 or len(addrs) <= 2:
                out[s] = addrs[0]
            else:
                # Find densest 0x10000 window (ties broken by lowest address)
                best_count = -1
                best_start = addrs[0]
                j = 0
                for i, a in enumerate(addrs):
                    while j < len(addrs) and addrs[j] - a <= 0x10000:
                        j += 1
                    cnt = j - i
                    if cnt > best_count:
                        best_count = cnt
                        best_start = a
                out[s] = best_start
        elif s in by_other:
            out[s] = by_other[s]
        else:
            out[s] = None
    return out


def smart_object_order(srcs, funcs, ex):
    keys = smart_object_keys(srcs, funcs, ex)
    main = sorted((k, s) for s, k in keys.items() if k is not None and k < ex["text_x"])
    rest = sorted(
        (k, s) for s, k in keys.items() if k is not None and k >= ex["text_x"]
    )
    none = sorted(s for s, k in keys.items() if k is None)
    return [s for _, s in main] + [s for _, s in rest] + none, keys


def known_addresses(learned, ex):
    """name -> exe .text address for the functions our objects' matched code proves (the checker's learned bindings,
    every object agreeing), annotated or not: the template instances and compiler-made functions too."""
    # and the functions only our data proves (tools/link/data_compare.py: a vftable's deleting destructor, a throw
    # info's copy constructor and destructor), as one more voter
    data_names = L.LINK / "data" / "inferred_names.json"
    if data_names.exists():
        learned = dict(
            learned, **{"<data>": json.loads(data_names.read_text(encoding="utf-8"))}
        )
    votes = collections.defaultdict(collections.Counter)
    for binds in learned.values():
        for n, addr_s in binds.items():
            a = int(addr_s, 16)
            if not ex["lo"] <= a < ex["text_x"] or n.startswith("__"):
                continue
            votes[n][a] += 1
    # objects that disagree: the address a strict majority of them proves (a few files call a sibling instance under
    # this name, e.g. std::string's where the exe calls the ECMemory::StringAllocator string's); a tie proves nothing
    out = {}
    for n, c in votes.items():
        (a, k), *rest = c.most_common()
        if k > sum(v for _, v in rest):
            out[n] = a
    return out


def identical_addresses(ex):
    """name -> exe .text address for the functions of ours tools/link/code_coverage.py pairs with identical code in the
    measuring link (its identical_names: learned bindings, the address library, propagation from identical pairs,
    adjacency, references): the template instances only other unannotated instances call (_Insert_n -> fill,
    _Uninit_copy, the sort family) that no annotated call binds."""
    import code_coverage as CC

    return {
        n: a
        for n, a in CC.identical_names().items()
        if ex["lo"] <= a < ex["text_x"] and not n.startswith("__dao_")
    }


def text_comdats(path, graph=None, ext_defs=None):
    """[(symbol, external, content, bytes)] for every .text COMDAT section of an object, in section order (the COMDAT
    symbol: the first symbol after the section's own definition that names the section). content: the section's size,
    alignment, None (unused digest slot), and its relocations (offset, type, target: an external's name, else a tuple).
    graph (a dict, filled when given): every section of the object as /OPT:ICF sees it, for fold_classes: 'defs'
    {external name: section}, 'nodes' [(section, foldable, content without targets, targets)], a target being
    ('n', name) or ('s', section, value).
    ext_defs (a dict, filled when given): 'strong' and 'any' external defined symbol sets."""
    data = Path(path).read_bytes()
    if len(data) < 20:
        return []
    machine, nsec, _, symptr, nsym, opt, _ = struct.unpack_from("<HHIIIHH", data, 0)
    if machine != 0x14C or not symptr:
        return []
    names, flags, heads = [], [], []
    for k in range(nsec):
        h = 20 + opt + k * 40
        names.append(data[h : h + 8].rstrip(b"\0"))
        flags.append(struct.unpack_from("<I", data, h + 36)[0])
        heads.append(h)
    strptr = symptr + nsym * 18

    def symname(raw):
        if raw[:4] == b"\0\0\0\0":
            (o,) = struct.unpack_from("<I", raw, 4)
            end = data.find(b"\0", strptr + o)
            return data[strptr + o : end if end >= 0 else None].decode("latin-1")
        return raw.rstrip(b"\0").decode("latin-1")

    seen, out, syms, defs, sec_sel = set(), {}, {}, {}, {}
    assoc = collections.defaultdict(set)
    weak_raw = {}
    sym_name_cache = {}
    strong, pick_any = set(), set()
    want_defs = ext_defs is not None
    i = 0
    while i < nsym:
        off = symptr + i * 18
        raw = data[off : off + 8]
        value, sec, _typ, storage, aux = struct.unpack_from("<IhHBB", data, off + 8)
        syms[i] = (raw, value, sec, storage)
        if storage == IMAGE_SYM_CLASS_WEAK_EXTERNAL and aux:
            nm = symname(raw)
            sym_name_cache[i] = nm
            (tag_idx,) = struct.unpack_from("<I", data, off + 18)
            weak_raw.setdefault(nm, tag_idx)
        if 0 < sec <= nsec:
            fl = flags[sec - 1]
            if storage == 3 and aux and value == 0:
                sel = data[off + 18 + 14]
                if sec not in sec_sel:
                    sec_sel[sec] = sel
                if sel == 5:  # IMAGE_COMDAT_SELECT_ASSOCIATIVE
                    (parent,) = struct.unpack_from("<H", data, off + 18 + 12)
                    if 0 < parent <= nsec:
                        assoc[parent].add(names[sec - 1])
            if storage == 2 and (graph is not None or want_defs):
                nm = symname(raw)
                sym_name_cache[i] = nm
                if graph is not None:
                    defs.setdefault(nm, (sec, value))
                if want_defs:
                    if not (fl & IMAGE_SCN_LNK_COMDAT) or sec_sel.get(sec, 1) == 1:
                        strong.add(nm)
                    else:
                        pick_any.add(nm)
            if names[sec - 1] == b".text" and fl & IMAGE_SCN_LNK_COMDAT:
                if (
                    storage == 3
                    and aux
                    and value == 0
                    and sec not in seen
                    and raw.rstrip(b"\0") == b".text"
                ):
                    seen.add(sec)  # the section's own symbol; the COMDAT symbol follows
                elif sec in seen and sec not in out and storage in (2, 3):
                    nm = sym_name_cache.get(i)
                    if nm is None:
                        nm = symname(raw)
                        sym_name_cache[i] = nm
                    out[sec] = (nm, storage == 2)
        i += 1 + aux

    weak_map = {}
    for wnm, tag_idx in weak_raw.items():
        tsym = syms.get(tag_idx)
        if tsym is None:
            continue
        traw, tval, tsec, tstor = tsym
        if tstor in (2, IMAGE_SYM_CLASS_WEAK_EXTERNAL):
            tnm = sym_name_cache.get(tag_idx)
            if tnm is None:
                tnm = symname(traw)
                sym_name_cache[tag_idx] = tnm
            weak_map[wnm] = ("n", tnm)
        elif 0 < tsec <= nsec:
            weak_map[wnm] = ("s", tsec, tval)

    sec_cache = {}

    def section(s):
        cached = sec_cache.get(s)
        if cached is not None:
            return cached
        h = heads[s - 1]
        size, rawptr, relptr = struct.unpack_from("<III", data, h + 16)
        (nrel,) = struct.unpack_from("<H", data, h + 32)
        rels = []
        for r in range(nrel):
            va, si, ty = struct.unpack_from("<IIH", data, relptr + r * 10)
            raw, value, sec, storage = syms.get(si, (b"", 0, 0, 0))
            if storage in (2, IMAGE_SYM_CLASS_WEAK_EXTERNAL):
                nm = sym_name_cache.get(si)
                if nm is None:
                    nm = symname(raw)
                    sym_name_cache[si] = nm
                tgt = ("n", nm)
            elif 0 < sec <= nsec:
                tgt = ("s", sec, value)
            else:
                tgt = (
                    "n",
                    "%s|%d" % (path, si),
                )  # absolute or unknown: this object's own
            rels.append((va, ty, tgt))
        body = data[rawptr : rawptr + size] if rawptr else bytes(size)
        val = (size, body, rels)
        sec_cache[s] = val
        return val

    res = []
    for s in sorted(out):
        size, body, rels = section(s)
        res.append(
            (
                out[s][0],
                out[s][1],
                (
                    size,
                    flags[s - 1] & 0x00F00000,
                    None,
                    tuple(
                        (
                            va,
                            ty,
                            t[1]
                            if t[0] == "n"
                            else ("self", t[2])
                            if t[1] == s
                            else ("own", t[1], t[2]),
                        )
                        for va, ty, t in rels
                    ),
                ),
                body,
            )
        )
    if graph is not None:
        nodes = []
        for s in range(1, nsec + 1):
            fl = flags[s - 1]
            if fl & 0x800 or not fl & 0xE0:  # LNK_REMOVE (directives) / no code/data/bss
                continue
            foldable = (
                bool(fl & IMAGE_SCN_LNK_COMDAT) and not fl & 0x80000000
            )  # read-only COMDAT
            if not foldable:
                # Non-foldable sections are always unique singletons in fold_classes();
                # only their section index (for gid) is needed, never their bytes or relocs.
                nodes.append((s, False, None, ()))
                continue
            size, body, rels = section(s)
            an = assoc.get(s)
            has_eh_debug = bool(
                an and b".debug$S" in an and (b".text$x" in an or b".xdata$x" in an)
            )
            nodes.append(
                (
                    s,
                    True,
                    (
                        size,
                        fl & 0x00F000E0,
                        hashlib.sha1(body).digest(),
                        tuple((va, ty) for va, ty, _t in rels),
                        has_eh_debug,
                    ),
                    tuple(t for _v, _y, t in rels),
                )
            )
        graph.update(defs=defs, nodes=nodes, weak=weak_map)
    if want_defs:
        ext_defs["strong"] = strong
        ext_defs["any"] = pick_any
    return res


def _comdats_job(path):
    try:
        g = {}
        return text_comdats(path, g), g
    except Exception:  # noqa: BLE001  (not a plain COFF object: nothing to order)
        return [], {}


def _comdats_ext_job(path):
    """Single-pass worker for pure_link.py: returns (comdats, graph, strong_defs, any_defs)."""
    try:
        g, ext = {}, {}
        comdats = text_comdats(path, g, ext)
        return comdats, g, ext.get("strong", set()), ext.get("any", set())
    except Exception:  # noqa: BLE001
        return [], {}, set(), set()


def coff_ext_defs(path):
    """Return (strong_defs, any_defs) of external defined symbols in a COFF .obj.
    strong_defs: non-COMDAT or IMAGE_COMDAT_SELECT_NODUPLICATES (sel == 1).
    any_defs: IMAGE_COMDAT_SELECT_ANY / other pick-any COMDATs."""
    data = Path(path).read_bytes()
    if len(data) < 20:
        return set(), set()
    machine, nsec, _, symptr, nsym, opt, _ = struct.unpack_from("<HHIIIHH", data, 0)
    if machine != 0x14C or not symptr:
        return set(), set()
    flags = [
        struct.unpack_from("<I", data, 20 + opt + k * 40 + 36)[0] for k in range(nsec)
    ]
    strptr = symptr + nsym * 18

    def sname(raw):
        if raw[:4] == b"\0\0\0\0":
            (o,) = struct.unpack_from("<I", raw, 4)
            end = data.find(b"\0", strptr + o)
            return data[strptr + o : end if end >= 0 else None].decode("latin-1")
        return raw.rstrip(b"\0").decode("latin-1")

    sec_sel = {}
    strong, pick_any = set(), set()
    i = 0
    while i < nsym:
        off = symptr + i * 18
        raw = data[off : off + 8]
        val, sec, _typ, stor, aux = struct.unpack_from("<IhHBB", data, off + 8)
        if stor == 3 and aux and val == 0 and 0 < sec <= nsec and sec not in sec_sel:
            sec_sel[sec] = data[off + 18 + 14]
        elif stor == 2 and 0 < sec <= nsec:
            nm = sname(raw)
            if not (flags[sec - 1] & IMAGE_SCN_LNK_COMDAT) or sec_sel.get(sec, 1) == 1:
                strong.add(nm)
            else:
                pick_any.add(nm)
        i += 1 + aux
    return strong, pick_any


def fold_classes(graphs):
    """name -> fold class of every external name an object defines: what /OPT:ICF makes one (read-only COMDAT
    sections of the same size, characteristics, bytes and relocations whose targets fold alike, to a fixed point;
    a name stands for its first definition in link order; weak externals without a strong definition resolve to
    their COFF TagIndex default target; static targets are their sections, so two functions with exception handling
    fold when their handlers and tables do)."""
    gid, first = {}, {}
    weak_all = []
    for rank, g in enumerate(graphs):
        for s, *_ in g.get("nodes", ()):
            gid[(rank, s)] = len(gid)
        for n, sv in g.get("defs", {}).items():
            s, val = sv if isinstance(sv, tuple) else (sv, 0)
            if (rank, s) in gid:
                first.setdefault(n, (gid[(rank, s)], val))
        for wnm, tgt in g.get("weak", {}).items():
            weak_all.append((rank, wnm, tgt))
    # Resolve COFF weak externals (e.g. ??_E -> ??_G) to their default target unless a
    # regular external definition exists somewhere in the link.
    for _ in range(4):
        changed = False
        for rank, wnm, tgt in weak_all:
            if wnm in first:
                continue
            if tgt[0] == "n":
                if tgt[1] in first:
                    first[wnm] = first[tgt[1]]
                    changed = True
            elif tgt[0] == "s":
                if (rank, tgt[1]) in gid:
                    first[wnm] = (gid[(rank, tgt[1])], tgt[2])
                    changed = True
        if not changed:
            break
    n_nodes = len(gid)
    cls = [0] * n_nodes
    tg = [None] * n_nodes
    ids = {}
    next_id = 0
    foldable_nodes = []
    for rank, g in enumerate(graphs):
        for s, foldable, k, targets in g.get("nodes", ()):
            i = gid[(rank, s)]
            if not foldable:
                cls[i] = next_id
                next_id += 1
            else:
                c = ids.get(k)
                if c is None:
                    c = next_id
                    ids[k] = c
                    next_id += 1
                cls[i] = c
                foldable_nodes.append((i, rank, targets))
    # Only foldable nodes in multi-element classes can ever split further.
    counts = collections.Counter(cls[i] for i, _, _ in foldable_nodes)
    active = []
    for i, rank, targets in foldable_nodes:
        if counts[cls[i]] > 1:
            tg[i] = tuple(
                first.get(t[1], t[1])
                if t[0] == "n"
                else (gid.get((rank, t[1]), -1), t[2])
                for t in targets
            )
            active.append(i)
    del foldable_nodes, ids
    while active:
        groups = collections.defaultdict(list)
        old_classes = set()
        for i in active:
            ci = cls[i]
            old_classes.add(ci)
            sig = (
                ci,
                tuple(
                    (cls[t[0]], t[1])
                    if isinstance(t, tuple)
                    and len(t) == 2
                    and isinstance(t[0], int)
                    and t[0] >= 0
                    else cls[t]
                    if isinstance(t, int)
                    else t
                    for t in tg[i]
                ),
            )
            groups[sig].append(i)
        if len(groups) == len(old_classes):
            break
        next_active = []
        for members in groups.values():
            cid = next_id
            next_id += 1
            if len(members) > 1:
                for i in members:
                    cls[i] = cid
                next_active.extend(members)
            else:
                cls[members[0]] = cid
        active = next_active
    return {n: cls[i] if val == 0 else (cls[i], val) for n, (i, val) in first.items()}


def _weak_aliases(graphs):
    """Map unresolved COFF weak external names (e.g. ??_E... with no regular definition) to their
    resolved external target symbol name (e.g. ??_G...)."""
    real_defs = {n for g in graphs for n in g.get("defs", ())}
    raw = {}
    for g in graphs:
        for wnm, tgt in g.get("weak", {}).items():
            if wnm not in real_defs and tgt[0] == "n":
                raw.setdefault(wnm, tgt[1])
    out = {}
    for wnm, tgt in raw.items():
        cur = tgt
        for _ in range(4):
            nxt = raw.get(cur)
            if nxt is None or nxt == cur:
                break
            cur = nxt
        out[wnm] = cur
    return out


def _propagate_weak(known, weak_alias, new=None):
    """Propagate proven exe addresses bidirectionally across unresolved weak-external aliases."""
    if not weak_alias:
        return 0
    added = 0
    for wnm, tgt in weak_alias.items():
        if wnm in known and tgt not in known:
            known[tgt] = known[wnm]
            if new is not None:
                new[tgt] = known[wnm]
            added += 1
        elif tgt in known and wnm not in known:
            known[wnm] = known[tgt]
            if new is not None:
                new[wnm] = known[tgt]
            added += 1
    return added


def _known_data_addresses():
    """name -> exe address for uniquely placed external data items (vftables, strings, globals,
    float constants, RTTI, throw info) from build/link/data/items.json, when present."""
    items_path = L.LINK / "data" / "items.json"
    if not items_path.is_file():
        return {}
    items = json.loads(items_path.read_text(encoding="utf-8"))
    by_name = collections.defaultdict(set)
    for it in items:
        addr_s = it.get("address")
        nm = it.get("name")
        if addr_s and nm and it.get("external") and it.get("status") == "identical":
            by_name[nm].add(int(addr_s, 16) + int(it.get("value", 0)))
    return {n: next(iter(v)) for n, v in by_name.items() if len(v) == 1}


@functools.lru_cache(maxsize=1)
def _exe_text_bytes():
    import pefile

    pe = pefile.PE(str(daodb.EXE), fast_load=True)
    try:
        sec = next(s for s in pe.sections if s.Name.rstrip(b"\0") == b".text")
        return (
            pe.OPTIONAL_HEADER.ImageBase + sec.VirtualAddress,
            sec.get_data(),
        )
    finally:
        pe.close()


def _targets(body, rels, a, t0, text):
    """None when body (its relocated fields masked) differs from the exe's bytes at a; else [(target name, exe
    address)] for its rel32 and absolute references to external names."""
    o, size = a - t0, len(body)
    if o < 0 or o + size > len(text):
        return None
    if not rels:
        return [] if text[o : o + size] == body else None
    if size and rels[0][0] > 0 and body[0] != text[o]:
        return None
    mine, theirs = bytearray(body), bytearray(text[o : o + size])
    for va, ty, _t in rels:
        if ty in (6, 0x14) and va + 4 <= size:
            mine[va : va + 4] = theirs[va : va + 4] = b"\0\0\0\0"
    if mine != theirs:
        return None
    out = []
    for va, ty, tgt in rels:
        if not isinstance(tgt, str) or va + 4 > size or ty not in (6, 0x14):
            continue
        (d,) = struct.unpack_from("<i", text, o + va)
        (add,) = struct.unpack_from("<i", body, va)
        out.append(
            (tgt, (a + va + 4 + d - add if ty == 0x14 else d - add) & 0xFFFFFFFF)
        )
    return out


def refute(lists, known, cls):
    """Names whose proven address the code at it contradicts: more copies whose bytes equal the exe's there but whose
    references reach another address than their target's proven one (or one its fold class proves) than copies whose
    references all agree."""
    t0, text = _exe_text_bytes()
    at = collections.defaultdict(set)
    for n, a in known.items():
        at[cls.get(n, n)].add(a)
    score = collections.defaultdict(lambda: [0, 0])
    for comdats in lists:
        for name, _external, (_s, _al, _dg, rels), body in comdats:
            if name.startswith("__") or name not in known:
                continue
            checked = [
                (t, d)
                for t, d in _targets(body, rels, known[name], t0, text) or ()
                if t in known
            ]
            if checked:
                bad = any(
                    d != known[t] and d not in at[cls.get(t, t)] for t, d in checked
                )
                score[name][1 if bad else 0] += 1
    return {n for n, (good, bad) in score.items() if bad > good}


def unlike(lists, known, skip=()):
    """Names proven at an address whose code is none of our copies': every copy's bytes (relocated fields masked)
    differ from the exe's there. Often the callers that proved it call a sibling instance under this name (a container
    declared with another element type in their file), and the exe function with our bytes is elsewhere."""
    t0, text = _exe_text_bytes()
    same, seen = set(), set()
    for rank, comdats in enumerate(lists):
        if rank in skip:
            continue
        for name, _external, (_s, _al, _dg, rels), body in comdats:
            if name.startswith("__") or name not in known or name in same:
                continue
            seen.add(name)
            if _targets(body, rels, known[name], t0, text) is not None:
                same.add(name)
    return seen - same


def known_by_name(lists, known, cls, ex, skip=(), held=None):
    """Proven addresses for COMDATs nothing calls (exported default constructor closures, functions reached from data
    only): the address library's function of the same name (last two components, linklib.alias_table; an overload or
    template instance among several: the candidates) whose bytes equal ours outside the relocations, the one such
    candidate, every reference we can check reaching its target's proven address, and no other function proven there.
    Returns {name: address}."""
    t0, text = _exe_text_bytes()
    taken = {a for a in known.values()}
    at_cls = collections.defaultdict(set)
    for n, a in known.items():
        at_cls[cls.get(n, n)].add(a)
    bodies = {}
    for rank, comdats in enumerate(lists):
        if rank in skip:
            continue
        for name, external, (_s, _al, _dg, rels), body in comdats:
            if (
                external
                and name not in known
                and not name.startswith("__")
                and name not in bodies
            ):
                bodies[name] = (body, rels)
    at, _how = L.alias_table(set(bodies), {}, allow_template_strip=True)
    out = {}
    for name, r in at.items():
        cands = (
            [int(r["address"], 16)]
            if r["address"]
            else [int(a, 16) for a in r.get("candidates", ())]
        )
        body, rels = bodies[name]
        good = []
        for a in cands:
            if (
                not ex["lo"] <= a < ex["text_x"]
                or a in taken
                or (held or {}).get(a, cls.get(name)) != cls.get(name)
            ):
                continue
            tg = _targets(body, rels, a, t0, text)
            if tg is not None and all(
                d == known[t] or d in at_cls[cls.get(t, t)] for t, d in tg if t in known
            ):
                good.append(a)
        if len(good) == 1:
            out[name] = good[0]
    return out


def known_by_bytes(lists, known, cls, ex, skip=(), held=None, known_data=None):
    """Proven addresses for COMDATs no name or caller places: /OPT:ICF leaves one copy of any code, so a COMDAT whose
    references have proven addresses (in .text or uniquely placed external data in items.json) and whose bytes,
    references included, equal exactly one exe function (padding after it only) is that function. Also matches
    functions (>= 16B) whose every rel32 (.text) call/jump is proven and whose bytes + all proven .text/data
    references match a single globally unique (untaken) exe function (e.g. functions with EH handler relocations).
    Returns {name: address}."""
    t0, text = _exe_text_bytes()
    starts = [a for a in ex["fns"] if a < ex["text_x"]]
    nxt = dict(zip(starts, starts[1:] + [ex["text_x"]], strict=False))
    lens = (8, 6, 4, 3)
    index = {n: collections.defaultdict(list) for n in lens}
    for a in starts:
        o = a - t0
        for n in lens:
            index[n][text[o : o + n]].append(a)
    taken = set(known.values())
    known_data = known_data or {}
    at_cls = collections.defaultdict(set)
    for n, a in known.items():
        at_cls[cls.get(n, n)].add(a)

    def _ref_ok(t, d):
        if t in known:
            return d == known[t] or d in at_cls[cls.get(t, t)]
        if t in known_data:
            return d == known_data[t]
        return True

    out, partial, seen = {}, {}, set()
    for rank, comdats in enumerate(lists):
        if rank in skip:
            continue
        for name, external, (size, _al, _dg, rels), body in comdats:
            if (
                not external
                or name in known
                or name in seen
                or name.startswith("__")
                or size < 4
            ):
                continue
            all_known = all(
                isinstance(t, str) and (t in known or t in known_data)
                for _v, _y, t in rels
            )
            all_rel32_known = (
                not all_known
                and size >= 16
                and all(
                    isinstance(t, str) and t in known
                    for _v, ty, t in rels
                    if ty == 0x14
                )
            )
            if not all_known and not all_rel32_known:
                continue  # a .text reference we cannot check: the bytes alone do not tell
            seen.add(name)
            first = min([va for va, *_ in rels] + [size])
            n = next((n for n in lens if n <= first), None)
            if n is None:
                continue
            good = []
            for a in index[n].get(body[:n], ()):
                if (
                    (all_known and a in taken)
                    or nxt[a] - a < size
                    or text[a - t0 + size : nxt[a] - t0].strip(b"\xcc\x90")
                ):
                    continue
                tg = _targets(body, rels, a, t0, text)
                if tg is not None and all(_ref_ok(t, d) for t, d in tg):
                    good.append(a)
                    if len(good) > 1:
                        break
            c = cls.get(name, name)
            if len(good) == 1 and (held or {}).get(good[0], c) == c:
                if all_known:
                    out[name] = good[0]
                elif good[0] not in taken:
                    partial[name] = good[0]
    if partial:
        by_addr = collections.defaultdict(set)
        for n, a in partial.items():
            by_addr[a].add(cls.get(n, n))
        out.update({n: a for n, a in partial.items() if len(by_addr[a]) == 1})
    return out


def known_from_code(lists, known, cls, ex, held=None, weak_alias=None):
    """More proven addresses, from code that is not annotated: a COMDAT of ours whose exe address is known (its name,
    or a COMDAT it folds with) and whose bytes equal the exe's there outside its relocations proves the targets of its
    calls and jumps (rel32) and its absolute references into .text: ~string at its address proves _Tidy, which only
    such code calls. Every copy that matches votes; a strict majority proves; repeated to a fixed point. Returns
    {name: address} of the new ones."""
    t0, text = _exe_text_bytes()
    known = dict(known)
    new = {}
    _propagate_weak(known, weak_alias, new)
    for _ in range(16):
        at = dict(known)
        for n, c in cls.items():
            if n in known and c not in at:
                at[c] = known[n]
        votes = collections.defaultdict(collections.Counter)
        for comdats in lists:
            for name, external, (_s, _al, _dg, rels), body in comdats:
                a = known.get(name)
                if a is None and external:
                    a = at.get(cls.get(name))
                if a is None:
                    continue
                for tgt, d in _targets(body, rels, a, t0, text) or ():
                    if (
                        tgt not in known
                        and not tgt.startswith("__")
                        and ex["lo"] <= d < ex["text_x"]
                        and (held or {}).get(d, cls.get(tgt, tgt)) == cls.get(tgt, tgt)
                    ):
                        votes[tgt][d] += 1
        added = 0
        for n, c in votes.items():
            (a, k), *rest = c.most_common()
            if k > sum(v for _, v in rest):
                known[n] = new[n] = a
                added += 1
        added += _propagate_weak(known, weak_alias, new)
        if not added:
            break
    return new


def kept_copies(lists, ordered, kept, known, outdir):
    """Check whether the copy the link keeps of each proven COMDAT (the first object's in link
    order) matches the exe's code at its proven address (bytes equal, relocated fields masked).
    Any proven COMDAT whose kept copy differs while a later object's matches is recorded in
    outdir/order-copies.json. Returns stats Counter."""
    t0, text = _exe_text_bytes()
    bad, stats = {}, collections.Counter()
    for name, rank in kept.items():
        if name not in known:
            continue
        c = next(c for c in lists[rank] if c[0] == name)
        if _targets(c[3], c[2][3], known[name], t0, text) is not None:
            stats["proven: the copy the link keeps has the exe bytes"] += 1
        else:
            bad[name] = []
    for rank, comdats in enumerate(lists):
        for name, external, (_s, _al, _dg, rels), body in comdats:
            if (
                name in bad
                and external
                and rank != kept[name]
                and _targets(body, rels, known[name], t0, text) is not None
            ):
                bad[name].append(rank)
    later = {n: [ordered[r] for r in v] for n, v in bad.items() if v}
    stats["proven: the kept copy differs, a later object's has the exe bytes"] = len(
        later
    )
    stats["proven: no copy of ours has the exe bytes"] = len(bad) - len(later)
    (Path(outdir) / "order-copies.json").write_text(
        json.dumps(
            {
                n: dict(
                    address="0x%08X" % known[n],
                    kept=ordered[kept[n]],
                    exe_bytes_in=v[:4],
                    objects_with_them=len(v),
                )
                for n, v in sorted(later.items())
            },
            indent=1,
        ),
        encoding="utf-8",
    )
    return stats


# ---------------------------------------------------------------------------------------------- link-order manifest
def manifest(srcs, funcs, ex, tu_path=TU_MAP):
    """The link-order manifest: tools/tu_map.py's proposed original objects in exe order, each with the src files whose
    annotated functions it holds; and what using our files as objects costs (files of one original object that
    interleave in the exe, files spanning several original objects)."""
    tu = json.loads(Path(tu_path).read_text(encoding="utf-8"))
    objs = sorted(tu["objects"], key=lambda o: int(o["start"], 16))
    starts = [int(o["start"], 16) for o in objs]
    ends = [int(o["end"], 16) for o in objs]
    srcset = set(srcs)
    main = sorted(
        (addr, src)
        for src, addr, _s, _r in funcs
        if src in srcset and addr < ex["text_x"]
    )
    per_obj = collections.defaultdict(collections.Counter)
    per_file = collections.defaultdict(collections.Counter)
    outside = 0
    for addr, src in main:
        i = bisect.bisect_right(starts, addr) - 1
        if i < 0 or addr > ends[i]:
            outside += 1
            continue
        per_obj[i][src] += 1
        per_file[src][i] += 1
    # interleaving: in exe order, a function whose file already had a run that ended before it is out of place when
    # our files are linked as whole objects (each file's functions together)
    runs = collections.Counter()
    displaced, prev = collections.Counter(), None
    for _addr, src in main:
        if src != prev:
            runs[src] += 1
        if runs[src] > 1:
            displaced[src] += 1
        prev = src
    first = {}
    for addr, src in main:
        first.setdefault(src, addr)
    rows = []
    for i, o in enumerate(objs):
        files = per_obj.get(i)
        if not files:
            continue
        rows.append(
            dict(
                start=o["start"],
                end=o["end"],
                keys=o["keys"][:6],
                confidence=o.get("confidence"),
                files=[
                    [s, n] for s, n in sorted(files.items(), key=lambda x: first[x[0]])
                ],
                split_files=sorted(s for s in files if len(per_file[s]) > 1),
            )
        )
    multi = [r for r in rows if len(r["files"]) > 1]
    spanning = {s: len(c) for s, c in per_file.items() if len(c) > 1}
    stats = dict(
        tu_objects_with_our_functions=len(rows),
        one_file=sum(1 for r in rows if len(r["files"]) == 1 and not r["split_files"]),
        several_files=len(multi),
        functions_in_several_file_objects=sum(n for r in multi for _, n in r["files"]),
        files_spanning_objects=len(spanning),
        functions_in_spanning_files=sum(sum(per_file[s].values()) for s in spanning),
        annotated_in_text=len(main),
        outside_tu_objects=outside,
        files_interleaved=len(displaced),
        functions_displaced_by_file_order=sum(displaced.values()),
    )
    return dict(
        stats=stats,
        objects=rows,
        spanning=dict(sorted(spanning.items(), key=lambda x: -x[1])[:200]),
    )


# ------------------------------------------------------------------------------------------------------------ measure
def read_map(path):
    """The map's section groups [(section, start offset, length, name)], and its symbols: [(name, address, section,
    offset, object)] (public and static, absolute symbols left out)."""
    groups, syms = [], []
    for line in Path(path).read_text(errors="replace").splitlines():
        m = re.match(
            r"\s*([0-9a-fA-F]{4}):([0-9a-fA-F]{8}) ([0-9a-fA-F]{8})H (\S+)\s+(CODE|DATA)",
            line,
        )
        if m:
            groups.append(
                (
                    int(m.group(1), 16),
                    int(m.group(2), 16),
                    int(m.group(3), 16),
                    m.group(4),
                )
            )
            continue
        p = line.split()
        if (
            len(p) >= 3
            and re.fullmatch(r"[0-9a-fA-F]{4}:[0-9a-fA-F]{8}", p[0])
            and not p[0].startswith("0000:")
            and re.fullmatch(r"[0-9a-fA-F]{8}", p[2])
        ):
            sec, off = p[0].split(":")
            syms.append((p[1], int(p[2], 16), int(sec, 16), int(off, 16), p[-1]))
    return groups, syms


def group_of(groups, sec, off):
    best = None
    for s, start, _length, name in groups:
        if s == sec and start <= off:
            best = name
    return best


def lis_length(seq):
    tails = []
    for x in seq:
        i = bisect.bisect_left(tails, x)
        if i == len(tails):
            tails.append(x)
        else:
            tails[i] = x
    return len(tails)


def runs_of(pairs):
    """pairs [(exe, ours)] sorted by exe -> runs of one displacement: [(first exe, count, displacement)]."""
    out = []
    for e, o in pairs:
        d = o - e
        if out and out[-1][2] == d:
            out[-1][1] += 1
        else:
            out.append([e, 1, d])
    return out


def symbol_kind(name):
    if name.startswith(("??_E", "??_G")):
        return "deleting destructor"
    if "@std@@" in name or "@stdext@@" in name:
        return "STL"
    if "?$" in name:
        return "template instance"
    if name.startswith(("??__E", "??__F")):
        return "initializer/atexit"
    return "other function"


def exe_kind(ex, x):
    b = ex["bucket"].get(x, "unknown")
    if b == "ThirdParty:STL":
        return "STL"
    if b.startswith(("ThirdParty:", "Compiler", "Linker:")):
        return b
    n = ex["names"].get(x) or ""
    if not n:
        return "unnamed"
    if "deleting destructor" in n:
        return "deleting destructor"
    if "<" in n:
        return "template instance"
    if n.startswith("Stub::"):
        return "Stub:: (ICF fold)"
    return "engine, not annotated"


def pure_order_file(
    ordered,
    objs_dir,
    annotated_by_sym,
    jobs,
    path,
    known=None,
    members=None,
    trusted=(),
    identical=None,
    ex=None,
    precomputed=None,
):
    """Write a pure-MSVC /ORDER file directly from unmodified plain .obj files (zero COFF
    rewrites, zero __dao_ symbols). Uses real C++ mangled symbol names: annotated functions
    (annotated_by_sym: {sym: exe_addr}), proven COMDATs (known, identical, known_by_name,
    known_from_code, known_by_bytes, minus refuted), grouped by /OPT:ICF fold classes.
    precomputed: optional {Path: (comdats, graph)} map to avoid re-parsing .obj files."""
    from concurrent.futures import ProcessPoolExecutor

    known = dict(known or {})
    identical = identical or {}
    stats0 = collections.Counter()
    for n, a in identical.items():
        stats0[
            "identical code: proven by it alone"
            if n not in known
            else "identical code: agrees with the learned address"
            if known[n] == a
            else "identical code: replaces a learned address"
        ] += 1
        known[n] = a
    # Annotated functions are authoritative over learned/heuristic addresses.
    for sym, a in annotated_by_sym.items():
        known[sym] = a

    members = members or {}
    paths = [Path(s) if s in members else objs_dir / (s + ".obj") for s in ordered]
    if precomputed is not None and all(p in precomputed for p in paths):
        lists = [precomputed[p][0] for p in paths]
        graphs = [precomputed[p][1] for p in paths]
        results = None
    else:
        with ProcessPoolExecutor(jobs) as pool:
            results = list(pool.map(_comdats_job, paths, chunksize=32))
        lists, graphs = [r[0] for r in results], [r[1] for r in results]

    rows, seen, stats, fallback, kept = [], set(), stats0, {}, {}
    far = 1 << 40
    for rank, comdats in enumerate(lists):
        is_member = ordered[rank] in members
        if is_member:
            anchor = members[ordered[rank]]
        else:
            ann = [annotated_by_sym[n] for n, *_ in comdats if n in annotated_by_sym]
            anchor = min(ann) if ann else far
        for idx, (name, external, *_) in enumerate(comdats):
            if not is_member and name in annotated_by_sym:
                anchor = annotated_by_sym[name]
            if not external:
                stats["static (cannot be ordered)"] += 1
                continue
            if name in seen:
                stats["duplicate COMDAT (listed with its first object)"] += 1
                continue
            if len(name) > ORDER_NAME_MAX:
                stats["name too long for /ORDER"] += 1
                continue
            seen.add(name)
            kept[name] = rank
            fallback[name] = anchor
            if name in annotated_by_sym:
                rows.append([annotated_by_sym[name], rank, idx, name])
                stats["annotated"] += 1
            elif name in known:
                rows.append([known[name], rank, idx, name])
                stats["other external, at its proven exe address"] += 1
            else:
                rows.append([anchor, rank, idx, name])
                stats["other external, after an annotated function of its object"] += 1

    cls = fold_classes(graphs)
    weak_alias = _weak_aliases(graphs)
    del graphs, results

    # Propagate proven addresses across unresolved COFF weak-external aliases (e.g. ??_E -> ??_G
    # from data_compare's inferred_names.json or vftable references).
    _propagate_weak(known, weak_alias)

    ann_set = set(annotated_by_sym)
    refuted = refute(lists, known, cls) - set(trusted) - ann_set
    ann_at = {
        annotated_by_sym[n]: cls.get(n, n)
        for c in lists
        for n, *_ in c
        if n in annotated_by_sym
    }
    refuted |= {
        n
        for n, a in known.items()
        if a in ann_at and cls.get(n, n) != ann_at[a] and n not in ann_set
    }
    for n in refuted:
        known.pop(n, None)
    stats[
        "proven address refuted (by the code at it, or an annotated function holds it)"
    ] = len(refuted & set(fallback))

    ex = ex or exe_text()
    member_ranks = {r for r, o in enumerate(ordered) if o in members}
    aside = {
        n: known.pop(n)
        for n in unlike(lists, known, skip=member_ranks) - set(trusted) - ann_set
    }
    named = known_by_name(
        lists, known, cls, ex, skip=member_ranks, held=ann_at
    )
    stats["other external, at the address of its name whose bytes are ours"] = len(named)
    known.update(named)
    _propagate_weak(known, weak_alias)
    more = known_from_code(lists, known, cls, ex, held=ann_at, weak_alias=weak_alias)
    stats[
        "other external, at an address proven by matching code that is not annotated"
    ] = len(more)
    known.update(more)
    known_data = _known_data_addresses()
    same = known_by_bytes(
        lists, known, cls, ex, skip=member_ranks, held=ann_at, known_data=known_data
    )
    stats["other external, at the one exe function with its bytes and references"] = len(
        same
    )
    known.update(same)
    _propagate_weak(known, weak_alias)
    more = known_from_code(lists, known, cls, ex, held=ann_at, weak_alias=weak_alias)
    stats[
        "other external, at an address proven by matching code that is not annotated"
    ] += len(more)
    known.update(more)
    moved = {n for n in aside if n in known}
    stats[
        "proven address of code unlike ours, moved to the exe function with our code"
    ] = len(moved & set(fallback))
    for n, a in aside.items():
        known.setdefault(n, a)

    for row in rows:
        if row[3] not in ann_set:
            row[0] = known.get(row[3], fallback[row[3]])

    t0_exe, text_exe = _exe_text_bytes()
    comdat_bytes = {}
    for rank, comdats in enumerate(lists):
        for name, external, (_s, _al, _dg, rels), body in comdats:
            if external and name in kept and kept[name] == rank:
                comdat_bytes[name] = (body, rels)

    def _bytes_match(sym, addr):
        b_info = comdat_bytes.get(sym)
        return bool(
            b_info and _targets(b_info[0], b_info[1], addr, t0_exe, text_exe) is not None
        )

    # A fold class places its single surviving COMDAT at its best verified exe address:
    #   tier 0: annotated function (ground truth; lowest annotated address wins, never
    #           dragged away by a non-annotated proven binding).
    #   tier 1: non-annotated proven with matching exe bytes and no ann_at conflict;
    #           when multiple addresses appear in one fold class (e.g. a few minority
    #           symbols crossing Bucket A vs Bucket B /Z7 debug-info boundaries), pick
    #           the majority-voted exe address (ties broken by lowest address/object)
    #           so 1-8 cross-bucket symbols cannot hijack a 100-230 symbol class and
    #           collide with the other bucket's copy.
    #   tier 2: proven without verified exe bytes (majority-voted, then lowest).
    #   tier 3: unproven fallback (earliest object).
    cls_tier0 = {}  # c -> best [addr, rank, idx]
    cls_votes = {1: collections.defaultdict(collections.Counter), 2: collections.defaultdict(collections.Counter)}
    cls_pos = {1: {}, 2: {}}  # (c, addr) -> earliest [addr, rank, idx]
    cls_ident = {1: set(), 2: set()}  # (c, addr) with identical match
    cls_tier3 = {}  # c -> earliest [addr, rank, idx]
    for row in rows:
        sym = row[3]
        c = cls.get(sym, sym)
        addr = int(row[0])
        pos = row[:3]
        if sym in ann_set:
            if c not in cls_tier0 or pos < cls_tier0[c]:
                cls_tier0[c] = pos
        elif (
            sym in known
            and ann_at.get(addr, c) == c
            and _bytes_match(sym, addr)
        ):
            cls_votes[1][c][addr] += 1
            key = (c, addr)
            if key not in cls_pos[1] or pos < cls_pos[1][key]:
                cls_pos[1][key] = pos
            if sym in identical and identical[sym] == addr:
                cls_ident[1].add(key)
        elif sym in known:
            cls_votes[2][c][addr] += 1
            key = (c, addr)
            if key not in cls_pos[2] or pos < cls_pos[2][key]:
                cls_pos[2][key] = pos
            if sym in identical and identical[sym] == addr:
                cls_ident[2].add(key)
        else:
            if c not in cls_tier3 or pos < cls_tier3[c]:
                cls_tier3[c] = pos

    def _ranked_candidates(c, t):
        # Returns [(addr, votes, pos)] sorted by (-votes, pos)
        vc = cls_votes[t].get(c)
        if not vc:
            return []
        return sorted(
            ((a, cnt, cls_pos[t][(c, a)]) for a, cnt in vc.items()),
            key=lambda x: (-x[1], x[2]),
        )

    lead = {}  # c -> (tier, [addr, rank, idx], vote_count)
    tier1_alts = {}  # c -> [(addr, votes, pos)] for re-homing if first choice collides
    all_classes = {cls.get(r[3], r[3]) for r in rows}
    for c in all_classes:
        if c in cls_tier0:
            lead[c] = (0, cls_tier0[c], 0)
        elif c in cls_votes[1]:
            cands = _ranked_candidates(c, 1)
            a0, v0, p0 = cands[0]
            lead[c] = (1, p0, v0)
            if len(cands) > 1:
                tier1_alts[c] = cands[1:]
        elif c in cls_votes[2]:
            cands = _ranked_candidates(c, 2)
            a0, v0, p0 = cands[0]
            lead[c] = (2, p0, v0)
        else:
            lead[c] = (3, cls_tier3[c], 0)

    # At most one fold class may occupy any proven exe address (unless it's a library member's
    # fallback anchor): when two non-folding classes claim the same exe address (e.g. a sibling
    # template instance bound by a caller to the exe's primary instance), placing both inserts
    # extra bytes right in the middle of .text. Keep the single best fold class at each address
    # (annotated > highest vote count > identical > bytes-match-exe > earliest object).
    # Losing non-annotated classes try their next-best unoccupied verified (tier-1) address
    # before being moved to far.
    by_addr_cls = collections.defaultdict(dict)
    for c, (tier, pos, vcnt) in lead.items():
        if tier == 3:
            continue
        addr = int(pos[0])
        is_ann = 0 if tier == 0 else 1
        is_ident = 0 if (tier in (1, 2) and (c, addr) in cls_ident[tier]) else 1
        is_bytes = 0 if tier in (0, 1) else 1
        by_addr_cls[addr][c] = (is_ann, -vcnt, is_ident, is_bytes, pos[1], pos[2])

    occupied = set(by_addr_cls)
    losers = []
    for addr, cmap in by_addr_cls.items():
        if len(cmap) <= 1:
            continue
        winner = min(cmap, key=lambda c: cmap[c])
        for c in cmap:
            if c != winner and cmap[c][0] > 0:
                losers.append((c, addr))

    demoted_classes = set()
    # Try to re-home losing classes with unoccupied verified tier-1 alternatives first
    # (deterministic order: highest alternative vote count, then lowest address/object).
    rehome_order = []
    for c, orig_addr in losers:
        alts = tier1_alts.get(c)
        if alts:
            rehome_order.append((-alts[0][1], alts[0][2], c, orig_addr, alts))
        else:
            demoted_classes.add((orig_addr, c))
    rehome_order.sort()
    for _nv, _p, c, orig_addr, alts in rehome_order:
        placed = False
        for alt_addr, alt_v, alt_pos in alts:
            if alt_addr not in occupied and ann_at.get(alt_addr, c) == c:
                lead[c] = (1, alt_pos, alt_v)
                occupied.add(alt_addr)
                stats["collision loser re-homed to unoccupied verified address"] += 1
                placed = True
                break
        if not placed:
            demoted_classes.add((orig_addr, c))

    for row in rows:
        c = cls.get(row[3], row[3])
        lpos = lead[c][1]
        if lpos != row[:3]:
            if row[0] != lpos[0]:
                stats["folded with another COMDAT, moved to its place"] += 1
            row[0:3] = lpos[:2] + [lpos[2] + 0.5]

    for row in rows:
        c = cls.get(row[3], row[3])
        if (
            lead[c][0] == 3
            and ordered[int(row[1])] not in members
        ):
            row[0] = far
            stats["unproven, after all proven ones"] += 1
        elif (int(row[0]), c) in demoted_classes and ordered[int(row[1])] not in members:
            row[0] = far
            stats["duplicate non-folding claimant at proven address, moved to end"] += 1

    # /OPT:ICF folds a class whatever /ORDER lists, and keeps a member of its own choosing (not
    # the first listed, not the first object); the folded body goes where that member is listed,
    # or after every listed COMDAT when it is not listed (dev/order-icf-audit.md). So a fold class
    # is listed whole or not at all: a class the rules above listed only in part (library-member
    # rows keep their place while their non-member twins go to the end) is listed whole, at its
    # listed lead.
    listed_at = {}
    for row in rows:
        if row[0] != far:
            c = cls.get(row[3], row[3])
            if c not in listed_at or row[:3] < listed_at[c]:
                listed_at[c] = row[:3]
    for row in rows:
        if row[0] == far:
            c = cls.get(row[3], row[3])
            if c in listed_at:
                row[0:3] = listed_at[c]
                stats["fold class listed in part: member listed with the rest"] += 1

    rows.sort()
    (path.parent / "order-proven.json").write_text(
        json.dumps(
            dict(
                proven={
                    n: "0x%08X" % a for n, a in sorted(known.items()) if n in fallback
                },
                refuted=sorted(refuted & set(fallback)),
                unproven=sorted(r[3] for r in rows if r[0] == far),
            ),
            indent=0,
        ),
        encoding="utf-8",
    )
    got = kept_copies(
        lists,
        ordered,
        kept,
        {n: a for n, a in known.items() if n in fallback and n not in ann_set},
        path.parent,
    )
    stats.update(got)

    # link.exe adds the C prefix '_' to a name without '?': give C names without it.
    # Omit unproven/demoted tail rows (row[0] == far): link.exe automatically places unlisted
    # COMDATs after all listed ones in object order, cutting ~32K lines from order.txt with
    # identical VAs for every proven/annotated function and identical section sizes.
    path.write_text(
        "\n".join(n if n.startswith("?") else n[1:] for k, *_r, n in rows if k != far)
        + "\n",
        encoding="ascii",
        errors="replace",
    )
    return dict(stats)


def measure_text(groups, syms, funcs, ex, known=None, tu_path=TU_MAP):
    known = known or {}
    at_exe = collections.defaultdict(set)
    for n, a in known.items():
        at_exe[a].add(n)
    ours = {}
    text_syms = []
    sym_to_va = {}
    for name, addr, sec, off, obj in syms:
        g = group_of(groups, sec, off)
        if g == ".text" or (g or "").startswith(".text"):
            text_syms.append((addr, name, g, obj))
            sym_to_va.setdefault(name, addr)
        if name.startswith("__dao_"):
            ours.setdefault(int(name[6:], 16), addr)
    if not ours:
        for _src, addr, sym, _r in funcs:
            if sym in sym_to_va:
                ours.setdefault(addr, sym_to_va[sym])
    text_syms.sort()
    our_addrs = sorted({a for a, *_ in text_syms})
    our_name = {}
    for a, name, _g, _o in text_syms:
        if a not in our_name or name.startswith("__dao_"):
            our_name[a] = name
    our_annotated_vas = set(ours.values())
    src_of = {}
    for src, addr, _s, _r in funcs:
        src_of.setdefault(addr, src)
    annotated = sorted(src_of)
    linked = [(a, ours[a]) for a in annotated if a in ours]
    exact = [a for a, o in linked if a == o]
    by_bucket = collections.defaultdict(lambda: [0, 0])
    for a, o in linked:
        b = ex["bucket"].get(a, "unknown")
        b = b if b.startswith(("ThirdParty:", "Compiler", "Linker")) else "engine"
        by_bucket[b][0] += 1
        by_bucket[b][1] += a == o
    # first divergence: the first annotated function (exe order) not at its address
    first = next(((a, o) for a, o in linked if a != o), None)
    prev_ok = max((a for a in exact if not first or a < first[0]), default=None)
    fns = ex["fns"]

    def exe_next(a):
        i = bisect.bisect_right(fns, a)
        return fns[i] if i < len(fns) else ex["hi"]

    def our_next(o):
        i = bisect.bisect_right(our_addrs, o)
        return our_addrs[i] if i < len(our_addrs) else o

    runs = runs_of(linked)
    placed_rel = sum(n for _, n, _ in runs if n >= RUN_MIN)
    # order: by our address, the exe addresses should increase
    by_ours = [a for a, o in sorted(linked, key=lambda x: x[1])]
    in_order = lis_length(by_ours)
    breaks = collections.Counter()
    causes = collections.Counter()
    cause_bytes = collections.Counter()
    content = (
        collections.Counter()
    )  # (side, what) -> bytes, between consecutive annotated functions in order
    content_n = collections.Counter()
    our_names = set(our_name.values()) | {n for _a, n, _g, _o in text_syms}
    examples = collections.defaultdict(list)
    for (fa, fo), (ga, go) in zip(linked, linked[1:], strict=False):
        if go - ga == fo - fa:
            continue
        same = src_of[fa] == src_of[ga]
        region = "main" if ga < ex["text_x"] else "later"
        if go < fo:
            breaks["backwards, same file" if same else "backwards, across files"] += 1
            continue
        between = our_addrs[
            bisect.bisect_right(our_addrs, fo) : bisect.bisect_left(our_addrs, go)
        ]
        if any(x in our_annotated_vas for x in between):
            breaks[
                "annotated functions of elsewhere between, same file"
                if same
                else "annotated functions of elsewhere between, across files"
            ] += 1
            continue
        d = (go - fo) - (ga - fa)
        size_d = (our_next(fo) - fo) - (exe_next(fa) - fa)
        xs = fns[bisect.bisect_right(fns, fa) : bisect.bisect_left(fns, ga)]
        for x in xs:
            if x in src_of:
                what = "annotated, not in our image (dropped or folded)"
            elif at_exe.get(x, set()) & our_names:
                what = "in ours elsewhere: " + exe_kind(ex, x)
            else:
                what = "not in ours: " + exe_kind(ex, x)
            content[("exe", what)] += exe_next(x) - x
            content_n[("exe", what)] += 1
        for y in between:
            n = our_name[y]
            what = (
                "the exe has it elsewhere: "
                if n in known and not fa < known[n] < ga
                else "the exe has it here: "
                if n in known
                else "not proven in the exe: "
            ) + symbol_kind(n)
            content[("ours", what)] += our_next(y) - y
            content_n[("ours", what)] += 1
        rest = d - size_d
        kinds = []
        if size_d:
            kinds.append("function extent (size or padding)")
            cause_bytes["function extent (size or padding)"] += abs(size_d)
        if rest > 0:
            kinds.append("ours has code here the exe lacks")
            cause_bytes["ours has code here the exe lacks"] += rest
        elif rest < 0:
            kinds.append("the exe has code here ours lacks")
            cause_bytes["the exe has code here ours lacks"] += -rest
        key = " + ".join(kinds) + (" (same file)" if same else " (object boundary)")
        causes[key] += 1
        if len(examples[key]) < 12 and region == "main":
            exe_between = [
                (x, ex["names"].get(x, ""))
                for x in fns[bisect.bisect_right(fns, fa) : bisect.bisect_left(fns, ga)]
            ]
            our_between = [(x, our_name[x]) for x in between]
            examples[key].append(
                dict(
                    after="0x%08X" % fa,
                    before="0x%08X" % ga,
                    files=[src_of[fa], src_of[ga]],
                    shift=d,
                    extent_diff=size_d,
                    exe_between=["0x%08X %s" % (x, n[:80]) for x, n in exe_between[:6]]
                    + (["... %d" % len(exe_between)] if len(exe_between) > 6 else []),
                    ours_between=["0x%08X %s" % (x, n[:80]) for x, n in our_between[:6]]
                    + (["... %d" % len(our_between)] if len(our_between) > 6 else []),
                )
            )
    longest = sorted(runs, key=lambda r: -r[1])[:25]
    per_object = None
    if Path(tu_path).exists():
        tu = json.loads(Path(tu_path).read_text(encoding="utf-8"))
        objs = sorted(
            (int(o["start"], 16), int(o["end"], 16))
            for o in tu["objects"]
            if not o.get("hard")
        )
        starts = [o[0] for o in objs]
        shifts = collections.defaultdict(set)
        count = collections.Counter()
        for a, o in linked:
            i = bisect.bisect_right(starts, a) - 1
            if i >= 0 and a <= objs[i][1]:
                shifts[i].add(o - a)
                count[i] += 1
        unlinked = collections.Counter()
        for a in annotated:
            if a not in ours:
                i = bisect.bisect_right(starts, a) - 1
                if i >= 0 and a <= objs[i][1]:
                    unlinked[i] += 1
        consistent = [i for i, v in shifts.items() if len(v) == 1 and not unlinked[i]]
        per_object = dict(
            objects_with_annotated=len(shifts),
            one_shift=len(consistent),
            functions_in_them=sum(count[i] for i in consistent),
            one_shift_with_2_or_more=sum(1 for i in consistent if count[i] >= 2),
            at_exe_address=sum(1 for i in consistent if 0 in shifts[i]),
        )
    first_info = None
    if first:
        fa, fo = first
        pa = prev_ok
        first_info = dict(
            function="0x%08X %s" % (fa, ex["names"].get(fa, "")),
            file=src_of[fa],
            ours="0x%08X" % fo,
            shift=fo - fa,
            previous_exact="0x%08X %s" % (pa, ex["names"].get(pa, "")) if pa else None,
            previous_file=src_of.get(pa),
            exe_between=[
                "0x%08X %s" % (x, ex["names"].get(x, "")[:80])
                for x in fns[
                    bisect.bisect_right(fns, pa or ex["lo"]) : bisect.bisect_left(
                        fns, fa
                    )
                ]
            ][:12],
        )
    return dict(
        annotated=len(annotated),
        linked=len(linked),
        exact=len(exact),
        exact_by_bucket={
            b: dict(linked=v[0], exact=v[1])
            for b, v in sorted(by_bucket.items(), key=lambda x: -x[1][0])
        },
        exact_prefix_end="0x%08X" % prev_ok if prev_ok else None,
        first_divergence=first_info,
        runs=len(runs),
        in_runs_of_16_or_more=placed_rel,
        in_order=in_order,
        order_breaks=dict(breaks.most_common()),
        shift_changes=dict(causes.most_common()),
        shift_bytes=dict(cause_bytes.most_common()),
        between_in_order={
            "%s | %s" % k: dict(bytes=v, functions=content_n[k])
            for k, v in content.most_common()
        },
        tu_objects=per_object,
        longest_runs=[
            dict(first="0x%08X" % e, count=n, shift=d) for e, n, d in longest
        ],
        examples=dict(examples),
    )


def measure_data(groups, syms, items_path):
    """Data items placed by data_compare (build/link/data/items.json): exact, constant-displacement runs and order
    agreement, per category."""
    if not Path(items_path).exists():
        return dict(missing=str(items_path))
    items = json.loads(Path(items_path).read_text(encoding="utf-8"))
    ours = {}
    for name, addr, sec, off, _obj in syms:
        ours.setdefault(name, (addr, group_of(groups, sec, off)))
    cats = collections.defaultdict(list)
    for it in items:
        if not it.get("address"):
            continue
        o = ours.get(it["name"])
        if o:
            cats[it["category"]].append((int(it["address"], 16), o[0], o[1]))
    out = {}
    for cat, rows in sorted(cats.items(), key=lambda x: -len(x[1])):
        rows.sort()
        pairs = [(e, o) for e, o, _ in rows]
        runs = runs_of(pairs)
        out[cat] = dict(
            found=len(rows),
            exact=sum(1 for e, o in pairs if e == o),
            in_order=lis_length([e for e, o in sorted(pairs, key=lambda x: x[1])]),
            runs=len(runs),
            in_runs_of_16_or_more=sum(n for _, n, _ in runs if n >= RUN_MIN),
            our_groups=dict(collections.Counter(g for *_, g in rows).most_common(4)),
        )
    return out


def lis_nondecreasing(seq):
    tails = []
    for x in seq:
        i = bisect.bisect_right(tails, x)
        if i == len(tails):
            tails.append(x)
        else:
            tails[i] = x
    return len(tails)


def exe_data_order(ex, items_path=None, tu_path=TU_MAP):
    """Does the exe's data follow its object order? Each data item data_compare placed (items.json) gets the lowest
    .text address that refers to it (the exe's base relocations); per category, the share of items whose first
    referring function, and its proposed original object (tu_map), rise with the item's own address."""
    items_path = items_path or (L.LINK / "data" / "items.json")
    if not Path(items_path).exists():
        return dict(missing=str(items_path))
    import pefile

    pe = pefile.PE(str(daodb.EXE), fast_load=True)
    pe.parse_data_directories(
        directories=[pefile.DIRECTORY_ENTRY["IMAGE_DIRECTORY_ENTRY_BASERELOC"]]
    )
    base = pe.OPTIONAL_HEADER.ImageBase
    sec = next(x for x in pe.sections if x.Name.rstrip(b"\0") == b".text")
    text = sec.get_data()
    first_ref = {}
    for block in pe.DIRECTORY_ENTRY_BASERELOC:
        for e in block.entries:
            if e.type != 3:
                continue
            site = base + e.rva
            if not ex["lo"] <= site < ex["text_x"]:
                continue
            o = site - base - sec.VirtualAddress
            (target,) = struct.unpack_from("<I", text, o)
            if target not in first_ref or site < first_ref[target]:
                first_ref[target] = site
    starts = []
    if Path(tu_path).exists():
        starts = sorted(
            int(o["start"], 16)
            for o in json.loads(Path(tu_path).read_text(encoding="utf-8"))["objects"]
        )
    items = json.loads(Path(items_path).read_text(encoding="utf-8"))
    cats = collections.defaultdict(dict)
    for it in items:
        if it.get("address"):
            a = int(it["address"], 16)
            # a vftable's placed section starts with its complete object locator slot; code refers to the slot after
            r = first_ref.get(a + 4 if it["category"] == "vftable" else a)
            if r:
                cats[it["category"]][a] = r
    out = {}
    for cat, m in sorted(cats.items(), key=lambda x: -len(x[1])):
        seq = [m[a] for a in sorted(m)]
        objs = [bisect.bisect_right(starts, x) for x in seq]
        out[cat] = dict(
            items=len(seq),
            first_reference_rises=lis_length(seq),
            object_rises=lis_nondecreasing(objs) if starts else None,
        )
    return out


def _crt_start(map_path, groups, syms):
    """Lowest .text VA of a libcmt member in the map: matches both LIBCMT:* archive
    members and extracted libobjs/libcmt/*.obj members (via libobjs/placement.json,
    excluding basenames shared with other prebuilt libraries)."""
    unique_libcmt = set()
    libcmt_comdats = set()
    placement_path = Path(map_path).parent / "libobjs" / "placement.json"
    if placement_path.is_file():
        placement = json.loads(placement_path.read_text(encoding="utf-8"))
        by_base = collections.defaultdict(set)
        for r in placement:
            by_base[Path(r["path"]).name.lower()].add(r.get("lib"))
            if r.get("lib") == "libcmt":
                libcmt_comdats.update(r.get("comdats", ()))
        unique_libcmt = {b for b, libs in by_base.items() if libs == {"libcmt"}}
    else:
        # Fallback when measuring a copied .map without sibling libobjs/placement.json
        libcmt_comdats = {
            "??1type_info@@UAE@XZ",
            "_WinMainCRTStartup",
            "___security_init_cookie",
            "__cinit",
        }
    return min(
        (
            a
            for n, a, sec, off, obj in syms
            if group_of(groups, sec, off) == ".text"
            and (
                obj.upper().startswith("LIBCMT:")
                or obj.lower() in unique_libcmt
                or (
                    n in libcmt_comdats
                    and (not placement_path.is_file() and re.fullmatch(r"\d+-m\.obj", obj, re.I) or placement_path.is_file())
                )
            )
        ),
        default=None,
    )


def measure(map_path, funcs, ex=None, items_path=None, learned=None):
    ex = ex or exe_text()
    known = {**known_addresses(learned or {}, ex), **identical_addresses(ex)}
    groups, syms = read_map(map_path)
    out = dict(
        map=str(map_path),
        groups=[
            dict(section=s, start="0x%08X" % st, length=n, name=g)
            for s, st, n, g in groups
            if g.startswith((".text", ".rdata", ".data", ".xdata", ".bss"))
        ],
    )
    out["text"] = measure_text(groups, syms, funcs, ex, known)
    lib_first = _crt_start(map_path, groups, syms)
    out["crt_start"] = dict(
        exe="0x%08X" % ex["crt"], ours="0x%08X" % lib_first if lib_first else None
    )
    out["data"] = measure_data(
        groups, syms, items_path or (L.LINK / "data" / "items.json")
    )
    return out


def main():
    ap = argparse.ArgumentParser(
        description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter
    )
    ap.add_argument(
        "--map", default=str(L.ROOT / "build" / "pure-exe" / "DAOrigins.map")
    )
    ap.add_argument(
        "--out", default=str(L.ROOT / "build" / "pure-exe" / "layout.json")
    )
    ap.add_argument(
        "--manifest",
        action="store_true",
        help="also write the link-order manifest (link-order.json)",
    )
    a = ap.parse_args()
    sys.path.insert(0, str(Path(__file__).resolve().parent))
    import measure_link as M

    plain = M.load_manifest("plain")
    srcs = sorted(s for s, r in plain.items() if r.get("ok"))
    funcs = M.annotated_functions(plain)
    learned = {
        s: {
            k: v
            for r in plain[s].get("results") or []
            for k, v in (r.get("learned") or {}).items()
        }
        for s in srcs
    }
    del plain
    ex = exe_text()
    res = dict(
        exe_modules=exe_modules(ex),
        exe_data_order=exe_data_order(ex),
        measured=measure(a.map, funcs, ex, learned=learned),
    )
    if a.manifest:
        man = manifest(srcs, funcs, ex)
        res["manifest"] = man["stats"]
        Path(a.out).with_name("link-order.json").write_text(
            json.dumps(man, indent=1), encoding="utf-8"
        )
    Path(a.out).write_text(json.dumps(res, indent=1), encoding="utf-8")
    t = res["measured"]["text"]
    print(
        "[layout] %d annotated, %d linked, %d at their exe address; %d in runs of >= %d; in order %d; first divergence %s"
        % (
            t["annotated"],
            t["linked"],
            t["exact"],
            t["in_runs_of_16_or_more"],
            RUN_MIN,
            t["in_order"],
            (t["first_divergence"] or {}).get("function"),
        )
    )


if __name__ == "__main__":
    main()
