"""Before/after check of a candidate branch against master over the whole reach of what it changes.
usage: python reach_compare.py <after-tree> <before-tree> [jobs] [--split-standins] [--allow-flaky FILE] [--out-standins FILE]
Reach = every src file the candidate changes + every src file including (transitively) a header it changes.
Prints LOST <addr> <file> for each function matched before and not after, then a summary; exit 1 if anything is lost.

With --split-standins:
  - LOST_CLEAN   regressed function in a clean (stand-in-free) unit -> fails gate (exit 1)
  - LOST_STANDIN regressed function in a legacy unit with local stand-ins (`namespace std`, `#define std/wstring`,
                 or local copies of real classes) -> reported as adoption debt, does not fail gate
  - LOST_FLAKY   known VC8 declaration-count-sensitive function (from --allow-flaky, default dev/decl-count-flaky.txt)
                 -> reported as advisory, does not fail gate"""

import argparse
import json
import os
import re
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

_HT = os.environ.get(
    "DAO_HEADERTOOLS",
    os.path.dirname(os.path.abspath(globals().get("__file__") or "tools/x.py")),
)

sys.path.insert(0, _HT)
from header_spans import reverse_closure  # noqa: E402
from workgraph import _strip_decl_only_std  # noqa: E402

NS_STD_RE = re.compile(r"\bnamespace\s+std\b")
DEF_STD_RE = re.compile(
    r"^\s*#\s*define\s+(?:std|wstring|string|vector|list|map|pair)\b", re.M
)
LEGACY_INC_RE = re.compile(r'#\s*include\s*"[^"]*Legacy/', re.I)


def load_flaky(path):
    addrs = set()
    if not path or not Path(path).is_file():
        return addrs
    for line in Path(path).read_text(encoding="utf-8", errors="replace").splitlines():
        cleaned = line.split("#", 1)[0].strip()
        if not cleaned:
            continue
        m = re.match(r"(0x[0-9a-fA-F]+)", cleaned)
        if m:
            addrs.add("0x%08x" % int(m.group(1), 16))
    return addrs


def is_standin_unit(tree, rel_file, standin_fn=None):
    """True if the source file contains local stand-ins (namespace std, #define std/wstring, Legacy include, or own class copies)."""
    p = tree / rel_file
    if not p.is_file():
        return False
    text = p.read_text(encoding="utf-8", errors="replace")
    # a `namespace std` block of only template<> declarations or noinline explicit instantiations is the accepted
    # form (lint.py, workgraph.py), not a stand-in: losses in such a unit are clean losses
    clean = re.sub(r"//[^\n]*|/\*.*?\*/", "", _strip_decl_only_std(text), flags=re.S)
    if (
        NS_STD_RE.search(clean)
        or DEF_STD_RE.search(clean)
        or LEGACY_INC_RE.search(clean)
    ):
        return True
    if standin_fn is not None and standin_fn(text):
        return True
    return False


def main():
    ap = argparse.ArgumentParser(
        description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter
    )
    ap.add_argument("after", help="candidate tree")
    ap.add_argument("before", help="base tree checked out at base commit")
    ap.add_argument("jobs", nargs="?", type=int, default=12)
    ap.add_argument(
        "--split-standins",
        action="store_true",
        help="classify losses into clean vs legacy stand-in debt vs known flaky",
    )
    ap.add_argument(
        "--allow-flaky",
        default=None,
        help="path to declaration-count flaky list (defaults to dev/decl-count-flaky.txt when --split-standins)",
    )
    ap.add_argument(
        "--out-standins",
        default=None,
        help="write broken stand-in (addr, file) rows to this TSV for adoption requeue",
    )
    ap.add_argument(
        "--headers",
        nargs="*",
        default=None,
        help="explicit changed headers (relative to repo root) instead of git diff against before",
    )
    args = ap.parse_args()

    after, before = Path(args.after).resolve(), Path(args.before).resolve()
    jobs = args.jobs
    if args.headers:
        changed = [h.replace("\\", "/") for h in args.headers]
    else:
        base = subprocess.run(
            ["git", "rev-parse", "HEAD"],
            cwd=before,
            capture_output=True,
            text=True,
            check=False,
        ).stdout.strip()
        changed = subprocess.run(
            ["git", "diff", "--name-only", base, "HEAD"],
            cwd=after,
            capture_output=True,
            text=True,
            check=False,
        ).stdout.split()
        dirty = subprocess.run(
            ["git", "diff", "--name-only"],
            cwd=after,
            capture_output=True,
            text=True,
            check=False,
        ).stdout.split()
        changed = sorted(set(changed) | set(dirty))

    files = sorted(
        {
            f
            for f in changed
            if f.startswith("src/") and f.endswith(".cpp") and (after / f).exists()
        }
        | reverse_closure(after, [f for f in changed if f.startswith("include/")])
    )

    flaky_path = args.allow_flaky
    if flaky_path is None and args.split_standins:
        cand = after / "dev" / "decl-count-flaky.txt"
        if cand.is_file():
            flaky_path = str(cand)
    flaky = load_flaky(flaky_path)

    standin_fn = None
    if args.split_standins:
        import header_spans
        import daodb

        defined = set()
        for p in (after / "include").rglob("*.h"):
            defined.update(
                n
                for n, _, _ in header_spans.class_spans(
                    p.read_text(encoding="utf-8", errors="replace")
                )
            )
        owners = set()
        for t in daodb.table().values():
            n = t.get("name") or ""
            if t.get("kind") == "function" and "::" in n:
                owners.add(
                    daodb.strip_templates(re.sub(r"\(.*", "", n)).rsplit("::", 1)[0]
                )

        def _has_standins(text):
            code = header_spans.classdb.strip(text)
            for name, start, _ in header_spans.class_spans(text):
                if re.search(r"\)\s*(?:const\s*)?\{[^{}]*$", code[:start][-400:]):
                    continue
                if name in defined or name in owners:
                    return True
            return False

        standin_fn = _has_standins

    def ck(tree, f):
        if not (tree / f).exists():
            return None
        r = subprocess.run(
            [sys.executable, "tools/daocheck.py", f, "--json"],
            cwd=tree,
            capture_output=True,
            text=True,
            errors="replace",
            creationflags=0x08000000 | 0x00004000,
            check=False,
        )
        try:
            return {
                x["address"].lower()
                for x in json.loads(r.stdout[r.stdout.index("[") :])
                if x.get("match")
            }
        except ValueError:
            return set()

    with ThreadPoolExecutor(jobs) as ex:
        b = dict(zip(files, ex.map(lambda f: ck(before, f), files), strict=True))
        a = dict(zip(files, ex.map(lambda f: ck(after, f), files), strict=True))

    lost_clean = lost_standin = lost_flaky = gained = 0
    standin_rows = []
    for f in files:
        bb, aa = b[f] or set(), a[f] or set()
        diff_lost = sorted(bb - aa)
        if diff_lost:
            st = (
                is_standin_unit(before, f, standin_fn) if args.split_standins else False
            )
            for x in diff_lost:
                if args.split_standins:
                    if x in flaky:
                        print("LOST_FLAKY", x, f)
                        lost_flaky += 1
                    elif st:
                        print("LOST_STANDIN", x, f)
                        lost_standin += 1
                        standin_rows.append((x, f))
                    else:
                        print("LOST_CLEAN", x, f)
                        lost_clean += 1
                else:
                    print("LOST", x, f)
                    lost_clean += 1
        gained += len(aa - bb)

    if args.out_standins and standin_rows:
        Path(args.out_standins).write_text(
            "address\tfile\n" + "\n".join("%s\t%s" % r for r in standin_rows) + "\n",
            encoding="utf-8",
        )

    if args.split_standins:
        print(
            "reach %d files: lost_clean %d, lost_standin %d, lost_flaky %d, gained %d"
            % (len(files), lost_clean, lost_standin, lost_flaky, gained)
        )
    else:
        print("reach %d files: lost %d, gained %d" % (len(files), lost_clean, gained))
    sys.exit(1 if lost_clean else 0)


if __name__ == "__main__":
    main()
