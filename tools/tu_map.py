"""Map the exe's original translation units (object files): the input for the consolidation phase.

Walks the whole code section and proposes the list of original object files: extent, functions in order, the
classes inside, the evidence for each boundary and a confidence. Then cross-checks each engine object against src/
(how many of its functions are matched, in how many files, how many private class copies those files carry) and
marks the objects that are ready to be restored the way src/Core/CpuFeatures.cpp was (dev/translation-units.md).

Evidence, in order of use:
1. Keys. Every function gets a key: its owner class or namespace from its name (template arguments stripped), or for
   unnamed functions the class the library's subsystems.csv assigns (how=owner etc.). Template instantiations, STL,
   compiler-made functions (`...'), Stub:: folds, EH funclets and CRT/ATL code are NEUTRAL: COMDATs or funclets that sit
   inside whichever object emitted them, so they never end a run. Free global functions and unknown functions are
   SOFT: they join the run they sit in.
2. Header-inline COMDATs. A keyed function whose callers all come after it, the lowest within 64 KB and in a run of
   another key, is a header-inline member emitted with its first user (the pilot's BlockRef rule): NEUTRAL.
3. Runs and interleaving. Consecutive functions of one key form a run; when a key comes back within a few runs the
   runs in between are one object (one .cpp holding several classes interleaved, like Gff4's).
4. Static data. Each object's own statics and globals sit in .data in the same object order, so two adjacent
   proposed objects whose .data references overlap are one object; disjoint and ordered references support the
   boundary. References to template statics (s_default, guards of template functions) are COMDATs and ignored.
5. Static initialisers. The dynamic initialisers (Compiler:DynamicInit) sit together at the end of .text in link
   order; the globals each one writes map it to the object that uses them. Used as a check of the proposed order.
Middleware (ThirdParty:* except STL/ATL/CRT) and Linker/Compiler buckets are hard boundaries; each library's
contiguous ranges are reported on their own.

usage: python tools/tu_map.py [--out build/tu/map.json] [--check C:/project/DAODecomp/build/out/check-*.jsonl]
                              [--workgraph C:/project/DAODecomp/build/out/workgraph.json] [--report]
"""

import argparse
import bisect
import collections
import json
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import daodb  # noqa: E402

NEUTRAL_NAME = re.compile(
    r"^(std::|stdext::|Stub::|ATL::|Catch|Unwind|`|\?|_|operator |FUN_)|scalar deleting|vector deleting"
    r"|`dynamic|::s_default$|`vftable|`string'"
)
NEUTRAL_BUCKET = (
    "ThirdParty:STL",
    "ThirdParty:ATL",
    "ThirdParty:CRT",
    "Compiler:EHFunclets",
    "Compiler",
)
HARD_BUCKET = ("ThirdParty:", "Linker:", "Compiler:DynamicInit", "Compiler:AtexitDtors")
INTERLEAVE_RUNS = 6  # a key that comes back within this many runs makes them one object
INTERLEAVE_BYTES = 0x6000  # ... and within this distance
SMALL = 2  # a same-namespace object this small joins its neighbour
RUN_SMALL = (
    6  # a member-kind run joins classes of at most this many keyed functions each
)
INTERLEAVE_MIN = 2  # ... with at least this many functions of that key on both sides
INLINE_REACH = 0x10000  # a header-inline COMDAT sits at most this far before its first (foreign) user
ISOLATION = (
    0x800  # a same-key function this close means a run of its own, not an inline COMDAT
)
SCATTER_GAP = 0x20000  # keyed functions further apart than this are separate clusters
SCATTER_CLUSTERS = 4  # a key in this many clusters is a scattered (inline/utility) key


def is_engine(bucket):
    return not bucket.startswith(("ThirdParty:", "Compiler", "Linker:"))


def key_of(name, cls, how):
    """(key, kind): kind is 'neutral', 'soft' or 'key'."""
    if name:
        if NEUTRAL_NAME.search(name):
            return None, "neutral"
        name = re.sub(
            r"\(.*$", "", name
        )  # drop a parameter list (overloads are named with one)
        base = daodb.strip_templates(name)
        if "::" not in base:
            return None, "soft"  # free global function
        k, last = name.rsplit("::", 1)
        if "<" in k:
            return None, "neutral"  # a template class's member: COMDAT
        if "<" in last and not last.startswith("operator"):
            return (
                None,
                "neutral",
            )  # a function template's instantiation: COMDAT, emitted with a user
        return daodb.strip_templates(k), "key"
    if cls:
        if "<" in cls:
            return None, "neutral"
        return cls, "key"
    return None, "soft"


def load(exe):
    import pefile

    pe = pefile.PE(str(exe), fast_load=True)
    ib = pe.OPTIONAL_HEADER.ImageBase
    secs = {
        s.Name.rstrip(b"\0").decode(): (
            ib + s.VirtualAddress,
            ib + s.VirtualAddress + s.Misc_VirtualSize,
            s,
        )
        for s in pe.sections
    }
    return pe, ib, secs


def scan(pe, ib, secs, fns):
    """Per function: call targets (call sites) and .data references, from a linear disassembly of its extent."""
    import capstone
    from capstone import x86

    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    md.detail = True
    t_lo, t_hi, t_sec = secs[".text"]
    text = t_sec.get_data()
    d_lo, d_hi = secs[".data"][0], secs[".data"][1]
    calls = collections.defaultdict(list)  # target -> [call site]
    data = {}
    for _i, (a, _end) in enumerate(fns):
        end = min(_end, t_hi)
        if not (t_lo <= a < t_hi) or end <= a:
            data[a] = ()
            continue
        refs = set()
        code = text[a - t_lo : end - t_lo]
        for ins in md.disasm(code, a):
            if (
                ins.id == x86.X86_INS_CALL
                and ins.operands
                and ins.operands[0].type == x86.X86_OP_IMM
            ):
                calls[ins.operands[0].imm & 0xFFFFFFFF].append(ins.address)
                continue
            for op in ins.operands:
                v = None
                if op.type == x86.X86_OP_MEM and op.mem.base == 0 and op.mem.index == 0:
                    v = op.mem.disp & 0xFFFFFFFF
                elif op.type == x86.X86_OP_IMM:
                    v = op.imm & 0xFFFFFFFF
                if v is not None and d_lo <= v < d_hi:
                    refs.add(v)
        data[a] = tuple(sorted(refs))
    return calls, data


def build(args):
    t = daodb.table()
    ss = daodb.subsystems()
    pe, ib, secs = load(daodb.EXE)
    t_lo, t_hi = secs[".text"][0], secs[".text"][1]
    rows = sorted(
        (a, r) for a, r in t.items() if r["kind"] == "function" and t_lo <= a < t_hi
    )
    addrs = [a for a, _ in rows]
    fns = [
        (a, addrs[i + 1] if i + 1 < len(addrs) else t_hi) for i, a in enumerate(addrs)
    ]
    datanames = {a: r["name"] for a, r in t.items() if r["kind"] == "data"}
    import pickle

    cache = daodb.REPO / "build" / "tu" / "scan.pickle"
    stamp = (Path(daodb.EXE).stat().st_mtime, len(fns), fns[0], fns[-1])
    calls = None
    if cache.exists():
        got = pickle.loads(cache.read_bytes())
        if got.get("stamp") == stamp:
            calls, dref = got["calls"], got["dref"]
    if calls is None:
        print("scanning %d functions..." % len(fns), file=sys.stderr)
        calls, dref = scan(pe, ib, secs, fns)
        cache.parent.mkdir(parents=True, exist_ok=True)
        cache.write_bytes(pickle.dumps(dict(stamp=stamp, calls=dict(calls), dref=dref)))

    info = []
    for a, r in rows:
        sub, cls, how = ss.get(r["id"], ("unknown", "", ""))
        k, kind = key_of(r["name"], cls, how)
        if sub.startswith(NEUTRAL_BUCKET) and kind != "neutral":
            kind, k = "neutral", None
        hard = sub.startswith(HARD_BUCKET) and not sub.startswith(NEUTRAL_BUCKET)
        info.append(
            dict(
                a=a,
                name=r["name"],
                id=r["id"],
                sub=sub,
                cls=cls,
                key=k,
                kind=kind,
                hard=hard,
            )
        )

    # 1b. EH funclets: VC8 puts unwind funclets and the __CxxFrameHandler thunks of every object in .text$x, grouped
    # after the code in object order. They are tiny, unnamed, and end in a jmp (lea/mov ecx,...; jmp dtor or mov eax,
    # FuncInfo; jmp handler). They belong to their parent function's object: never keys, never objects of their own.
    text = secs[".text"][2].get_data()
    for i, f in enumerate(info):
        size = (addrs[i + 1] if i + 1 < len(addrs) else t_hi) - f["a"]
        f["size"] = size
        if not f["name"] and size <= 0x30:
            code = text[f["a"] - t_lo : f["a"] - t_lo + size]
            if (
                code[:1] in (b"\x8d", b"\x8b", b"\xb8", b"\x6a", b"\xff")
                and b"\xe9" in code[:0x20]
            ):
                f["kind"], f["key"], f["funclet"] = "neutral", None, True

    # 1c. destructor-only classes (interfaces: IAnimatable, IRenderable, GraphicsCapabilitiesDriver...): a class
    # whose only out-of-line code anywhere is its destructor has an inline virtual destructor in its header, emitted
    # as a COMDAT beside its first user's vftable. It is not an object's own code (2026-11-24, tu-restore-1).
    by_key = collections.defaultdict(list)
    for f in info:
        if f["kind"] == "key" and not f["hard"]:
            by_key[f["key"]].append(f)
    for k, fl in by_key.items():
        last = k.rsplit("::", 1)[-1]
        if all(
            re.search(r"::~" + re.escape(last) + r"\b", f["name"] or "") for f in fl
        ):
            for f in fl:
                f["kind"], f["key"], f["inline_of"] = (
                    "neutral",
                    None,
                    "inline virtual destructor",
                )

    def fn_index(addr):
        return bisect.bisect_right(addrs, addr) - 1

    # 2. header-inline COMDATs
    inline = 0
    for i, f in enumerate(info):
        if f["kind"] != "key" or f["hard"]:
            continue
        sites = sorted(calls.get(f["a"], ()))
        if not sites or sites[0] < f["a"] or sites[0] - f["a"] > INLINE_REACH:
            continue
        j = fn_index(sites[0])
        if j <= i:
            continue
        g = info[j]
        # only an isolated function: inside a run of its own key it is the run's own code, defined there
        lo_n = bisect.bisect_left(addrs, f["a"] - ISOLATION)
        hi_n = bisect.bisect_right(addrs, f["a"] + ISOLATION)
        if any(h["key"] == f["key"] and h is not f for h in info[lo_n:hi_n]):
            continue

        def fam(k):
            return (k or "").split("::")[0]

        if g["kind"] == "key" and fam(g["key"]) != fam(f["key"]) and not g["hard"]:
            f["kind"], f["inline_of"] = "neutral", g["key"]
            inline += 1

    # 2b. scattered keys: an original class's own out-of-line code sits in one object, so a key found in many
    # far-apart clusters (Math, Vector3, Core...) is mostly header-inline code: keep its biggest cluster keyed, the
    # rest soft
    pos = collections.defaultdict(list)
    for i, f in enumerate(info):
        if f["kind"] == "key" and not f["hard"]:
            pos[f["key"]].append(i)
    scattered = 0
    for k, idx in pos.items():
        clusters, cur = [], [idx[0]]
        for x, y in zip(idx, idx[1:], strict=False):
            if addrs[y] - addrs[x] > SCATTER_GAP:
                clusters.append(cur)
                cur = []
            cur.append(y)
        clusters.append(cur)
        if len(clusters) >= SCATTER_CLUSTERS:
            big = max(clusters, key=len)
            for c in clusters:
                if c is not big:
                    for i in c:
                        info[i]["kind"], info[i]["scattered"] = "soft", k
                        scattered += 1

    # 3. runs: contiguous engine stretches cut at hard boundaries; inside, a new run when the key changes
    runs = []  # dict(lo, hi (index range, inclusive), key)
    cur = None
    for i, f in enumerate(info):
        if (
            f["hard"]
            or not is_engine(f["sub"])
            and not f["sub"].startswith(NEUTRAL_BUCKET)
        ):
            cur = None
            runs.append(dict(lo=i, hi=i, key=None, hard=f["sub"]))
            continue
        if f["kind"] == "key":
            if cur is None or (cur["key"] is not None and cur["key"] != f["key"]):
                cur = dict(lo=i, hi=i, key=f["key"], hard=None)
                runs.append(cur)
            else:
                cur["key"] = f["key"]
                cur["hi"] = i
        else:
            if cur is None:
                cur = dict(lo=i, hi=i, key=None, hard=None)
                runs.append(cur)
            cur["hi"] = i

    # soft functions at the end of a run whose name belongs to the next run's namespace (and not to this run's)
    # open the next object: Gff4::GetPrimitiveSize starts the Gff4 object, not the end of the Messages one
    def fam_name(f):
        base = daodb.strip_templates(re.sub(r"\(.*$", "", f["name"] or ""))
        return base.split("::")[0] if "::" in base else None

    for r, s in zip(runs, runs[1:], strict=False):
        if r["hard"] or s["hard"] or not r["key"] or not s["key"]:
            continue
        fa, fb = r["key"].split("::")[0], s["key"].split("::")[0]
        if fa == fb:
            continue
        i = r["hi"]
        while (
            i > r["lo"]
            and info[i]["kind"] != "key"
            and (info[i]["kind"] == "neutral" or fam_name(info[i]) in (fb, None))
        ):
            i -= 1
        # move only if at least one moved function is named in the next namespace
        moved = [f for f in info[i + 1 : r["hi"] + 1] if fam_name(f) == fb]
        if moved and info[i]["kind"] == "key":
            s["lo"], r["hi"] = i + 1, i
    # merge hard runs of one bucket into ranges
    merged = []
    for r in runs:
        if (
            r["hard"]
            and merged
            and merged[-1]["hard"] == r["hard"]
            and merged[-1]["hi"] + 1 == r["lo"]
        ):
            merged[-1]["hi"] = r["hi"]
        else:
            merged.append(r)
    runs = merged

    # objects start as runs; interleave merge (within one hard-free stretch)
    def keycount(lo, hi):
        return collections.Counter(
            f["key"] for f in info[lo : hi + 1] if f["kind"] == "key"
        )

    objs = [
        dict(
            lo=r["lo"],
            hi=r["hi"],
            keys=[r["key"]] if r["key"] else [],
            hard=r["hard"],
            why=set(),
            kc=keycount(r["lo"], r["hi"]),
        )
        for r in runs
    ]
    changed = True
    while changed:
        changed = False
        out = []
        i = 0
        while i < len(objs):
            o = objs[i]
            if o["hard"]:
                out.append(o)
                i += 1
                continue
            # look ahead for one of o's keys within the window, without crossing a hard object
            hit = None
            for j in range(i + 1, min(len(objs), i + 1 + INTERLEAVE_RUNS)):
                p = objs[j]
                if p["hard"]:
                    break
                if addrs[p["lo"]] - addrs[o["hi"]] > INTERLEAVE_BYTES:
                    break
                if j > i + 1 and any(
                    o["kc"][k] >= INTERLEAVE_MIN and p["kc"][k] >= INTERLEAVE_MIN
                    for k in set(p["keys"]) & set(o["keys"])
                ):
                    hit = j
            if hit:
                m = dict(
                    lo=o["lo"],
                    hi=objs[hit]["hi"],
                    keys=[],
                    hard=None,
                    why=set(o["why"]) | {"interleave"},
                    kc=keycount(o["lo"], objs[hit]["hi"]),
                )
                for p in objs[i : hit + 1]:
                    for k in p["keys"]:
                        if k not in m["keys"]:
                            m["keys"].append(k)
                    m["why"] |= p["why"]
                out.append(m)
                i = hit + 1
                changed = True
            else:
                out.append(o)
                i += 1
        objs = out
    # adjacent objects with the same single key are one object (a neutral stretch split them)
    out = []
    for o in objs:
        if (
            out
            and not o["hard"]
            and not out[-1]["hard"]
            and o["keys"]
            and out[-1]["keys"]
            and o["keys"][0] in out[-1]["keys"]
            and len(o["keys"]) == 1
        ):
            out[-1]["hi"] = o["hi"]
            out[-1]["kc"] = out[-1]["kc"] + o["kc"]
            out[-1]["why"].add("same key")
        elif out and not o["hard"] and not out[-1]["hard"] and not o["keys"]:
            out[-1]["hi"] = o["hi"]  # a keyless stretch joins the object before it
        else:
            out.append(o)
    objs = out

    # a tiny object (<= SMALL keyed functions) of a namespace::Class key between objects of the same namespace is
    # part of its neighbour (Gff4::TypeWord, Gff4::Field beside the Gff4 object); flagged, the boundary is soft
    def ns(o):
        return {k.split("::")[0] for k in o["keys"] if "::" in k}

    changed = True
    while changed:
        changed = False
        for n in range(len(objs)):
            o = objs[n]
            if o["hard"] or sum(o["kc"].values()) > SMALL or not ns(o):
                continue
            nxt = objs[n + 1] if n + 1 < len(objs) else None
            prv = objs[n - 1] if n else None
            tgt = (
                nxt
                if nxt and not nxt["hard"] and ns(nxt) & ns(o)
                else (prv if prv and not prv["hard"] and ns(prv) & ns(o) else None)
            )
            if tgt is None:
                continue
            lo, hi = min(o["lo"], tgt["lo"]), max(o["hi"], tgt["hi"])
            tgt.update(lo=lo, hi=hi, kc=keycount(lo, hi))
            for k in o["keys"]:
                if k not in tgt["keys"]:
                    tgt["keys"].append(k)
            tgt["why"] |= o["why"] | {"small same-namespace"}
            del objs[n]
            changed = True
            break

    # a run of one member kind across classes of one namespace is one object: several small classes' constructors
    # (or Update, or ~X) side by side, each class's run split off as its own object (GUI message constructors from
    # 0x006058C0, the cutscene actions' Update run 0x007D3100..0x007D3600). Merged at medium confidence.
    def kind_of(f):
        if f["kind"] != "key" or not f["name"]:
            return None
        base = daodb.strip_templates(re.sub(r"\(.*$", "", f["name"]))
        if "::" not in base:
            return None
        cls, last = base.rsplit("::", 1)
        short = cls.rsplit("::", 1)[-1]
        if last == short:
            return "ctor"
        if last == "~" + short:
            return "dtor"
        return last

    def run_kind(o):
        ks = {kind_of(f) for f in info[o["lo"] : o["hi"] + 1] if f["kind"] == "key"}
        ks.discard(None)
        return next(iter(ks)) if len(ks) == 1 else None

    def space(o):
        sp = {k.rsplit("::", 1)[0] if "::" in k else "" for k in o["keys"]}
        return next(iter(sp)) if len(sp) == 1 else None

    def edge(o, tail):
        # (kind, class namespace) of the keyed functions at one end of o, if the last/first two agree
        fs = [f for f in info[o["lo"] : o["hi"] + 1] if f["kind"] == "key"]
        fs = fs[-2:] if tail else fs[:2]
        if len(fs) < 2:
            return None
        ks = {kind_of(f) for f in fs}
        sp = {
            daodb.strip_templates(re.sub(r"\(.*$", "", f["name"] or "")).rsplit(
                "::", 2
            )[0]
            for f in fs
        }
        cl = {f["key"] for f in fs}
        if len(ks) != 1 or None in ks or len(sp) != 1 or len(cl) < 2:
            return None
        return next(iter(ks)), next(iter(sp))

    out = []
    for o in objs:
        p = out[-1] if out else None
        whole = (
            p
            and p["keys"]
            and o["keys"]
            and sum(o["kc"].values()) <= RUN_SMALL
            and run_kind(p)
            and run_kind(p) == run_kind(o)
            and space(p) is not None
            and space(p) == space(o)
        )
        # or a run straddling the boundary: p ends and o begins with the same member kind across classes of one
        # namespace (the cutscene actions' Update run spans three objects' edges)
        straddle = (
            p
            and p["keys"]
            and o["keys"]
            and edge(p, True)
            and edge(p, True) == edge(o, False)
        )
        if (
            p
            and not p["hard"]
            and not o["hard"]
            and (whole or straddle)
            and not set(p["keys"]) & set(o["keys"])
        ):
            p["hi"] = o["hi"]
            p["kc"] = keycount(p["lo"], p["hi"])
            for k in o["keys"]:
                if k not in p["keys"]:
                    p["keys"].append(k)
            p["why"] |= o["why"] | {"member-kind run"}
        else:
            out.append(o)
    objs = out

    # 4. static data. An object's own statics sit in .data in object order. Only data referenced from a single
    # proposed object counts (a global used across the program says nothing); two adjacent objects whose private
    # data interleave (A..B..A..B, not A A B B) are one object.
    def refs(o):
        s = set()
        for f in info[o["lo"] : o["hi"] + 1]:
            if f["kind"] == "neutral":
                continue
            for d in dref.get(f["a"], ()):
                n = datanames.get(d, "")
                if "<" in n or "s_default" in n or n.startswith(("std::", "`")):
                    continue
                s.add(d)
        return s

    users = collections.Counter()
    for o in objs:
        o["refs"] = refs(o) if not o["hard"] else set()
        for d in o["refs"]:
            users[d] += 1
    for o in objs:
        o["data"] = {d for d in o["refs"] if users[d] == 1}

    def alternations(x, y):
        seq = sorted([(d, 0) for d in x] + [(d, 1) for d in y])
        return sum(1 for u, v in zip(seq, seq[1:], strict=False) if u[1] != v[1])

    changed = True
    while changed:
        changed = False
        out = []
        for o in objs:
            p = out[-1] if out else None
            if (
                p
                and not p["hard"]
                and not o["hard"]
                and len(p["data"]) >= 2
                and len(o["data"]) >= 2
                and alternations(p["data"], o["data"]) >= 3
            ):
                p["hi"] = o["hi"]
                for k in o["keys"]:
                    if k not in p["keys"]:
                        p["keys"].append(k)
                p["data"] |= o["data"]
                p["why"] |= o["why"] | {"data interleave"}
                changed = True
            else:
                out.append(o)
        objs = out

    # 4b. Hard binary constraints from tools/tu_bounds.py (conventions.json, __FILE__, .data/.bss/.text$x
    # crossing proofs, /Z7 debug buckets, library changes, _bad_alloc_Message windows, duplicate static copies,
    # and scrambled .data/.bss/.CRT$XCU separation). Ensures 0 impossible cuts, 0 missing forced cuts, and 0
    # missing proven open windows in build/tu/map.json.
    bounds_stats = {}
    try:
        import tu_bounds

        # Helper to rebuild objs list from a sorted list of cut indices in `addrs`
        def rebuild_objs_from_cuts(cut_indices, orig_objs, extra_why):
            n_addrs = len(addrs)
            cut_indices = sorted({i for i in cut_indices if 0 <= i < n_addrs} | {0})
            # Map each original hard span so hard/middleware ranges keep their hard label
            hard_at = {}
            for o in orig_objs:
                if o["hard"]:
                    for idx in range(o["lo"], o["hi"] + 1):
                        hard_at[idx] = o["hard"]
            new_objs = []
            for k_idx, lo in enumerate(cut_indices):
                hi = (cut_indices[k_idx + 1] - 1) if k_idx + 1 < len(cut_indices) else (n_addrs - 1)
                if hi < lo:
                    continue
                hard_lbl = hard_at.get(lo)
                if hard_lbl and all(hard_at.get(x) == hard_lbl for x in range(lo, hi + 1)):
                    new_objs.append(dict(lo=lo, hi=hi, keys=[], hard=hard_lbl, why=set(extra_why.get(lo, ())), kc=collections.Counter()))
                else:
                    kc = keycount(lo, hi)
                    ks = []
                    for f in info[lo : hi + 1]:
                        if f["kind"] == "key" and f["key"] not in ks:
                            ks.append(f["key"])
                    new_objs.append(dict(lo=lo, hi=hi, keys=ks, hard=None, why=set(extra_why.get(lo, ())), kc=kc))
            return new_objs

        # Build Solve model directly (without needing an existing map.json)
        m_b = tu_bounds.build_model()
        own_b, _users_b, fwd_b = tu_bounds.owners(m_b)
        nf_b = bisect.bisect_left(m_b.fstarts, tu_bounds.MAIN_END)
        addrs_b = m_b.fstarts[:nf_b]
        fams_b, direct_b = tu_bounds.reliable(m_b, own_b, fwd_b)
        calls_b = tu_bounds.call_graph(m_b)

        # Build a lightweight Solve instance without reading stale map.json
        S = object.__new__(tu_bounds.Solve)
        S.m = m_b
        S.own = own_b
        S.fwd = fwd_b
        S.nf = nf_b
        S.addrs = addrs_b
        S.fams = fams_b
        S.direct = direct_b
        S.calls = calls_b
        S.tm = {"objects": []}
        S.tm_cuts = [addrs[o["lo"]] for o in objs if addrs[o["lo"]] < tu_bounds.MAIN_END]
        S.data_owners = sorted({o_v for f_k in tu_bounds.FAMILIES for o_v in fams_b[f_k][0]})
        S.run()

        addr_to_idx = {a: i for i, a in enumerate(addrs)}
        extra_why = collections.defaultdict(set)
        for o in objs:
            extra_why[o["lo"]] |= set(o["why"])

        # Current cuts (as VA) in main .text vs tail (>= MAIN_END)
        tail_cuts = {o["lo"] for o in objs if addrs[o["lo"]] >= tu_bounds.MAIN_END}
        main_cuts = {addrs[o["lo"]] for o in objs if addrs[o["lo"]] < tu_bounds.MAIN_END}
        forced_set = set(S.forced)
        merged_set = set(S.merged)

        # 4b.1 Remove ALL impossible cuts (conventions, __FILE__, .data/.bss/.text$x inversions)
        removed_impossible = 0
        for c in sorted(list(main_cuts)):
            if c in merged_set and c not in forced_set:
                main_cuts.discard(c)
                removed_impossible += 1

        # 4b.2 Add ALL forced cuts (/Z7 debug buckets, library changes, pinned windows)
        added_forced = 0
        for c in sorted(forced_set):
            if c not in main_cuts and c in addr_to_idx:
                main_cuts.add(c)
                extra_why[addr_to_idx[c]].add("bounds_forced_cut")
                added_forced += 1

        # 4b.3 Remove cuts refuted by .bss / .CRT$XCU / .data / .text$x interleaving
        removed_interleaved = 0
        changed_b = True
        while changed_b:
            changed_b = False
            cl = sorted(main_cuts) + [tu_bounds.MAIN_END]
            skip_next = False
            for idx_c in range(1, len(cl) - 1):
                if skip_next:
                    skip_next = False
                    continue
                x = cl[idx_c]
                if x in forced_set:
                    continue
                j = tu_bounds.judge(S.fams, cl[idx_c - 1], x, cl[idx_c + 1])
                if j["refuted"]:
                    main_cuts.discard(x)
                    removed_interleaved += 1
                    changed_b = True
                    skip_next = True

        # 4b.4 Ensure every proven open_window (_bad_alloc_Message, __FILE__, duplicate copies) has >= 1 cut
        added_window = 0
        for w in S.open_windows:
            wa, wb = int(w["window"][0], 16), int(w["window"][1], 16)
            if any(wa < c <= wb for c in main_cuts):
                continue
            fr = [p for p in S.free(wa, wb) if p in addr_to_idx]
            if not fr:
                continue
            cl = sorted(main_cuts) + [tu_bounds.MAIN_END]
            k_pos = bisect.bisect_right(cl, wa)
            lo_s, hi_s = cl[max(0, k_pos - 1)], cl[min(len(cl) - 1, k_pos)]
            if len(fr) <= 400:
                cr = S.crossing(lo_s, fr, hi_s)
                # Prefer highest forward-call crossing score, breaking ties by key transition then lowest VA
                def win_key(pair):
                    sc, p = pair
                    ix = addr_to_idx[p]
                    key_chg = 1 if (ix > 0 and info[ix]["kind"] == "key" and info[ix]["key"] != info[ix - 1]["key"]) else 0
                    return (sc, key_chg, -p)
                best_p = max(zip(cr, fr), key=win_key)[1]
            else:
                best_p = fr[0]
            main_cuts.add(best_p)
            extra_why[addr_to_idx[best_p]].add("bounds_window_cut")
            added_window += 1

        # 4b.5 Split over-merged objects where scrambled families (.data/.bss/.CRT$XCU) prove a clean separation
        added_scrambled = 0
        cl_init = sorted(main_cuts) + [tu_bounds.MAIN_END]
        segs_b = list(zip(cl_init, cl_init[1:]))
        while segs_b:
            lo_s, hi_s = segs_b.pop()
            best = None
            for x, sc in S.scan(lo_s, hi_s):
                if best is not None and sc <= best[1]["score"]:
                    continue
                j = tu_bounds.judge(S.fams, lo_s, x, hi_s)
                if S.proven_split(j) and (best is None or j["score"] > best[1]["score"]):
                    best = (x, j)
            if best is None:
                continue
            x, _j = best
            a_w, b_w = S.sep_window(lo_s, x, hi_s)
            fr = [p for p in S.free(a_w, b_w) if lo_s < p < hi_s and p in addr_to_idx]
            if not fr:
                continue
            if len(fr) <= 400:
                cr = S.crossing(lo_s, fr, hi_s)
                best_p = max(zip(cr, fr), key=lambda pr: (pr[0], 1 if (addr_to_idx[pr[1]] > 0 and info[addr_to_idx[pr[1]]]["kind"] == "key" and info[addr_to_idx[pr[1]]]["key"] != info[addr_to_idx[pr[1]] - 1]["key"]) else 0, -pr[1]))[1]
            else:
                best_p = x if x in addr_to_idx else fr[0]
            if lo_s < best_p < hi_s and best_p not in main_cuts:
                main_cuts.add(best_p)
                extra_why[addr_to_idx[best_p]].add("bounds_scrambled_split")
                added_scrambled += 1
                segs_b.extend([(lo_s, best_p), (best_p, hi_s)])

        # 4b.6 Multi-class wave-interleave merge: when >= 3 distinct non-neutral, non-scattered classes EACH
        # appear both before and after a non-forced, non-window, non-separated cut x within 0x20000 bytes,
        # AND both sides of x actually belong to that straddling wave set (preventing unrelated intervening
        # objects like CCTrigger from being swallowed by distant bracketing classes).
        win_bounds = [(int(w["window"][0], 16), int(w["window"][1], 16)) for w in S.open_windows]
        cls_positions = collections.defaultdict(list)
        for idx_f, f in enumerate(info):
            if f["kind"] == "key" and not f["hard"] and f["key"] and addrs[idx_f] < tu_bounds.MAIN_END:
                cls_positions[f["key"]].append(addrs[idx_f])
        wave_spans = []
        for k_cls, vas in cls_positions.items():
            if len(vas) >= 2 and vas[-1] - vas[0] <= 0x20000:
                wave_spans.append((vas[0], vas[-1], k_cls))
        removed_wave = 0
        cl_w = sorted(main_cuts) + [tu_bounds.MAIN_END]
        for idx_c in range(1, len(cl_w) - 1):
            x = cl_w[idx_c]
            if x in forced_set:
                continue
            sole_in_win = False
            for wa, wb in win_bounds:
                if wa < x <= wb:
                    if sum(1 for c in main_cuts if wa < c <= wb) <= 1:
                        sole_in_win = True
                        break
            if sole_in_win:
                continue
            lo_v_seg, hi_v_seg = cl_w[idx_c - 1], cl_w[idx_c + 1]
            j_w = tu_bounds.judge(S.fams, lo_v_seg, x, hi_v_seg)
            if j_w["separated"]:
                continue
            straddling_keys = {k_cls for lo_v, hi_v, k_cls in wave_spans if lo_v < x <= hi_v}
            if len(straddling_keys) < 3:
                continue
            # Require BOTH adjacent objects to either participate in the straddling multi-class wave, or be
            # tiny (<= 6 keyed fns) micro-classes sandwiched inside a >= 5-class wave (e.g. single-method
            # *Message classes inside MessageFactories / DragonAgeGUISystem), never swallowing real TUs
            # like CCTrigger/Equipment.
            l_lo, l_hi = addr_to_idx[lo_v_seg], addr_to_idx[x]
            r_hi = addr_to_idx[hi_v_seg] if hi_v_seg in addr_to_idx else len(addrs)
            l_kfns = [f["key"] for f in info[l_lo:l_hi] if f["kind"] == "key" and f["key"]]
            r_kfns = [f["key"] for f in info[l_hi:r_hi] if f["kind"] == "key" and f["key"]]
            l_ok = bool(set(l_kfns) & straddling_keys) or (len(straddling_keys) >= 5 and len(l_kfns) <= 6)
            r_ok = bool(set(r_kfns) & straddling_keys) or (len(straddling_keys) >= 5 and len(r_kfns) <= 6)
            if l_ok and r_ok:
                main_cuts.discard(x)
                removed_wave += 1

        all_cut_indices = sorted({addr_to_idx[c] for c in main_cuts if c in addr_to_idx} | tail_cuts)
        objs = rebuild_objs_from_cuts(all_cut_indices, objs, extra_why)
        # Recompute private .data refs on updated objs so confidence/init_check stay exact
        users = collections.Counter()
        for o in objs:
            o["refs"] = refs(o) if not o["hard"] else set()
            for d in o["refs"]:
                users[d] += 1
        for o in objs:
            o["data"] = {d for d in o["refs"] if users[d] == 1}
        bounds_stats = dict(
            removed_impossible=removed_impossible,
            removed_interleaved=removed_interleaved,
            removed_wave=removed_wave,
            added_forced=added_forced,
            added_window=added_window,
            added_scrambled=added_scrambled,
        )
        # Keep the solved binary constraints so main() writes bounds.json/map_proven.json/dev/tu-bounds.tsv
        # in one unified pass (no need to run tu_bounds.py separately).
        S._updated_main_cuts = sorted(main_cuts)
        bounds_stats["_solve"] = S
    except Exception as exc:
        print("note: tu_bounds integration skipped (%s)" % exc, file=sys.stderr)

    # boundaries and confidence
    def top(k):
        return (k or "").split("::")[0]

    for n, o in enumerate(objs):
        o["start"], o["end"] = (
            addrs[o["lo"]],
            (addrs[o["hi"] + 1] if o["hi"] + 1 < len(addrs) else t_hi),
        )
        if o["hard"]:
            continue
        sides = []
        for q in (
            objs[n - 1] if n else None,
            objs[n + 1] if n + 1 < len(objs) else None,
        ):
            if q is None or q["hard"]:
                sides.append("hard")
            elif not (set(top(k) for k in q["keys"]) & set(top(k) for k in o["keys"])):
                sides.append("namespace")
            elif (
                q["data"]
                and o["data"]
                and (max(q["data"]) < min(o["data"]) or max(o["data"]) < min(q["data"]))
            ):
                sides.append("data")
            else:
                sides.append("ambiguous")
        o["sides"] = sides
        fl = info[o["lo"] : o["hi"] + 1]
        keyed = sum(1 for f in fl if f["kind"] == "key")
        known = sum(1 for f in fl if f["name"] or f["kind"] != "soft")
        if known < len(fl) / 2 or keyed == 0:
            conf = "low"
        elif (
            "ambiguous" in sides
            or "small same-namespace" in o["why"]
            or "member-kind run" in o["why"]
        ):
            conf = "medium"
        else:
            conf = "high"
        o["confidence"] = conf
        o["keyed"] = keyed

    # 5. initialiser order check: each dynamic initialiser -> the object whose own data it writes
    obj_of_data = {}
    for n, o in enumerate(objs):
        for d in o.get("data", ()):
            obj_of_data.setdefault(d, n)
    inits = [f for f in info if f["sub"] == "Compiler:DynamicInit"]
    seq = []
    for f in inits:
        ns = sorted({obj_of_data[d] for d in dref.get(f["a"], ()) if d in obj_of_data})
        if ns:
            seq.append(ns[0])
            objs[ns[0]].setdefault("inits", 0)
            objs[ns[0]]["inits"] += 1
    mono = sum(1 for x, y in zip(seq, seq[1:], strict=False) if y >= x)
    init_check = dict(
        initialisers=len(inits),
        mapped=len(seq),
        in_order=mono,
        pairs=max(0, len(seq) - 1),
    )

    return (
        info,
        objs,
        addrs,
        dict(inline_comdats=inline, scattered=scattered, init_check=init_check, bounds=bounds_stats),
    )


SRC_ROOT = daodb.REPO / "src"
INC = re.compile(r'^[ \t]*#[ \t]*include[ \t]*[<"]([^">]+)[">]', re.M)
CLASSDEF = re.compile(
    r"^\s*(?:template\s*<[^>]*>\s*)?(?:class|struct|union)\s+([A-Za-z_][\w:]*)\s*(?::[^;{]*)?\{",
    re.M,
)
STDBLOCK = re.compile(r"namespace\s+std\s*\{")
RENAME = re.compile(
    r"^\s*#\s*define\s+(wstring|std|ECBase|Core|Math|Object|Vector3|Quaternion|Messages|string|vector)\s+\w+",
    re.M,
)


def crosscheck(info, objs, check_path, wg_path):
    src = {}
    for p in daodb.src_files():
        rel = p.relative_to(daodb.REPO).as_posix()
        for m in re.finditer(
            r"//\s*FUNCTION:\s*0x([0-9A-Fa-f]+)",
            p.read_text(encoding="utf-8", errors="replace"),
        ):
            src.setdefault(int(m.group(1), 16), []).append(rel)
    match = {}
    if check_path and Path(check_path).exists():
        for line in open(check_path, encoding="utf-8"):
            r = json.loads(line)
            for x in r["results"]:
                try:
                    match[int(str(x.get("address")), 16)] = bool(x.get("match"))
                except ValueError:
                    pass
    wg = (
        json.load(open(wg_path, encoding="utf-8"))
        if wg_path and Path(wg_path).exists()
        else {}
    )
    headers = collections.defaultdict(list)
    for h in (daodb.REPO / "include").rglob("*.h"):
        headers[h.stem].append(h.relative_to(daodb.REPO / "include").as_posix())
    structs = set(daodb.structs())
    filestat = {}

    def stat(rel):
        if rel not in filestat:
            t = (daodb.REPO / rel).read_text(encoding="utf-8", errors="replace")
            scaleform_unit = rel.endswith("_unit.cpp")
            filestat[rel] = dict(
                classes=0 if scaleform_unit else len(CLASSDEF.findall(t)),
                std=len(STDBLOCK.findall(t)),
                renames=len(RENAME.findall(t)),
            )
        return filestat[rel]

    for o in objs:
        fl0 = info[o["lo"] : o["hi"] + 1]
        if not o["hard"] and sum(1 for f in fl0 if f.get("funclet")) > len(fl0) / 2:
            o["hard"] = "funclets (.text$x)"
    for o in objs:
        if (
            o["hard"]
            or not is_engine(info[o["lo"]]["sub"])
            and not any(is_engine(f["sub"]) for f in info[o["lo"] : o["hi"] + 1])
        ):
            o["engine"] = False
            continue
        o["engine"] = True
        fl = info[o["lo"] : o["hi"] + 1]
        defined = [
            f for f in fl if f["kind"] in ("key", "soft") and is_engine(f["sub"])
        ]
        files = sorted({x for f in defined for x in src.get(f["a"], ())})
        in_src = [f for f in defined if f["a"] in src]
        matched = [f for f in in_src if match.get(f["a"])]
        cp = sum(stat(x)["classes"] for x in files)
        stdb = sum(stat(x)["std"] for x in files)
        ren = sum(stat(x)["renames"] for x in files)
        need, dirty = [], []
        for k in o["keys"]:
            leaf = k.split("::")[-1]
            # a header in a subdirectory belongs to that namespace or outer class (PlaceableStateTable/Row.h is not
            # MessageRegistry::Row's): keep top-level headers and those whose directory names a qualifier of k
            quals = set(k.split("::")[:-1])
            hs = [
                h
                for h in headers.get(leaf, [])
                if "/" not in h or h.rsplit("/", 1)[0].split("/")[-1] in quals
            ]
            if not hs and len(k.split("::")) > 1:
                hs = headers.get(
                    k.split("::")[-2], []
                )  # a nested class lives in its outer class's header
            if hs:
                if any(wg.get(h, {}).get("dirty") for h in hs):
                    dirty.append(k)
            elif k in structs or any(
                f["name"].endswith("::" + leaf) or f["name"].endswith("::~" + leaf)
                for f in fl
            ):
                need.append(
                    k
                )  # a class (it has a struct row or a constructor) with no header
        o["src"] = dict(
            defined=len(defined),
            in_src=len(in_src),
            matched=len(matched),
            files=files,
            private_classes=cp,
            std_blocks=stdb,
            renames=ren,
            no_header=need,
            dirty_header=dirty,
        )
        blockers = []
        if not defined:
            blockers.append("nothing defined")
        if len(in_src) < len(defined):
            blockers.append("undecompiled")
        if len(matched) < len(in_src):
            blockers.append("not matching")
        if need:
            blockers.append("class without header")
        if dirty:
            blockers.append("dirty header")
        if cp or stdb or ren:
            blockers.append("private copies")
        o["blockers"] = blockers
        o["ready"] = not blockers
        o["restored"] = (
            len(files) == 1 and len(in_src) == len(defined) and len(defined) > 1
        )


def report(info, objs, stats, out):
    eng = [o for o in objs if o.get("engine")]
    mid = [o for o in objs if o["hard"]]
    cnt = collections.Counter(o["confidence"] for o in eng)
    blk = collections.Counter(b for o in eng for b in o["blockers"])
    ready = sorted(
        (
            o
            for o in eng
            if o["ready"] and not o["restored"] and o["src"]["defined"] > 1
        ),
        key=lambda o: -o["src"]["defined"],
    )
    lines = [
        "objects proposed (engine): %d  confidence %s" % (len(eng), dict(cnt)),
        "ready: %d (not yet one file, >1 function); already one file: %d"
        % (len(ready), sum(1 for o in eng if o["restored"])),
        "blocked by cause (an object can have several): %s" % dict(blk.most_common()),
        "header-inline COMDATs found: %d; scattered-key functions: %d; initialiser order: %s"
        % (stats["inline_comdats"], stats["scattered"], stats["init_check"]),
    ]
    lines.append("middleware/linker/compiler ranges: %d" % len(mid))
    lines.extend(
        "  %s..%s %3d fn %2d files %-8s %s"
        % (
            "0x%08X" % o["start"],
            "0x%08X" % o["end"],
            o["src"]["defined"],
            len(o["src"]["files"]),
            o["confidence"],
            ", ".join(o["keys"][:4]),
        )
        for o in ready[:40]
    )
    text = "\n".join(lines)
    print(text)
    return text, ready


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--out", default=str(daodb.REPO / "build" / "tu" / "map.json"))
    ap.add_argument(
        "--check", default=r"C:/project/DAODecomp/build/out/check-48ba7a79e.jsonl"
    )
    ap.add_argument(
        "--workgraph", default=r"C:/project/DAODecomp/build/out/workgraph.json"
    )
    a = ap.parse_args()
    info, objs, addrs, stats = build(a)
    crosscheck(info, objs, a.check, a.workgraph)
    text, ready = report(info, objs, stats, a.out)
    out = []
    for o in objs:
        d = dict(
            start="0x%08X" % o["start"],
            end="0x%08X" % o["end"],
            keys=o["keys"],
            hard=o["hard"],
            why=sorted(o["why"]),
            confidence=o.get("confidence"),
            sides=o.get("sides"),
            inits=o.get("inits", 0),
            engine=o.get("engine", False),
            ready=o.get("ready", False),
            restored=o.get("restored", False),
            blockers=o.get("blockers", []),
            src=o.get("src"),
            functions=[
                dict(
                    address="0x%08X" % f["a"],
                    name=f["name"],
                    kind=f["kind"],
                    inline_of=f.get("inline_of"),
                )
                for f in info[o["lo"] : o["hi"] + 1]
            ]
            if not o["hard"]
            else len(info[o["lo"] : o["hi"] + 1]),
        )
        out.append(d)
    solve_obj = None
    if isinstance(stats.get("bounds"), dict):
        solve_obj = stats["bounds"].pop("_solve", None)
    Path(a.out).parent.mkdir(parents=True, exist_ok=True)
    Path(a.out).write_text(
        json.dumps(dict(stats=stats, summary=text, objects=out), indent=1),
        encoding="utf-8",
    )
    print("written", a.out)
    if solve_obj is not None:
        import tu_bounds

        solve_obj.tm = dict(objects=out)
        solve_obj.tm_cuts = sorted({int(o["start"], 16) for o in out if int(o["start"], 16) < tu_bounds.MAIN_END})
        solve_obj.tm_set = set(solve_obj.tm_cuts)
        validation = solve_obj.validate()
        contradicted, lacking = solve_obj.compare()
        summary = tu_bounds.write_solve(solve_obj, validation, contradicted, lacking)
        print(
            "bounds: impossible=%d, forced=%d, tu_map_impossible=%d, forced_lacking=%d | written bounds.json, map_proven.json, dev/tu-bounds.tsv"
            % (
                summary["impossible_positions"],
                summary["forced_cuts"],
                summary["tu_map_cuts_impossible"],
                summary["forced_cuts_tu_map_lacks"],
            )
        )


if __name__ == "__main__":
    main()
