"""A group of shared headers onto the real string types together with their includers, one header at a time.

For each header (smallest reach first): rewrite it with destandin (variants ec, then std); measure every unit it reaches
(transitively); every unit that got worse is then given the per-file treatment of apply.py (its own stand-in string
replaced by each variant, the compiler-error fixes, or the file unchanged with the error fixes only), kept only when
no function is worse than the baseline. The header change stays only if, after that, every unit it reaches is no worse
than the baseline; otherwise the header and every file changed for it are restored. One log row a header.

usage: python tools/bighdr/group_pass.py <headers.txt> <baseline.jsonl> <log.jsonl> [threads]
"""

import json
import re
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path.insert(0, str(Path(__file__).parent))
import apply  # noqa: E402
import destandin  # noqa: E402
import fixes  # noqa: E402
from group_units import includer_index, reach  # noqa: E402
from measure import check  # noqa: E402

ROOT = Path(__file__).resolve().parents[2]


RENAME = re.compile(
    r"^[ \t]*#[ \t]*define[ \t]+([A-Za-z]\w*)[ \t]+([A-Za-z_]\w*)[ \t]*\r?\n", re.M
)
KEEP_MACROS = ("WIN32", "NOMINMAX", "STRICT", "DAO_")


def unwrap(text):
    """Remove the file's rename macros (`#define Command PoolCommand` ... `#undef Command`): the isolation stand-in
    headers needed from each other. Only identifier-to-identifier defines whose name is later #undef'd, or that name a
    type the headers define (std, wstring, vector, ECString, ECBase...), are removed; others stay."""
    names = set()
    for m in RENAME.finditer(text):
        a = m.group(1)
        if a.startswith(KEEP_MACROS) or a.startswith("_") or a.isupper():
            continue
        names.add(a)
    if not names:
        return None
    t = RENAME.sub(lambda m: "" if m.group(1) in names else m.group(0), text)
    t = re.sub(
        r"^[ \t]*#[ \t]*undef[ \t]+(%s)[ \t]*\r?\n"
        % "|".join(map(re.escape, sorted(names))),
        "",
        t,
        flags=re.M,
    )
    return t


def try_text(f, p, new, base):
    p.write_bytes(new.encode("utf-8", "surrogateescape"))
    res = check(str(ROOT), f)
    for _ in range(5):
        if res["ok"]:
            break
        fixed, what = fixes.fix_errors(new, res.get("error", []))
        if fixed is None:
            break
        new = fixed
        p.write_bytes(new.encode("utf-8", "surrogateescape"))
        res = check(str(ROOT), f)
    return res, new


def fix_file(f, base):
    """The file's own stand-ins replaced (apply.run's variants); else the file as is with its compile errors fixed;
    else its rename macros removed (alone, then with each stand-in variant), each with the compile-error fixes."""
    row = apply.run(f, base, False)
    if row["chosen"]:
        return row
    p = ROOT / f
    orig = p.read_bytes()
    text = orig.decode("utf-8", "surrogateescape")
    attempts = [("asis", text)]
    u = unwrap(text)
    if u is not None:
        attempts.append(("unwrap", u))
        for v in ("ec", "std", "pool"):
            d, _ = destandin.transform(u, v)
            if d is not None:
                attempts.append(("unwrap+" + v, d))
    last = None
    for name, t in attempts:
        res, new = try_text(f, p, t, base)
        last = res
        if apply.no_worse(res, base):
            return {
                "file": f,
                "chosen": name + ("+fixes" if new != t else ""),
                "result": res,
            }
    p.write_bytes(orig)
    return {"file": f, "chosen": None, "error": (last or {}).get("error", [])[:3]}


def one_header(h, base, threads):
    hp = ROOT / h
    horig = hp.read_bytes()
    htext = horig.decode("utf-8", "surrogateescape")
    units = sorted(reach([h], includer_index()))
    log = {"header": h, "units": len(units), "tried": []}
    for variant in ("ec", "std"):
        new, note = destandin.transform(htext, variant)
        if new is None:
            log["tried"].append({"variant": variant, "skip": note})
            continue
        hp.write_bytes(new.encode("utf-8", "surrogateescape"))
        with ThreadPoolExecutor(threads) as ex:
            res = dict(
                zip(units, ex.map(lambda u: check(str(ROOT), u), units), strict=True)
            )
        worse = [u for u in units if not apply.no_worse(res[u], base.get(u))]
        saved = {u: (ROOT / u).read_bytes() for u in worse}
        with ThreadPoolExecutor(threads) as ex:
            fixed = list(ex.map(lambda u: fix_file(u, base.get(u)), worse))
        still = [r["file"] for r in fixed if not r["chosen"]]
        entry = {
            "variant": variant,
            "note": note,
            "worse_before_fixing": len(worse),
            "still_worse": len(still),
            "fixed": {r["file"]: r["chosen"] for r in fixed if r["chosen"]},
            "examples": [
                {"file": r["file"], "error": r.get("error")}
                for r in fixed
                if not r["chosen"]
            ][:6],
        }
        log["tried"].append(entry)
        if not still:
            log["kept"] = variant
            return log
        for u, b in saved.items():
            (ROOT / u).write_bytes(b)
        hp.write_bytes(horig)
    log["kept"] = None
    return log


def main():
    args = [a for a in sys.argv[1:] if not a.startswith("--")]
    headers = [line.strip() for line in open(args[0], encoding="utf-8") if line.strip()]
    base = {}
    for line in open(args[1], encoding="utf-8"):
        r = json.loads(line)
        base[r["file"]] = r
    threads = int(args[3]) if len(args) > 3 else 16
    idx = includer_index()
    headers.sort(key=lambda h: len(reach([h], idx)))
    with open(args[2], "a", encoding="utf-8") as fo:
        for h in headers:
            row = one_header(h, base, threads)
            fo.write(json.dumps(row) + "\n")
            fo.flush()
            t = row["tried"][-1] if row["tried"] else {}
            print(
                "%-45s units %4d  kept %-5s  %s"
                % (
                    h,
                    row["units"],
                    row.get("kept"),
                    {
                        k: t.get(k)
                        for k in ("worse_before_fixing", "still_worse", "skip")
                    },
                ),
                flush=True,
            )


if __name__ == "__main__":
    main()
