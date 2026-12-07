"""Per-object .CRT$XCU COMDAT initializer sets next to GOG's per-unit slot counts.

usage: python tools/link/rdl/xcu_sets.py PURE_DIR [ROOT] [--rows-only]

For every object of the link (staged one-member archives resolved like crt.py) lists each template-static
initializer COMDAT of its .CRT$XCU: the static it initializes (the COMDAT's parent symbol), whether any code or
data section of the object other than the initializer, its atexit destructor and debug info references that
static ("used" = real code names it; "implicit" = the compiler instantiated it without a reference, e.g. the
class completion of an Attribute<ECDynArray<E>, IndexedMemberLookup>), and whether the link kept this copy.
Units that appear in the ledger (rdl_crt_units.json: GOG minus pure rows) are printed with GOG's live/zero counts.
"""

import json
import sys
from collections import defaultdict
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from crt import obj_xcu, rsp_objects  # noqa: E402

sys.path.insert(0, str(Path(__file__).resolve().parents[2]))
from coff import Coff  # noqa: E402


def sets(obj):
    c = Coff(obj)
    out = []
    for name, kind, slots, parent in obj_xcu(obj):
        if name == ".CRT$XCU" and kind == "C":
            out.append([parent, slots[0] if slots else None])
    if not out:
        return out
    syms = c.symbols
    by_name = {s["name"]: i for i, s in syms.items()}
    for ent in out:
        idx = by_name.get(ent[0])
        init = ent[1]
        used = False
        for sec in c.sections[1:]:
            if sec["name"] in (".debug$S", ".CRT$XCU", ".text$yc", ".text$yd", ".xdata$x", ".text$x"):
                continue
            for r in sec["relocs"]:
                if r[1] == idx:
                    used = True
                    break
            if used:
                break
        ent.append("used" if used else "implicit")
    return out


def main():
    argv = [a for a in sys.argv[1:] if not a.startswith("--")]
    rows_only = "--rows-only" in sys.argv
    pure = Path(argv[0])
    root = Path(argv[1]) if len(argv) > 1 else Path(__file__).resolve().parents[3]
    units = {}
    up = pure / "rdl_crt_units.json"
    if up.exists():
        for row in json.load(open(up)):
            units[row[1]] = row
    kept = json.load(open(pure / "rdl_crt.json"))
    keptobj = defaultdict(set)
    for _v, o, kind, t, parent in kept["pure"]:
        if kind == "C" and t:
            keptobj[o].add(parent)
    for o in rsp_objects(pure / "link.rsp", root):
        try:
            ent = sets(o)
        except Exception:  # noqa: BLE001
            continue
        short = o.replace("\\", "/").split("/objs/")[-1]
        short = short[:-4] if short.endswith(".obj") else short
        row = units.get(short)
        if rows_only and not (row and row[0]):
            continue
        if not ent and not row:
            continue
        hdr = short
        if row:
            hdr += "  [GOG minus ours %+d B: GOG live %d zero %d (k=%d); ours live %d zero %d]" % (
                row[0], row[2], row[3], row[4], row[5], row[6])
        print(hdr)
        for parent, _init, use in ent:
            print("   %-9s %-4s %s" % (use, "kept" if parent in keptobj[o] else "dup", (parent or "")[:150]))


if __name__ == "__main__":
    main()
