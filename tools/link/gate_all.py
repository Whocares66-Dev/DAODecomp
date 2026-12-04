"""Every gate in one command, run from a worktree root. Agents run this before reporting done or asking for a merge,
after merging the latest claude/other-exe-integ, so problems show up on their branch, not at merge time.

usage: python tools/link/gate_all.py [--jobs 4] [--skip custom_exe,...]
Exit 0 only if every gate passes. One line per gate; logs in build/gates/<gate>.log.
"""

import argparse
import subprocess
import sys
import time
from pathlib import Path

NO_WINDOW_LOW = 0x08000000 | 0x00004000
GATES = [  # name, command (run from the worktree root).
    # build_objs + measure_link come first so lint (standin_kinds fake overload) and name_splits read fresh
    # measurements rather than stale/absent ones; extract reuses the just-built plain link instead of running it twice;
    # codegate and layoutgate read that extract, so they come after it.
    ("build_objs", ["tools/link/build_objs.py", "--set", "plain", "--jobs", "{jobs}"]),
    (
        "measure_link",
        ["tools/link/measure_link.py", "plain", "--jobs", "{jobs}", "--strict"],
    ),
    ("lint", ["tools/lint.py", "--strict"]),
    ("name_splits", ["tools/link/name_splits.py", "--check"]),
    ("extract", ["tools/custom_exe.py", "extract", "--jobs", "{jobs}"]),
    ("custom_exe", ["tools/custom_exe.py", "build", "--jobs", "{jobs}"]),
    ("codegate", ["tools/link/codegate.py", "--check"]),
    ("layoutgate", ["tools/link/layoutgate.py", "--check"]),
    # the final link is not unresolved-free yet (code still exe-filled), so it is reported, not gated with --strict
    (
        "final_link",
        [
            "tools/link/final_link.py",
            "--force",
            "--no-post",
            "--order",
            "tu_map+comdat",
        ],
    ),
]


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--jobs", default="4")
    ap.add_argument("--skip", default="")
    a = ap.parse_args()
    root = Path.cwd()
    out = root / "build" / "gates"
    out.mkdir(parents=True, exist_ok=True)
    skip = set(filter(None, a.skip.split(",")))
    failed = []
    for name, cmd in GATES:
        if name in skip:
            print("%-13s SKIPPED (asked)" % name, flush=True)
            continue
        if not (root / cmd[0]).exists():
            print(
                "%-13s MISSING on this branch (%s): merge claude/other-exe-integ"
                % (name, cmd[0]),
                flush=True,
            )
            failed.append(name)
            continue
        run_cmd = [c.format(jobs=a.jobs) for c in cmd]
        if (
            name == "extract"
            and "build_objs" not in skip
            and "measure_link" not in skip
        ):
            run_cmd.append("--reuse-plain")
        t0 = time.time()
        log = out / (name + ".log")
        with open(log, "w", encoding="utf-8", errors="replace") as f:
            r = subprocess.run(
                [sys.executable] + run_cmd,
                cwd=root,
                stdout=f,
                stderr=subprocess.STDOUT,
                creationflags=NO_WINDOW_LOW,
                check=False,
            )
        tail = ""
        try:
            lines = [
                line
                for line in log.read_text(
                    encoding="utf-8", errors="replace"
                ).splitlines()
                if line.strip()
            ]
            tail = lines[-1][:160] if lines else ""
        except OSError:
            pass
        ok = r.returncode == 0
        try:  # a tool that exits 0 while reporting failures still fails the gate (build_objs: '(N failed')
            import re as _re

            text = log.read_text(encoding="utf-8", errors="replace")
            bad = [int(n) for n in _re.findall(r"\((\d+) failed", text)] + [
                int(n) for n in _re.findall(r"\x08failed[:=]\s*(\d+)", text)
            ]
            if any(n > 0 for n in bad):
                ok = False
                tail = "reported %d failed: " % max(bad) + tail
        except OSError:
            pass
        print(
            "%-13s %s (%ds) %s"
            % (
                name,
                "PASS" if ok else "FAIL rc=%d" % r.returncode,
                time.time() - t0,
                tail,
            ),
            flush=True,
        )
        if not ok:
            failed.append(name)
    print(
        "ALL GATES PASS" if not failed else "FAILED: " + ", ".join(failed), flush=True
    )
    sys.exit(1 if failed else 0)


if __name__ == "__main__":
    main()
