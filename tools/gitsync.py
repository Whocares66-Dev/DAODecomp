"""Commit and push what agents filed, for tools/drive.py.

The user's guard hook (~/.claude/hooks/pii_guard.py) checks commits and pushes made from a Claude Code session, but
cannot see git run from a script. So the staged diff goes through its --check before committing, and the outgoing
commits before pushing; anything flagged is left for a person (the user's rule: a commit with personal data is
fixed before it is pushed, in an ordinary commit that does not say why).
"""

import os
import subprocess
import sys
import time
from pathlib import Path

REPO = Path(__file__).resolve().parent.parent
# build/ (attempts, logs, queue, triage) is local working state, never committed
PATHS = ["src", "include", "docs", "dev"]
GUARD = Path(os.path.expanduser("~")) / ".claude" / "hooks" / "pii_guard.py"
TRAILER = (
    "Co-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>\n"
    "Claude-Session: https://claude.ai/code/session_01NEsERDsaEVQcDRpiNjhLou\n"
)


def _git(*args, check=False, **kw):
    return subprocess.run(
        ["git"] + list(args),
        cwd=REPO,
        capture_output=True,
        text=True,
        encoding="utf-8",
        errors="replace",
        check=check,
        **kw,
    )


def _guard_ok(text, name):
    if not GUARD.exists():
        return True
    tmp = REPO / "build" / "out" / name
    tmp.parent.mkdir(parents=True, exist_ok=True)
    tmp.write_text(text, encoding="utf-8")
    try:
        g = subprocess.run(
            [sys.executable, str(GUARD), "--check", str(tmp)],
            capture_output=True,
            text=True,
            stdin=subprocess.DEVNULL,
            check=False,
        )
        return g.returncode == 0
    finally:
        tmp.unlink(missing_ok=True)


def commit_and_push(push=True, log=print):
    """Returns 'nothing', 'committed', 'pushed', 'held' (the guard flagged something) or 'failed'."""
    _git("add", "--", *[p for p in PATHS if (REPO / p).exists()])
    staged = _git("diff", "--cached", "--name-only").stdout.split()
    if not staged:
        return "nothing"
    if not _guard_ok(_git("diff", "--cached").stdout, "staged.diff"):
        log(
            "[%s] commit held: the guard flagged the staged changes; they stay staged for a person to check"
            % time.strftime("%H:%M:%S")
        )
        return "held"
    n = sum(1 for f in staged if f.startswith("src/"))
    msg = (
        (
            "Add %d matched function%s" % (n, "" if n == 1 else "s")
            if n
            else "Record agent attempts"
        )
        + "\n\nFiled by tools/drive.py agents; every function in src/ compiles to the original bytes.\n\n"
        + TRAILER
    )
    c = _git("commit", "-q", "-F", "-", input=msg)
    if c.returncode != 0:
        log(
            "[%s] commit failed: %s"
            % (time.strftime("%H:%M:%S"), (c.stdout + c.stderr)[-400:])
        )
        return "failed"
    if not push:
        return "committed"
    if not _guard_ok(_git("log", "-p", "@{u}..HEAD").stdout, "outgoing.diff"):
        log(
            "[%s] push held: the guard flagged an outgoing commit; fix it in a new commit before pushing"
            % time.strftime("%H:%M:%S")
        )
        return "held"
    p = _git("push", "-q")
    if (
        p.returncode != 0
    ):  # usually a push of ours from elsewhere at the same moment: once more after a pause
        time.sleep(15)
        p = _git("push", "-q")
    log(
        "[%s] committed %d functions%s"
        % (
            time.strftime("%H:%M:%S"),
            n,
            " and pushed" if p.returncode == 0 else "; push failed: " + p.stderr[-300:],
        )
    )
    return "pushed" if p.returncode == 0 else "failed"
