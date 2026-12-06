"""Per-unit .CRT$XCU ledger from rdl_crt.json (crt.py)."""

import json
import math
import sys
from collections import defaultdict
from pathlib import Path

pure_dir = Path(sys.argv[1])
d = json.load(open(pure_dir / "rdl_crt.json"))
gs = d["gslots"]
attr = {int(k): v for k, v in d["gog_attr"].items()}


def short(o):
    if o is None:
        return None
    o = o.replace("\\", "/")
    i = o.find("/objs/")
    if i >= 0:
        o = o[i + 6 :]
    i = o.find("/libobjs/")
    if i >= 0:
        o = "lib:" + o[i + 9 :]
    if o.endswith(".cpp.obj"):
        o = o[: -len(".obj")]
    return o


# owner per GOG slot index: attributed lives; zeros and unattributed lives take the owner of the preceding
# attributed live when the next attributed live has the same owner or the zero run is a multiple of that
# owner's k; else "?".
owner = [None] * len(gs)
for i, (v, src, how) in attr.items():
    owner[i] = short(src)
# forward fill zeros within an object: a zero run belongs to the previous live's object (zeros follow a COMDAT init)
last = None
for i, v in enumerate(gs):
    if v and owner[i]:
        last = owner[i]
    elif v and not owner[i]:
        # unattributed live: same owner as previous and next attributed if they agree
        nxt = next(
            (owner[j] for j in range(i + 1, len(gs)) if gs[j] and owner[j]), None
        )
        owner[i] = last if last == nxt else "?"
        if owner[i] != "?":
            last = owner[i]
        else:
            last = "?"
    elif not v:
        owner[i] = last
gog = defaultdict(lambda: dict(lives=0, zeros=0, runs=[]))
run = 0
for i, v in enumerate(gs):
    o = owner[i] or "?"
    if v:
        gog[o]["lives"] += 1
    else:
        gog[o]["zeros"] += 1
for i, v in enumerate(gs):
    if not v:
        run += 1
    else:
        if run and i > 0:
            gog[owner[i - 1] or "?"]["runs"].append(run)
        run = 0
pure = defaultdict(lambda: dict(normal=0, comdat=0, comdat_kept=0, zeros=0))
for o, r in d["per_obj"].items():
    pure[short(o)] = r
rows = []
for o in set(gog) | set(pure):
    g, p = (
        gog.get(o, dict(lives=0, zeros=0, runs=[])),
        pure.get(o, dict(normal=0, comdat=0, comdat_kept=0, zeros=0)),
    )
    pl = p["normal"] + p["comdat_kept"]
    k = 0
    for r in g["runs"]:
        k = math.gcd(k, r)
    rows.append(
        (
            4 * ((g["lives"] - pl) + (g["zeros"] - p["zeros"])),
            o,
            g["lives"],
            g["zeros"],
            k,
            pl,
            p["zeros"],
            p["normal"],
            p["comdat"],
            p["comdat_kept"],
        )
    )
rows.sort(key=lambda r: (-abs(r[0]), r[1] or ""))
tot = sum(r[0] for r in rows)
print(
    "total GOG-pure bytes %+d (GOG lives %d zeros %d; pure lives %d zeros %d)"
    % (
        tot,
        sum(r[2] for r in rows),
        sum(r[3] for r in rows),
        sum(r[5] for r in rows),
        sum(r[6] for r in rows),
    )
)
print(
    "%7s %-55s %5s %5s %3s | %5s %5s %4s %4s %4s"
    % (
        "GOG-pure",
        "unit",
        "Glive",
        "Gzero",
        "Gk",
        "Plive",
        "Pzero",
        "Pn",
        "Pc",
        "Pkept",
    )
)
for r in rows:
    if r[0]:
        print("%+7d %-55s %5d %5d %3d | %5d %5d %4d %4d %4d" % r)
json.dump(rows, open(pure_dir / "rdl_crt_units.json", "w"), indent=0)
