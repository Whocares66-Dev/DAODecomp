"""Print what the exe says about a class: RTTI vftable slots with library names, allocation sizes before its
constructor calls, library functions of the class. usage: python exe_class.py <tree> <Ns::Class> [...]   (the tree is accepted for the callers that pass it; the facts are the exe's)"""

import collections
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import alloc_index  # noqa: E402
import exe_functions  # noqa: E402
import header_gen  # noqa: E402

ev = header_gen.exe_evidence()
for q in sys.argv[2:]:
    sl = ev.slot_functions(q)
    vt = ev.vftable(q)
    print(
        "== %s  vftable: %s" % (q, ("%d slots" % len(sl)) if sl else "none (no RTTI)")
    )
    for k, va in enumerate(sl or []):
        print("   %2d %08X %s" % (k, va, exe_functions.name_at(va) or "?"))
    ctors = ev.constructors(q)
    sizes = collections.Counter(
        n
        for _, n, _ in alloc_index.allocations(
            int(vt["address"], 16) if vt else None, ctors
        )
    )
    print(
        "   alloc sizes:",
        dict(sizes) or "none found",
        " ctors:",
        ["%08X" % c for c in ctors],
    )
    fns = sorted(
        (n, a)
        for a, n in ((a, exe_functions.name_at(a)) for a, _ in ev.methods.get(q, []))
        if n
    )
    print(
        "   library functions (%d):" % len(fns),
        ", ".join("%s %08X" % (n.split("::")[-1][:28], a) for n, a in fns[:12]),
    )
