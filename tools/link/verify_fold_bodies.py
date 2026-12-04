"""Check the trivial bodies that were written for names the exe folds into a shared stub.

Each such definition carries a comment naming the folded exe address, e.g.
    // the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
    // folded in the exe with Stub::GetDword_0x4 (0x006EF100)
    // Read: the exe folds this body with ... (0x006092D0)
For every source file changed since <base>, this tool copies the file to build/tmp/fold_check/, puts a
`// FUNCTION: 0x<address>` line above each such definition, runs tools/daocheck.py on the copy and reports which of
those definitions compile to the exe's bytes at that address. Nothing in src/ is changed (the real file already
carries an annotation for the address, if any, and one address must not be annotated twice).

usage: python tools/link/verify_fold_bodies.py <base-commit> [--jobs 4]
Writes build/tmp/fold_check/result.json and prints the definitions whose bytes differ.
"""

import argparse
import json
import os
import re
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent.parent
OUT = ROOT / "build" / "tmp" / "fold_check"
MARK = re.compile(
    r"^(// (?:the exe folds this trivial body with|Read: the exe folds this body with|folded in the exe "
    r"with|the exe shares this body)[^\r\n]*?\(?0x([0-9A-Fa-f]{8})\)?[^\r\n]*)(\r?\n)",
    re.M,
)
FUNC = re.compile(r"// FUNCTION: 0x([0-9A-Fa-f]{8})")


def check(rel, jobs_flag=0):
    src = ROOT / rel
    if not src.exists() or "ThirdParty" in rel:
        return rel, 0, []
    text = src.read_text(encoding="utf-8", errors="replace")
    count = [0]

    def put(m):
        count[0] += 1
        return (
            m.group(1)
            + m.group(3)
            + "// FUNCTION: 0x%s" % m.group(2).upper()
            + m.group(3)
        )

    new = MARK.sub(put, text)
    if not count[0]:
        return rel, 0, []
    OUT.mkdir(parents=True, exist_ok=True)
    scratch = OUT / rel.replace("/", "__")
    scratch.write_text(new, encoding="utf-8", newline="")
    run = subprocess.run(
        [sys.executable, str(ROOT / "tools" / "daocheck.py"), str(scratch), "--json"],
        cwd=ROOT,
        capture_output=True,
        text=True,
        creationflags=0x08004000 if os.name == "nt" else 0,
        check=False,
    )
    try:
        results = json.loads(run.stdout)
    except ValueError:
        return rel, count[0], [dict(file=rel, name="(does not compile)", address="-")]
    mine = {a.lower() for a in FUNC.findall(new)} - {
        a.lower() for a in FUNC.findall(text)
    }
    bad = [
        dict(
            file=rel,
            name=r["name"],
            address=r["address"],
            byte_diffs=r.get("byte_diffs"),
        )
        for r in results
        if r["address"][2:].lower() in mine and not r["match"]
    ]
    return rel, count[0], bad


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("base")
    ap.add_argument("--jobs", type=int, default=4)
    args = ap.parse_args()
    files = subprocess.run(
        ["git", "diff", "--name-only", args.base, "HEAD", "--", "src"],
        cwd=ROOT,
        capture_output=True,
        text=True,
        check=False,
    ).stdout.split()
    total, bad = 0, []
    with ThreadPoolExecutor(args.jobs) as ex:
        for _rel, n, b in ex.map(check, files):
            total += n
            bad += b
    OUT.mkdir(parents=True, exist_ok=True)
    (OUT / "result.json").write_text(
        json.dumps(dict(definitions=total, differ=bad), indent=1)
    )
    print(
        "%d folded-body definitions in %d changed files, %d differ from the exe"
        % (total, len(files), len(bad))
    )
    for b in bad:
        print("  %s  %s  %s" % (b["address"], b["name"], b["file"]))


if __name__ == "__main__":
    main()
