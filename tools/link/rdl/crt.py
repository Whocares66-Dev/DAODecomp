""".CRT$XC* ledger: GOG vs pure, per object.

VC8 rule (verified on our objects, see dev/rdata-data-final-closure.md): every COMDAT (template static) .CRT$XCU
initializer section the compiler emits after k ordinary dynamic initializers starts a new non-COMDAT .CRT$XCU fragment
holding k zero dwords. So a unit's zero slots = sum over its COMDAT initializers of the ordinary initializers before
it (k*c when the template statics come last), and they survive even when the COMDAT itself is a discarded duplicate.
"""

import bisect
import json
import struct
import sys
from collections import Counter, defaultdict
from pathlib import Path

from common import (
    ROOT,
    Image,
    MapFile,
    addrlib_functions,
    gog,
    learned,
    load_manifest,
    annotated,
)

sys.path.insert(0, str(ROOT / "tools"))
from coff import Coff  # noqa: E402


def rsp_objects(rsp):
    """Our units in link order: plain .obj lines, plus the units the audit stages as one-member libraries
    (stage_ulibs/<hash>_<File>.lib, pulled on demand): each resolves to its object in build/link/plain/objs, so
    their .CRT$XCU slots are counted for the unit instead of reading as 0."""
    out = []
    plain = None
    for line in Path(rsp).read_text(encoding="utf-8", errors="replace").splitlines():
        s = line.strip().strip('"')
        if not s or s.startswith("/"):
            continue
        if s.lower().endswith(".obj"):
            out.append(s)
        elif s.lower().endswith(".lib") and "stage_ulibs" in s.replace("\\", "/"):
            if plain is None:
                plain = defaultdict(list)
                objroot = Path(rsp).resolve().parents[2] / "link" / "plain" / "objs"
                for o in objroot.rglob("*.obj"):
                    plain[o.name.lower()].append(str(o))
            name = Path(s).name[:-4]  # <hash>_<File>.cpp
            base = name.split("_", 1)[1] if "_" in name else name
            cands = plain.get((base + ".obj").lower(), [])
            if len(cands) == 1:
                out.append(cands[0])
    return out


def obj_xcu(path):
    """[(kind, nslots, [(slot, target name or None)], comdat parent name)] of a unit's .CRT$XC sections in order."""
    c = Coff(path)
    data = c.data
    _, count, _, symptr, symcount, _, _ = struct.unpack_from("<HHIIIHH", data)
    sec_aux = {}
    i = 0
    while i < symcount:
        raw, value, sec, typ, stor, aux = struct.unpack_from(
            "<8sIhHBB", data, symptr + i * 18
        )
        if stor == 3 and aux and value == 0 and sec > 0:
            ln, nrel, nlin, chk, num, sel = struct.unpack_from(
                "<IHHIHB", data, symptr + (i + 1) * 18
            )
            sec_aux.setdefault(sec, (sel, num))
        i += 1 + aux
    out = []
    for s in c.sections[1:]:
        if not s["name"].startswith(".CRT$XC"):
            continue
        sel, num = sec_aux.get(s["index"], (0, 0))
        rel = {r[0]: c.symbols[r[1]]["name"] for r in s["relocs"]}
        slots = [rel.get(4 * k) for k in range(len(s["data"]) // 4)]
        parent = None
        if sel == 5:
            ps = [x["name"] for x in c.section_symbols(num) if x["storage"] == 2]
            parent = ps[0] if ps else "sec%d" % num
        out.append(
            (
                s["name"],
                "C" if sel == 5 else ("D" if s["flags"] & 0x1000 else "N"),
                slots,
                parent,
            )
        )
    return out


def predict_pure(objs, present=None):
    """The .CRT$XCU slot list the link builds: [(obj, kind, target name or None, comdat parent)]."""
    seen = set()
    global per_dropped
    per_dropped = []
    groups = defaultdict(list)
    per_obj = {}
    for o in objs:
        try:
            secs = obj_xcu(o)
        except Exception:  # noqa: BLE001
            continue
        c = z = live_n = 0
        kept = 0
        for name, kind, slots, parent in secs:
            if name != ".CRT$XCU":
                for t in slots:
                    groups[name].append((o, kind, t, parent))
                continue
            if kind == "C":
                c += 1
                if parent in seen:
                    continue
                if (
                    present is not None
                    and slots
                    and slots[0]
                    and slots[0] not in present
                ):
                    per_dropped.append((o, slots[0]))
                    continue
                seen.add(parent)
                kept += 1
            for t in slots:
                groups[name].append((o, kind, t, parent))
                if t is None:
                    z += 1
                elif kind == "N":
                    live_n += 1
        if c or live_n or z:
            per_obj[o] = dict(normal=live_n, comdat=c, comdat_kept=kept, zeros=z)
    return groups, per_obj


def text_extent_fn(starts):
    def ext(va):
        i = bisect.bisect_right(starts, va)
        return starts[i] if i < len(starts) else va + 64

    return ext


def main():
    pure_dir = Path(sys.argv[1]) if len(sys.argv) > 1 else ROOT / "build" / "pure-exe"
    root = Path(sys.argv[2]) if len(sys.argv) > 2 else ROOT
    g = gog()
    p = Image(pure_dir / "DAOrigins.exe")
    mp = MapFile(pure_dir / "DAOrigins.map")
    secs = json.load(open(pure_dir / "rdl_sections.json"))
    gx = secs["gog"]["xc"]
    # GOG slots
    gslots = [g.d(a) for a in range(gx[0], gx[1] + 4, 4)]
    # pure slots
    starts = {i + 1: p.ib + s.VirtualAddress for i, s in enumerate(p.pe.sections)}
    grp = {name: (starts[sec] + off, ln) for sec, off, ln, name in mp.groups}
    pslots = {}
    for n in (".CRT$XCA", ".CRT$XCC", ".CRT$XCU", ".CRT$XCZ"):
        a, ln = grp[n]
        pslots[n] = [p.d(x) for x in range(a, a + ln, 4)]
    objs = rsp_objects(pure_dir / "link.rsp")
    groups, per_obj = predict_pure(objs, set(mp.by_name))
    print("COMDAT initializers dropped by /OPT:REF:", len(per_dropped))
    # verify the prediction against the image
    pu = pslots[".CRT$XCU"]
    pred = groups[".CRT$XCU"]
    ok = len(pu) == len(pred)
    mism = 0
    for v, (o, kind, t, parent) in zip(pu, pred):
        if (v == 0) != (t is None):
            mism += 1
        elif v:
            s = mp.at_or_before(v)
            if s[1] != t and s[0] == v:
                mism += 1
    print(
        "pure .CRT$XCU slots %d predicted %d (len ok %s, mismatches %d)"
        % (len(pu), len(pred), ok, mism)
    )
    print(
        "pure XCC %d slots, GOG XC total %d slots (%d zero incl XCA/XCZ)"
        % (len(pslots[".CRT$XCC"]), len(gslots), gslots.count(0))
    )
    tot = Counter()
    for o, r in per_obj.items():
        for k, v in r.items():
            tot[k] += v
    print("pure per-object totals", dict(tot))

    # ---- GOG side: attribute live initializers to our units
    man = load_manifest(root)
    ann, _ = annotated(man)
    lrn = learned(man)
    by_addr = defaultdict(set)
    for n, ads in lrn.items():
        if len(ads) == 1:
            by_addr[next(iter(ads))].add(n)
    fstarts = sorted(a for a, _n, _i in addrlib_functions())
    gext = text_extent_fn(fstarts)
    pstarts = sorted(s[0] for s in mp.syms if s[3])
    pext = text_extent_fn(pstarts)

    def gog_targets(F):
        e = gext(F)
        out = set()
        for a in range(F, e):
            if a in g.relocs:
                t = g.d(a)
                if 0xBF0000 <= t < 0xC4E000 or 0xADA000 <= t < 0xBF0000:
                    out.add(t)
        return out

    def pure_targets(f):
        e = pext(f)
        out = set()
        for a in range(f, e):
            if a in p.relocs:
                t = p.d(a)
                s = mp.at_or_before(t)
                if not s or p.section_of(t) not in (".data", ".rdata"):
                    continue
                ads = lrn.get(s[1])
                if ads and len(ads) == 1:
                    out.add(next(iter(ads)) + (t - s[0]))
        return out

    # pure live slots: target -> object
    pure_live = []
    for v, (o, kind, t, parent) in zip(pu, pred):
        if v:
            pure_live.append((v, o, kind, t, parent))
    key_to_pure = defaultdict(list)
    for v, o, kind, t, parent in pure_live:
        for k in pure_targets(v):
            key_to_pure[k].append((v, o, kind, t))
    gog_attr = {}
    inv = {}
    rp = pure_dir / "rdl_pairs.json"
    if rp.exists():
        for k, vv in json.load(open(rp)).items():
            inv.setdefault(int(vv, 16), int(k, 16))
    init_obj = {}
    for v_, o_, kind_, t_, parent_ in pure_live:
        sy = mp.at_or_before(v_)
        if sy and sy[0] == v_:
            init_obj[sy[1]] = o_
    # atexit destructors registered by those initializers belong to the same object
    for v_, o_, kind_, t_, parent_ in pure_live:
        for a in range(v_, pext(v_)):
            if a in p.relocs:
                sy = mp.at_or_before(p.d(a))
                if sy and sy[0] == p.d(a) and sy[1].startswith("??__F"):
                    init_obj.setdefault(sy[1], o_)
    by_base = defaultdict(list)
    for o_ in objs:
        by_base[Path(o_).name].append(o_)

    def base_to_src(b):
        b = b.split(":")[-1]
        c = by_base.get(b)
        return c[0] if c and len(c) == 1 else None

    for idx, v in enumerate(gslots):
        if not v:
            continue
        src = ann.get(v)
        how = "annotated" if src else None
        if not src:
            cands = Counter()
            for k in gog_targets(v):
                for pv, o, kind, t in key_to_pure.get(k, []):
                    cands[(o, t, kind)] += 1
            if cands:
                (o, t, kind), _n = cands.most_common(1)[0]
                src, how = o, "data:" + str(t)
        if not src:
            # through the relocation pairs (pairing.py): the function itself, or what it references
            cands = Counter()
            pv = inv.get(v)
            if pv is not None:
                sy = mp.at_or_before(pv)
                if sy and sy[0] == pv and sy[1] in init_obj:
                    cands[init_obj[sy[1]]] += 10
            e = gext(v)
            for a in range(v, e):
                if a in g.relocs:
                    t = g.d(a)
                    q = inv.get(t)
                    if q is None:
                        continue
                    sy = mp.at_or_before(q)
                    if not sy:
                        continue
                    if sy[1] in init_obj:
                        cands[init_obj[sy[1]]] += 3
                    elif not sy[3]:
                        ob = base_to_src(sy[2])
                        if ob:
                            cands[ob] += 1
            if cands:
                src, how = cands.most_common(1)[0][0], "reloc-pairs"
        gog_attr[idx] = (v, src, how)
    json.dump(
        dict(
            gslots=gslots,
            gog_attr={str(k): v for k, v in gog_attr.items()},
            per_obj=per_obj,
            pure=[(v, o, kind, t, parent) for v, (o, kind, t, parent) in zip(pu, pred)],
            pure_xcc=pslots[".CRT$XCC"],
        ),
        open(pure_dir / "rdl_crt.json", "w"),
        indent=0,
    )
    att = sum(1 for v in gog_attr.values() if v[1])
    print("GOG live slots %d attributed %d" % (len(gog_attr), att))


if __name__ == "__main__":
    main()
