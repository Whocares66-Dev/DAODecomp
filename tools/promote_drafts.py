"""Promote tools/gen_headers.py's verified drafts into include/ in one pass.

usage: python tools/promote_drafts.py [--dry-run] [--allow-conflicts] [-j N]

Takes build/genhdr/summary.tsv (run `python tools/gen_headers.py --all` first) and, for every drafted class that
  - the address library knows (a function or data row is qualified by the class),
  - has no class definition in include/ yet,
  - compiles alone with every offset check passing, and its size check passing (or no size known),
  - has no unresolved member conflict (unless --allow-conflicts),
copies the draft to include/<Ns>/<Class>.h, then compiles every promoted header alone in the final tree and drops any
that fails. A promoted header changes no existing file's bytes: nothing includes it until tools/absorb_file.py moves a
file onto it, and that tool keeps a file only if every function that matched still matches."""

import argparse
import csv
import os
import re
import shutil
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

REPO = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(REPO / "tools"))
LIB = (
    Path(os.environ.get("DAO_ADDRLIB", r"C:\project\DAOAddressLibrary"))
    / "data"
    / "addresses.csv"
)
CLASSDEF = re.compile(
    r"^\s*(?:template\s*<[^>]*>\s*)?(?:class|struct|union)\s+(?:__declspec\([^)]*\)\s*)?([A-Za-z_]\w*)\s*(?:final\s*)?(?::[^;{]*)?\{",
    re.M,
)


def library_scopes():
    scopes = set()
    for r in csv.reader(open(LIB, encoding="utf-8", errors="replace")):
        if len(r) > 2 and "::" in r[2]:
            parts = re.sub(r"<[^<>]*>", "", r[2]).split("::")
            for k in range(1, len(parts)):
                scopes.add("::".join(parts[:k]))
    return scopes


def defined_in_include():
    names = set()
    for dp, _, fs in os.walk(REPO / "include"):
        for f in fs:
            if f.endswith((".h", ".inl")):
                names.update(
                    CLASSDEF.findall(
                        open(
                            os.path.join(dp, f), encoding="utf-8", errors="replace"
                        ).read()
                    )
                )
    return names


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--dry-run", action="store_true")
    ap.add_argument("--allow-conflicts", action="store_true")
    ap.add_argument("-j", type=int, default=8)
    a = ap.parse_args()
    import gen_headers

    rows = list(
        csv.DictReader(
            open(REPO / "build" / "genhdr" / "summary.tsv", encoding="utf-8"),
            delimiter="\t",
        )
    )
    scopes, have = library_scopes(), defined_in_include()
    picked, why = [], {}
    for r in rows:
        cls = r["cls"]
        bare = cls.split("::")[-1]
        if cls not in scopes:
            why[cls] = "not a library class"
        elif bare in have:
            why[cls] = "already has a header"
        elif r["compiles"] != "True" or r["offsets_verified"] != "True":
            why[cls] = "draft does not compile or offsets unverified"
        elif r["size_verified"] != "True" and r["size"] not in ("", "None", "?"):
            why[cls] = "size check failed"
        elif not a.allow_conflicts and r["conflicts"] not in ("0", "", "[]"):
            why[cls] = "unresolved conflicts"
        else:
            src = REPO / r["path"].replace("\\", "/")
            dst = REPO / "include" / src.relative_to(REPO / "build" / "genhdr")
            if dst.exists():
                why[cls] = "path taken: " + str(dst.relative_to(REPO))
            else:
                picked.append((cls, src, dst))
    print("candidates %d; promoting %d" % (len(rows), len(picked)))
    for k in sorted(set(why.values())):
        print("  skipped %4d  %s" % (sum(1 for v in why.values() if v == k), k))
    if a.dry_run:
        return
    for _cls, src, dst in picked:
        dst.parent.mkdir(parents=True, exist_ok=True)
        shutil.copyfile(src, dst)
    work = REPO / "build" / "promote-work"
    work.mkdir(parents=True, exist_ok=True)

    def check(item):
        cls, src, dst = item
        w = work / cls.replace("::", "_")
        w.mkdir(exist_ok=True)
        rc, out = gen_headers.compile_draft(dst, w)
        return item, rc == 0, out

    with ThreadPoolExecutor(a.j) as ex:
        res = list(ex.map(check, picked))
    ok = [i for i, good, _ in res if good]
    for (cls, _src, dst), good, out in res:
        if not good:
            dst.unlink()
            print(
                "dropped %s: %s" % (cls, (out.strip().splitlines() or ["?"])[-1][:120])
            )
    print("promoted %d headers" % len(ok))
    for cls, _src, dst in ok:
        print("  %s -> %s" % (cls, dst.relative_to(REPO).as_posix()))


if __name__ == "__main__":
    main()
