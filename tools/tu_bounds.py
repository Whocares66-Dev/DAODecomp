"""Prove the exe's original object (translation unit) boundaries from the exe's own evidence: a constraint solve.

The link appended every object's contribution to every section in one common object order, each contribution one run:
main .text, .text$x (unwind funclets, EH handler stubs), .text$yc/.text$yd (initializers, atexit destructors),
.CRT$XCU, .rdata, .rdata$r (RTTI), .xdata$x (EH tables), .data, .bss. Each item of each section is tied to the main
.text functions that reference it (the exe's relocations). COMDAT items (template statics, RTTI type descriptors,
string literals, vftables, everything referenced from far-apart code) sit in their first definer's run and are
exempt. On the rest (class Solve):

- IMPOSSIBLE cut: two non-COMDAT items of one section in the reverse of their owners' code order (one object), a
  callee with a custom register convention and its callers (VC8 gives one only to a callee whose body precedes its
  callers in the same file: tools/link/conventions.py), the functions naming one `__FILE__` string, and a cycle in
  the object order of items with exact owners (Solve.order_merges: initializers, atexit thunks, EH stubs and the
  statics the thunks destroy), applied only while it contradicts nothing (Solve.same_object_check).
- FORCED cut: a compile-flag change (dev/debug-info-buckets.tsv), a library change (address-library
  ThirdParty/Linker ranges; runs of at most ISLAND functions between two runs of one library are that library's
  header code or ICF keepers, not a boundary; a same-object proof overrides a library label), and per-object items
  where the impossible positions leave one free position: `_bad_alloc_Message` .data runs (every non-PCH
  `<exception>` user starts its .data with one) and two `__FILE__` strings. Two byte-identical copies of one
  non-template function (a static helper in two units ICF did not fold) say a cut lies between them.
- Everything else is UNPROVEN: the exe holds no constraint there; nothing is guessed. tu_map's cuts at impossible
  positions are listed as contradicted.

An object (a run between forced cuts) is PROVEN when every position inside it is impossible. Validation runs on
held-out known objects (DAThreadManager, Fesl, CNetLayer, CCTrigger, LookAt|PartConfig, ScriptCommand) and reports
agreement, disagreement or unknown; it is never used to fit. Earlier scored helpers in this file (judge, Proof) are
the building blocks the solve reuses (owners, item families, windows, outputs).

Outputs: build/tu/bounds.json (summary with counts per constraint type, validation, objects, conflicts, open
windows, impossible positions with their witness, tu_map comparison), dev/tu-bounds.tsv (one row per run between
forced cuts), build/tu/map_proven.json (tu_map's map.json format, PROVEN objects only:
`TU_MAP=build/tu/map_proven.json python tools/tu_restore.py ...`), build/tu/audit.json (--audit REF: files that hold
several proven objects or span forced cuts, proven-same functions split across files, commits since --since that
move functions across a forced cut).

Needs build/tu/map.json and build/tu/scan.pickle (python tools/tu_map.py) and build/link/conventions.json (python
tools/link/conventions.py).

--evidence also measures the candidate kinds that failed validation (evidence_audit: build/tu/evidence.json).

--ea runs the solve and then only ea_order (the cuts the EA 1.05 build's other link order proves, with their
calibration; build/tu/ea_order.json), writing nothing else; the cuts are reported, not added to the solve.

usage: python tools/tu_bounds.py [--audit REF] [--since "2026-12-05 08:00"] [--no-audit] [--evidence]
       python tools/tu_bounds.py --ea [--ea-window 16] [--ea-at 0xADDR ...]
"""

import argparse
import bisect
import collections
import json
import pickle
import re
import struct
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
sys.path.insert(0, str(Path(__file__).resolve().parent / "link" / "rdl"))
import daodb  # noqa: E402

REPO = daodb.REPO
OUT_DIR = REPO / "build" / "tu"
MAIN_END = 0x00A6E9A0  # end of main .text: .text$x funclets follow (dev/layout.md)
YC_START = 0x00ACE0C0  # .text$yc dynamic initializers
YD_START = 0x00AD51B0  # .text$yd atexit destructors
INF = 1 << 40

# Known proofs the method must reproduce (dev/translation-units.md section 6, dev/no-order-roadmap.md section 21-section 28).
KNOWN = {
    # name: (objects as [start, end) runs that must be exactly one object each; extra cuts allowed only outside)
    "DAThreadManager": [(0x00401000, 0x00401740)],  # the end is at or after 0x00401740: no cut inside
    "Fesl": [
        (0x0041CAD0, 0x00431160),
        (0x00431160, 0x00436A50),
        (0x00436A50, 0x00436E80),
        (0x00436E80, 0x00442230),
        (0x00442230, 0x00443FC0),
    ],
    "CNetLayer": [
        (0x00A40740, 0x00A417C0),
        (0x00A417C0, 0x00A42E70),
        (0x00A42E70, 0x00A43760),
        (0x00A43760, 0x00A454D0),
    ],
    "CCTrigger": [(0x00798DB0, 0x0079BDA0)],
    "LookAt/PartConfig": [(None, 0x007F5C40), (0x007F5C40, None)],  # a cut at 0x007F5C40
    "ScriptCommand": [(0x0064DC00, 0x00679670)],
}


# ---------------------------------------------------------------------------------------------------------------
# The exe model: sections, functions, items, references, owners


def regions(im):
    """name -> (lo, hi) for every ordered sub-section (each one object run per object)."""
    from sections import gog_layout

    gl = gog_layout(im)
    rows = {n: (a, b) for n, a, b in gl["rows"]}
    t0, tvs, _ = im.sec[".text"]
    d0, dvs, draw = im.sec[".data"]
    xc_a, xc_z = gl["xc"]
    # .bss follows .data inside the section's raw size (file-aligned): the first .bss globals lie before d0 + draw.
    # Initialized .data ends at its last non-zero byte (VC8 puts zero-initialized globals in .bss).
    raw = bytes(im.img[d0 - im.ib : d0 - im.ib + draw])
    d_end = d0 + ((len(raw.rstrip(b"\0")) + 3) & ~3)
    return {
        "text": (t0, MAIN_END),
        "text$x": (MAIN_END, YC_START),
        "text$yc": (YC_START, YD_START),
        "text$yd": (YD_START, t0 + tvs),
        "crt": (xc_a + 4 * 4, xc_z),  # .CRT$XCU: after XCA and the three XCC slots
        "rdata": rows[".rdata (main)"],
        "rdata$r": rows[".rdata$r"],
        "xdata": (rows[".rdata$sxdata"][0], rows[".xdata$x"][1]),
        "data": (d0, d_end),
        "bss": (d_end, d0 + dvs),
    }


DATA_REGIONS = ("crt", "rdata", "rdata$r", "xdata", "data", "bss")
CODE_REGIONS = ("text$x", "text$yc", "text$yd")


class Model:
    pass


def build_model():
    from common import gog

    im = gog()
    stamp = (Path(daodb.EXE).stat().st_mtime, len(im.relocs), 6)
    cache = OUT_DIR / "bounds_model.pickle"
    if cache.exists():
        got = pickle.loads(cache.read_bytes())
        if got.get("stamp") == stamp:
            m = Model()
            m.__dict__.update(got["m"])
            m.im = im
            return m
    t = daodb.table()
    ss = daodb.subsystems()
    reg = regions(im)
    t0, tvs, _ = im.sec[".text"]
    t_hi = t0 + tvs
    fstarts = sorted(a for a, r in t.items() if r["kind"] == "function" and t0 <= a < t_hi)
    relocs = sorted(im.relocs)
    img = im.img
    ib = im.ib

    def dword(va):
        return struct.unpack_from("<I", img, va - ib)[0]

    def region_of(va):
        for n, (lo, hi) in reg.items():
            if lo <= va < hi:
                return n
        return None

    # item starts per data region: reference targets plus the address library's data rows
    starts = collections.defaultdict(set)
    refs = []  # (loc, target)
    for loc in relocs:
        tgt = dword(loc)
        refs.append((loc, tgt))
        r = region_of(tgt)
        if r in DATA_REGIONS:
            starts[r].add(tgt)
    # every .CRT$XCU slot is an item (zero slots included)
    lo, hi = reg["crt"]
    starts["crt"] = set(range(lo, hi, 4))
    items = {r: sorted(s) for r, s in starts.items()}

    def node(va, src):
        """the node (function start or item start) holding va; src: a referencing location (COL-slot rule)."""
        r = region_of(va)
        if r is None:
            return None, None
        if r.startswith("text"):
            i = bisect.bisect_right(fstarts, va) - 1
            return (fstarts[i] if i >= 0 else None), r
        lst = items.get(r)
        if not lst:
            return None, None
        i = bisect.bisect_right(lst, va) - 1
        if src and r == "rdata" and i + 1 < len(lst) and lst[i + 1] == va + 4 and lst[i] != va:
            return lst[i + 1], r  # a vftable's locator slot belongs to the vftable after it
        return (lst[i] if i >= 0 else None), r

    edges = []  # (src node, src region, dst node, dst region)
    for loc, tgt in refs:
        s, sr = node(loc, True)
        d, dr = node(tgt, False)
        if s is None or d is None or (s == d and sr == dr):
            continue
        edges.append((s, sr, d, dr))
    m = Model()
    m.im = im
    m.reg = reg
    m.fstarts = fstarts
    m.items = items
    m.edges = edges
    m.names = {a: t[a]["name"] for a in fstarts}
    m.subs = {a: ss.get(t[a]["id"], ("unknown", "", ""))[0] for a in fstarts}
    m.datanames = {a: r["name"] for a, r in t.items() if r["kind"] == "data"}
    OUT_DIR.mkdir(parents=True, exist_ok=True)
    d = dict(m.__dict__)
    d.pop("im")
    cache.write_bytes(pickle.dumps(dict(stamp=stamp, m=d)))
    return m


def owners(m):
    """owner[(region, node)] = main .text function address; users[(region, node)] = set of referencing main functions.

    Main functions own themselves. Every other node: the lowest owner among its referrers (a COMDAT sits with its
    first user), following data-to-data and code-to-funclet chains. Initializers, atexit destructors and .CRT$XCU
    slots take the owner of the globals they construct."""
    own = {}
    users = collections.defaultdict(set)
    for a in m.fstarts:
        if a < MAIN_END:
            own[("text", a)] = a
    fwd = collections.defaultdict(list)
    for s, sr, d, dr in m.edges:
        fwd[(sr, s)].append((dr, d))
        if sr == "text" and dr != "text":
            users[(dr, d)].add(s)
    late = ("text$yc", "text$yd", "crt")
    # fixed point, lowest owner first (Dijkstra-like on min)
    import heapq

    heap = [(o, k) for k, o in own.items()]
    heapq.heapify(heap)
    while heap:
        o, k = heapq.heappop(heap)
        if own.get(k, INF) < o:
            continue
        for d in fwd.get(k, ()):
            if d[0] == "text" or d[0] in late:
                continue
            if o < own.get(d, INF):
                own[d] = o
                heapq.heappush(heap, (o, d))
    # initializers and atexit destructors: the owner of the .data/.bss globals they construct. Main code often
    # reaches a global only through its members (g+8), which are items of their own: the global's owner is the
    # lowest owner of the items from g up to the next item an initializer constructs (at most 0x100 bytes).
    ctor_targets = collections.defaultdict(set)
    for r in ("text$yc", "text$yd"):
        lo, hi = m.reg[r]
        for a in m.fstarts:
            if lo <= a < hi:
                for d in fwd.get((r, a), ()):
                    if d[0] in ("data", "bss"):
                        ctor_targets[d[0]].add(d[1])
    gown = {}
    for g, tg in ctor_targets.items():
        lst = m.items[g]
        tl = sorted(tg)
        for n, a in enumerate(tl):
            lim = min(a + 0x100, tl[n + 1] if n + 1 < len(tl) else INF)
            i = bisect.bisect_left(lst, a)
            best = own.get((g, a), INF)
            while i < len(lst) and lst[i] < lim:
                best = min(best, own.get((g, lst[i]), INF))
                i += 1
            if best < INF:
                gown[(g, a)] = best
    for r in ("text$yc", "text$yd"):
        lo, hi = m.reg[r]
        for a in m.fstarts:
            if lo <= a < hi:
                cand = [gown[d] for d in fwd.get((r, a), ()) if d in gown]
                if cand:
                    own[(r, a)] = min(cand)
    # atexit destructor registered by an initializer: same owner
    for a in m.fstarts:
        k = ("text$yc", a)
        if k in own:
            for d in fwd.get(k, ()):
                if d[0] == "text$yd" and d not in own:
                    own[d] = own[k]
    # .CRT$XCU slots: the initializer's owner
    for s in m.items.get("crt", ()):
        for d in fwd.get(("crt", s), ()):
            if d in own:
                own[("crt", s)] = own[d]
    # data touched only by initializers (string arguments of global constructors): the initializer's owner
    heap = [(o, k) for k, o in own.items() if k[0] in ("text$yc", "text$yd")]
    heapq.heapify(heap)
    while heap:
        o, k = heapq.heappop(heap)
        for d in fwd.get(k, ()):
            if d[0] in ("text",) + late:
                continue
            if d not in own:
                own[d] = o
                heapq.heappush(heap, (o, d))
    return own, users, fwd




# ---------------------------------------------------------------------------------------------------------------
# Reliable owners: the items whose owner is the object that placed them

LOCAL = 0x8000  # an item whose code users are spread wider than this is shared: its owner is unknown
# Evidence families. A family whose items keep their code order inside an object (EH tables and funclets, RTTI,
# mostly the literals) can only refute a cut: within one object it shows no inversion either. The families whose
# order inside an object is not the code order (.data: definition order; .bss: name-hash order; .CRT$XCU:
# definition order of the constructed globals) can also prove one: two objects' items lie in two blocks, one
# object's items interleave.
FAMILIES = ("data", "bss", "init", "rdata", "rtti", "eh")
SCRAMBLED = ("data", "bss", "init")
# Families whose owners are exact or whose order is scrambled refute a cut; the read-only COMDAT families (literals,
# RTTI: placed with their first definer, which can be an object whose referring code /OPT:REF removed, or that ICF
# folded elsewhere) only weaken one.
STRONG = ("data", "bss", "init", "eh")
FAMILY_SECTIONS = {
    "data": "data",
    "bss": "bss",
    "init": "crt",
    "rdata": "rdata",
    "rtti": "rdata$r",
    "eh": "text$x",
}


DATA_LEDGER = REPO / "build" / "link" / "data" / "items.json"


def global_extents():
    """sorted [(start, end)] of the .data/.bss globals larger than a dword that our objects define with the exe's
    bytes (the data ledger build/link/data/items.json, status identical). A reference inside one (g+k) reaches a
    member of that global, not an item of its own: its users are the global's users. Without this, a member read by
    one function of another object reads as that object's item (g_lodManager+0x14C, read only by CCObject's
    SetActive, made 0x0067CDD0..0x00698CD0 one object)."""
    if not DATA_LEDGER.is_file():
        return []
    out = set()
    for x in json.loads(DATA_LEDGER.read_text(encoding="utf-8")):
        sec = x.get("section") or ""
        if x.get("status") == "identical" and sec.startswith((".data", ".bss")) and (x.get("size") or 0) > 4:
            a = int(x["address"], 16)
            out.add((a, a + x["size"]))
    return sorted(out)


def reliable(m, own, fwd):
    """family -> list of (item address, owner) sorted by owner; only items whose owner is known."""
    direct = collections.defaultdict(set)
    for s, sr, d, dr in m.edges:
        if sr == "text" and s < MAIN_END:
            direct[(dr, d)].add(s)
    ext = global_extents()
    ext_lo = [e[0] for e in ext]

    def global_of(a):
        i = bisect.bisect_right(ext_lo, a) - 1
        return ext[i][0] if i >= 0 and a < ext[i][1] else None

    rel = {}
    for sec in ("rdata", "data", "bss"):
        # one table referenced at several offsets is one item: adjacent small items with a common user are merged
        # (a shared constant table split at every offset its users reach would look like many private items);
        # the members of one global are one item with it (global_extents)
        out = {}
        lst = m.items[sec]
        blk, bu = [], set()
        for n, a in enumerate(lst + [None]):
            u = direct.get((sec, a), set()) if a is not None else set()
            near = blk and a is not None and a - blk[-1] <= 0x40
            packed = blk and a is not None and a - blk[-1] <= 8  # a run of numeric constants: one table
            g = global_of(a) if blk and a is not None and sec != "rdata" else None
            member = g is not None and g == global_of(blk[-1])
            if blk and not (near and u & bu or packed or member):
                if bu and max(bu) - min(bu) <= LOCAL:
                    for b in blk:
                        out[b] = min(bu)
                blk, bu = [], set()
            if a is None:
                break
            if u:
                blk.append(a)
                bu |= u
        rel[sec] = out
    # globals an initializer constructs: their reliable owner (members reached as g+k count, up to 0x100)
    gown = {}
    for g in ("data", "bss"):
        lst = m.items[g]
        tl = sorted(
            {
                d[1]
                for r in ("text$yc",)
                for a in m.fstarts
                if m.reg[r][0] <= a < m.reg[r][1]
                for d in fwd.get((r, a), ())
                if d[0] == g
            }
        )
        for n, a in enumerate(tl):
            lim = min(a + 0x100, tl[n + 1] if n + 1 < len(tl) else INF)
            i = bisect.bisect_left(lst, a)
            cand = []
            while i < len(lst) and lst[i] < lim:
                if lst[i] in rel[g]:
                    cand.append(rel[g][lst[i]])
                i += 1
            if cand and max(cand) - min(cand) <= LOCAL:
                gown[(g, a)] = min(cand)
    init = {}
    for s in m.items["crt"]:
        for d in fwd.get(("crt", s), ()):
            if d[0] == "text$yc":
                cand = [gown[x] for x in fwd.get(d, ()) if x in gown]
                if cand and max(cand) - min(cand) <= LOCAL:
                    init[s] = min(cand)
    fam = {
        "data": rel["data"],
        "bss": rel["bss"],
        "init": init,
        "rdata": rel["rdata"],
        "rtti": {a: own[("rdata$r", a)] for a in m.items["rdata$r"] if ("rdata$r", a) in own},
        # EH handler stubs (`mov eax, FuncInfo; jmp __CxxFrameHandler3`) pushed by exactly one function's
        # prologue: the unwind funclets themselves are folded across functions (ICF), their first user is no owner
        "eh": {
            a: next(iter(direct[("text$x", a)]))
            for a in m.fstarts
            if m.reg["text$x"][0] <= a < m.reg["text$x"][1] and len(direct.get(("text$x", a), ())) == 1
        },
    }
    out = {}
    for f, d in fam.items():
        lst = sorted((o, a) for a, o in d.items() if o < MAIN_END)
        out[f] = ([o for o, _ in lst], [a for _, a in lst])
    return out, direct


def split_test(fam, lo, x, hi):
    """Items of one family owned in [lo, x) (A) and [x, hi) (B): (nA, nB, r, inv) where r is the fewest items to drop
    so that every A item precedes every B item in the section, inv the A/B pairs out of order."""
    owners, addrs = fam
    i, j, k = (
        bisect.bisect_left(owners, lo),
        bisect.bisect_left(owners, x),
        bisect.bisect_left(owners, hi),
    )
    if i == j or j == k:
        return j - i, k - j, 0, 0
    lab = sorted([(addrs[n], 0) for n in range(i, j)] + [(addrs[n], 1) for n in range(j, k)])
    na, nb = j - i, k - j
    best = nb
    pa, sb = 0, nb
    inv = 0
    seen_b = 0
    for _a, l in lab:
        if l == 0:
            pa += 1
            inv += seen_b
        else:
            sb -= 1
            seen_b += 1
        best = max(best, pa + sb)
    return na, nb, na + nb - best, inv


def judge(fams, lo, x, hi):
    """Evidence about a cut at x between the candidate objects [lo, x) and [x, hi).

    Returns dict(families={f: [nA, nB, r]}, refuted=[f], weak=[f], separated=[f], score)."""
    res = dict(families={}, refuted=[], weak=[], separated=[], agree=[], score=0)
    for f in FAMILIES:
        na, nb, r, _inv = split_test(fams[f], lo, x, hi)
        if not (na and nb):
            continue
        res["families"][f] = [na, nb, r]
        mn = min(na, nb)
        if r >= 2 and r * 5 >= mn and f in STRONG:
            res["refuted"].append(f)
        elif r >= 1:
            res["weak"].append(f)
        elif f in SCRAMBLED:
            res["separated"].append(f)
            res["score"] += min(mn, 8)
        else:
            res["agree"].append(f)
    return res


# ---------------------------------------------------------------------------------------------------------------
# Code-side evidence: same-file register conventions, __FILE__ strings, calls, flags, libraries, .data markers


def ipa_merges(m, nf):
    """Same-object proofs from register conventions (tools/link/conventions.py): a callee that takes inputs in
    registers no declaration can give is internal to its callers' file. (A caller that relies on a callee leaving
    ecx alone is not used: it proves the callee's body was visible to the caller's compiler, which a header-inline
    COMDAT kept from another object also is.) Returns [(lo addr, hi addr, why)]."""
    path = REPO / "build" / "link" / "conventions.json"
    if not path.exists():
        print("note: %s missing (python tools/link/conventions.py): no register-convention merges" % path, file=sys.stderr)
        return []
    rows = json.loads(path.read_text(encoding="utf-8"))
    out = []
    main_end = m.fstarts[nf - 1]
    for r in rows:
        if r.get("class") in ("asm", "funclet"):
            continue
        a = int(r["address"], 16)
        if a > main_end:
            continue
        callers = [int(c, 16) for c in r.get("callers", [])]
        callers = [c for c in callers if c < MAIN_END]
        if r.get("class") == "custom" and callers:
            fs = [m.fstarts[bisect.bisect_right(m.fstarts, c) - 1] for c in callers] + [a]
            if max(fs) - min(fs) <= SPAN_SAME:
                out.append((min(fs), max(fs), "convention %s at 0x%08X" % ("+".join(r["live"]), a)))
    return out


SPAN_SAME = 0x40000  # a same-object proof spanning more than this is a misread, not an object
WINDOW = 64  # out-of-order pairs are looked for between items at most this many places apart in a section
CALL_NEAR = 0x8000  # a backward call this short across a cut is the usual shape inside one object


def call_graph(m):
    """caller function -> [callee], from tu_map's scan (build/tu/scan.pickle; run tools/tu_map.py first)."""
    path = OUT_DIR / "scan.pickle"
    got = pickle.loads(path.read_bytes())
    calls = got["calls"]  # target -> [call sites]
    fwd = collections.defaultdict(set)
    site_target = {}
    for tgt, sites in calls.items():
        for s in sites:
            site_target[s] = tgt
            i = bisect.bisect_right(m.fstarts, s) - 1
            if i >= 0:
                fwd[m.fstarts[i]].add(tgt)
    m.call_target = site_target
    return fwd


def neutral(m, a):
    """A template instance, STL/compiler code or an unnamed stub: a COMDAT that sits inside its first user's object."""
    c = m.__dict__.setdefault("_neutral", {})
    if a not in c:
        c[a] = _neutral(m, a)
    return c[a]


def _neutral(m, a):
    import tu_map

    name = m.names.get(a) or ""
    sub = m.subs.get(a, "")
    if sub.startswith(tu_map.NEUTRAL_BUCKET):
        return True
    if not name:
        return False
    return tu_map.key_of(name, "", "")[1] == "neutral"


def file_strings(m, direct):
    """`__FILE__` strings (wide `.\X.cpp`): file name -> sorted referring main functions."""
    img = bytes(m.im.img)
    ib = m.im.ib
    lo, hi = m.reg["rdata"]
    out = {}
    for mm in re.finditer(rb"(?:[\x20-\x7e]\x00){2,200}?\.\x00c\x00p\x00p\x00\x00\x00", img[lo - ib : hi - ib]):
        raw = mm.group()
        # back up to the string start: a wide string begins after a 2-byte null on an even boundary
        start = lo + mm.start()
        name = raw[:-2].decode("utf-16-le", "replace")
        k = name.rfind("\x00")
        users = set()
        for d in range(start, start + len(raw), 2):
            users |= direct.get(("rdata", d), set())
        if users:
            out[name.split("\\")[-1]] = sorted(users)
    return out


def markers(m, own):
    """`_bad_alloc_Message` pointers in .data: each starts an object's .data run. Returns the runs in order:
    [(marker address, sorted owners of the run's .data items)]. Owners are first users here (a run is one object's
    .data, so its items' first users are mostly that object's functions; the window below is robust to strays)."""
    img = bytes(m.im.img)
    ib = m.im.ib
    r0, r1 = m.reg["rdata"][0], m.reg["xdata"][1]
    i = img.find(b"bad allocation\x00", r0 - ib, r1 - ib)
    if i < 0:
        return []
    ba = ib + i
    d0, d1 = m.reg["data"]
    marks = sorted(loc for loc in m.im.relocs if d0 <= loc < d1 and m.im.d(loc) == ba)
    keys = m.items["data"]
    runs = []
    for n, mk in enumerate(marks):
        nx = marks[n + 1] if n + 1 < len(marks) else d1
        j, k = bisect.bisect_right(keys, mk), bisect.bisect_left(keys, nx)
        runs.append((mk, sorted(own[("data", a)] for a in keys[j:k] if ("data", a) in own and own[("data", a)] < MAIN_END)))
    return runs


def buckets():
    """Edges of the /Z7 debug-info ranges (dev/debug-info-buckets.tsv): a compile-flag change."""
    path = REPO / "dev" / "debug-info-buckets.tsv"
    edges = {}
    for ln in path.read_text(encoding="utf-8").splitlines():
        if ln.startswith("#") or not ln.startswith("range"):
            continue
        f = ln.split("\t")
        lo, hi = int(f[2], 16), int(f[3], 16)
        edges[lo] = "debug bucket B starts (/Z7): %s" % f[5][:60]
        edges[hi] = "debug bucket B ends (/Z7)"
    return edges


def libraries(m, nf):
    """Cuts where the code changes library (address-library subsystem ThirdParty:X / Linker:X / engine), ignoring
    the buckets that are COMDATs inside other objects (STL, ATL, CRT helpers, compiler-made code) and islands of at
    most ISLAND functions whose neighbours on both sides are one library: those are ICF keepers named after another
    library's function (`IRoomLayout`'s destructor inside Fesl) or a header-inline SDK member emitted by its user
    (NxUserTriggerReport's deleting destructor inside PhysicsTrigger)."""
    import tu_map

    def lib(a):
        s = m.subs.get(a, "")
        if s.startswith(tu_map.NEUTRAL_BUCKET):
            return None
        if s.startswith(("ThirdParty:", "Linker:")):
            return s
        return "engine"

    runs = []  # [library, first function, count]
    for i in range(nf):
        a = m.fstarts[i]
        x = lib(a)
        if x is None:
            continue
        if runs and runs[-1][0] == x:
            runs[-1][2] += 1
        else:
            runs.append([x, a, 1])
    changed = True
    while changed:
        changed = False
        for k in range(1, len(runs) - 1):
            if runs[k][2] <= ISLAND and runs[k - 1][0] == runs[k + 1][0] != runs[k][0]:
                runs[k - 1][2] += runs[k][2] + runs[k + 1][2]
                del runs[k : k + 2]
                changed = True
                break
    out = {}
    for p, q in zip(runs, runs[1:]):
        if p[0] != q[0]:
            out[q[1]] = "library change %s -> %s" % (p[0], q[0])
    return out


ISLAND = 8  # an SDK's header code emitted inside its user object comes in short runs (GImage in ECWinApp: 3)


# ---------------------------------------------------------------------------------------------------------------
# The proof

PROVE_SCORE = 4  # separated scrambled-family pairs (each family counts min(nA, nB), at most 8) for a proven cut ...
PROVE_FAMILIES = 2  # ... in at least this many families, or PROVE_SINGLE in one
PROVE_SINGLE = 6
GRADES = ("PROVEN", "SUPPORTED", "INFERRED")


def load_tu_map():
    path = OUT_DIR / "map.json"
    if not path.exists():
        sys.exit("build/tu/map.json missing: run python tools/tu_map.py first")
    return json.loads(path.read_text(encoding="utf-8"))


class Proof:
    def __init__(self):
        self.m = build_model()
        m = self.m
        self.own, _users, self.fwd = owners(m)
        self.nf = bisect.bisect_left(m.fstarts, MAIN_END)
        self.addrs = m.fstarts[: self.nf]
        self.fams, self.direct = reliable(m, self.own, self.fwd)
        self.calls = call_graph(m)
        self.tm = load_tu_map()
        self.tm_cuts = sorted({int(o["start"], 16) for o in self.tm["objects"] if int(o["start"], 16) < MAIN_END})
        # owners of any reliable item, for the windows a cut can move in
        self.data_owners = sorted({o for f in FAMILIES for o in self.fams[f][0]})

    # -- same-object proofs from code
    def code_merges(self):
        m = self.m
        mg = ipa_merges(m, self.nf)
        self.files = file_strings(m, self.direct)
        for name, us in self.files.items():
            fs = [m.fstarts[bisect.bisect_right(m.fstarts, u) - 1] for u in us]
            if max(fs) - min(fs) <= SPAN_SAME:
                mg.append((min(fs), max(fs), "__FILE__ %s" % name))
        cover = {}
        for lo, hi, why in mg:
            i = bisect.bisect_right(self.addrs, lo)
            while i < self.nf and self.addrs[i] <= hi:
                cover.setdefault(self.addrs[i], why)
                i += 1
        self.merged = cover  # cut position (function start) -> why it cannot be a cut
        return mg

    # -- windows where a cut must lie
    def windows(self):
        out = []
        runs = markers(self.m, self.own)
        nonempty = [(n, mk, ow) for n, (mk, ow) in enumerate(runs) if ow]
        for (n1, m1, a), (n2, m2, b) in zip(nonempty, nonempty[1:]):
            # the run's own code: drop strays (first users far from the run's median, ICF keepers and the like)
            b25 = b[(len(b) - 1) // 4]
            amax = max((x for x in a if x < b25), default=None) if len(b) > 3 else max((x for x in a if x < b[0]), default=None)
            if amax is None:
                continue
            bmin = next((x for x in b if x > amax), None)
            if bmin is None:
                continue
            # a marker starts an object only where the .text runs switch too: the two runs' own code (their median
            # first users) must lie on the two sides of the window
            am, bm = a[(len(a) - 1) // 2], b[(len(b) - 1) // 2]
            if not am <= amax < bmin <= bm:
                continue
            out.append(
                (amax, bmin, "bad_alloc marker 0x%08X starts a .data run (%d empty marker runs before it)" % (m2, n2 - n1 - 1))
            )
        fl = sorted((min(u), max(u), n) for n, u in self.files.items())
        for (lo1, hi1, n1), (lo2, hi2, n2) in zip(fl, fl[1:]):
            if hi1 < lo2:
                out.append((hi1, lo2, "__FILE__ %s then %s" % (n1, n2)))
        self.marker_runs = runs
        return out

    def window_of(self, lo, x, hi):
        """(a, b): the cut at x can move anywhere in (a, b] and keep its evidence: past a or b one of the families
        that order an object's items by something else than code (.data, .bss, initializers) interleaves.

        Only those families pin a cut: moving it past a function whose .data/.bss/initializer item lies inside the
        other side's block makes the two sides interleave. Families that keep code order inside an object never pin
        (both placements look the same); same-object proofs from code (conventions, __FILE__) narrow the window's
        free positions."""
        if not hasattr(self, "_scr"):
            self._scr = sorted({o for f in SCRAMBLED for o in self.fams[f][0]})
        so = self._scr
        a = lo
        i = bisect.bisect_left(so, x) - 1
        steps = 0
        while i >= 0 and so[i] >= lo and steps < 40:
            if self.breaks(judge(self.fams, lo, so[i], hi)):
                a = so[i]
                break
            i -= 1
            steps += 1
        b = hi
        i = bisect.bisect_left(so, x)
        steps = 0
        while i < len(so) and so[i] < hi and steps < 40:
            steps += 1
            k = bisect.bisect_right(self.addrs, so[i])
            nxt = self.addrs[k] if k < self.nf else MAIN_END
            if self.breaks(judge(self.fams, lo, nxt, hi)):
                b = so[i]
                break
            i += 1
        return a, b

    def sep_window(self, lo, x, hi):
        """(a, b): the positions with the same scrambled-family items on each side as x (between the last function
        before x and the first from x that own .data/.bss/initializer items)."""
        if not hasattr(self, "_scr"):
            self._scr = sorted({o for f in SCRAMBLED for o in self.fams[f][0]})
        so = self._scr
        i = bisect.bisect_left(so, x)
        a = so[i - 1] if i and so[i - 1] >= lo else lo
        b = so[i] if i < len(so) and so[i] < hi else hi
        return a, b

    @staticmethod
    def breaks(j):
        """the two sides interleave in a family that orders by something else than code (or refutes outright)"""
        return bool(j["refuted"] or set(j["weak"]) & set(SCRAMBLED))

    def free(self, a, b):
        """function starts in (a, b] that no same-object proof covers."""
        i = bisect.bisect_right(self.addrs, a)
        out = []
        while i < self.nf and self.addrs[i] <= b:
            p = self.addrs[i]
            if p not in self.merged:
                out.append(p)
            i += 1
        return out

    def forward_calls(self, lo, x, hi):
        return self.crossing(lo, [x], hi)[0]

    def crossing(self, lo, xs, hi):
        """Call score of a cut at each x in xs: calls from [lo, x) forward to a non-template function in [x, hi)
        (rare inside an object: callees precede callers) minus nearby backward calls across x (a caller at most
        CALL_NEAR after its callee: the usual shape inside one object)."""
        i = bisect.bisect_left(self.addrs, lo)
        edges = []
        while i < self.nf and self.addrs[i] < hi:
            c = self.addrs[i]
            for t in self.calls.get(c, ()):
                if lo <= t < hi and t != c and not neutral(self.m, t):
                    edges.append((c, t))
            i += 1
        out = []
        for x in xs:
            f = sum(1 for c, t in edges if c < x <= t)
            b = sum(1 for c, t in edges if t < x <= c and c - t <= CALL_NEAR)
            out.append(f - b)
        return out

    def place(self, a, b, lo, hi):
        """The best position in (a, b] for one cut: tu_map's cut there, else the most forward calls crossing it,
        else the first free position."""
        fr = self.free(a, b)
        if not fr:
            return None
        tm = [p for p in fr if p in self.tm_set and p not in self.refuted]
        if tm:
            return tm[0]
        if len(fr) > 400:
            return fr[0]
        cr = self.crossing(lo, fr, hi)
        return -max(zip(cr, [-p for p in fr]))[1]

    def scan(self, lo, hi):
        """Positions x in (lo, hi) where every scrambled family with items on both sides separates them (all of
        [lo, x)'s items before all of [x, hi)'s): [(x, score)], the candidates for a demanded cut."""
        per = []
        pos = set()
        for f in SCRAMBLED:
            ow, ad = self.fams[f]
            i, k = bisect.bisect_left(ow, lo), bisect.bisect_left(ow, hi)
            if k - i < 2:
                continue
            o, d = ow[i:k], ad[i:k]
            pm, sm = [0] * (len(o) + 1), [INF] * (len(o) + 1)
            for n in range(len(o)):
                pm[n + 1] = max(pm[n], d[n])
            for n in range(len(o) - 1, -1, -1):
                sm[n] = min(sm[n + 1], d[n])
            per.append((o, pm, sm))
            for x in o:
                k2 = bisect.bisect_right(self.addrs, x)
                if k2 < self.nf:
                    pos.add(self.addrs[k2])
        out = []
        for x in sorted(pos):
            if not (lo < x < hi) or x in self.merged:
                continue
            sc, ok, fams = 0, True, 0
            for o, pm, sm in per:
                n = bisect.bisect_left(o, x)
                if n == 0 or n == len(o):
                    continue
                if pm[n] < sm[n]:
                    sc += min(n, len(o) - n, 8)
                    fams += 1
                else:
                    ok = False
                    break
            if ok and ((sc >= PROVE_SCORE and fams >= PROVE_FAMILIES) or sc >= PROVE_SINGLE):
                out.append((x, sc))
        return out

    def proven_split(self, j):
        sep = j["separated"]
        return not self.breaks(j) and (
            (j["score"] >= PROVE_SCORE and len(sep) >= PROVE_FAMILIES) or j["score"] >= PROVE_SINGLE
        )

    def run(self):
        self.tm_set = set(self.tm_cuts)
        self.code_merges()
        hard = {}
        for a, why in libraries(self.m, self.nf).items():
            hard.setdefault(a, []).append(why)
        for a, why in buckets().items():
            if a < MAIN_END:
                i = bisect.bisect_left(self.addrs, a)
                if i < self.nf and self.addrs[i] == a:
                    hard.setdefault(a, []).append(why)
        start, end = self.addrs[0], MAIN_END
        hard.setdefault(start, []).append("start of .text")
        self.hard = hard
        cuts = set(self.tm_cuts) | set(hard) | {start}
        cuts = {c for c in cuts if start <= c < end}
        refuted = {}
        # tu_map's islands: an object of at most ISLAND functions whose two neighbours are one library and it another
        # (an ICF keeper or a header-inline SDK member inside its user): not an object, both its cuts go
        tl = [o for o in self.tm["objects"] if int(o["start"], 16) < end]
        lab = [o["hard"] or "engine" for o in tl]
        for k in range(1, len(tl) - 1):
            n = tl[k]["functions"]
            n = len(n) if isinstance(n, list) else n
            if n <= ISLAND and lab[k - 1] == lab[k + 1] != lab[k] and "funclets" not in lab[k]:
                for c in (int(tl[k]["start"], 16), int(tl[k + 1]["start"], 16)):
                    if c in cuts and c not in hard:
                        refuted[c] = dict(by="code", why="island of %d functions (%s) inside %s" % (n, lab[k], lab[k - 1]))
                        cuts.discard(c)
        # a template/inline COMDAT (and its RTTI, vftable, EH data) sits inside its first definer's run: it never
        # starts an object
        for c in sorted(cuts):
            if c not in hard and neutral(self.m, c):
                refuted[c] = dict(by="code", why="a COMDAT (%s) never starts an object" % (self.m.names.get(c) or "unnamed"))
                cuts.discard(c)
        for c in sorted(cuts):
            if c in self.merged and c not in hard:
                refuted[c] = dict(by="code", why=self.merged[c])
                cuts.discard(c)
        # refutation passes: a cut whose two sides interleave in a family with exact or scrambled owners goes
        changed = True
        while changed:
            changed = False
            cl = sorted(cuts) + [end]
            removed_prev = False
            for n in range(1, len(cl) - 1):
                x = cl[n]
                if x in hard or removed_prev:
                    removed_prev = False
                    continue
                j = judge(self.fams, cl[n - 1], x, cl[n + 1])
                if j["refuted"]:
                    refuted[x] = dict(by="data", families=j["families"], refuted=j["refuted"], lo=cl[n - 1], hi=cl[n + 1])
                    cuts.discard(x)
                    changed = True
                    removed_prev = True
        print("refuted %d cuts" % len(refuted), file=sys.stderr)
        # cuts the evidence demands: inside every object, a position whose two sides separate in scrambled families
        self.refuted = refuted
        demanded = {}
        todo = sorted(cuts) + [end]
        segs = list(zip(todo, todo[1:]))
        done = 0
        while segs:
            lo, hi = segs.pop()
            done += 1
            if done % 500 == 0:
                print("  demanded search: %d segments, %d cuts so far" % (done, len(demanded)), file=sys.stderr)
            best = None
            for x, sc in self.scan(lo, hi):
                if best is not None and sc <= best[1]["score"]:
                    continue
                j = judge(self.fams, lo, x, hi)
                if self.proven_split(j) and (best is None or j["score"] > best[1]["score"]):
                    best = (x, j)
            if best is None:
                continue
            x, j = best
            a, b = self.sep_window(lo, x, hi)
            p = self.place(a, b, lo, hi) or x
            if not lo < p < hi or p in cuts:
                continue
            cuts.add(p)
            demanded[p] = dict(families=j["families"], separated=j["separated"], score=j["score"], window=[a, b])
            segs += [(lo, p), (p, hi)]
        print("demanded %d cuts" % len(demanded), file=sys.stderr)
        # windows (markers, __FILE__) must hold a cut
        win_ev = collections.defaultdict(list)
        for a, b, why in self.windows():
            inside = [c for c in cuts if a < c <= b]
            if not inside:
                cl = sorted(cuts) + [end]
                k = bisect.bisect_right(cl, a)
                lo, hi = cl[k - 1], cl[k]
                p = self.place(a, b, lo, hi)
                if p is None:
                    continue
                cuts.add(p)
                demanded.setdefault(p, dict(window=[a, b]))
                inside = [p]
            if len(inside) == 1:
                win_ev[inside[0]].append(dict(why=why, window=[a, b], cuts_in_window=1))
        self.cuts, self.refuted, self.demanded, self.win_ev = sorted(cuts), refuted, demanded, win_ev
        self.grade()

    def grade(self):
        cl = self.cuts + [MAIN_END]
        g = {}
        for n, x in enumerate(self.cuts):
            lo = cl[n - 1] if n else x
            hi = cl[n + 1]
            ev = []
            if x in self.hard:
                ev += self.hard[x]
            j = judge(self.fams, lo, x, hi) if n else dict(families={}, refuted=[], weak=[], separated=[], agree=[], score=0)
            a, b = self.window_of(lo, x, hi)
            free = self.free(a, b)
            wins = self.win_ev.get(x, [])
            exists = bool(x in self.hard) or self.proven_split(j) or any(w["cuts_in_window"] == 1 for w in wins)
            pinned = x in self.hard or len(free) <= 1 or any(len(self.free(*w["window"])) <= 1 for w in wins)
            fc = self.forward_calls(lo, x, hi) if n else 0
            if j["separated"]:
                ev.append("separated in %s" % ",".join(j["separated"]))
            if j["agree"]:
                ev.append("consistent in %s" % ",".join(j["agree"]))
            if j["weak"]:
                ev.append("one interleaved item in %s" % ",".join(j["weak"]))
            if j["refuted"]:
                ev.append("CONFLICT: interleaved in %s" % ",".join(j["refuted"]))
            ev += [w["why"] for w in wins]
            if fc:
                ev.append("call score %+d (forward calls across minus nearby backward calls)" % fc)
            if exists and pinned and not self.breaks(j):
                grade = "PROVEN"
            elif exists or j["separated"] or wins or fc >= 3:
                grade = "SUPPORTED"
            else:
                grade = "INFERRED"
            g[x] = dict(
                address=x,
                grade=grade,
                evidence=ev,
                families=j["families"],
                window=[a, b],
                free_positions=len(free),
                pinned=bool(pinned),
                tu_map=x in self.tm_set,
                demanded=x in self.demanded,
                forward_calls=fc,
            )
        self.grades = g

    # -- objects, validation, comparison
    def evidenced(self):
        """the cuts with evidence (PROVEN or SUPPORTED): the object runs. INFERRED cuts (tu_map's, nothing in the exe
        for or against them) do not split a run; they are listed as candidates."""
        return [c for c in self.cuts if self.grades[c]["grade"] != "INFERRED"]

    def objects(self):
        cuts = self.evidenced()
        cl = cuts + [MAIN_END]
        rank = {g: i for i, g in enumerate(GRADES)}
        out = []
        for n, x in enumerate(cuts):
            e = cl[n + 1]
            g1 = self.grades[x]["grade"]
            g2 = self.grades[e]["grade"] if e in self.grades else "PROVEN"
            bounds = GRADES[max(rank[g1], rank[g2])]
            i, k = bisect.bisect_left(self.addrs, x), bisect.bisect_left(self.addrs, e)
            fns = self.addrs[i:k]
            # one object, not just two proven ends: every position inside is a refuted cut (a same-object proof
            # from code, or the two sides interleave in a family that orders by something else than code)
            open_ = [p for p in fns[1:] if p not in self.merged and not self.breaks(judge(self.fams, x, p, e))]
            grade = bounds
            if bounds == "PROVEN" and open_:
                grade = "SUPPORTED"
            out.append(
                dict(
                    start=x,
                    end=e,
                    grade=grade,
                    functions=len(fns),
                    ordinary=sum(1 for a in fns if not neutral(self.m, a)),
                    library=self.m.subs.get(next((a for a in fns if not neutral(self.m, a)), x), ""),
                    first=self.m.names.get(x) or "",
                    bounds=bounds,
                    open_inside=len(open_),
                    inferred_cuts_inside=["0x%08X" % c for c in self.cuts if x < c < e],
                )
            )
        return out

    def validate(self):
        """The hard test: every known object must come out exactly (its start and end are cuts where given, no cut
        inside; DAThreadManager's end may lie later). Returns (passed, details)."""
        out = {}
        cs = set(self.evidenced()) | {MAIN_END}
        ok_all = True
        for name, objs in KNOWN.items():
            fails = []
            for lo, hi in objs:
                if lo is not None and lo not in cs:
                    fails.append("no cut at 0x%08X" % lo)
                if hi is not None and hi not in cs and name != "DAThreadManager":
                    fails.append("no cut at 0x%08X" % hi)
                if lo is not None and hi is not None:
                    inside = sorted(c for c in cs if lo < c < hi)
                    if inside:
                        fails.append(
                            "cuts inside 0x%08X..0x%08X: %s"
                            % (lo, hi, ", ".join("0x%08X %s" % (c, self.grades[c]["grade"]) for c in inside[:12]))
                            + (" (+%d)" % (len(inside) - 12) if len(inside) > 12 else "")
                        )
            out[name] = dict(passed=not fails, failures=fails)
            ok_all &= not fails
        fx = [c for c in self.cuts if 0x00A08000 <= c < 0x00A1C700]
        out["FaceFX (informative)"] = dict(
            expected_objects=35,
            cuts=len(fx),
            grades=dict(collections.Counter(self.grades[c]["grade"] for c in fx)),
        )
        return ok_all, out

    def compare(self):
        cs = set(self.cuts)
        contradicted = []
        for c, r in sorted(self.refuted.items()):
            if c in self.tm_set:
                contradicted.append(dict(address="0x%08X" % c, name=self.m.names.get(c) or "", **{k: (v if not isinstance(v, int) else "0x%08X" % v) for k, v in r.items()}))
        lacking = []
        for c in sorted(cs - self.tm_set):
            g = self.grades[c]
            if g["grade"] in ("PROVEN", "SUPPORTED"):
                lacking.append(dict(address="0x%08X" % c, name=self.m.names.get(c) or "", grade=g["grade"], evidence=g["evidence"]))
        return contradicted, lacking


# ---------------------------------------------------------------------------------------------------------------
# Outputs


def hx(a):
    return "0x%08X" % a


def write_outputs(P, validation, contradicted, lacking):
    objs = P.objects()
    rank = collections.Counter(o["grade"] for o in objs)
    fn = collections.Counter()
    for o in objs:
        fn[o["grade"]] += o["functions"]
    cuts = []
    for x in P.cuts:
        g = dict(P.grades[x])
        g["address"] = hx(x)
        g["name"] = P.m.names.get(x) or ""
        g["window"] = [hx(g["window"][0]), hx(g["window"][1])]
        cuts.append(g)
    summary = dict(
        objects=len(objs),
        objects_by_grade=dict(rank),
        functions_by_grade=dict(fn),
        cuts_by_grade=dict(collections.Counter(P.grades[x]["grade"] for x in P.cuts)),
        pinned_proven_cuts=sum(1 for x in P.cuts if P.grades[x]["grade"] == "PROVEN"),
        tu_map_cuts=len(P.tm_cuts),
        tu_map_cuts_contradicted=len(contradicted),
        cuts_tu_map_lacks=len(lacking),
        same_object_proofs_from_code=len(P.merged),
        marker_runs=len(P.marker_runs),
        file_strings=len(P.files),
    )
    out = dict(
        summary=summary,
        method=__doc__,
        validation=validation,
        objects=[dict(o, start=hx(o["start"]), end=hx(o["end"])) for o in objs],
        cuts=cuts,
        tu_map_contradicted=contradicted,
        tu_map_lacks=lacking,
    )
    OUT_DIR.mkdir(parents=True, exist_ok=True)
    (OUT_DIR / "bounds.json").write_text(json.dumps(out, indent=1), encoding="utf-8")
    # dev/tu-bounds.tsv: one row per object run
    rows = ["start\tend\tgrade\tfunctions\tordinary\tlibrary\tfirst_function\tstart_evidence"]
    for o in objs:
        g = P.grades[o["start"]]
        rows.append(
            "\t".join(
                [
                    hx(o["start"]),
                    hx(o["end"]),
                    o["grade"],
                    str(o["functions"]),
                    str(o["ordinary"]),
                    o["library"],
                    (o["first"] or "")[:80],
                    "; ".join(g["evidence"])[:300] + ("; window %s..%s (%d free)" % (hx(g["window"][0]), hx(g["window"][1]), g["free_positions"]) if not g["pinned"] else ""),
                ]
            )
        )
    (REPO / "dev" / "tu-bounds.tsv").write_text("\n".join(rows) + "\n", encoding="utf-8")
    write_map_proven(P, objs)
    return summary


def write_map_proven(P, objs):
    """build/tu/map_proven.json: tu_map's map.json format, PROVEN objects only (both ends pinned), so that
    `TU_MAP=build/tu/map_proven.json python tools/tu_restore.py ...` restores exactly the proven units. Fields
    tu_restore reads (start, end, keys, functions, confidence) come from tu_map's object where the extents agree,
    else from tu_map's rows of the object's functions."""
    tm = {(o["start"], o["end"]): o for o in P.tm["objects"]}
    rows = {}
    for o in P.tm["objects"]:
        for f in o["functions"] if isinstance(o["functions"], list) else ():
            rows[f["address"]] = (f, o)
    out = []
    for o in objs:
        if o["grade"] != "PROVEN" or not P.passed:  # nothing counts while the hard test fails
            continue
        s, e = hx(o["start"]), hx(o["end"])
        if (s, e) in tm:
            d = dict(tm[(s, e)])
        else:
            fns, keys, hard = [], [], None
            i, k = bisect.bisect_left(P.addrs, o["start"]), bisect.bisect_left(P.addrs, o["end"])
            for a in P.addrs[i:k]:
                r = rows.get(hx(a))
                if r:
                    fns.append(r[0])
                    for kk in r[1].get("keys", []):
                        if kk not in keys and any(
                            isinstance(x, dict) and x.get("kind") == "key" and (x.get("name") or "").startswith(kk + "::")
                            for x in [r[0]]
                        ):
                            keys.append(kk)
                    hard = hard or r[1].get("hard")
                else:
                    fns.append(dict(address=hx(a), name=P.m.names.get(a) or "", kind="neutral" if neutral(P.m, a) else "soft", inline_of=None))
            d = dict(keys=keys, hard=hard, why=["tu_bounds"], functions=fns, engine=not hard)
        d.update(start=s, end=e, confidence="high", grade="PROVEN", evidence=P.grades[o["start"]]["evidence"])
        out.append(d)
    (OUT_DIR / "map_proven.json").write_text(
        json.dumps(dict(source="tools/tu_bounds.py", hard_test_passed=P.passed, objects=out), indent=1), encoding="utf-8"
    )


# ---------------------------------------------------------------------------------------------------------------
# Audit of a tree's annotations against the proven objects


FUNC_RE = re.compile(r"^(?:[^:]+):(src/[^:]+):\d+:\s*//\s*FUNCTION:\s*(0x[0-9A-Fa-f]+)")


def annotations(ref):
    """address -> [file] of `// FUNCTION:` annotations in src/ at a git ref."""
    r = subprocess.run(
        ["git", "grep", "-n", "-E", r"//[[:space:]]*FUNCTION:[[:space:]]*0x", ref, "--", "src"],
        cwd=REPO,
        capture_output=True,
        text=True,
        encoding="utf-8",
        errors="replace",
    )
    out = collections.defaultdict(list)
    for ln in r.stdout.splitlines():
        mm = FUNC_RE.match(ln)
        if mm:
            out[int(mm.group(2), 16)].append(mm.group(1))
    return out


def audit(P, ref, since):
    objs = [o for o in P.objects() if o["grade"] == "PROVEN"]
    starts = [o["start"] for o in objs]

    def obj_of(a):
        i = bisect.bisect_right(starts, a) - 1
        if i >= 0 and objs[i]["start"] <= a < objs[i]["end"]:
            return i
        return None

    ann = annotations(ref)
    files = collections.defaultdict(lambda: collections.defaultdict(list))  # file -> obj -> [addr]
    per_obj = collections.defaultdict(lambda: collections.defaultdict(list))
    for a, fl in ann.items():
        if a >= MAIN_END or neutral(P.m, a):
            continue
        k = obj_of(a)
        if k is None:
            continue
        for f in fl:
            files[f][k].append(a)
            per_obj[k][f].append(a)
    merged = []
    for f, d in sorted(files.items()):
        if len(d) > 1:
            merged.append(
                dict(
                    file=f,
                    objects=[
                        dict(object="%s..%s" % (hx(objs[k]["start"]), hx(objs[k]["end"])), functions=len(v))
                        for k, v in sorted(d.items())
                    ],
                )
            )
    split = []
    for k, d in sorted(per_obj.items()):
        if len(d) > 1:
            split.append(
                dict(
                    object="%s..%s" % (hx(objs[k]["start"]), hx(objs[k]["end"])),
                    files={f: len(v) for f, v in sorted(d.items(), key=lambda kv: -len(kv[1]))},
                )
            )
    # today's commits: annotations moved across a proven boundary (a file made to hold two proven objects)
    log = subprocess.run(
        ["git", "log", ref, "--first-parent", "--since", since, "--format=%H %ad %s", "--date=iso"],
        cwd=REPO,
        capture_output=True,
        text=True,
        encoding="utf-8",
        errors="replace",
    ).stdout.splitlines()
    commits = []
    cache = {}

    def ann_at(rev):
        h = subprocess.run(["git", "rev-parse", rev], cwd=REPO, capture_output=True, text=True).stdout.strip()
        if h not in cache:
            cache.clear() if len(cache) > 4 else None
            cache[h] = annotations(h)
        return cache[h]

    for ln in reversed(log):
        h, rest = ln.split(" ", 1)
        before, after = ann_at(h + "^1"), ann_at(h)
        moved = []
        dest_objs = collections.defaultdict(set)
        for a, fl in after.items():
            k = obj_of(a)
            if k is None or a >= MAIN_END or neutral(P.m, a):
                continue
            for f in fl:
                dest_objs[f].add(k)
        for a, fl in after.items():
            if a >= MAIN_END or neutral(P.m, a):
                continue
            k = obj_of(a)
            old = set(before.get(a, []))
            for f in fl:
                if old and f not in old and k is not None:
                    others = dest_objs[f] - {k}
                    if others:
                        moved.append(
                            dict(
                                address=hx(a),
                                to=f,
                                from_=sorted(old),
                                object="%s..%s" % (hx(objs[k]["start"]), hx(objs[k]["end"])),
                                file_also_holds=["%s..%s" % (hx(objs[o]["start"]), hx(objs[o]["end"])) for o in sorted(others)],
                            )
                        )
        if moved:
            commits.append(dict(commit=h[:10], subject=rest, contradicting_moves=moved))
    # Beyond whole proven objects: the forced cuts and the same-object proofs themselves
    cuts = P.cuts + [MAIN_END]

    def run_of(a):
        return bisect.bisect_right(cuts, a) - 1

    span = collections.defaultdict(set)
    for a, fl in ann.items():
        if a < MAIN_END and not neutral(P.m, a):
            for f in fl:
                span[f].add(run_of(a))
    across_forced = {f: ["0x%08X" % cuts[r] for r in sorted(v)] for f, v in sorted(span.items()) if len(v) > 1}
    split_same = []
    ordered = sorted(a for a in ann if a < MAIN_END and not neutral(P.m, a))
    for x, y in zip(ordered, ordered[1:]):
        i, k = bisect.bisect_right(P.addrs, x), bisect.bisect_right(P.addrs, y)
        between = P.addrs[i:k]  # the cut positions between x and y
        if between and all(p in P.merged for p in between) and set(ann[x]).isdisjoint(ann[y]):
            split_same.append(dict(a="0x%08X" % x, a_file=ann[x], b="0x%08X" % y, b_file=ann[y], proof=P.merged[between[-1]][:160]))
    cross_commits = []
    cache2 = {}
    for ln in reversed(log):
        h, rest = ln.split(" ", 1)
        before, after = ann_at(h + "^1"), ann_at(h)
        bad = []
        span_after = collections.defaultdict(set)
        for a, fl in after.items():
            if a < MAIN_END and not neutral(P.m, a):
                for f in fl:
                    span_after[f].add(run_of(a))
        for a, fl in after.items():
            if a >= MAIN_END or neutral(P.m, a):
                continue
            old = set(before.get(a, []))
            for f in fl:
                if old and f not in old and len(span_after[f]) > 1 and run_of(a) not in {
                    run_of(b) for b, gl in before.items() if f in gl and b < MAIN_END and not neutral(P.m, b)
                } and any(f in gl for gl in before.values()):
                    bad.append(dict(address="0x%08X" % a, to=f, from_=sorted(old), run="0x%08X" % cuts[run_of(a)]))
        if bad:
            cross_commits.append(dict(commit=h[:10], subject=rest, moves_across_forced_cut=bad[:50], count=len(bad)))
    return dict(
        ref=ref,
        since=since,
        proven_objects=len(objs),
        wrongly_merged_files=merged,
        split_objects=split,
        commits=commits,
        commits_checked=len(log),
        files_across_forced_cuts=across_forced,
        same_object_split_across_files=split_same,
        commits_moving_across_forced_cuts=cross_commits,
    )


# Held-out known objects (dev/translation-units.md section 6, dev/no-order-roadmap.md section 21): never used to fit,
# only to check. DAThreadManager's end may lie later than 0x00401740.
HELD_OUT = {
    "DAThreadManager": [(0x00401000, 0x00401740)],
    "Fesl": [(0x0041CAD0, 0x00431160), (0x00431160, 0x00436A50), (0x00436A50, 0x00436E80), (0x00436E80, 0x00442230), (0x00442230, 0x00443FC0)],
    "CNetLayer": [(0x00A40740, 0x00A417C0), (0x00A417C0, 0x00A42E70), (0x00A42E70, 0x00A43760), (0x00A43760, 0x00A454D0)],
    "CCTrigger": [(0x00798DB0, 0x0079BDA0)],
    "LookAt|PartConfig": [(0x007F5C40, None)],
    "ScriptCommandCore+ScriptCommand": [(0x0064DC00, 0x00679670)],
}


def scc(n, adj):
    """component id of each of n nodes (iterative Tarjan); adj: node -> iterable of successors"""
    index, low, comp = [None] * n, [0] * n, [None] * n
    onst, st = [False] * n, []
    nxt_index = nxt_comp = 0
    for v0 in range(n):
        if index[v0] is not None:
            continue
        index[v0] = low[v0] = nxt_index
        nxt_index += 1
        st.append(v0)
        onst[v0] = True
        stack = [(v0, iter(adj.get(v0, ())))]
        while stack:
            v, it = stack[-1]
            w = next(it, None)
            if w is not None:
                if index[w] is None:
                    index[w] = low[w] = nxt_index
                    nxt_index += 1
                    st.append(w)
                    onst[w] = True
                    stack.append((w, iter(adj.get(w, ()))))
                elif onst[w]:
                    low[v] = min(low[v], index[w])
                continue
            stack.pop()
            if stack:
                u = stack[-1][0]
                low[u] = min(low[u], low[v])
            if low[v] == index[v]:
                while True:
                    w = st.pop()
                    onst[w] = False
                    comp[w] = nxt_comp
                    if w == v:
                        break
                nxt_comp += 1
    return comp


class Solve(Proof):
    """The constraint solve (the method of record).

    The link appended every object's contribution to every section in one object order, each contribution one run.
    So for every section the objects of its items' owners, read in data order, never go backwards:

    - IMPOSSIBLE cut (same object): two items of one section in the reverse of their owners' code order. Only items
      that are not COMDATs count (a COMDAT sits in its first definer's run): .data and .bss items referenced by code
      in one place (users within LOCAL), not template statics (`<` in the address library's name), not RTTI type
      descriptors; the .CRT$XCU slots of initializers of such globals; the EH handler stubs of non-template
      functions. A member of a global (g+k inside a global of the data ledger) is that global's item. A window that
      must hold a cut (two `__FILE__` strings, two marker runs, two identical copies) refutes the data proofs that
      leave it no free position (owner misreads). Code adds the same proof: a callee with a custom register
      convention is internal to its callers' file; functions naming one `__FILE__` string are one file. Items whose
      object is certain (an initializer; an atexit thunk or EH stub referenced by one function; the static a thunk
      destroys) give `owner <= next owner` along .text$yc, .text$yd, .text$x, .bss and .data; a cycle with main
      .text's order is one object (order_merges), used only when same_object_check finds no contradiction.
    - FORCED cut: a compile-flag or library change (the /Z7 bucket table, the address library's ThirdParty/Linker
      ranges), and a per-object item: every non-PCH `<exception>` user starts its .data with a `_bad_alloc_Message`
      pointer, so between the code of two marker runs lies a cut; it is pinned when the IMPOSSIBLE positions leave
      one free position in that window. Two `__FILE__` strings likewise.
    - Everything else is UNPROVEN: no constraint either way.

    An object (a run between forced cuts) is PROVEN when its ends are forced and every position inside it is
    impossible; otherwise it is UNPROVEN, with its free positions (where cuts may lie) listed."""

    def exempt_filter(self):
        m = self.m
        dn = m.datanames
        img = m.im

        def comdat(fam, a):
            n = dn.get(a, "")
            if "<" in n or n.endswith("::typeinfo") or n.startswith(("??_", "`")):
                return True
            if fam == "data":
                # a type descriptor: its name `.?A` follows the vftable pointer and the spare word
                try:
                    return img.b(a + 8, 3) == b".?A"
                except Exception:
                    return False
            return False

        fams = {}
        for f in ("data", "bss"):
            ow, ad = self.fams[f]
            keep = [(o, a) for o, a in zip(ow, ad) if not comdat(f, a)]
            fams[f] = ([o for o, _ in keep], [a for _, a in keep])
        # initializers: drop the slots whose initializer constructs a template static (COMDAT, associative slot)
        ow, ad = self.fams["init"]
        keep = []
        for o, a in zip(ow, ad):
            yc = m.im.d(a)
            tg = [d for d in self.fwd.get(("text$yc", yc), ()) if d[0] in ("data", "bss")]
            if any(comdat(d[0], d[1]) for d in tg):
                continue
            keep.append((o, a))
        # The initializer slots' owners come from the first users of the globals they construct, which can be
        # another object's code (an extern global): measured, one such pair merged 0x0057D940..0x005BA530 across
        # three library changes. They are reported, not used as proofs.
        self.init_kept = keep
        ow, ad = self.fams["eh"]
        keep = [(o, a) for o, a in zip(ow, ad) if not neutral(m, o)]
        fams["eh"] = ([o for o, _ in keep], [a for _, a in keep])
        self.cfams = fams

    def duplicates(self):
        """Byte-identical copies of one non-template function at two addresses (call targets compared as absolute
        addresses): a static helper compiled into two units that ICF did not fold. Two copies are two objects, so a
        cut lies between them: [(a, b, why)] windows."""
        import capstone

        md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
        img, ib = bytes(self.m.im.img), self.m.im.ib
        groups = collections.defaultdict(list)
        for i in range(self.nf):
            a = self.addrs[i]
            if neutral(self.m, a) or re.match(r"(Catch|Unwind)", self.m.names.get(a) or ""):
                continue
            b = self.addrs[i + 1] if i + 1 < self.nf else MAIN_END
            code = img[a - ib : b - ib].rstrip(bytes([0xCC]))
            if len(code) < 24:
                continue
            out = []
            for ins in md.disasm(code, a):
                bs = bytes(ins.bytes)
                if bs[0] in (0xE8, 0xE9) and len(bs) == 5:
                    t = (ins.address + 5 + struct.unpack("<i", bs[1:])[0]) & 0xFFFFFFFF
                    bs = bs[:1] + struct.pack("<I", t - a if a <= t < b else t)
                out.append(bs)
            groups[b"".join(out)].append(a)
        wins = []
        for v in groups.values():
            for x, y in zip(v, v[1:]):
                wins.append((x, y, "identical copies 0x%08X and 0x%08X (%s)" % (x, y, self.m.names.get(x) or "unnamed")))
        self.n_duplicates = len(wins)
        return wins

    def crossing_merges(self):
        """same-object proofs: [(lo, hi, why)] from every pair of items out of code order in one section"""
        out = []
        for f, (ow, ad) in self.cfams.items():
            seq = sorted(zip(ad, ow))
            n = len(seq)
            for j in range(n):
                aj, oj = seq[j]
                best = None
                for i in range(max(0, j - WINDOW), j):
                    ai, oi = seq[i]
                    if oi > oj and oi - oj <= SPAN_SAME and (best is None or oi > seq[best][1]):
                        best = i
                if best is not None:
                    ai, oi = seq[best]
                    out.append((oj, oi, "%s: 0x%08X (used by 0x%08X) lies before 0x%08X (used by 0x%08X)" % (f, ai, oi, aj, oj)))
        return out

    def order_merges(self):
        """Same-object proofs from items whose object is certain: [(lo, hi, why)].

        Every object's .text, .text$yc (dynamic initializers), .text$yd (atexit thunks) and .text$x (EH handler
        stubs) contributions lie in the one object order, so along each of these sections the objects never go
        backwards. The owners are exact, not first users: an initializer is its object's own code; an atexit thunk
        is registered by the function that constructs the static it destroys (a function-local static's thunk by
        that function, a global's by its initializer) and an EH stub is pushed by its function's prologue, so a
        thunk or stub referenced by exactly one function was compiled with it (a COMDAT function's thunk and stub
        are its first definer's, like the function). Each section gives `owner(item) <= owner(next item)`; main
        .text gives `F <= next F`; .text$yc gives `I <= next I`. A cycle in these relations is one object: a
        strongly connected component holding main functions F1 < F2 makes every position between them impossible.
        The static a thunk destroys (`mov ecx, offset x; jmp ~X`) is defined by the thunk's unit, so .bss and .data
        give the same relation for those statics (in name-hash and definition order inside an object). Within an
        object the thunks are not emitted in code order and the statics are not in code order: that is what closes
        the cycles. .CRT$XCU adds nothing: its live slots are in .text$yc order. Other .data/.bss items are left out:
        their owners are users, and an extern global reads like the user's own."""
        m = self.m
        ref = collections.defaultdict(set)
        for s, sr, d, dr in m.edges:
            ref[(dr, d)].add((sr, s))

        def code(k):
            return k[0] == "text$yc" or (k[0] == "text" and k[1] < MAIN_END)

        owner = {}
        for sec in ("text$yd", "text$x"):  # thunks first: a stub may be pushed by an owned thunk
            for (dr, d), rs in ref.items():
                if dr == sec and len(rs) == 1:
                    (k,) = rs
                    if code(k):
                        owner[(dr, d)] = k
                    elif k in owner:
                        owner[(dr, d)] = owner[k]
        # the static an owned thunk destroys (`mov ecx, offset x; jmp/call x's destructor`): only the unit that
        # defines x registers its destruction
        for (dr, d), o in list(owner.items()):
            if dr == "text$yd":
                b = m.im.b(d, 10)
                if b[0] == 0xB9 and b[5] in (0xE8, 0xE9):
                    x = struct.unpack_from("<I", b, 1)[0]
                    for sec in ("bss", "data"):
                        if m.reg[sec][0] <= x < m.reg[sec][1]:
                            owner[(sec, x)] = o
        ids = {}

        def nid(k):
            return ids.setdefault(k, len(ids))

        adj = collections.defaultdict(set)
        lo, hi = m.reg["text$yc"]
        for chain in (self.addrs, [a for a in m.fstarts if lo <= a < hi]):
            r = "text" if chain is self.addrs else "text$yc"
            for a, b in zip(chain, chain[1:]):
                adj[nid((r, a))].add(nid((r, b)))
        for sec in ("text$yd", "text$x", "bss", "data"):
            seq = sorted((k[1], o) for k, o in owner.items() if k[0] == sec)
            for (_, o1), (_, o2) in zip(seq, seq[1:]):
                if o1 != o2:
                    adj[nid(o1)].add(nid(o2))
        comp = scc(len(ids), adj)
        groups = collections.defaultdict(list)
        for k, v in ids.items():
            groups[comp[v]].append(k)
        out = []
        for g in groups.values():
            fs = sorted(a for r, a in g if r == "text")
            if len(fs) > 1:
                ni = sum(1 for r, _ in g if r == "text$yc")
                out.append(
                    (fs[0], fs[-1], "order: 0x%08X..0x%08X one object by initializer/atexit/EH-stub/static order (a cycle of %d functions%s)"
                     % (fs[0], fs[-1], len(fs), ", %d initializers" % ni if ni else ""))
                )
        self.n_order = (len(owner), len(out))
        return out

    def same_object_check(self, spans, wins):
        """Validation of same-object proofs [(lo, hi, why)] against what the exe shows apart, before use: a forced
        cut inside (debug bucket; library change, whose labels come from names), a held-out known cut inside, users
        of two `__FILE__` strings inside, or a window that must hold a cut (markers, `__FILE__` pairs, identical
        copies) left without a free position. Returns counts, examples and the positions it would add."""
        held = sorted({x for objs in HELD_OUT.values() for o in objs for x in o if x is not None} - {0x00401740})
        bad = collections.Counter()
        ex = collections.defaultdict(list)
        fu = collections.defaultdict(set)
        for n, us in self.files.items():
            for u in us:
                fu[self.addrs[bisect.bisect_right(self.addrs, u) - 1]].add(n)
        fl = sorted(fu)
        flags = sorted(a for a in buckets() if a < MAIN_END)
        libs = sorted(libraries(self.m, self.nf))
        cover = set(self.merged)
        for lo, hi, why in spans:
            reasons = []
            for name, edges in (("debug bucket", flags), ("library change", libs), ("held-out cut", held)):
                k = bisect.bisect_right(edges, lo)
                if k < len(edges) and edges[k] <= hi:
                    reasons.append(name)
            files = set()
            for u in fl[bisect.bisect_left(fl, lo) : bisect.bisect_right(fl, hi)]:
                files |= fu[u]
            if len(files) > 1:
                reasons.append("two __FILE__ strings")
            for r in reasons:
                bad[r] += 1
                ex[r].append("0x%08X..0x%08X %s" % (lo, hi, why[:120]))
            i = bisect.bisect_right(self.addrs, lo)
            while i < self.nf and self.addrs[i] <= hi:
                cover.add(self.addrs[i])
                i += 1
        closed = []
        for a, b, why in wins:
            inner = self.addrs[bisect.bisect_right(self.addrs, a) : bisect.bisect_right(self.addrs, b)]
            if all(p in cover for p in inner) and not all(p in self.merged for p in inner):
                closed.append(why)
        if closed:
            bad["window closed"] += len(closed)
            ex["window closed"] = closed
        return dict(
            claims=len(spans),
            contradicted=dict(bad),
            examples={k: v[:5] for k, v in ex.items()},
            new_positions=len(cover) - len(self.merged),
        )

    def run(self):
        m = self.m
        self.tm_set = set(self.tm_cuts)
        self.exempt_filter()
        mg = self.code_merges()  # sets self.merged from conventions and __FILE__
        wins = self.windows() + self.duplicates()  # neither depends on the same-object proofs
        # exact-owner section order (initializers, atexit thunks, EH stubs): applied only when it contradicts
        # nothing the exe shows (validated on every run)
        om = self.order_merges()
        self.order_check = self.same_object_check(om, wins)
        if not self.order_check["contradicted"]:
            for lo, hi, why in om:
                i = bisect.bisect_right(self.addrs, lo)
                while i < self.nf and self.addrs[i] <= hi:
                    self.merged.setdefault(self.addrs[i], why)
                    i += 1
            mg = mg + om
        code_cover = dict(self.merged)
        cm = self.crossing_merges()
        bucket_edges = sorted(a for a in buckets() if a < MAIN_END)
        dropped, kept = [], []
        for lo, hi, why in cm:
            # a compile-flag change is certain: a same-object proof across one is an owner misread
            k = bisect.bisect_right(bucket_edges, lo)
            if k < len(bucket_edges) and bucket_edges[k] <= hi:
                dropped.append((lo, hi, why))
                continue
            kept.append((lo, hi, why))
        # A window that must hold a cut (two `__FILE__` strings, two marker runs, two identical copies) and that the
        # crossing proofs leave without a free position refutes those proofs: their owners are misread (an extern
        # global of another object, an unnamed template static). Drop every crossing proof that covers such a
        # window's positions and solve again; windows the code proofs (conventions, `__FILE__`) close stay conflicts.
        refuted = []
        while True:
            self.merged = dict(code_cover)
            for lo, hi, why in kept:
                i = bisect.bisect_right(self.addrs, lo)
                while i < self.nf and self.addrs[i] <= hi:
                    self.merged.setdefault(self.addrs[i], why)
                    i += 1
            bad = {}
            for a, b, why in wins:
                if self.free(a, b):
                    continue
                for n, (lo, hi, w) in enumerate(kept):
                    # the proof covers positions (lo, hi]; it is refuted where it closes a position of (a, b]
                    inner = self.addrs[bisect.bisect_right(self.addrs, max(a, lo)) : bisect.bisect_right(self.addrs, min(b, hi))]
                    if n not in bad and any(p not in code_cover for p in inner):
                        bad[n] = dict(proof=w, refuted_by="%s (0x%08X..0x%08X)" % (why, a, b))
            if not bad:
                break
            refuted += [bad[n] for n in sorted(bad)]
            kept = [x for n, x in enumerate(kept) if n not in bad]
        self.n_merge_proofs = (len(mg), len(kept))
        self.dropped_merges = dropped
        self.refuted_merges = refuted
        start, end = self.addrs[0], MAIN_END
        forced = {}
        self.conflicts = {}
        for a, why in libraries(m, self.nf).items():
            # library labels come from names: a library's header code emitted inside an engine object (GImage in
            # ECWinApp's object, proven by its __FILE__) is no boundary; a same-object proof wins
            if a in self.merged:
                self.conflicts[a] = "%s, but %s" % (why, self.merged[a])
                continue
            forced.setdefault(a, []).append(why)
        for a, why in buckets().items():
            i = bisect.bisect_left(self.addrs, a)
            if a < end and i < self.nf and self.addrs[i] == a:
                forced.setdefault(a, []).append(why)
        forced.setdefault(start, []).append("start of .text")
        for a in forced:
            if a in self.merged and a != start:
                self.conflicts[a] = "%s, but %s" % ("; ".join(forced[a]), self.merged[a])
        windows = []
        for a, b, why in wins:
            fr = self.free(a, b)
            if len(fr) == 1:
                forced.setdefault(fr[0], []).append(why + "; pinned: the only free position in 0x%08X..0x%08X" % (a, b))
            elif not fr:
                self.conflicts.setdefault(b, "no free position for: " + why)
            else:
                windows.append(dict(window=["0x%08X" % a, "0x%08X" % b], why=why, free=len(fr), cut_somewhere_in=True))
        self.forced = forced
        self.open_windows = windows
        self.cuts = sorted(forced)

    def objects(self):
        cl = self.cuts + [MAIN_END]
        out = []
        for n, x in enumerate(self.cuts):
            e = cl[n + 1]
            i, k = bisect.bisect_left(self.addrs, x), bisect.bisect_left(self.addrs, e)
            fns = self.addrs[i:k]
            free = [p for p in fns[1:] if p not in self.merged]
            out.append(
                dict(
                    start=x,
                    end=e,
                    grade="PROVEN" if not free else "UNPROVEN",
                    functions=len(fns),
                    ordinary=sum(1 for a in fns if not neutral(self.m, a)),
                    free_positions=len(free),
                    tu_map_cuts_inside=sum(1 for c in self.tm_cuts if x < c < e),
                    library=self.m.subs.get(next((a for a in fns if not neutral(self.m, a)), x), ""),
                    first=self.m.names.get(x) or "",
                    start_evidence=self.forced[x],
                )
            )
        return out

    def validate(self):
        """held-out known objects: agreement, disagreement (a forced cut inside, or a known cut impossible) or
        unknown (free positions, no constraint)"""
        cases = HELD_OUT
        fs = set(self.cuts)
        out = {}
        for name, objs in cases.items():
            agree, disagree, unknown = [], [], []
            ends = sorted({x for o in objs for x in o if x is not None})
            for c in ends:
                if name == "DAThreadManager" and c == 0x00401740:
                    continue
                if c in fs:
                    agree.append("cut 0x%08X forced (%s)" % (c, "; ".join(self.forced[c])[:120]))
                elif c in self.merged:
                    disagree.append("cut 0x%08X IMPOSSIBLE by %s" % (c, self.merged[c][:160]))
                else:
                    unknown.append("cut 0x%08X unproven" % c)
            for lo, hi in objs:
                if lo is None or hi is None:
                    continue
                inside = [p for p in self.addrs if lo < p < hi]
                f_in = [p for p in inside if p in fs]
                free = [p for p in inside if p not in self.merged and p not in fs]
                if f_in:
                    disagree.append("forced cuts inside 0x%08X..0x%08X: %s" % (lo, hi, ", ".join("0x%08X (%s)" % (p, "; ".join(self.forced[p])[:80]) for p in f_in[:6])))
                if free:
                    unknown.append("0x%08X..0x%08X: %d of %d inside positions unconstrained" % (lo, hi, len(free), len(inside)))
                elif not f_in:
                    agree.append("0x%08X..0x%08X proven one object" % (lo, hi))
            out[name] = dict(agree=agree, disagree=disagree, unknown=unknown)
        return out

    def compare(self):
        contradicted = [
            dict(address="0x%08X" % c, name=self.m.names.get(c) or "", why=self.merged[c])
            for c in self.tm_cuts
            if c in self.merged
        ]
        lacking = [dict(address="0x%08X" % c, name=self.m.names.get(c) or "", evidence=self.forced[c]) for c in self.cuts if c not in self.tm_set]
        return contradicted, lacking


def single_object_runs(P):
    """maximal runs of adjacent main functions with every position between them impossible (one object each,
    whether or not their ends are forced): count and functions of the runs of at least two functions"""
    runs, cur = [], 1
    for p in P.addrs[1:]:
        if p in P.merged:
            cur += 1
        else:
            runs.append(cur)
            cur = 1
    runs.append(cur)
    big = [r for r in runs if r > 1]
    return dict(runs=len(big), functions=sum(big), largest=max(big, default=0))


def write_solve(P, validation, contradicted, lacking):
    objs = P.objects()
    oc = collections.Counter(o["grade"] for o in objs)
    fc = collections.Counter()
    for o in objs:
        fc[o["grade"]] += o["functions"]
    nf = P.nf
    def kind(w):
        w = w.split(";")[0]
        for k in ("library change", "debug bucket", "bad_alloc marker", "__FILE__", "identical copies", "start of"):
            if w.startswith(k):
                return k
        return w.split(" ")[0].rstrip(":")

    forced_by = collections.Counter(kind(P.forced[c][0]) for c in P.cuts)
    impossible_by = collections.Counter(kind(w) for w in P.merged.values())
    summary = dict(
        forced_cuts_by_constraint=dict(forced_by),
        impossible_positions_by_constraint=dict(impossible_by),
        identical_copy_windows=getattr(P, "n_duplicates", 0),
        functions=nf,
        objects=len(objs),
        objects_by_grade=dict(oc),
        functions_by_grade=dict(fc),
        forced_cuts=len(P.cuts),
        impossible_positions=len(P.merged),
        free_positions=nf - 1 - len(P.merged) - (len(P.cuts) - 1),
        merge_proofs_code=P.n_merge_proofs[0],
        merge_proofs_data=P.n_merge_proofs[1],
        merge_proofs_refuted=len(getattr(P, "refuted_merges", [])),
        order_evidence=dict(P.order_check, owned_items=P.n_order[0], applied=not P.order_check["contradicted"]),
        single_object_runs=single_object_runs(P),
        conflicts=len(P.conflicts),
        open_windows=len(P.open_windows),
        tu_map_cuts=len(P.tm_cuts),
        tu_map_cuts_impossible=len(contradicted),
        forced_cuts_tu_map_lacks=len(lacking),
    )
    out = dict(
        summary=summary,
        method=Solve.__doc__,
        validation=validation,
        objects=[dict(o, start=hx(o["start"]), end=hx(o["end"])) for o in objs],
        conflicts={hx(a): w for a, w in sorted(P.conflicts.items())},
        open_windows=P.open_windows,
        tu_map_impossible=contradicted,
        tu_map_lacks=lacking,
        refuted_merges=getattr(P, "refuted_merges", []),
        impossible={hx(a): w for a, w in sorted(P.merged.items())},
    )
    OUT_DIR.mkdir(parents=True, exist_ok=True)
    (OUT_DIR / "bounds.json").write_text(json.dumps(out, indent=1), encoding="utf-8")
    rows = ["start\tend\tgrade\tfunctions\tordinary\tfree_positions\ttu_map_cuts_inside\tlibrary\tfirst_function\tstart_evidence"]
    for o in objs:
        rows.append(
            "\t".join(
                [hx(o["start"]), hx(o["end"]), o["grade"], str(o["functions"]), str(o["ordinary"]), str(o["free_positions"]),
                 str(o["tu_map_cuts_inside"]), o["library"], o["first"][:80], "; ".join(o["start_evidence"])[:240]]
            )
        )
    (REPO / "dev" / "tu-bounds.tsv").write_text("\n".join(rows) + "\n", encoding="utf-8")
    # map_proven.json: PROVEN objects only, tu_map's format
    P.grades = {o["start"]: dict(grade=o["grade"], evidence=o["start_evidence"]) for o in objs}
    P.passed = True
    write_map_proven(P, objs)
    return summary


# ---------------------------------------------------------------------------------------------------------------
# Candidate evidence kinds that failed validation (--evidence): kept measurable, never used


FLOAT_OPS = re.compile(r"^(f|movs[sd]|cvt|u?comis|(add|sub|mul|div|max|min|sqrt)s[sd])")


def data_refs(m, addrs):
    """[(function, target, access size or None, mnemonic)] for every relocated operand in main .text"""
    import capstone
    from capstone import x86

    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    md.detail = True
    img, ib = bytes(m.im.img), m.im.ib
    relocs = sorted(m.im.relocs)
    out = []
    for i, a in enumerate(addrs):
        b = addrs[i + 1] if i + 1 < len(addrs) else MAIN_END
        rl = relocs[bisect.bisect_left(relocs, a) : bisect.bisect_left(relocs, b)]
        if not rl:
            continue
        for ins in md.disasm(img[a - ib : b - ib], a):
            for r in (r for r in rl if ins.address <= r < ins.address + ins.size):
                tgt = m.im.d(r)
                size = None
                for op in ins.operands:
                    if op.type == x86.X86_OP_MEM and op.mem.disp & 0xFFFFFFFF == tgt and op.mem.base == 0 and op.mem.index == 0:
                        size = op.size
                out.append((a, tgt, size, ins.mnemonic))
    return out


def evidence_audit(P):
    """Measure the candidate kinds with P.same_object_check: (1) a callee's body visible to its caller's compiler
    (the caller relies on it keeping ecx: the same fact an inlined body gives), (2) private copies of read-only
    data (duplicated .rdata contents, the most-used copy of each dropped as a possible pooled literal), (3)
    replicated header statics (dynamic initializers identical but for their own global), (4) per-object compile
    switches visible per function (EH FuncInfo version and flags, the stub's EH cookie check), (5) .CRT$XCU."""
    m = P.m
    wins = P.windows() + P.duplicates()
    out = {}
    # (1)
    rows = json.loads((REPO / "build" / "link" / "conventions.json").read_text(encoding="utf-8"))
    sp = []
    for r in rows:
        a = int(r["address"], 16)
        if r.get("class") in ("asm", "funclet") or a >= MAIN_END:
            continue
        for k in r.get("after", {}):
            reg, c = k.split("@")
            c = int(c, 16)
            if reg == "ecx" and c < MAIN_END:
                sp.append((min(a, c), max(a, c), "0x%08X relies on 0x%08X keeping ecx" % (a, c)))
    out["callee body visible (inlining / kept registers)"] = P.same_object_check(sp, wins)
    # (2)
    relocs = sorted(m.im.relocs)
    refs = data_refs(m, P.addrs)
    lo, hi = m.reg["rdata"]
    by = collections.defaultdict(list)
    for f, t, size, mn in refs:
        if lo <= t < hi:
            by[t].append((f, size, mn))
    t0, tvs, _ = m.im.sec[".text"]
    from_data = {m.im.d(r) for r in m.im.relocs if not t0 <= r < t0 + tvs}
    items = m.items["rdata"]
    groups = {"scalar": collections.defaultdict(list), "other": collections.defaultdict(list)}
    for t, rs in by.items():
        if t in from_data:
            continue
        sizes = {s for _, s, mn in rs if s in (4, 8, 10) and FLOAT_OPS.match(mn)}
        if len(sizes) == 1:
            s = sizes.pop()
            groups["scalar"][(s, m.im.b(t, s))].append(t)
            continue
        if sizes:
            continue
        i = bisect.bisect_right(items, t)
        end = min(items[i] if i < len(items) else hi, t + 256)
        raw = m.im.b(t, end - t)
        key = raw.rstrip(b"\0")
        text = key.replace(b"\0", b"")
        if len(key) < 4 or (raw.endswith(b"\0") and text and all(32 <= c < 127 for c in text)):
            continue  # strings: pooled literals under /GF
        if any(t0 <= m.im.d(r) < t0 + tvs for r in relocs[bisect.bisect_left(relocs, t) : bisect.bisect_left(relocs, end)]):
            continue  # vftables and other code-pointer tables
        groups["other"][key].append(t)
    for g, d in groups.items():
        sp = []
        for v in d.values():
            if len(v) < 2:
                continue
            us = sorted((sorted({f for f, _, _ in by[c]}) for c in v), key=len, reverse=True)
            sp += [(u[0], u[-1], "private copy? %s" % g) for u in us[1:] if len(u) > 1]
        out["private read-only copies (%s)" % g] = P.same_object_check(sp, wins)
    # (3)
    ylo, yhi = m.reg["text$yc"]
    inits = [a for a in m.fstarts if ylo <= a < yhi]
    direct = collections.defaultdict(set)
    for s, sr, d, dr in m.edges:
        if sr == "text" and s < MAIN_END:
            direct[(dr, d)].add(s)
    shapes = collections.defaultdict(list)
    for n, a in enumerate(inits):
        b = inits[n + 1] if n + 1 < len(inits) else yhi
        code = bytearray(m.im.b(a, b - a).rstrip(b"\xcc"))
        own = []
        for r in relocs[bisect.bisect_left(relocs, a) : bisect.bisect_left(relocs, a + len(code))]:
            t = m.im.d(r)
            sec = next((s for s in ("data", "bss", "text$yd") if m.reg[s][0] <= t < m.reg[s][1]), None)
            if sec:
                code[r - a : r - a + 4] = b"\0\0\0\0"
                own.append((sec, t))
        shapes[bytes(code)].append(own)
    sp = []
    for v in shapes.values():
        if len(v) > 1:
            for own in v:
                us = sorted({u for k in own for u in direct.get(k, ())})
                if len(us) > 1:
                    sp.append((us[0], us[-1], "replicated static"))
    out["replicated header statics"] = P.same_object_check(sp, wins)
    # (4) one compile switch per object: EH FuncInfo magic/flags and the stub's cookie check, per EH function
    sw = collections.Counter({"switch inside one library run": 0})
    xlo, xhi = m.reg["text$x"]
    prev = None
    lib_of = libraries(m, P.nf)
    libs = sorted(lib_of)
    for f, t, size, mn in refs:
        if mn != "push" or not xlo <= t < xhi:
            continue
        code = m.im.b(t, 0x60)
        k = next((k for k in range(0x50) if code[k] == 0xB8 and code[k + 5] == 0xE9), None)
        if k is None:
            continue
        fi = struct.unpack_from("<I", code, k + 1)[0]
        magic = m.im.d(fi)
        key = (magic, m.im.d(fi + 32) if magic >= 0x19930522 else None, k > 0)
        run = bisect.bisect_right(libs, f)
        if prev and prev[1] == run and prev[2] != key:
            sw["switch inside one library run"] += 1
        sw["EH functions"] += 1
        sw["FuncInfo 0x%08X, EHFlags %s, %s" % (key[0], key[1], "stub checks the EH cookie" if key[2] else "no cookie check")] += 1
        prev = (f, run, key)
    out["compile switches (EH version/flags, EH cookie)"] = dict(sw)
    # (5)
    clo, chi = m.reg["crt"]
    slots = [m.im.d(a) for a in range(clo, chi, 4)]
    live = [v for v in slots if v]
    out[".CRT$XCU"] = dict(
        slots=len(slots),
        live=len(live),
        zero=len(slots) - len(live),
        live_runs=sum(1 for x, y in zip([0] + slots, slots) if y and not x),
        out_of_text_yc_order=sum(1 for x, y in zip(live, live[1:]) if y < x),
    )
    return out


# ---------------------------------------------------------------------------------------------------------------
# The EA 1.05 build's object order (--ea)

EA_WINDOW = 16  # anchors; must exceed every reconnection distance the solve proves inside one object (checked)
EA_COL = "ea-1.05"


def ea_anchors(m, nf):
    """GOG main function -> EA 1.05 address, for the functions whose EA place shows where their object is.

    The address library pairs the builds instruction by instruction (DAOAddressLibrary dev/BUILDS.md). Left out:
    functions without a one-to-one pair (an EA address shared by several GOG ones or the reverse), IDs with an EA
    note (`ambiguous`/`shared`: identical bodies the two linkers folded differently; `changed` code), GOG addresses
    that hold several IDs or a folds.csv row (ICF here), and neutral() functions (templates, STL/CRT,
    compiler-made members, Stub:: keepers): pick-any COMDATs and ICF survivors sit wherever an object needed them
    first. Returns (anchors, counts of the dropped by reason)."""
    import csv

    data = daodb.ADDRLIB / "data"
    with open(data / "notes.csv", encoding="utf-8") as f:
        noted = {r["id"] for r in csv.DictReader(f) if r["build"] == EA_COL}
    with open(data / "folds.csv", encoding="utf-8") as f:
        folded = {r["id"] for r in csv.DictReader(f)}
    g2e, e2g, ids = collections.defaultdict(set), collections.defaultdict(set), collections.defaultdict(set)
    with open(data / "addresses.csv", encoding="utf-8") as f:
        for r in csv.DictReader(f):
            if r["kind"] != "function" or not r["gog-1.05"]:
                continue
            g = int(r["gog-1.05"], 16)
            ids[g].add(r["id"])
            if r[EA_COL]:
                e = int(r[EA_COL], 16)
                g2e[g].add(e)
                e2g[e].add(g)
    out, why = {}, collections.Counter()
    for a in m.fstarts[:nf]:
        es = g2e.get(a, ())
        if len(es) != 1 or len(e2g[next(iter(es))]) != 1:
            why["no one-to-one EA address"] += 1
        elif ids[a] & noted:
            why["EA note"] += 1
        elif len(ids[a]) > 1 or ids[a] & folded:
            why["fold"] += 1
        elif neutral(m, a):
            why["neutral"] += 1
        else:
            out[a] = next(iter(es))
    return out, dict(why)


def ea_order(P, W=EA_WINDOW, at=()):
    """Object cuts the EA 1.05 build's link order proves (P: a Solve after run()).

    Both builds link the same objects (EA's rebuilt in 2013 with a few source changes) in different orders. In each
    build an object's code is one run, its ordinary functions keep their order up to local reorders, and a pick-any
    COMDAT sits in whichever object needed it first in that build's order. Anchors (ea_anchors) are read in GOG
    order; an anchor's EA rank is its place among the anchors in EA order.

    - Co-runs (anchors consecutive in both orders) prove nothing about objects: the EA order keeps most object
      neighbours (of the held-out cuts only CNetLayer's end is an EA breakpoint), so two functions that are
      neighbours in both builds can be one object's end and the next one's start. There is no same-object kind.
    - Separation: a GOG breakpoint (anchors i and i+1 not EA-consecutive) whose reconnection distance exceeds W. The
      distance is the smallest max(dl + 1, dr, |EA rank(R) - EA rank(L)|) over L = anchor i - dl and R = anchor
      i + dr: how far one must look on either side to find the two sides together again in the EA order. Were the
      two sides one object, its ordinary functions next to the breakpoint would lie within (moved COMDATs + local
      reorder) places of each other in both orders. So a separation is a cut, provided no object holds more than W
      anchors of moved COMDATs or reordered functions at one place in either build. Separations at most W anchors
      apart (moved COMDATs and small objects between two bodies) form one window: (lo, hi] holds at least one cut.
    - Calibration, checked every run (`valid`): every breakpoint the solve proves inside one object (all its
      positions impossible) or that lies inside a held-out object has a reconnection distance below W; no window
      lies inside a held-out object or has no free position in the solve."""
    m = P.m
    anc, dropped = ea_anchors(m, P.nf)
    seq = sorted(anc)
    gr = {a: i for i, a in enumerate(seq)}
    eo = sorted(seq, key=lambda a: anc[a])
    er = {a: i for i, a in enumerate(eo)}
    n = len(seq)
    cap = 4 * W + 64

    def recon(i):
        best = cap
        for dl in range(cap):
            if i - dl < 0 or dl + 1 >= best:
                break
            e = er[seq[i - dl]]
            for k in range(max(0, e - best + 1), min(n, e + best)):
                g = gr[eo[k]]
                if g > i:
                    w = max(dl + 1, g - i, abs(k - e))
                    if w < best:
                        best = w
        return best

    brk = {i: recon(i) for i in range(n - 1) if er[seq[i + 1]] != er[seq[i]] + 1}
    held_cuts = sorted({x for objs in HELD_OUT.values() for o in objs for x in o if x is not None} - {0x00401740})

    def positions(lo, hi):
        return P.addrs[bisect.bisect_right(P.addrs, lo) : bisect.bisect_right(P.addrs, hi)]

    def inside_held(lo, hi):
        return next(("%s 0x%08X..0x%08X" % (k, x, y) for k, objs in HELD_OUT.items() for x, y in objs
                     if x is not None and y is not None and x <= lo and hi < y), None)

    known = []  # breakpoints inside one object: their reconnection distances calibrate W
    for i, w in brk.items():
        lo, hi = seq[i], seq[i + 1]
        pos = positions(lo, hi)
        if (pos and all(p in P.merged for p in pos)) or inside_held(lo, hi):
            known.append((w, lo, hi))
    known.sort(reverse=True)
    seps = sorted(i for i, w in brk.items() if w > W)
    groups = []
    for i in seps:
        if groups and i - groups[-1][-1] <= W:
            groups[-1].append(i)
        else:
            groups.append([i])
    ann = annotations("HEAD")
    annl = sorted(ann)

    def files_near(a, side):
        k = bisect.bisect_right(annl, a) - 1 if side < 0 else bisect.bisect_left(annl, a)
        return (set(ann[annl[k]]), annl[k]) if 0 <= k < len(annl) else (set(), None)

    tm = set(P.tm_cuts)
    wins, bad = [], collections.Counter()
    for g in groups:
        lo, hi = seq[g[0]], seq[g[-1] + 1]
        pos = positions(lo, hi)
        lf, la = files_near(lo, -1)
        rf, ra = files_near(hi, 1)
        k1, k2 = sorted((er[lo], er[hi]))
        between = eo[k1 + 1 : k2]
        problems = []
        h = inside_held(lo, hi)
        if h:
            problems.append("inside held-out " + h)
        if pos and all(p in P.merged for p in pos):
            problems.append("no free position: " + P.merged[pos[0]][:100])
        for p in problems:
            bad[p.split(":")[0].split(" 0x")[0]] += 1
        wins.append(
            dict(
                window=[hx(lo), hx(hi)],
                positions=len(pos),
                exact=len(pos) == 1,
                margin=min(brk[i] for i in g),
                left=dict(last=hx(lo), name=m.names.get(lo) or "", ea=hx(anc[lo]), annotated=hx(la) if la else None, files=sorted(lf)),
                right=dict(first=hx(hi), name=m.names.get(hi) or "", ea=hx(anc[hi]), annotated=hx(ra) if ra else None, files=sorted(rf)),
                inside=[dict(address=hx(p), name=m.names.get(p) or "", ea=hx(anc[p]) if p in anc else None) for p in pos[:-1]][:24],
                ea_between=dict(anchors=len(between), first=[dict(gog=hx(x), name=(m.names.get(x) or "")[:60]) for x in between[:4]]),
                one_file_across=sorted(lf & rf),
                tu_map_cut_inside=any(lo < c <= hi for c in tm),
                forced_cut_inside=[hx(c) for c in P.cuts if lo < c <= hi],
                problems=problems,
            )
        )
    valid = not bad and (not known or known[0][0] < W)
    near = {}
    for a in at:
        i = bisect.bisect_left(seq, a)
        near[hx(a)] = [
            dict(gog=hx(x), ea=hx(anc[x]), ea_rank=er[x], name=m.names.get(x) or "", files=ann.get(x, []), breakpoint_after=brk.get(gr[x]))
            for x in seq[max(0, i - 6) : i + 7]
        ]
    summary = dict(
        window=W,
        valid=valid,
        anchors=n,
        dropped=dropped,
        breakpoints=len(brk),
        held_out_cuts=len(held_cuts),
        held_out_cuts_at_breakpoints=[hx(c) for c in held_cuts if c in gr and gr[c] - 1 in brk],
        known_same_object_breakpoints=len(known),
        known_largest_reconnection=[dict(distance=w, between=[hx(a), hx(b)], names=[m.names.get(a) or "", m.names.get(b) or ""]) for w, a, b in known[:5]],
        separations=len(seps),
        cut_windows=len(wins),
        exact_cuts=sum(1 for w in wins if w["exact"]),
        windows_one_file_across=sum(1 for w in wins if w["one_file_across"]),
        windows_without_tu_map_cut=sum(1 for w in wins if not w["tu_map_cut_inside"]),
        windows_with_forced_cut=sum(1 for w in wins if w["forced_cut_inside"]),
        contradictions=dict(bad),
    )
    return dict(summary=summary, method=ea_order.__doc__, windows=wins, at=near)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--audit", default="claude/addr-parity", help="git ref whose src/ annotations are audited")
    ap.add_argument("--since", default="2026-12-05 08:00", help="audit this ref's commits since this time")
    ap.add_argument("--no-audit", action="store_true")
    ap.add_argument("--evidence", action="store_true", help="also measure the rejected candidate kinds (build/tu/evidence.json)")
    ap.add_argument("--ea", action="store_true", help="only the EA 1.05 object-order cuts (build/tu/ea_order.json); writes nothing else")
    ap.add_argument("--ea-window", type=int, default=EA_WINDOW, help="anchors (default %d)" % EA_WINDOW)
    ap.add_argument("--ea-at", nargs="*", default=[], help="addresses whose GOG/EA neighbourhood --ea prints")
    a = ap.parse_args()
    P = Solve()
    P.run()
    if a.ea:
        ea = ea_order(P, a.ea_window, [int(x, 16) for x in a.ea_at])
        OUT_DIR.mkdir(parents=True, exist_ok=True)
        (OUT_DIR / "ea_order.json").write_text(json.dumps(ea, indent=1), encoding="utf-8")
        print(json.dumps(ea["summary"], indent=1))
        for k, rows in ea["at"].items():
            print("near %s (GOG order; break = reconnection distance where the EA order breaks after it):" % k)
            for r in rows:
                print("  %s EA %s rank %6d %-60s %s%s" % (r["gog"], r["ea"], r["ea_rank"], r["name"][:60], ",".join(r["files"]),
                                                       "" if r["breakpoint_after"] is None else "  | break %d" % r["breakpoint_after"]))
        print("written build/tu/ea_order.json")
        return
    validation = P.validate()
    print("VALIDATION (held-out known objects; never used to fit):")
    for k, v in validation.items():
        print("  %s" % k)
        for tag in ("agree", "disagree", "unknown"):
            for x in v[tag]:
                print("    %-8s %s" % (tag.upper(), x))
    contradicted, lacking = P.compare()
    summary = write_solve(P, validation, contradicted, lacking)
    print(json.dumps(summary, indent=1))
    if a.evidence:
        ev = evidence_audit(P)
        (OUT_DIR / "evidence.json").write_text(json.dumps(ev, indent=1), encoding="utf-8")
        print("candidate evidence kinds (not used unless nothing contradicts them):")
        print(json.dumps(ev, indent=1))
    if not a.no_audit:
        au = audit(P, a.audit, a.since)
        (OUT_DIR / "audit.json").write_text(json.dumps(au, indent=1), encoding="utf-8")
        print(
            "audit %s: %d proven objects, %d files hold >1 proven object, %d proven objects split across files, "
            "%d of %d commits since %s move functions across a proven boundary"
            % (au["ref"], au["proven_objects"], len(au["wrongly_merged_files"]), len(au["split_objects"]), len(au["commits"]), au["commits_checked"], a.since)
        )
        print(
            "  files spanning a forced cut: %d; adjacent annotated functions proven one object but in different files: %d; "
            "commits moving a function into a file across a forced cut: %d"
            % (len(au["files_across_forced_cuts"]), len(au["same_object_split_across_files"]), len(au["commits_moving_across_forced_cuts"]))
        )
    print("written build/tu/bounds.json, build/tu/map_proven.json, dev/tu-bounds.tsv" + ("" if a.no_audit else ", build/tu/audit.json"))


if __name__ == "__main__":
    main()
