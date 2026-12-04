"""Agent progress watch: one line per new commit on an agent branch; a STALL line when a branch has no new commit
and no file written in its worktree for STALL_MIN minutes (once per stall). Runs until killed or --once."""

import os
import subprocess
import sys
import time

from pathlib import Path

ROOT = str(Path(__file__).resolve().parents[1])
WT = ROOT + r"\.claude\worktrees"
AGENTS = {  # worktree name (under .claude/worktrees) -> label; edit for the agents running
    "exefill": "crash loop",
    "redir": "redirect/undefined names",
    "splitfix": "split globals",
    "libfill": "libraries/TinyXML",
    "consRender": "Rendering cleanup",
    "consEngine": "engine cleanup",
    "consGfx": "Scaleform cleanup",
    "splitDecl": "fake declarations",
    "namecheck": "name check",
    "layoutgate": "gate fixes",
    "integ": "merge",
    "chainCam": "camera/physics getters",
    "chainGfx": "render getters",
    "feslA": "Fesl low",
    "feslB": "Fesl high",
    "gfxTess": "Scaleform tess/action",
}
STALL_MIN = int(os.environ.get("STALL_MIN", "40"))
NO_WINDOW = 0x08000000


def git(wt, *args):
    r = subprocess.run(
        ["git", "-C", wt, *args],
        capture_output=True,
        text=True,
        creationflags=NO_WINDOW,
        check=False,
    )
    return r.stdout.strip()


def last_write(wt):
    newest = 0.0
    for sub in (
        "src",
        "include",
        "tools",
        "dev",
        "scratch",
        "build/tmp",
        "build/link/plain",
    ):
        top = os.path.join(wt, sub)
        if not os.path.isdir(top):
            continue
        for d, dirs, files in os.walk(top):
            dirs[:] = [x for x in dirs if x not in ("objs", "objs2", "objcache")]
            for f in files:
                try:
                    newest = max(newest, os.path.getmtime(os.path.join(d, f)))
                except OSError:
                    pass
    return newest


def main():
    once = "--once" in sys.argv
    seen, stalled = {}, set()
    for name in AGENTS:
        wt = os.path.join(WT, name)
        seen[name] = git(wt, "rev-parse", "HEAD") if os.path.isdir(wt) else ""
    while True:
        now = time.time()
        for name, label in AGENTS.items():
            wt = os.path.join(WT, name)
            if not os.path.isdir(wt):
                continue
            head = git(wt, "rev-parse", "HEAD")
            if head and head != seen[name]:
                for line in git(
                    wt, "log", "--format=%h %s", "%s..%s" % (seen[name], head)
                ).splitlines()[:5]:
                    print("COMMIT %s: %s" % (label, line[:150]), flush=True)
                seen[name] = head
                stalled.discard(name)
            commit_age = (now - int(git(wt, "log", "-1", "--format=%ct") or now)) / 60
            write_age = (now - last_write(wt)) / 60
            if min(commit_age, write_age) > STALL_MIN and name not in stalled:
                stalled.add(name)
                print(
                    "STALL %s: no commit for %d min, no file written for %d min"
                    % (label, commit_age, write_age),
                    flush=True,
                )
            elif write_age < STALL_MIN / 2:
                stalled.discard(name)
        if once:
            return
        time.sleep(300)


if __name__ == "__main__":
    main()
