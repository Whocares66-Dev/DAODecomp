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


def rsp_objects(rsp, root=None):
    """Objects of the link in order. A staged one-member archive (stage_ulibs/<digest>_<name>.lib, packed by
    no_order_audit) stands for its object, found by name under <root>/build/link/plain/objs."""
    out = []
    byname = None
    for line in Path(rsp).read_text(encoding="utf-8", errors="replace").splitlines():
        s = line.strip().strip('"')
        if not s or s.startswith("/"):
            continue
        if s.lower().endswith(".obj"):
            out.append(s)
        elif s.lower().endswith(".lib") and "stage_ulibs" in s and root is not None:
            if byname is None:
                byname = defaultdict(list)
                for sub in (("link", "plain", "objs"), ("pure-exe", "libobjs")):
                    for q in (Path(root) / "build" / Path(*sub)).rglob("*.obj"):
                        byname[q.name].append(str(q))
            name = Path(s).name.split("_", 1)[1][: -len(".lib")] + ".obj"
            c = [x for x in byname.get(name, []) if x not in out]
            if len(c) > 1:
                # same file name in two directories: the one the link order lists next
                order = Path(rsp).with_name("link-order.txt")
                want = [
                    str(Path(root) / "build" / "link" / "plain" / "objs" / (ln.strip() + ".obj"))
                    for ln in order.read_text(encoding="utf-8").splitlines()
                    if Path(ln.strip()).name + ".obj" == name
                ]
                c = [x for x in want if x in c] or c
            if c:
                out.append(c[0])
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
    objs = rsp_objects(pure_dir / "link.rsp", root)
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
    # Live slots no data/relocation evidence reaches (initializers that only register an atexit destructor, or
    # that touch no paired data): the link lays initializers out in object order in both images, so a run of
    # unattributed GOG slots between two attributed ones belongs to the objects between them. Take the slots of
    # our link between the two anchors and match the run to them by initializer code size, in order; accept
    # only a unique match.
    pl_idx = defaultdict(list)
    for j, e in enumerate(pure_live):
        pl_idx[e[1]].append(j)
    psize = [pext(e[0]) - e[0] for e in pure_live]
    slot_by_target = {}
    for j, e in enumerate(pure_live):
        if e[3]:
            slot_by_target.setdefault(str(e[3]), j)
    key_by_tail = {}
    for k_ in pl_idx:
        key_by_tail[k_.replace("\\", "/")] = k_

    def objkey(o):
        """The object path of an attribution (annotated owners are source-relative paths)."""
        if o in pl_idx or o is None:
            return o
        t = "/" + o + ".obj"
        for k_, v_ in key_by_tail.items():
            if k_.endswith(t):
                return v_
        return o

    # Relocation-pair attributions are the weakest evidence (a pair can land on a neighbouring function or a
    # same-named static): the anchored size match gets to override them; they stand where it finds no unique match.
    weak = {i: v for i, v in gog_attr.items() if v[2] == "reloc-pairs"}
    for i, v in weak.items():
        gog_attr[i] = (v[0], None, None)
    order = sorted(gog_attr)
    pos = 0
    while pos < len(order):
        if gog_attr[order[pos]][1]:
            pos += 1
            continue
        end = pos
        while end < len(order) and not gog_attr[order[end]][1]:
            end += 1
        run = order[pos:end]
        prev = objkey(gog_attr[order[pos - 1]][1]) if pos else None
        nxt = objkey(gog_attr[order[end]][1]) if end < len(order) else None
        if prev in pl_idx and nxt in pl_idx:
            want = [gext(gog_attr[i2][0]) - gog_attr[i2][0] for i2 in run]
            lo = pl_idx[prev][-1] + 1
            his = [pl_idx[nxt][0], pl_idx[nxt][-1] + 1]
            # an anchor attributed through the static it constructs is an exact slot of ours, not just an object
            nh = gog_attr[order[end]][2] or ""
            if nh.startswith("data:") and nh[5:] in slot_by_target:
                his.insert(0, slot_by_target[nh[5:]])
            ph = gog_attr[order[pos - 1]][2] or ""
            if ph.startswith("data:") and ph[5:] in slot_by_target:
                lo = slot_by_target[ph[5:]] + 1
            for hi in his:
                sols = []

                def walk(k, j, acc):
                    if len(sols) > 1:
                        return
                    if k == len(want):
                        sols.append(list(acc))
                        return
                    for j2 in range(j, hi):
                        if psize[j2] == want[k]:
                            acc.append(j2)
                            walk(k + 1, j2 + 1, acc)
                            acc.pop()

                walk(0, lo, [])
                if len(sols) == 1:
                    for j2, i2 in zip(sols[0], run):
                        gog_attr[i2] = (gog_attr[i2][0], pure_live[j2][1], "aligned")
                    break
        pos = end
    for i, v in weak.items():
        if not gog_attr[i][1]:
            gog_attr[i] = v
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
