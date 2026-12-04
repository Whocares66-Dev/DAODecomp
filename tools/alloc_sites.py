"""List the traced allocation sites behind a class's size. usage: python alloc_sites.py <Ns::Class> ..."""

import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import alloc_index  # noqa: E402
import header_gen  # noqa: E402

ev = header_gen.exe_evidence()
for q in sys.argv[1:]:
    vt = ev.vftable(q)
    va = int(vt["address"], 16) if vt else None
    ctors = ev.constructors(q)
    print(q, "vftable", hex(va) if va else None, "ctors", [hex(c) for c in ctors])
    for call, size, ctor in alloc_index.allocations(va, ctors):
        print(
            "  alloc at %#x size %#x ctor %s"
            % (call, size, hex(ctor) if ctor else None)
        )
