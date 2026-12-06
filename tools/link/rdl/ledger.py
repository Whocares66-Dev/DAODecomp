"""Write the item ledger TSV from the rdl_*.json outputs (sections.py, crt.py + crt_report.py, ehtrees.py, rtti.py,
coverage.py, gaps.py). Every row's delta is pure minus GOG bytes; per section the rows sum to the section delta.

usage: python ledger.py PURE_DIR OUT_TSV [MIN_GAP]
"""

import json
import sys
from pathlib import Path

pure_dir, out = Path(sys.argv[1]), Path(sys.argv[2])
min_gap = int(sys.argv[3]) if len(sys.argv) > 3 else 8
secs = {r["name"]: r for r in json.load(open(pure_dir / "rdl_sections.json"))["rows"]}
rows = []


def add(
    section, kind, delta, gog="", glen="", pure="", plen="", owner="", item="", note=""
):
    rows.append((section, kind, delta, gog, glen, pure, plen, owner, item, note))


def owner_of(g):
    r = {k: v for k, v in g["gog_refs"].items() if not k.startswith("fn@")}
    if r:
        return max(r, key=r.get)
    return "after " + (g["after_obj"] or "?")


# .CRT$XC*: per unit
crt = json.load(open(pure_dir / "rdl_crt_units.json"))
s = secs[".CRT$XC* (XCA..XCZ)"]
tot = 0
for b, u, gl, gz, gk, pl, pz, pn, pc, pk in crt:
    if not b:
        continue
    d = -b
    tot += d
    est = ""
    if u and u != "?" and gl == pl and pn > 0 and gz % pn == 0:
        est = (
            "k=%d ordinary initializers; template-static initializers ours %d, GOG %d"
            % (pn, pc, gz // pn)
        )
    add(
        ".CRT$XCU",
        "initializer slots",
        d,
        owner=u or "?",
        item="GOG %d live + %d zero slots; ours %d live + %d zero" % (gl, gz, pl, pz),
        note=est,
    )
rest = (s["pure_size"] - s["gog_size"]) - tot
add(
    ".CRT$XC*",
    "XCA/XCC/XCZ and unattributed",
    rest,
    note="GOG XCA+XCZ zero slots and XCC; see crt_report",
)
# .CRT$XI / XL..XT
for name in (
    ".CRT$XI*",
    ".CRT$XL*/XP*/XT* + pad",
    ".rdata$T",
    ".rdata$debug (+pad)",
    ".rtc$*",
    ".idata$5 (IAT)",
    ".idata$2..6",
    ".edata",
):
    r = secs[name]
    d = r["pure_size"] - r["gog_size"]
    note = {
        ".CRT$XL*/XP*/XT* + pad": "16-byte alignment pad before .rdata; follows the .CRT$XCU size",
        ".rdata$debug (+pad)": "CodeView record: PDB path of the build (checkout dependent); PE metadata",
    }.get(name, "")
    add(
        name,
        "subsection",
        d,
        "%08X" % r["gog"][0],
        r["gog_size"],
        "%08X" % r["pure"][0],
        r["pure_size"],
        note=note,
    )
# EH
eh = json.load(open(pure_dir / "rdl_eh.json"))
for x in eh["extra"]:
    add(
        ".xdata$x",
        "extra EH tree"
        + (" (GOG folded it with %s)" % x["dup_of_gog"] if x.get("dup_of_gog") else ""),
        x["size"],
        pure=x["pfi"],
        plen=x["size"],
        owner=x["obj"] or "",
        item=" | ".join(f[:160] for f in x["funcs"][:2]),
    )
for x in eh["missing"]:
    add(
        ".xdata$x",
        "missing EH tree",
        -x["size"],
        gog=x["gfi"],
        glen=x["size"],
        item=" | ".join(x["funcs"][:2]),
    )
for x in eh["diff"]:
    add(
        ".xdata$x",
        "EH tree size differs",
        x["delta"],
        gog=x["gfi"],
        pure=x["pfi"],
        item=" | ".join(f[:160] for f in x["funcs"][:2]),
    )
r = secs[".rdata$sxdata"]
add(
    ".rdata$sxdata",
    "SafeSEH handler entries",
    r["pure_size"] - r["gog_size"],
    "%08X" % r["gog"][0],
    r["gog_size"],
    "%08X" % r["pure"][0],
    r["pure_size"],
    note="one 4-byte entry per C++ EH handler stub: follows the EH tree count (+%d trees)"
    % ((r["pure_size"] - r["gog_size"]) // 4),
)
# RTTI
rt = json.load(open(pure_dir / "rdl_rtti.json"))
r = secs[".rdata$r"]
add(
    ".rdata$r",
    "RTTI records (COL/CHD/BCA/BCD)",
    0,
    note="all 10,464 records equal by class name, size and layout",
)
add(
    ".rdata$r",
    "alignment padding",
    r["pure_size"] - r["gog_size"],
    note="BCA (4n+1 bytes) padding depends on record order",
)
for n, dd in rt["td"]:
    add(
        ".data",
        "type descriptor name differs (0 B)",
        0,
        item=n,
        note="anonymous-namespace hash / local-class number",
    )
# .data / .bss boundary
pdat = json.load(open(pure_dir / "rdl_sections.json"))["pure_data"]
add(
    ".data (init)",
    ".data/.bss boundary alignment",
    pdat["bss_start"] - pdat["init_end"],
    note="ours pads the initialized part to the .bss alignment; GOG's .bss starts at the boundary",
)
# gaps
gp = json.load(open(pure_dir / "rdl_gaps.json"))
for sec in (".rdata (main)", ".data (init)", ".bss"):
    v = gp[sec]
    small = 0
    n_small = 0
    for g in v["gaps"]:
        if abs(g["delta"]) < min_gap:
            small += g["delta"]
            n_small += 1
            continue
        ps = "; ".join("%s (%s)" % (a[:100], b) for a, b in g["pure_syms"][:4])
        add(
            sec,
            "gap",
            g["delta"],
            g["gog"][0],
            g["gog"][2],
            g["pure"][0],
            g["pure"][2],
            owner_of(g),
            "after anchor " + (g["after"] or "-")[:120],
            ("ours: " + ps if ps else "")
            + (" | exe bytes " + g["gog_head"][:32] if g["gog_head"] else ""),
        )
    add(
        sec,
        "gaps under %d B" % min_gap,
        small,
        note="%d small gaps (alignment and fragments)" % n_small,
    )
with open(out, "w", encoding="utf-8", newline="\n") as f:
    f.write(
        "section\tkind\tdelta_pure_minus_gog\tgog_addr\tgog_bytes\tpure_addr\tpure_bytes\towner\titem\tnote\n"
    )
    for r_ in rows:
        f.write(
            "\t".join(str(x).replace("\t", " ").replace("\n", " ") for x in r_) + "\n"
        )
print("rows", len(rows))
by = {}
for r_ in rows:
    by[r_[0]] = by.get(r_[0], 0) + (r_[2] if isinstance(r_[2], int) else 0)
for k, v in by.items():
    print("%-24s %+d" % (k, v))
