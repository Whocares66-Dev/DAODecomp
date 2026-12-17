"""COMDAT & Reverse-Name-Split Gate: prevent silent linker ODR / COMDAT collisions.

Why this exists:
  `name_splits.py` checks 1 orig address -> N mangled names (and 1 writable-data name -> N addresses),
  while `measure_link.py` checks each annotated `// FUNCTION:` inside its own `.obj`. Neither caught:
    1. Reverse code name-splits (`1 mangled code symbol -> >=2 distinct orig .text addresses` with
       genuinely different original bodies — e.g. `Vector3::Normalized` 0x00451A30 exact sqrt vs
       0x0057BEC0 12-bit rsqrtss, `PlotTip` NoMemberLookup vs ObjectIDMemberLookup,
       `SOMaterialObjectInstanceOverride` ECString(const ECString&) vs ECString(const wchar_t*),
       `LightState` vs `LightStateOwner`, `FlatRef::SetVector4Field` MOVAPS vs unaligned,
       `DefaultSet<int>` signed vs unsigned, `LogWarning` vs `LogScriptWarning`).
    2. Cross-`.obj` COFF COMDAT ODR collisions (`IMAGE_COMDAT_SELECT_ANY` code sections emitted with
       the same mangled name across >=2 `.obj`s whose bodies have semantically different behavior —
       e.g. `CollisionOutputParameter(void*)` copy ctor vs zero-init ctor, `ECDynArray<MessageEntry*>::Clear`
       deleting vs non-deleting, `StructReader::MakeListReader` calling ReadStringPtrAt vs GetQword_0x0,
       `ScopedVisualEffectParams` 15B vs 28B).

Checks (all ratcheted against dev/comdat-gate-baseline.json):
  - annotated_def_collisions: same mangled symbol annotated (// FUNCTION:) at >=2 distinct orig code
    addresses whose original code differs (not identical duplicate copies).
  - reverse_code_splits: non-STL/non-deleting-dtor code symbol bound in manifest.json to >=2 distinct
    orig .text addresses whose original code differs (ignoring identical copies and 5-byte JMP thunks).
  - comdat_nontemplate_odr: non-template, non-deleting-dtor COMDAT code symbol emitted in >=2 `.obj`s
    with different non-EH bodies (excluding pure `/EHsc` vs `/EHs-c-` unwind-frame differences and
    single-hop inline wrappers of the same target).
  - comdat_dtor_odr: COMDAT code symbol (excluding deleting destructors) where one `.obj` invokes a
    non-trivial class destructor (`??1`) directly or 1-hop and another `.obj` does not.

Usage:
  python tools/link/comdat_gate.py --check
  python tools/link/comdat_gate.py --update [--force]
  python tools/link/comdat_gate.py --report
"""

import argparse
import json
import struct
import sys
from collections import defaultdict
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parent.parent
sys.path.insert(0, str(HERE.parent))
sys.path.insert(0, str(HERE))
import daodb  # noqa: E402

BASELINE = ROOT / "dev" / "comdat-gate-baseline.json"
MANIFEST = ROOT / "build" / "link" / "plain" / "manifest.json"
OBJ_DIR = ROOT / "build" / "link" / "plain" / "objs"

SKIP_REF_PREFIXES = (
    "??_7",
    "??_8",
    "??_R",
    "??_C",
    "__ehfuncinfo",
    "__unwindtable",
    "__tryblocktable",
    "__catchsym",
    "__real@",
    "__xmm@",
    "__imp_",
    "__TI",
    "__CTA",
    "__CT?",
    "$LN",
    "$T",
    "??_S",
)

STL_OR_CONTAINER_MARKERS = (
    "@std@@",
    "@stdext@@",
    "??_G",
    "??_E",
    "ECDynArray@",
    "WStringMap@",
    "StringMap@",
    "ECHashMap@",
    "Map@",
    "DeletingMap@",
)

EH_MARKERS = ("___CxxFrameHandler", "__ehhandler", "__EH_")

TRIVIAL_DTOR_BASES = (
    "ECString@",
    "GRefCountBaseImpl@",
    "IObservable@",
    "Observable@",
    "ObserverNotification@",
    "IAttribute@",
    "GMemoryHeap@",
    "basic_string@",
    "ECDynArray@",
    "TextBuffer@GFxTextParagraph@",
    "NameStorage@",
    "TriggerEventObj@",
    "ShaderParameter@",
    "Resources@",
    "IExternalDeviceCaps@",
    "ManagerBase@Fesl@",
)


def _is_code_va(addr_str):
    v = int(addr_str, 16)
    return 0x00401000 <= v < 0x00AD0000


def _orig_signature(addr_int):
    """Return (n_ins, mnem_tuple, jmp_target_or_none, db_name) for an orig .text function."""
    f = daodb.facts(addr_int) or {}
    row = daodb.table().get(addr_int) or {}
    dis = f.get("disassembly") or ""
    mnems = []
    jmp_target = None
    for line in dis.splitlines():
        line = line.strip()
        if ":" not in line:
            continue
        ins = line.split(":", 1)[1].strip()
        toks = ins.split()
        if not toks:
            continue
        mnems.append(toks[0])
        if len(mnems) == 1 and toks[0] == "JMP" and len(toks) >= 2 and toks[1].startswith("0x"):
            try:
                jmp_target = int(toks[1], 16)
            except ValueError:
                pass
    if len(mnems) > 2:
        jmp_target = None
    return len(mnems), tuple(mnems), jmp_target, row.get("name") or ""


def _addrs_genuinely_differ(addrs):
    """True if >=2 addresses in `addrs` have genuinely different orig functions
    (not identical mnemonic sequences and not a 1-instruction JMP thunk to another address in `addrs`)."""
    addr_ints = [int(a, 16) for a in addrs]
    addr_set = set(addr_ints)
    sigs = {}
    for ai in addr_ints:
        sigs[ai] = _orig_signature(ai)
    # Collapse pure JMP thunks pointing to another address in the same set
    canonical = []
    for ai in addr_ints:
        n_ins, mnems, jmp_tgt, db_name = sigs[ai]
        if jmp_tgt is not None and jmp_tgt in addr_set:
            continue
        canonical.append((ai, n_ins, mnems, db_name))
    if len(canonical) <= 1:
        return False
    # Check if all canonical copies have the exact same mnemonic sequence (identical orig duplicates)
    mnem_sets = {c[2] for c in canonical if c[2]}
    if len(mnem_sets) == 1:
        # Still flag if their disassembly differs in signed vs unsigned compare? No, SETC vs SETL
        # have different mnemonics! So identical mnemonic sequence == genuinely identical logic.
        return False
    return True


# A dynamic initializer (??__E) or atexit destructor (??__F) is a function the compiler emits with internal
# linkage. A header that defines a static object gives every including unit its own copy of the object and of
# these two functions under the same name, so one such name at several addresses is not a collision.
INTERNAL_LINKAGE_PREFIXES = ("??__E", "??__F")


def check_manifest():
    """Return (annotated_def_collisions, reverse_code_splits) lists of dicts."""
    if not MANIFEST.exists():
        raise FileNotFoundError(f"Missing {MANIFEST}; run measure_link.py first.")
    m = json.loads(MANIFEST.read_text(encoding="utf-8"))
    sym_defs = defaultdict(set)
    sym_all = defaultdict(set)

    for u, d in m.items():
        if not isinstance(d, dict):
            continue
        for r in d.get("results", []):
            sym = r.get("symbol")
            addr = r.get("address")
            if sym and addr:
                sym_defs[sym].add((addr, u))
                sym_all[sym].add((addr, u))
            for k, v in (r.get("learned") or {}).items():
                if k.startswith(SKIP_REF_PREFIXES):
                    continue
                sym_all[k].add((v, u + " (ref)"))

    ann_collisions = []
    for sym, pairs in sorted(sym_defs.items()):
        if sym.startswith(INTERNAL_LINKAGE_PREFIXES):
            continue
        addrs = sorted({a for a, _ in pairs if _is_code_va(a)})
        if len(addrs) > 1 and _addrs_genuinely_differ(addrs):
            ann_collisions.append(
                {
                    "symbol": sym,
                    "addresses": addrs,
                    "units": sorted({u for _, u in pairs})[:6],
                }
            )

    rev_splits = []
    for sym, pairs in sorted(sym_all.items()):
        if any(k in sym for k in STL_OR_CONTAINER_MARKERS):
            continue
        if sym.startswith(INTERNAL_LINKAGE_PREFIXES):
            continue
        addrs = sorted({a for a, _ in pairs if _is_code_va(a)})
        if len(addrs) > 1 and _addrs_genuinely_differ(addrs):
            rev_splits.append(
                {
                    "symbol": sym,
                    "addresses": addrs,
                    "units": sorted({u for _, u in pairs})[:6],
                }
            )

    return ann_collisions, rev_splits


def _parse_coff_code(path: Path):
    """Return list of (sym_name, is_comdat, size, callees_frozenset, has_eh) for code sections."""
    data = path.read_bytes()
    if len(data) < 20:
        return []
    machine, nsec, _, sym_off, nsym, opt_sz, _ = struct.unpack_from("<HHIIIHH", data, 0)
    if machine != 0x14C:
        return []
    sec_off = 20 + opt_sz
    secs = []
    for i in range(nsec):
        o = sec_off + i * 40
        _, _, rsz, rptr, relptr, _, nrel, _, chars = struct.unpack_from("<IIIIIIHHI", data, o + 8)
        secs.append((rsz, rptr, relptr, nrel, chars))
    str_off = sym_off + nsym * 18

    def get_name(n8):
        z, off = struct.unpack_from("<II", n8, 0)
        if z == 0:
            end = data.find(b"\x00", str_off + off)
            return data[str_off + off : end].decode("latin1", "replace")
        return n8.rstrip(b"\x00").decode("latin1", "replace")

    sym_names = {}
    comdat_secs = set()
    sec_ext_sym = {}
    i = 0
    while i < nsym:
        o = sym_off + i * 18
        n8 = data[o : o + 8]
        val, secnum, typ, sclass, naux = struct.unpack_from("<IhHBB", data, o + 8)
        nm = get_name(n8)
        sym_names[i] = nm
        if sclass == 3 and naux >= 1 and secnum > 0:
            if data[o + 18 + 14] != 0:
                comdat_secs.add(secnum)
        elif sclass == 2 and val == 0 and secnum > 0 and secnum not in sec_ext_sym:
            sec_ext_sym[secnum] = nm
        i += 1 + naux

    out = []
    for secnum, nm in sec_ext_sym.items():
        rsz, rptr, relptr, nrel, chars = secs[secnum - 1]
        if not (chars & 0x20):
            continue
        callees = set()
        has_eh = False
        for r in range(nrel):
            ro = relptr + r * 10
            _, sidx, rtyp = struct.unpack_from("<IIH", data, ro)
            sn = sym_names.get(sidx, "?")
            if any(sn.startswith(eh) for eh in EH_MARKERS):
                has_eh = True
                continue
            if rtyp == 0x14:
                if sn.startswith(("@__security_check_cookie", "$LN")):
                    continue
                callees.add(sn)
        out.append((nm, secnum in comdat_secs, rsz, frozenset(callees), has_eh))
    return out


def check_coff_comdats():
    """Scan all plain .obj files for genuine COMDAT ODR violations."""
    objs = sorted(OBJ_DIR.rglob("*.obj"))
    if not objs:
        raise FileNotFoundError(f"No .obj files under {OBJ_DIR}; run build_objs.py first.")

    comdat_variants = defaultdict(lambda: defaultdict(list))  # sym -> (rsz, callees, has_eh) -> [rel]
    sym_callees = defaultdict(set)

    for obj in objs:
        rel = str(obj.relative_to(OBJ_DIR)).replace("\\", "/")
        for nm, is_comdat, rsz, callees, has_eh in _parse_coff_code(obj):
            sym_callees[nm].update(callees)
            if is_comdat:
                comdat_variants[nm][(rsz, callees, has_eh)].append(rel)

    # 1. Non-template COMDAT ODR divergence (excluding pure EH-frame diff and 1-hop inline wrapper)
    nontemplate_odr = []
    for nm, vmap in sorted(comdat_variants.items()):
        if len(vmap) < 2:
            continue
        if "?$" in nm or "@std@@" in nm or "@stdext@@" in nm or nm.startswith(("??_G", "??_E")):
            continue
        # Group by (callees, has_eh) and compare
        callees_list = list({k[1] for k in vmap})
        eh_vals = {k[2] for k in vmap}
        sizes = [k[0] for k in vmap]
        sdiff = max(sizes) - min(sizes)
        # If same callees and difference is purely EH vs non-EH (/EHsc vs /EHs-c-), skip
        if len(callees_list) == 1 and len(eh_vals) > 1:
            continue
        # If same callees and small size diff (<=8B, e.g. register choice/alignment), skip
        if len(callees_list) == 1 and sdiff <= 8:
            continue
        # If callees differ, check whether every extra callee in A is just an inlined target of a callee in B
        if len(callees_list) > 1:
            # Expand each variant's callees by 1 hop + self
            def one_hop(cs):
                s = set(cs)
                for c in cs:
                    s.update(sym_callees.get(c, ()))
                return s

            expanded = [one_hop(cs) for cs in callees_list]
            # If one variant's direct callees are all subsets of another's 1-hop expansion (pure inlining),
            # check if size/callee difference is purely base-class inline (e.g. ctor calling base vs inlining base)
            all_covered = True
            for i, cs in enumerate(callees_list):
                if not cs:
                    continue
                for j, exp_j in enumerate(expanded):
                    if i == j:
                        continue
                    if not (cs <= exp_j):
                        all_covered = False
                        break
            if all_covered:
                continue

        nontemplate_odr.append(
            {
                "symbol": nm,
                "size_spread": sdiff,
                "variants": [
                    {
                        "objs": len(rels),
                        "size": rsz,
                        "has_eh": has_eh,
                        "callees": sorted(callees)[:6],
                        "sample": rels[:2],
                    }
                    for (rsz, callees, has_eh), rels in sorted(vmap.items(), key=lambda x: -len(x[1]))[:4]
                ],
            }
        )

    # 2. Destructor-presence mismatch in ANY COMDAT (catches deleting vs non-deleting & incomplete-type delete)
    dtor_odr = []
    for nm, vmap in sorted(comdat_variants.items()):
        if len(vmap) < 2 or nm.startswith(("??_G", "??_E")):
            continue
        var_dtors = []
        for (rsz, callees, has_eh), rels in vmap.items():
            dtors = set()
            for c in callees:
                if c.startswith("??1") and "@std@@" not in c and "@stdext@@" not in c:
                    dtors.add(c)
                for c2 in sym_callees.get(c, ()):
                    if c2.startswith("??1") and "@std@@" not in c2 and "@stdext@@" not in c2:
                        dtors.add(c2)
            var_dtors.append((frozenset(dtors), rsz, callees, rels))
        uniq = {x[0] for x in var_dtors}
        if len(uniq) > 1:
            all_d = set().union(*uniq)
            common_d = set.intersection(*(set(u) for u in uniq))
            diff_d = sorted(
                d for d in (all_d - common_d) if not any(t in d for t in TRIVIAL_DTOR_BASES)
            )
            if diff_d:
                dtor_odr.append(
                    {
                        "symbol": nm,
                        "diff_dtors": diff_d[:6],
                        "variants": [
                            {
                                "objs": len(rels),
                                "size": rsz,
                                "dtors": sorted(dtors)[:4],
                                "sample": rels[:2],
                            }
                            for dtors, rsz, _, rels in sorted(var_dtors, key=lambda x: -len(x[3]))[:3]
                        ],
                    }
                )

    return nontemplate_odr, dtor_odr


def run_all():
    ann_collisions, rev_splits = check_manifest()
    nontemplate_odr, dtor_odr = check_coff_comdats()
    return {
        "counts": {
            "annotated_def_collisions": len(ann_collisions),
            "reverse_code_splits": len(rev_splits),
            "comdat_nontemplate_odr": len(nontemplate_odr),
            "comdat_dtor_odr": len(dtor_odr),
        },
        "annotated_def_collisions": ann_collisions,
        "reverse_code_splits": rev_splits,
        "comdat_nontemplate_odr": nontemplate_odr,
        "comdat_dtor_odr": dtor_odr,
    }


def print_report(res):
    c = res["counts"]
    print(
        "comdat_gate: annotated_def_collisions=%d reverse_code_splits=%d "
        "comdat_nontemplate_odr=%d comdat_dtor_odr=%d"
        % (
            c["annotated_def_collisions"],
            c["reverse_code_splits"],
            c["comdat_nontemplate_odr"],
            c["comdat_dtor_odr"],
        )
    )
    for key in (
        "annotated_def_collisions",
        "reverse_code_splits",
        "comdat_nontemplate_odr",
        "comdat_dtor_odr",
    ):
        items = res[key]
        if not items:
            continue
        print(f"\n=== {key} ({len(items)}) ===")
        for item in items:
            print(f"  {item['symbol']}")
            if "addresses" in item:
                print(f"    addrs={item['addresses']} units={item['units'][:3]}")
            if "diff_dtors" in item:
                print(f"    diff_dtors={item['diff_dtors']}")
            if "variants" in item:
                for v in item["variants"]:
                    print(f"    {v}")


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--check", action="store_true", help="Gate against dev/comdat-gate-baseline.json")
    ap.add_argument("--update", action="store_true", help="Update dev/comdat-gate-baseline.json")
    ap.add_argument("--force", action="store_true", help="Allow baseline increase with --update")
    ap.add_argument("--report", action="store_true", help="Print full report of all findings")
    args = ap.parse_args()

    res = run_all()
    counts = res["counts"]

    if args.report or (not args.check and not args.update):
        print_report(res)
        if not args.check and not args.update:
            return

    if args.update:
        if BASELINE.exists() and not args.force:
            old = json.loads(BASELINE.read_text(encoding="utf-8"))
            grew = [k for k, v in counts.items() if v > old.get(k, 0)]
            if grew:
                print(f"REFUSED: counts grew in {grew}; pass --force to raise baseline")
                sys.exit(1)
        BASELINE.write_text(json.dumps(counts, indent=2, sort_keys=True) + "\n", encoding="utf-8")
        print(f"Updated {BASELINE}: {counts}")
        return

    if args.check:
        if not BASELINE.exists():
            print(f"Missing baseline {BASELINE}; run with --update first.")
            sys.exit(1)
        base = json.loads(BASELINE.read_text(encoding="utf-8"))
        failed = []
        for k, v in counts.items():
            lim = base.get(k, 0)
            if v > lim:
                failed.append((k, v, lim))
        summary = " ".join(f"{k}={v}/{base.get(k, 0)}" for k, v in counts.items())
        if failed:
            print(f"FAIL comdat_gate: {summary}")
            for k, v, lim in failed:
                print(f"\n  GREW {k}: {v} > {lim}")
                for item in res[k]:
                    print(f"    - {item['symbol']}")
            sys.exit(1)
        print(f"PASS comdat_gate: {summary}")


if __name__ == "__main__":
    main()
