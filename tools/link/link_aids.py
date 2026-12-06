"""Measure each link aid of the pure link by linking without it (dev/link-hacks.md).

usage: python tools/link/link_aids.py [CONFIG ...] [--jobs N] [--out build/link-aids] [--list]

Each CONFIG is one pure_link.py run (tools/link/pure_link.py) into <out>/<CONFIG>/ with some aids turned off; for each,
the summary records the link result (exit code, LNK errors/warnings), exe_accuracy (bytes identical to GOG at the same
address over .text/.rdata/.data), drift (annotated .text functions linked, exact, exact prefix, baseline changes) and
the annotated functions our objects define that the linked map lacks (/OPT:REF dropped them), as
<out>/<CONFIG>/dropped.tsv. No CONFIG given: all of them. Results: <out>/summary.json.
"""

import argparse
import json
import re
import subprocess
import sys
import time
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
sys.path.insert(0, str(HERE))
import drift  # noqa: E402
import exe_accuracy  # noqa: E402

CONFIGS = {
    "base": [],
    # minimal /INCLUDE root list (dev/link-include-roots.tsv)
    "include_roots": ["--include-roots"],
    # every annotated function an /INCLUDE root (explicit default)
    "include_all": ["--include-all"],
    "no_order": ["--no-order-file"],
    "no_include": ["--no-include"],
    "link_res": ["--link-res"],
    # the PDB path as long as the original's (95 characters): the CodeView record is then the exe's 0x78 bytes
    "pdb_gog_length": ["--pdb", "PDB95"],
    "no_members": ["--no-members"],
    "no_def": ["--no-def"],
    "no_post": ["--no-post"],
    "no_loadcfg": ["--no-loadcfg-include"],
    "path_order": ["--path-order"],
    "no_nodefaultlib": ["--no-nodefaultlib"],
    "safeseh_no": ["--safeseh-no"],
    "safeseh_no_no_loadcfg": ["--safeseh-no", "--no-loadcfg-include"],
    "include_60": ["--include-list", "build/link-aids/roots60.tsv"],
    "include_249": ["--include-list", "dev/link-include-roots.tsv"],
    # library members placed only for the libraries the original compiled into the project (zlib, expat, TinyXML
    # objects among the engine's); the C runtime, NXU and libjpeg searched as libraries
    "members_project_only": ["env:DAO_MEMBER_LIBS=zlib,expat,tinyxml"],
    "members_no_crt": ["env:DAO_MEMBER_LIBS=zlib,expat,tinyxml,nxustream2,libjpeg"],
    "no_entry": ["--no-entry"],
    "no_order_no_include": ["--no-order-file", "--no-include"],
    "no_order_no_members": ["--no-order-file", "--no-members"],
    # the aids whose removal costs nothing, removed together
    "candidate": ["--no-def", "--no-loadcfg-include", "--no-nodefaultlib", "--no-entry"],
    # every aid off but the exe's object order (a project file listing the objects in the original's order)
    "plain_exe_order": [
        "--no-order-file", "--no-include", "--no-members", "--no-def", "--no-loadcfg-include", "--no-nodefaultlib", "--no-entry",
    ],
    # every aid off: objects in path order, libraries searched normally
    "plain_path_order": [
        "--no-order-file", "--no-include", "--no-members", "--no-def", "--no-loadcfg-include",
        "--no-nodefaultlib", "--no-entry", "--path-order",
    ],
}
TEXT_END = drift.TEXT_END
LNK = re.compile(r"\b(LNK\d{4})\b")


def load_manifest(manifest):
    """({symbol: (gog address, src, name)} of every annotated main-.text function our objects define,
    {exe address: {symbols our matched code binds to it}})."""
    import ast

    man = json.loads(Path(manifest).read_text(encoding="utf-8"))
    out, bound = {}, {}
    for f, row in man.items():
        for r in row.get("results") or []:
            if r.get("symbol") and r.get("address"):
                a = int(str(r["address"]), 16)
                if a < TEXT_END:
                    out[r["symbol"]] = (a, f, r.get("name") or "")
            lr = r.get("learned")
            if isinstance(lr, str):
                try:
                    lr = ast.literal_eval(lr)
                except (ValueError, SyntaxError):
                    lr = None
            for sym, addr in (lr or {}).items():
                try:
                    bound.setdefault(int(str(addr), 16), set()).add(sym)
                except ValueError:
                    pass
    del man
    return out, bound


def drift_pairs(map_path, ann):
    """drift.load with the manifest already read: (gog, ours - gog, src, name) per linked annotated function."""
    rx_seg, rx_va = re.compile(r"^[0-9a-f]{4}:[0-9a-f]{8}$"), re.compile(r"^[0-9a-f]{8}$")
    ours = {}
    for line in open(map_path, encoding="latin-1"):
        p = line.split()
        if len(p) >= 4 and rx_seg.match(p[0]) and rx_va.match(p[2]) and p[1] in ann:
            ours.setdefault(p[1], int(p[2], 16))
    return sorted((ann[s][0], ours[s] - ann[s][0], ann[s][1], ann[s][2]) for s in ours)


def map_names(map_path):
    rx_seg = re.compile(r"^[0-9a-f]{4}:[0-9a-f]{8}$")
    names = set()
    for line in open(map_path, encoding="latin-1"):
        p = line.split()
        if len(p) >= 3 and rx_seg.match(p[0]):
            names.add(p[1])
    return names


def run(name, extra, out, jobs, ann):
    # every config links in the same folder: the image's CodeView record holds the PDB's full path, whose length
    # moves everything after .rdata$debug (and every code reference to it); moved to <out>/<name> afterwards
    import shutil

    final = out / name
    d = out / "_run"
    for x in (d, final):
        if x.exists():
            shutil.rmtree(x)
    d.mkdir(parents=True)
    t0 = time.time()
    import os

    env = dict(os.environ)
    for x in extra:
        if x.startswith("env:"):
            k, v = x[4:].split("=", 1)
            env[k] = v
    flags = [x for x in extra if not x.startswith("env:")]
    if "PDB95" in flags:  # a PDB path of the original's length
        stem = str(d) + "\\"
        flags[flags.index("PDB95")] = stem + "P" * (95 - len(stem) - 4) + ".pdb"
    cmd = [sys.executable, str(HERE / "pure_link.py"), "--out", str(d), "--jobs", str(jobs)] + flags
    p = subprocess.run(cmd, cwd=ROOT, capture_output=True, text=True, check=False, env=env)
    (d / "pure_link.out").write_text(p.stdout + "\n" + p.stderr, encoding="utf-8")
    res = dict(config=name, flags=extra, exit=p.returncode, seconds=round(time.time() - t0, 1))
    log = d / "link.log"
    if log.is_file():
        codes = {}
        for c in LNK.findall(log.read_text(encoding="utf-8", errors="replace")):
            codes[c] = codes.get(c, 0) + 1
        res["lnk"] = codes
    exe, mp = d / "DAOrigins.exe", d / "DAOrigins.map"
    if not (exe.is_file() and mp.is_file()) or "SUCCESS" not in p.stdout and "audit FAIL" not in p.stdout:
        res["error"] = (p.stdout + p.stderr)[-2000:]
        if not exe.is_file():
            d.rename(final)
            return res
    acc = exe_accuracy.compare(exe)
    res["accuracy"] = {k: dict(identical=v["identical"], gog=v["gog"], pct=round(v["pct"], 3),
                               **({"delta": v["delta"]} if "delta" in v else {})) for k, v in acc.items()}
    pairs = drift_pairs(mp, ann)
    dd, base, ch = drift.drifts(pairs)
    first = next((i for i, b in enumerate(base) if b != 0), len(base))
    res["drift"] = dict(linked=len(dd), exact=sum(1 for x in dd if x == 0), prefix=first,
                        prefix_to="0x%08X" % pairs[first][0] if first < len(pairs) else None, changes=len(ch),
                        abs_change=sum(abs(x["change"]) for x in ch))
    have = map_names(mp)
    dropped = sorted((a, s, f, n) for s, (a, f, n) in ann.items() if s not in have)
    res["dropped_annotated"] = len(dropped)
    with open(d / "dropped.tsv", "w", encoding="utf-8") as fh:
        fh.write("address\tsymbol\tfile\tname\n")
        for a, s, f, n in dropped:
            fh.write("0x%08X\t%s\t%s\t%s\n" % (a, s, f, n))
    missing = d / "missing-annotated.tsv"
    if missing.is_file():
        rows = missing.read_text(encoding="utf-8").splitlines()[1:]
        res["missing_addresses"] = len({ln.split("\t")[0] for ln in rows})
    d.rename(final)
    return res


def gog_refs():
    """{function start: [(referrer location, 'call'|'jmp'|'abs')]} over the GOG exe: rel32 E8/E9 into .text
    function starts (address library), and every base-relocated dword whose value is a function start."""
    import bisect
    import struct

    sys.path.insert(0, str(ROOT / "tools"))
    import daodb

    d = Path(exe_accuracy.GOG).read_bytes()
    pe = struct.unpack_from("<I", d, 0x3C)[0]
    n = struct.unpack_from("<H", d, pe + 6)[0]
    opt = struct.unpack_from("<H", d, pe + 20)[0]
    ib = struct.unpack_from("<I", d, pe + 24 + 28)[0]
    reloc_rva, reloc_size = struct.unpack_from("<II", d, pe + 24 + 96 + 5 * 8)
    secs = []
    for i in range(n):
        o = pe + 24 + opt + 40 * i
        name = d[o:o + 8].rstrip(b"\0").decode()
        vs, va, rs, ra = struct.unpack_from("<IIII", d, o + 8)
        secs.append((name, va, vs, rs, ra))

    def off(rva):
        for _n, va, vs, rs, ra in secs:
            if va <= rva < va + min(vs, rs):
                return ra + rva - va
        return None

    t = daodb.table()
    fstarts = sorted(a for a, r in t.items() if r["kind"] == "function")
    fset = set(fstarts)
    refs = {}
    text = next(x for x in secs if x[0] == ".text")
    base, tdata = ib + text[1], d[text[4]:text[4] + min(text[2], text[3])]
    for i in range(len(tdata) - 5):
        b = tdata[i]
        if b == 0xE8 or b == 0xE9:
            dest = (base + i + 5 + struct.unpack_from("<i", tdata, i + 1)[0]) & 0xFFFFFFFF
            if dest in fset:
                refs.setdefault(dest, []).append((base + i, "call" if b == 0xE8 else "jmp"))
    o = off(reloc_rva)
    end = o + reloc_size
    while o < end:
        page, size = struct.unpack_from("<II", d, o)
        if size < 8:
            break
        for k in range((size - 8) // 2):
            e = struct.unpack_from("<H", d, o + 8 + 2 * k)[0]
            if e >> 12 == 3:
                rva = page + (e & 0xFFF)
                fo = off(rva)
                if fo is not None:
                    v = struct.unpack_from("<I", d, fo)[0]
                    if v in fset:
                        refs.setdefault(v, []).append((ib + rva, "abs"))
        o += size
    dstarts = sorted(a for a, r in t.items() if r["kind"] == "data")
    exports = set()
    exp_rva = struct.unpack_from("<I", d, pe + 24 + 96)[0]
    if exp_rva:
        eo = off(exp_rva)
        nfun, _nnam, afun = struct.unpack_from("<I", d, eo + 20)[0], 0, struct.unpack_from("<I", d, eo + 28)[0]
        for k in range(nfun):
            exports.add(ib + struct.unpack_from("<I", d, off(afun) + 4 * k)[0])

    def owner(loc):
        """('code', function start) or ('data', data start) holding loc."""
        if base <= loc < base + len(tdata):
            i = bisect.bisect_right(fstarts, loc) - 1
            return ("code", fstarts[i]) if i >= 0 else ("code", None)
        i = bisect.bisect_right(dstarts, loc) - 1
        return ("data", dstarts[i]) if i >= 0 else ("data", None)

    return refs, owner, exports, t


def causes(cfg_dir, ann, bound):
    """Group the annotated functions a config dropped by why nothing of ours keeps them (dev/link-hacks.md)."""
    import collections

    have = map_names(cfg_dir / "DAOrigins.map")
    by_addr = collections.defaultdict(list)
    for s, (a, f, _n) in ann.items():
        by_addr[a].append((s, f))
    linked_addr = {a for a, lst in by_addr.items() if any(s in have for s, _f in lst)}
    dropped = {}
    for line in open(cfg_dir / "dropped.tsv", encoding="utf-8").read().splitlines()[1:]:
        a, s, f, n = line.split("\t")
        a = int(a, 16)
        if a not in linked_addr:  # another name of the address (an ICF fold) is linked
            dropped.setdefault(a, (s, f, n))
    refs, owner, exports, t = gog_refs()
    gog = Path(exe_accuracy.GOG).read_bytes()
    import struct

    pe = struct.unpack_from("<I", gog, 0x3C)[0]
    ib = struct.unpack_from("<I", gog, pe + 24 + 28)[0]
    opt = struct.unpack_from("<H", gog, pe + 20)[0]
    tva, traw = struct.unpack_from("<I", gog, pe + 24 + opt + 12)[0], struct.unpack_from("<I", gog, pe + 24 + opt + 20)[0]
    rows = []
    for a, (s, f, n) in sorted(dropped.items()):
        rs = [(loc, k) for loc, k in refs.get(a, ()) if owner(loc) != ("code", a)]
        others = sorted(x for x in bound.get(a, ()) if x in have)
        first = gog[traw + a - ib - tva]
        if others:
            # the address's code is in the image under another instance's name (identical code, /OPT:ICF): no bytes
            # lost; the annotated instance is one nothing of ours calls
            rows.append(("fold_instance_unreferenced", a, s, f, n, len(rs), "kept as " + others[0][:120]))
            continue
        if first == 0xE9:
            dest = (a + 5 + struct.unpack_from("<i", gog, traw + a - ib - tva + 1)[0]) & 0xFFFFFFFF
            rows.append(("jmp_forwarder_bypassed", a, s, f, n, len(rs),
                         "exe body is jmp 0x%08X %s; our callers call that target directly (daocheck follows "
                         "one-jmp thunks)" % (dest, (t.get(dest) or {}).get("name", "")[:60])))
            continue
        kinds = collections.Counter()
        detail = []
        for loc, k in rs:
            kind, o = owner(loc)
            oname = (t.get(o) or {}).get("name", "") if o is not None else ""
            if kind == "code":
                if o in linked_addr:
                    of = by_addr[o][0][1]
                    st = "ours_linked_same_unit" if of == f else "ours_linked_other_unit"
                elif o in by_addr:
                    st = "ours_dropped"
                else:
                    st = "unwritten_code"
            else:
                syms = bound.get(o, set()) if o is not None else set()
                if syms & have:
                    st = "ours_data_linked"
                elif syms:
                    st = "ours_data_not_linked"
                else:
                    st = "unbound_data"
            kinds[st] += 1
            detail.append("%s:%s0x%08X %s" % (st, "" if k == "abs" else k + " ", o or 0, oname[:60]))
        if not rs:
            cause = "export_only" if a in exports else "no_exe_reference"
        elif kinds["ours_linked_other_unit"] or kinds["ours_linked_same_unit"] or kinds["ours_data_linked"]:
            cause = ("caller_ours_linked_other_unit" if kinds["ours_linked_other_unit"]
                     else "caller_ours_linked_same_unit" if kinds["ours_linked_same_unit"]
                     else "data_ours_linked")
        elif kinds["ours_dropped"] or kinds["ours_data_not_linked"]:
            cause = "referrer_ours_dropped"
        elif kinds["unwritten_code"]:
            cause = "caller_unwritten"
        else:
            cause = "data_unwritten"  # vftables / tables no object of ours binds
        rows.append((cause, a, s, f, n, len(rs), "; ".join(detail[:6])))
    with open(cfg_dir / "dropped_causes.tsv", "w", encoding="utf-8") as fh:
        fh.write("cause\taddress\tsymbol\tfile\tname\tgog_refs\treferrers\n")
        for r in sorted(rows):
            fh.write("%s\t0x%08X\t%s\t%s\t%s\t%d\t%s\n" % r)
    c = collections.Counter(r[0] for r in rows)
    files = collections.Counter(r[3] for r in rows)
    return dict(dropped_addresses=len(rows), by_cause=dict(c.most_common()), top_files=files.most_common(25))


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("configs", nargs="*")
    ap.add_argument("--jobs", type=int, default=6)
    ap.add_argument("--out", type=Path, default=ROOT / "build" / "link-aids")
    ap.add_argument("--manifest", default=str(ROOT / "build" / "link" / "plain" / "manifest.json"))
    ap.add_argument("--list", action="store_true")
    ap.add_argument("--causes", action="store_true",
                    help="group each config's dropped annotated functions by cause (dropped_causes.tsv)")
    a = ap.parse_args()
    if a.list:
        for k, v in CONFIGS.items():
            print("%-22s %s" % (k, " ".join(v) or "(all aids)"))
        return 0
    names = a.configs or list(CONFIGS)
    bad = [n for n in names if n not in CONFIGS]
    if bad:
        raise SystemExit("unknown configs: %s (--list)" % bad)
    a.out.mkdir(parents=True, exist_ok=True)
    ann, bound = load_manifest(a.manifest)
    if a.causes:
        for n in names:
            if (a.out / n / "dropped.tsv").is_file():
                c = causes(a.out / n, ann, bound)
                print("[link-aids] %s causes: %s" % (n, json.dumps(c, indent=1)), flush=True)
                (a.out / n / "dropped_causes.json").write_text(json.dumps(c, indent=1), encoding="utf-8")
        return 0
    sp = a.out / "summary.json"
    summary = json.loads(sp.read_text(encoding="utf-8")) if sp.is_file() else {}
    for n in names:
        print("[link-aids] %s %s" % (n, " ".join(CONFIGS[n])), flush=True)
        r = run(n, CONFIGS[n], a.out, a.jobs, ann)
        summary[n] = r
        sp.write_text(json.dumps(summary, indent=1), encoding="utf-8")
        acc = r.get("accuracy", {}).get("TOTAL", {})
        dr = r.get("drift", {})
        print("  exit %s  %ss  accuracy %s%%  linked %s exact %s prefix %s changes %s  dropped %s  lnk %s"
              % (r["exit"], r["seconds"], acc.get("pct"), dr.get("linked"), dr.get("exact"), dr.get("prefix"),
                 dr.get("changes"), "%s/%s" % (r.get("dropped_annotated"), r.get("missing_addresses")),
                 r.get("lnk")), flush=True)
    return 0


if __name__ == "__main__":
    sys.exit(main())
