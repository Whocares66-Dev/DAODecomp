"""Stage 1b, step 4: shared headers that carry a stand-in std::wstring, one header at a time, smallest reach first.

For each header: its includer units (directly or through other include/ headers) are listed; the header is rewritten
by destandin (variants std, ec), the includer units are measured, and the header change is kept only when no function
in any includer is worse than the baseline (no MATCH lost, no score worse). Includers are not edited here: a header
whose includers need their own changes stays, with the measured reason.
usage: python tools/bighdr/hdr_pass.py <headers.txt> <baseline.jsonl> <log.jsonl> [threads] [--dry]
"""

import json
import re
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path.insert(0, str(Path(__file__).parent))
import destandin  # noqa: E402
from measure import check  # noqa: E402

ROOT = Path(__file__).resolve().parents[2]
INC = re.compile(r'^\s*#\s*include\s*[<"]([^>"]+)[>"]', re.M)


def includer_units(target):
    headers = {
        p.relative_to(ROOT).as_posix(): p for p in (ROOT / "include").rglob("*.h*")
    }
    deps = {
        n: INC.findall(p.read_text(encoding="utf-8", errors="replace"))
        for n, p in headers.items()
    }
    reach = {target}

    def hits(d):
        d = d.replace("\\", "/")
        return any(r == "include/" + d or r.endswith("/" + d) for r in reach)

    changed = True
    while changed:
        changed = False
        for n, ds in deps.items():
            if n not in reach and any(hits(d) for d in ds):
                reach.add(n)
                changed = True
    return [
        p.relative_to(ROOT).as_posix()
        for p in sorted((ROOT / "src").rglob("*.cpp"))
        if any(
            hits(d)
            for d in INC.findall(p.read_text(encoding="utf-8", errors="replace"))
        )
    ]


def worse(res, base):
    if base is None:
        return []
    if not res["ok"]:
        return ["no longer compiles" if base.get("ok") else None]
    a = {f["address"]: f for f in res["functions"]}
    out = []
    for bf in base.get("functions", []):
        af = a.get(bf["address"])
        if af is None:
            out.append(bf["address"] + " gone")
        elif bf["match"] and not af["match"]:
            out.append(bf["address"] + " MATCH lost")
        elif (af["score"] or 0) > (bf["score"] or 0):
            out.append("%s score %s -> %s" % (bf["address"], bf["score"], af["score"]))
    return [w for w in out if w]


def main():
    args = [a for a in sys.argv[1:] if not a.startswith("--")]
    headers = [line.strip() for line in open(args[0], encoding="utf-8") if line.strip()]
    base = {}
    for line in open(args[1], encoding="utf-8"):
        r = json.loads(line)
        base[r["file"]] = r
    threads = int(args[3]) if len(args) > 3 else 16
    dry = "--dry" in sys.argv
    with open(args[2], "w", encoding="utf-8") as log:
        for h in headers:
            p = ROOT / h
            orig = p.read_bytes()
            text = orig.decode("utf-8", "surrogateescape")
            units = includer_units(h)
            row = {"header": h, "units": len(units), "tried": [], "kept": None}
            for v in ("std", "ec"):
                new, note = destandin.transform(text, v)
                if new is None:
                    row["tried"].append({"variant": v, "skip": note})
                    continue
                p.write_bytes(new.encode("utf-8", "surrogateescape"))
                with ThreadPoolExecutor(threads) as ex:
                    results = list(ex.map(lambda f: check(str(ROOT), f), units))
                bad, gained = [], 0
                for f, res in zip(units, results, strict=True):
                    w = worse(res, base.get(f))
                    if w:
                        bad.append(
                            {
                                "file": f,
                                "worse": w[:3],
                                "error": res.get("error", [])[:2],
                            }
                        )
                    elif res["ok"] and base.get(f):
                        gained += sum(x["match"] for x in res["functions"]) - sum(
                            x["match"] for x in base[f]["functions"]
                        )
                row["tried"].append(
                    {
                        "variant": v,
                        "note": note,
                        "worse_files": len(bad),
                        "gained": gained,
                        "examples": bad[:5],
                    }
                )
                if not bad:
                    row["kept"] = v
                    break
            if row["kept"] is None or dry:
                p.write_bytes(orig)
            log.write(json.dumps(row) + "\n")
            log.flush()
            t = row["tried"][-1]
            print(
                "%-50s units %4d  %s"
                % (
                    h,
                    len(units),
                    ("KEPT %s, gained %d" % (row["kept"], t["gained"]))
                    if row["kept"]
                    else "kept as is: "
                    + "; ".join(
                        "%s %s"
                        % (
                            x["variant"],
                            x.get("skip") or ("%d files worse" % x["worse_files"]),
                        )
                        for x in row["tried"]
                    ),
                ),
                flush=True,
            )


if __name__ == "__main__":
    main()
