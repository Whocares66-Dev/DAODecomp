"""usage: python tools/exe_callers.py 0xADDR...
For exe functions given, list E8 callers (function containing) and whether ours has that caller annotated."""

import bisect
import json
import sys
from pathlib import Path

wt = (
    Path(__file__).resolve().parents[1]
)  # run after tools/link/build_objs.py (reads its manifest)
sys.path.insert(0, str(wt / "tools"))
import daodb  # noqa: E402
import tu_extent  # noqa: E402

t = daodb.table()
ks = sorted(t)

man = json.load(open(wt / "build/link/plain/manifest.json"))


def fn_of(a):
    i = bisect.bisect_right(ks, a) - 1
    return ks[i]


for x in sys.argv[1:]:
    a = int(x, 16)
    cs = tu_extent.e8_callers().get(a, [])
    fs = sorted(set(fn_of(c) for c in cs))
    print("%08X %s  <- %d calls" % (a, t[a]["name"][:80], len(cs)))
    for f in fs[:12]:
        print("     %08X %s" % (f, t[f]["name"][:90]))
