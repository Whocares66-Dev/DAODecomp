"""Smoke test for a worker machine: run daocheck on a fixed sample of src/ and write each file's full verdict.

    python tools/cloud/smoke.py --n 300 --out build/out/smoke-<machine>.json
    python tools/cloud/smoke.py --compare build/out/smoke-local.json build/out/smoke-vm.json

The sample is the same on every machine (chosen by a hash of each file's path, spread over subsystems), so two
machines' outputs compare file by file: every verdict, score and differing byte count must agree, or the machine's
compiler is not to be trusted.
"""

import argparse
import hashlib
import json
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

REPO = Path(__file__).resolve().parents[2]


def sample(n, rev=None):
    """n files of src/, spread over subsystems. With rev, only files of that commit whose contents are unchanged in
    the working tree, so a machine holding that commit checks the same files with the same contents."""
    if rev:
        out = subprocess.run(
            ["git", "diff", "--name-only", rev, "--", "src"],
            cwd=REPO,
            capture_output=True,
            text=True,
            check=False,
        ).stdout
        changed = set(out.split())
        listed = subprocess.run(
            ["git", "ls-tree", "-r", "--name-only", rev, "--", "src"],
            cwd=REPO,
            capture_output=True,
            text=True,
            check=False,
        ).stdout
        files = sorted(
            f
            for f in listed.split()
            if f.endswith(".cpp") and f not in changed and (REPO / f).exists()
        )
    else:
        files = sorted(
            p.relative_to(REPO).as_posix() for p in (REPO / "src").rglob("*.cpp")
        )
    ranked = sorted(files, key=lambda f: hashlib.sha256(f.encode()).hexdigest())
    by_dir = {}
    for f in ranked:
        by_dir.setdefault(f.split("/")[1], []).append(f)
    out, i = [], 0
    while len(out) < n and any(by_dir.values()):  # round-robin over subsystems
        for d in sorted(by_dir):
            if by_dir[d] and len(out) < n:
                out.append(by_dir[d].pop(0))
        i += 1
    return out


def check(rel):
    r = subprocess.run(
        [sys.executable, str(REPO / "tools" / "daocheck.py"), rel, "--json"],
        cwd=REPO,
        capture_output=True,
        text=True,
        encoding="utf-8",
        errors="replace",
        timeout=600,
        check=False,
    )
    try:
        return rel, dict(
            sha=hashlib.sha256(
                (REPO / rel).read_bytes().replace(b"\r\n", b"\n")
            ).hexdigest(),
            verdict=json.loads(r.stdout),
        )
    except ValueError:
        return rel, {"error": (r.stdout + r.stderr)[-500:]}


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--n", type=int, default=300)
    ap.add_argument("--jobs", type=int, default=8)
    ap.add_argument("--out")
    ap.add_argument("--compare", nargs=2)
    ap.add_argument(
        "--like", help="check exactly the files of another machine's output"
    )
    ap.add_argument(
        "--rev",
        help="sample only files unchanged since this commit (the other machine holds it)",
    )
    a = ap.parse_args()
    if a.compare:
        x, y = (json.loads(Path(p).read_text(encoding="utf-8")) for p in a.compare)
        both = [f for f in x if f in y and x[f].get("sha") == y[f].get("sha")]
        same = [f for f in both if x[f] == y[f]]
        diff = [f for f in both if x[f] != y[f]]
        print(
            "%d files with the same contents on both; %d verdicts identical, %d differ"
            % (len(both), len(same), len(diff))
        )
        for f in diff[:20]:
            print("  DIFFERS", f)
        return 1 if diff else 0
    files = (
        sorted(json.loads(Path(a.like).read_text(encoding="utf-8")))
        if a.like
        else sample(a.n, a.rev)
    )
    with ThreadPoolExecutor(a.jobs) as ex:
        res = dict(ex.map(check, files))
    Path(a.out).parent.mkdir(parents=True, exist_ok=True)
    Path(a.out).write_text(json.dumps(res, indent=0, sort_keys=True), encoding="utf-8")
    ok = sum(1 for v in res.values() if "verdict" in v)
    print("%d files checked (%d without errors) -> %s" % (len(res), ok, a.out))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
