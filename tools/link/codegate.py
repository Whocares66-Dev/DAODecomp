"""The gate for code the compiler produced, and for what the custom exe still takes from the game's exe.

daocheck and the measuring link verify only the annotated functions. Template and STL instances, deleting destructors,
EH funclets and handler stubs, out-of-line copies of inline functions and initializers/atexit stubs are never annotated:
code_coverage.py pairs them with the exe's code by what they reference, and tools/link/exefill.py (as driven by
tools/custom_exe.py) decides per exe range whether our definition or the exe's copy goes into the custom exe (a
definition of ours that differs from the exe's is `redirected`: the exe's copy is used). This tool measures both in one
run and keeps them from getting worse.

What it reports (build/exe/codegate.json):
  - per kind of compiler-produced code (code_coverage's kinds): functions of ours identical / differs / with no exe
    address; "differs" excludes the likely mis-pairings below;
  - mis-pairings, listed separately and not counted as code errors: one exe address paired with several of ours whose
    bytes are mutually different (the exe function is at most one of them), and one function of ours whose name is
    ambiguous (several exe candidates, none identical);
  - the redirected definitions (exe address and why), by category;
  - the exe-filled bytes the custom exe needs from the exe: code (.text) and data (.rdata, .data, .tls).

The pairing is code_coverage's (build/exe/code_pairs.jsonl, code_coverage.json: python tools/custom_exe.py extract
makes them, or --refresh here runs code_coverage again); the redirect and exe-fill decisions are exefill's, made by
custom_exe.make_plan (the same plan `custom_exe.py build` links). Nothing is linked or written outside build/.

usage: python tools/link/codegate.py [--refresh] [--jobs 8]      write the current numbers, print the summary
       python tools/link/codegate.py --check                     also compare with dev/codegate-baseline.json; exit 1
                                                                 and list the newly worse items when any kind's
                                                                 identical count drops or the redirected definitions or
                                                                 the exe-filled bytes grow
       python tools/link/codegate.py --update                    raise the baseline to the current numbers (refused
                                                                 while --check would fail, unless --force)
"""

import argparse
import hashlib
import json
import sys
import time
from collections import Counter, defaultdict
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parent.parent
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(ROOT / "tools"))
BASELINE = ROOT / "dev" / "codegate-baseline.json"
OUTDIR = ROOT / "build" / "exe"
# kinds code_coverage gives our own compiler-produced code; the rest (CRT, libraries, SDK thunks) are listed too
LIBRARY_KINDS = ("CRT", "library: ", "import thunk")


def category(why):
    """The kind of thing exefill redirected, from the start of its reason."""
    if why.startswith("function ") and "which nothing supplies" in why:
        return "function calling something nothing supplies"
    if why.startswith("definition of ours"):
        return "definition that supplies no source piece"
    if why.startswith(("annotated function", "initialized global/static")):
        return " ".join(why.split(" ")[:2])
    return why.split(" ")[0]


def load_pairs(path):
    with open(path, encoding="utf-8") as f:
        return [json.loads(line) for line in f if line.strip()]


def mispairings(rows, cov):
    """{ours address: reason} for the functions of ours that differ from every exe address they are paired with and
    whose pairing is doubtful: (a) several of ours with mutually different bytes paired with one exe address, or (b) one
    of ours paired with several exe addresses, none identical."""
    by_exe, by_ours = defaultdict(set), defaultdict(set)
    ok = set()
    for r in rows:
        u, v = int(r["ours"], 16), int(r["exe"], 16)
        by_exe[v].add(u)
        by_ours[u].add(v)
        if r["status"] == "identical":
            ok.add(u)
    size = {int(r["ours"], 16): r["size"] for r in rows}
    out = {}
    for v, us in by_exe.items():
        if len(us) < 2:
            continue
        digests = {}
        for u in us:
            n = size[u]
            digests[u] = (
                hashlib.md5(cov.cmp._read(cov.cmp.ours, u, n)).hexdigest() if n else ""
            )
        if len(set(digests.values())) < 2:
            continue
        for u in us:
            if u not in ok:
                out[u] = (
                    "exe 0x%08x is paired with %d of ours whose bytes differ from each other"
                    % (v, len(us))
                )
    for u, vs in by_ours.items():
        if len(vs) > 1 and u not in ok and u not in out:
            out[u] = "ambiguous: %d exe candidates, none identical" % len(vs)
    return out


def measure(jobs, refresh):
    t0 = time.time()
    import custom_exe
    import code_coverage as C
    import linklib as L

    link_dir, out = L.LINK / "plain", OUTDIR
    out.mkdir(parents=True, exist_ok=True)
    pairs_path, cov_path, map_path = (
        out / "code_pairs.jsonl",
        out / "code_coverage.json",
        link_dir / "measure.map",
    )
    stale = (
        not pairs_path.exists()
        or not cov_path.exists()
        or (map_path.exists() and pairs_path.stat().st_mtime < map_path.stat().st_mtime)
    )
    if refresh or stale:
        print("[codegate] pairing (code_coverage)", flush=True)
        cov = C.Coverage(link_dir, out, 12, jobs)
        cov.run(link_dir, link_dir / "manifest.json")
    else:
        cov = C.Coverage(link_dir, out, 12, jobs)
    summary = json.loads((out / "code_coverage.json").read_text(encoding="utf-8"))
    rows = load_pairs(out / "code_pairs.jsonl")
    kind_of_u = {int(r["ours"], 16): r["kind"] for r in rows}
    sample_name = {int(r["ours"], 16): r["names"][0] for r in rows}
    mis = mispairings(rows, cov)

    kinds = {}
    for k, v in summary["ours_other_by_kind"].items():
        kinds[k] = dict(
            identical=v.get("identical", 0),
            differs=v.get("differs", 0),
            no_exe_address=v.get("no exe address", 0),
        )
    mis_by_kind = Counter()
    for u in mis:
        k = kind_of_u[u]
        mis_by_kind[k] += 1
        if kinds[k]["differs"]:
            kinds[k]["differs"] -= 1
    for k, n in mis_by_kind.items():
        kinds[k]["mispaired"] = n
    differs_items = {}
    ident_u = {int(r["ours"], 16) for r in rows if r["status"] == "identical"}
    for r in rows:
        u = int(r["ours"], 16)
        if r["status"] != "identical" and u not in ident_u and u not in mis:
            differs_items.setdefault(r["kind"], {})[r["names"][0]] = "%s exe %s: %s" % (
                r["ours"],
                r["exe"],
                r["detail"][:80],
            )
    print(
        "[codegate] pairing read (%d s); planning what the custom exe takes from the exe"
        % (time.time() - t0),
        flush=True,
    )

    plan, ctx, exe, facts, libs, implibs, syslibs, F, L2, M = custom_exe.make_plan(jobs)
    cov_json = plan.coverage()
    redirected = {a: w for a, w in cov_json["redirected"].items()}
    sec = cov_json["sections"]
    exe_filled = dict(
        code_needed=sec[".text"].get("exe-filled (needed)", 0),
        code_not_needed=sec[".text"].get(
            "exe-filled (not needed: nothing refers to it)", 0
        ),
        data_needed=sum(
            sec[s].get("exe-filled (needed)", 0) for s in sec if s != ".text"
        ),
        data_not_needed=sum(
            sec[s].get("exe-filled (not needed: nothing refers to it)", 0)
            for s in sec
            if s != ".text"
        ),
        code_source=sec[".text"].get("source", 0),
        code_total=sec[".text"].get("total", 0),
    )
    cur = dict(
        kinds=dict(sorted(kinds.items())),
        mispaired_count=len(mis),
        redirected_count=len(redirected),
        redirected_by_category=dict(
            sorted(Counter(category(w) for w in redirected.values()).items())
        ),
        redirected={a: w[:110] for a, w in redirected.items()},
        exe_filled_bytes=exe_filled,
        functions=cov_json["functions"],
    )
    detail = dict(
        mispaired={
            "0x%08x" % u: dict(kind=kind_of_u[u], name=sample_name[u][:120], why=w)
            for u, w in sorted(mis.items())
        },
        differs={k: v for k, v in sorted(differs_items.items())},
    )
    (out / "codegate.json").write_text(
        json.dumps(dict(cur, seconds=round(time.time() - t0)), indent=1),
        encoding="utf-8",
    )
    (out / "codegate-lists.json").write_text(
        json.dumps(detail, indent=1), encoding="utf-8"
    )
    return cur, detail, time.time() - t0


def summarize(cur):
    print(
        "compiler-produced code of ours, by kind (identical / differs / mispaired / no exe address):"
    )
    tot = Counter()
    for k, v in cur["kinds"].items():
        print(
            "  %-52s %6d %6d %6d %6d"
            % (
                k,
                v["identical"],
                v["differs"],
                v.get("mispaired", 0),
                v["no_exe_address"],
            )
        )
        for f in ("identical", "differs", "no_exe_address"):
            tot[f] += v[f]
        tot["mispaired"] += v.get("mispaired", 0)
    print(
        "  %-52s %6d %6d %6d %6d"
        % (
            "total",
            tot["identical"],
            tot["differs"],
            tot["mispaired"],
            tot["no_exe_address"],
        )
    )
    print(
        "redirected definitions (exe copy used): %d %s"
        % (cur["redirected_count"], cur["redirected_by_category"])
    )
    e = cur["exe_filled_bytes"]
    print(
        "exe-filled bytes needed: code %d, data %d (not needed: code %d, data %d); .text from source %d of %d"
        % (
            e["code_needed"],
            e["data_needed"],
            e["code_not_needed"],
            e["data_not_needed"],
            e["code_source"],
            e["code_total"],
        )
    )


def check(cur, base, detail):
    """Lines describing what got worse versus the baseline."""
    bad = []
    for k, b in base["kinds"].items():
        c = cur["kinds"].get(k, dict(identical=0))
        if c["identical"] < b["identical"]:
            bad.append(
                "%s: identical %d -> %d (-%d)"
                % (k, b["identical"], c["identical"], b["identical"] - c["identical"])
            )
            for n, d in list(detail["differs"].get(k, {}).items())[:15]:
                bad.append("    now differs: %s  [%s]" % (n[:100], d))
    new = [a for a in cur["redirected"] if a not in base["redirected"]]
    if new or cur["redirected_count"] > base["redirected_count"]:
        bad.append(
            "redirected definitions: %d -> %d"
            % (base["redirected_count"], cur["redirected_count"])
        )
        bad += [
            "    newly redirected %s: %s" % (a, cur["redirected"][a])
            for a in sorted(new)[:40]
        ]
    for f in ("code_needed", "data_needed"):
        if cur["exe_filled_bytes"][f] > base["exe_filled_bytes"][f]:
            bad.append(
                "exe-filled %s bytes: %d -> %d (+%d)"
                % (
                    f.split("_")[0],
                    base["exe_filled_bytes"][f],
                    cur["exe_filled_bytes"][f],
                    cur["exe_filled_bytes"][f] - base["exe_filled_bytes"][f],
                )
            )
    return bad


def main():
    ap = argparse.ArgumentParser(
        description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter
    )
    ap.add_argument(
        "--check",
        action="store_true",
        help="fail (exit 1) when anything got worse than the baseline",
    )
    ap.add_argument(
        "--update",
        action="store_true",
        help="write the baseline from the current numbers",
    )
    ap.add_argument(
        "--force",
        action="store_true",
        help="with --update: write even when --check would fail",
    )
    ap.add_argument(
        "--refresh",
        action="store_true",
        help="run code_coverage again first (else its last output is read)",
    )
    ap.add_argument("--jobs", type=int, default=8)
    a = ap.parse_args()
    cur, detail, secs = measure(a.jobs, a.refresh)
    summarize(cur)
    print("(%d s; build/exe/codegate.json, codegate-lists.json)" % secs)
    base = (
        json.loads(BASELINE.read_text(encoding="utf-8")) if BASELINE.exists() else None
    )
    bad = check(cur, base, detail) if base else []
    if a.check:
        if not base:
            raise SystemExit("codegate: no baseline (%s); run --update" % BASELINE)
        if bad:
            print("codegate: WORSE than the baseline:")
            print("\n".join("  " + b for b in bad))
            sys.exit(1)
        print("codegate: ok (nothing worse than the baseline)")
    if a.update:
        if bad and not a.force:
            print("codegate: not updating, the numbers are worse than the baseline:")
            print("\n".join("  " + b for b in bad))
            sys.exit(1)
        BASELINE.write_text(
            json.dumps(cur, indent=1, sort_keys=True) + "\n", encoding="utf-8"
        )
        print("codegate: baseline written to %s" % BASELINE)


if __name__ == "__main__":
    main()
