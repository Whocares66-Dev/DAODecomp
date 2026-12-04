"""Commit one checked filing under the filing lock. Git history is the batch journal."""

import hashlib
import io
import json
from pathlib import Path
import subprocess
import tempfile
import zipfile

from drive_jobs import atomic_json, read

VERIFIED = "refs/dao/verified"


def git(repo, *args, check=True, data=None):
    result = subprocess.run(
        ["git", "--literal-pathspecs", "-C", str(repo), *args],
        input=data,
        capture_output=True,
        check=False,
    )
    if check and result.returncode:
        raise RuntimeError(
            result.stderr.decode(errors="replace").strip() or "git failed: " + args[0]
        )
    return result


def rev(repo, name):
    result = git(repo, "rev-parse", "--verify", name + "^{commit}", check=False)
    return result.stdout.decode().strip() if result.returncode == 0 else None


def baseline(repo):
    base = rev(repo, VERIFIED)
    if not base:
        # Existing outgoing commits also need a batch before they may be shipped.
        base = rev(repo, "@{u}") or rev(repo, "HEAD")
        if not base:
            raise RuntimeError("a filing needs an existing base commit")
        git(repo, "update-ref", VERIFIED, base, "0" * 40)
    return base


def stamp(data):
    return (
        None
        if data is None
        else hashlib.sha256(data.replace(b"\r\n", b"\n")).hexdigest()
    )


def present(repo, paths):
    return {
        p: stamp((repo / p).read_bytes()) if (repo / p).is_file() else None
        for p in paths
    }


def guard_proposal(repo, parent, updates, message):
    """Check the outgoing paths before an atomic install, including new files and deletions."""
    import gitsync

    if not gitsync.GUARD.exists():
        return
    with tempfile.TemporaryDirectory(dir=repo / "build/consolidate") as tmp:
        work = Path(tmp)
        before, after = work / "a", work / "b"
        before.mkdir()
        after.mkdir()
        tracked = git(
            repo, "ls-tree", "-r", "-z", "--name-only", parent, "--", *updates
        ).stdout
        paths = [p.decode() for p in tracked.split(b"\0") if p]
        if paths:
            data = git(repo, "archive", "--format=zip", parent, "--", *paths).stdout
            with zipfile.ZipFile(io.BytesIO(data)) as archive:
                archive.extractall(before)
        for rel, content in updates.items():
            if content is not None:
                path = after / rel
                path.parent.mkdir(parents=True, exist_ok=True)
                path.write_bytes(content)
        diff = git(work, "diff", "--no-index", "--binary", "--", "a", "b", check=False)
        if diff.returncode not in (0, 1):
            raise RuntimeError("could not prepare filing diff")
        if not gitsync._guard_ok(
            message + "\n" + diff.stdout.decode(errors="replace"), "filing", repo
        ):
            raise ValueError("filing held by commit guard")


def finish_commit(repo, pending):
    """Also called on recovery. Only the named paths enter the commit."""
    entry = read(pending)
    if not entry:
        return
    paths = sorted(entry["after"])
    actual = present(repo, paths)
    if actual != entry["after"]:
        if actual == entry["before"]:
            pending.unlink()
            return
        raise RuntimeError("incomplete filing needs inspection: " + str(pending))
    # The worktree install is atomic. Git may have completed before a crash.
    if rev(repo, "HEAD") != entry["parent"]:
        if (
            git(repo, "log", "-1", "--format=%B").stdout.decode().strip()
            != entry["message"]
        ):
            raise RuntimeError("branch moved during filing: " + str(pending))
    else:
        git(
            repo,
            "update-index",
            "--add",
            "--remove",
            "-z",
            "--stdin",
            data=b"\0".join(p.encode() for p in paths) + b"\0",
        )
        # A consolidation can delete an input that predated the first Git snapshot.
        # Such untracked deletions must not enter the pathspec of git commit --only.
        staged = git(
            repo, "diff", "--cached", "--name-only", "--no-renames", "-z", "--", *paths
        ).stdout
        changed = [p.decode() for p in staged.split(b"\0") if p]
        if changed:
            git(
                repo,
                "commit",
                "--only",
                "-q",
                "-F",
                "-",
                "--",
                *changed,
                data=entry["message"].encode(),
            )
    pending.unlink()


def pending_file(repo):
    return repo / "build/consolidate/pending-commit.json"


def publish(repo, event, updates, install, *, verified_class=None):
    """Wrap the existing atomic install. Unversioned exports only get the files."""
    if not (repo / ".git").exists():
        return install()
    updates = {p: b for p, b in updates.items() if not p.startswith("build/")}
    paths = {p: stamp(b) for p, b in updates.items()}
    if not paths:
        return install()
    if any(
        Path(p).is_absolute() or ".." in Path(p).parts or p.startswith((".", "/"))
        for p in paths
    ):
        raise ValueError("invalid filing paths")
    pending = pending_file(repo)
    before = present(repo, paths)
    paths = {p: h for p, h in paths.items() if h != before[p]}
    if not paths:
        return install()
    before = {p: before[p] for p in paths}
    baseline(repo)
    parent = rev(repo, "HEAD")
    message = "File " + " ".join(event.splitlines())
    if verified_class:
        message += "\n\nDAO-Class: " + json.dumps(verified_class, sort_keys=True)
    guard_proposal(repo, parent, {p: updates[p] for p in paths}, message)
    atomic_json(
        pending, dict(before=before, after=paths, parent=parent, message=message)
    )
    result = install()
    finish_commit(repo, pending)
    return result
