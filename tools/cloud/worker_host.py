"""Windows end of the coordinator's IAP pipe. Runs one scratch-only subprocess per request."""

import base64
import hashlib
import json
import os
import re
import shutil
import subprocess
import sys
import tempfile
import threading
import time
import uuid
import zipfile
import zlib
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

REPO = Path(r"C:\dao\DAODecomp")
STATE = REPO / "build/out/vm-worker"
ROOTS = {
    "tables": Path(r"C:\dao\DAOAddressLibrary\data"),
    "exports": Path(r"C:\dao\DAOAddressLibrary\build\for-decomp"),
    "facts": Path(r"C:\dao\paragon-chain\facts"),
    "vtables": Path(r"C:\dao\paragon-chain\vtables"),
}
PACKET_FILES = (
    "build/symbols.json",
    "build/out/hierarchy.json",
    "dev/proven-layouts.tsv",
    "dev/member-type-decisions.tsv",
    "dev/proven-definitions.tsv",
    "build/consolidate/log.jsonl",
    "build/consolidate/agents.jsonl",
    "build/consolidate/*/classcheck.json",
)


def git(repo, *args):
    """git in repo; a failure raises with git's own message, so the coordinator sees why."""
    r = subprocess.run(
        ["git", "-C", str(repo), *args],
        capture_output=True,
        timeout=300,
        check=False,
    )
    if r.returncode:
        raise RuntimeError(
            "git %s: %s" % (args[0], r.stderr.decode("utf-8", "replace").strip()[-160:])
        )
    return r.stdout.decode("utf-8").strip()


def _walk(root):
    """(path, size, mtime_ns) of every file under root, from directory listings: on Windows os.scandir returns the
    size and times with the listing, so this costs one call per folder, not one per file (60,000 facts files)."""
    stack = [str(root)]
    while stack:
        with os.scandir(stack.pop()) as it:
            for e in it:
                if e.is_dir(follow_symlinks=False):
                    stack.append(e.path)
                elif e.is_file(follow_symlinks=False):
                    st = e.stat(follow_symlinks=False)
                    yield Path(e.path), st.st_size, st.st_mtime_ns


def inputs(roots, repo):
    for prefix, root in roots.items():
        if not root.is_dir():
            raise ValueError("missing input directory " + prefix)
        for path, size, mtime in _walk(root):
            yield prefix + "/" + path.relative_to(root).as_posix(), path, size, mtime
    for pattern in PACKET_FILES:
        for path in repo.glob(pattern):
            st = path.stat()
            yield (
                "packet/" + path.relative_to(repo).as_posix(),
                path,
                st.st_size,
                st.st_mtime_ns,
            )


def digest(path):
    with path.open("rb") as f:
        return hashlib.file_digest(f, "sha256").hexdigest()


def atomic(path, data):
    path.parent.mkdir(parents=True, exist_ok=True)
    tmp = path.with_name(path.name + "." + uuid.uuid4().hex + ".tmp")
    try:
        tmp.write_bytes(data)
        os.replace(tmp, path)
    finally:
        tmp.unlink(missing_ok=True)


def inventory(roots, repo, cache):
    try:
        old = json.loads(cache.read_bytes())
    except (OSError, ValueError):
        old = {}
    rows = {}
    for name, path, size, mtime in inputs(roots, repo):
        stamp = [size, mtime]
        prev = old.get(name)
        rows[name] = prev if prev and prev[:2] == stamp else [*stamp, digest(path)]
    atomic(cache, json.dumps(rows).encode())
    return {name: row[2] for name, row in rows.items()}


def safe_path(root, rel):
    path = (root / rel).resolve()
    if root.resolve() not in path.parents or any(s in rel for s in (":", "\\", "..")):
        raise ValueError("invalid sync path")
    return path


def source_path(repo, rel):
    # The uncommitted worker and the same source/headers used by packet.py before the next pipeline commit.
    if rel not in ("AGENTS.md", "CLAUDE.md") and not (
        rel.partition("/")[0] in ("tools", "src", "include", "docs")
        and Path(rel).suffix.lower() in (".py", ".ps1", ".cpp", ".h", ".hpp", ".md")
    ):
        raise ValueError("invalid source overlay")
    return safe_path(repo, rel)


def input_path(name, roots, repo):
    prefix, rel = name.split("/", 1)
    if prefix == "packet":
        if not any(Path(rel).match(pat) for pat in PACKET_FILES):
            raise ValueError("invalid packet input")
        return safe_path(repo, rel)
    return safe_path(roots[prefix], rel)


def snapshot():
    if git(REPO, "branch", "--show-current") != "master":
        raise ValueError("VM checkout is not master")
    git(REPO, "check-ignore", "-q", ".env")
    git(REPO, "check-ignore", "-q", "build/out/vm-worker/.env")
    files = inventory(ROOTS, REPO, STATE / "hashes.json")
    packed = base64.b64encode(zlib.compress(json.dumps(files).encode())).decode()
    return dict(head=git(REPO, "rev-parse", "HEAD"), files=packed)


def apply(upload, head, *, resume=False, install_env=True):
    # Only our explicitly journalled working-tree overlay is removed before a fast-forward.
    # If an update is interrupted, the next sync surveys actual input files and replays the journal.
    journal = STATE / "overlay.json"
    old = json.loads(journal.read_bytes()) if journal.exists() else []
    with zipfile.ZipFile(upload) as z:
        plan = json.loads(z.read("plan.json"))
        current = git(REPO, "rev-parse", "HEAD")
        if current != plan["base"] and not (resume and current == head):
            raise ValueError("VM head changed during sync")
        if "master.bundle" in z.namelist():
            bundle = STATE / "master.bundle"
            with z.open("master.bundle") as source, bundle.open("wb") as dest:
                shutil.copyfileobj(source, dest)
            git(
                REPO,
                "fetch",
                "--no-tags",
                str(bundle),
                plan.get("ref", "refs/dao/vm-sync"),
            )
            if git(REPO, "rev-parse", "FETCH_HEAD") != head:
                raise ValueError("bundle target changed")
        tracked = set(git(REPO, "ls-files", "-z").split("\0"))
        restore = []
        for rel in old:
            path = source_path(REPO, rel)
            if rel in tracked:
                restore.append(rel)
            else:
                path.unlink(missing_ok=True)
        for i in range(0, len(restore), 50):
            git(REPO, "restore", "--worktree", "--", *restore[i : i + 50])
        if plan["base"] != head:
            git(REPO, "merge", "--ff-only", head)
        if git(REPO, "rev-parse", "HEAD") != head:
            raise ValueError("VM did not reach master")
        git(REPO, "check-ignore", "-q", ".env")
        atomic(journal, json.dumps(plan["overlay"]).encode())
        for rel in plan["overlay"]:
            path = source_path(REPO, rel)
            if "overlay/" + rel in z.NameToInfo:
                atomic(path, z.read("overlay/" + rel))
            else:
                path.unlink(missing_ok=True)
        if any(name.startswith("vtables/") for name in (*plan["put"], *plan["remove"])):
            (REPO / "build/out/slot_names.json").unlink(missing_ok=True)
        for name in plan["remove"]:
            input_path(name, ROOTS, REPO).unlink(missing_ok=True)
        for name, sha in plan["put"].items():
            data = z.read("inputs/" + name)
            if hashlib.sha256(data).hexdigest() != sha:
                raise ValueError("input changed during transfer")
            atomic(input_path(name, ROOTS, REPO), data)
    if install_env:
        os.replace(STATE / ".env", REPO / ".env")
    return dict(head=head, changed=len(plan["put"]), removed=len(plan["remove"]))


def key_path(name):
    if not isinstance(name, str) or not re.fullmatch(r"[A-Za-z_][A-Za-z0-9_]*", name):
        raise ValueError("invalid key name")
    return Path.home() / ".dao-worker-keys" / name


def install_credential(op, name):
    if op == "install_login":
        dest = (
            Path(os.environ.get("CODEX_HOME") or Path.home() / ".codex") / "auth.json"
        )
        source = Path.home() / "dao-codex-login.pending"
    else:
        dest = key_path(name)
        source = Path.home() / "dao-key.pending"
    dest.parent.mkdir(parents=True, exist_ok=True)
    os.replace(source, dest)
    return True


def job(req):
    addr = req["address"]
    if not re.fullmatch(r"0x[0-9A-F]{8}", addr):
        raise ValueError("invalid function address")
    # A fresh directory for each invocation also isolates late completions after a connection loss.
    parent = REPO / "scratch/vm-worker"
    parent.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(dir=parent) as tmp:
        trial = Path(tmp) / "trial"
        if req.get("runner", "api") != "api":
            proc = subprocess.run(
                [sys.executable, str(Path(__file__).resolve()), "--cli", str(trial)],
                input=json.dumps(req).encode(),
                cwd=REPO,
                capture_output=True,
                timeout=req["timeout"],
                check=False,
            )
            if proc.returncode:
                raise RuntimeError("VM CLI worker failed")
            result = json.loads(proc.stdout)
            return with_edits(result, trial)
        provider = req.get("provider") or "openai"
        env = os.environ.copy()
        if provider == "anthropic":
            env["ANTHROPIC_API_KEY"] = key_path(req.get("key_env")).read_text(
                encoding="utf-8"
            )
        args = [
            sys.executable,
            "tools/apiworker.py",
            addr,
            "--provider",
            provider,
            "--model",
            req["model"],
            "--budget",
            str(req["budget"]),
            "--scratch-output",
            str(trial),
            "--json",
        ]
        if req.get("effort"):
            args += ["--effort", req["effort"]]
        if req.get("class_bases"):
            pin = Path(tmp) / "class-bases.json"
            pin.write_text(json.dumps(req["class_bases"]), encoding="utf-8")
            env["DAO_CLASS_BASES"] = str(pin)
        if req.get("context") is not None:
            prior = Path(tmp) / "prior.md"
            prior.write_text(req["context"], encoding="utf-8")
            args += ["--job-context", str(prior)]
        start = time.perf_counter()
        # stdin=DEVNULL: an agent must never inherit the dispatcher's stdin, the SSH connection carrying every
        # job request (2026-11-21: the dispatcher's loop ended right after a job finished)
        proc = subprocess.run(
            args,
            cwd=REPO,
            stdin=subprocess.DEVNULL,
            capture_output=True,
            timeout=req["timeout"],
            env=env,
            check=False,
        )
        # Never forward arbitrary stderr, SDK exceptions, or incomplete model output to the coordinator.
        if proc.returncode not in (0, 1):
            raise RuntimeError("apiworker startup failed")
        r = json.loads(proc.stdout)
        r.update(runner="api", provider=provider)
        limits = re.findall(
            rb"^rate limited: openai usage limit: HTTP 429, wait [0-9.e+-]+ s\s*$",
            proc.stderr,
            re.M,
        )
        if limits:
            r["rate_limit"] = limits[-1].strip().decode("ascii")
        r["worker_seconds"] = round(time.perf_counter() - start, 3)
        if not r.get("finished"):
            msg = r.get("result_text", "")
            if provider == "anthropic" and re.search(
                r"credit balance|insufficient.credit|billing", msg, re.I
            ):
                r["result_text"] = (
                    "rate limited: anthropic usage limit: credit balance is too low"
                )
                return r
            if provider == "anthropic" and re.search(r"rate.limit|429", msg, re.I):
                r["result_text"] = "rate limited: anthropic usage limit: HTTP 429"
                return r
            r["result_text"] = (
                msg
                if re.fullmatch(
                    r"rate limited: openai usage limit: (credits are depleted|HTTP 429(, wait [\d.e+-]+ s)?)",
                    msg,
                )
                else "apiworker ended without RESULT"
            )
            return r
        if proc.returncode:
            raise RuntimeError("apiworker exit disagrees with RESULT")
        r["candidate"] = (trial / "candidate.cpp").read_text(encoding="utf-8")
        best = trial / "best.cpp"
        if best.exists() and r["finished"] == "giveup":
            r["best"] = best.read_text(encoding="utf-8")
        return with_edits(r, trial)


def with_edits(result, trial):
    if (trial / ".class-bases.json").is_file() and result.get("finished"):
        import class_edits

        result["class_edits"] = class_edits.proposal(trial)
    return result


def cli_job(req, trial):
    import apiworker
    import drive

    runner, addr = req["runner"], req["address"]
    if runner not in ("codex", "agy", "claude"):
        raise ValueError("unknown VM runner")
    task = apiworker.Task(addr, req["model"], req["budget"], trial)
    context = None
    if req.get("context") is not None:
        context = trial / "prior.md"
        context.write_text(req["context"], encoding="utf-8")
    if req.get("class_bases"):
        pin = trial / "dispatch.json"
        pin.write_text(json.dumps(req["class_bases"]), encoding="utf-8")
        os.environ["DAO_CLASS_BASES"] = str(
            pin
        )  # this CLI runs in its own child process
    apiworker.prepare_packet(task, addr, context)
    workspace = trial.relative_to(REPO).as_posix()
    candidate = workspace + "/candidate.cpp"
    cwd = trial if runner == "codex" else REPO
    check = (
        'python "' + (REPO / "tools/job_daocheck.py").as_posix() + '" candidate.cpp'
        if runner == "codex"
        else "python tools/job_daocheck.py " + candidate
    )
    commands = [check, check + " --full"]
    allowed = [
        "Read",
        "Glob",
        "Grep",
        "Edit(%s/**)" % workspace,
        "Write(%s/**)" % workspace,
        *["Bash(%s)" % c for c in commands],
    ]
    prompt = (
        f"Decompile {addr}. Read AGENTS.md and dev/compiler_tips.md under {REPO.as_posix()} for the coding rules. "
        f"The prepared packet and candidate are in {trial.as_posix()}. Work only there. Do not look up the filed solution. "
        f"Run up to {req['budget']} checks using {commands[0]} (optionally --full). "
        "The coordinator handles claims, packet creation and filing. Finish by writing "
        f"{trial.as_posix()}/result.json with boolean giveup, integer checks and string notes, then "
        f"reply RESULT {addr} MATCH|GIVEUP <checks>."
    )
    cmd, stdin = drive.cli_command(
        runner,
        req["model"],
        req.get("effort"),
        req["timeout"],
        REPO,
        workspace,
        prompt,
        commands,
        allowed,
        remote=True,
    )
    env = {
        k: v
        for k, v in os.environ.items()
        if not k.startswith(("ANTHROPIC_API_KEY", "OPENAI_API_KEY"))
    }
    start = time.perf_counter()
    proc = subprocess.run(
        cmd,
        cwd=cwd,
        env=env,
        input=stdin,
        capture_output=True,
        text=True,
        encoding="utf-8",
        errors="replace",
        timeout=req["timeout"],
        stdin=None if stdin is not None else subprocess.DEVNULL,
        check=False,
    )
    text, usage, turns = drive.Pipeline.parse_cli(runner, proc.stdout)
    r = dict(
        address=addr,
        model=req["model"],
        runner=runner,
        provider=None,
        cost_usd=0,
        worker_seconds=time.perf_counter() - start,
        usage=usage,
        turns=turns,
        finished=None,
        checks=0,
        result_text="CLI ended without RESULT",
    )
    line = re.search(r"^RESULT (0x[0-9A-Fa-f]{8}) (MATCH|GIVEUP) (\d+)\s*$", text, re.M)
    if not line or proc.returncode:
        signal = drive.cli_limit(runner, proc.stdout, proc.stderr)
        if signal:
            # Keep only the classification and a numeric reset time on the wire.
            suffix = "HTTP 429"
            if drive.QUOTA.search(signal):
                suffix = "quota reached"
                r["reset_at"] = drive.limit_until(signal, 0)
            r["result_text"] = "rate limited: %s usage limit: %s" % (runner, suffix)
        return r
    finish = json.loads((trial / "result.json").read_bytes())
    outcome = line[2].lower()
    if (
        line[1] != addr
        or type(finish["giveup"]) is not bool
        or finish["giveup"] != (outcome == "giveup")
        or type(finish["checks"]) is not int
        or finish["checks"] != int(line[3])
    ):
        raise ValueError("inconsistent CLI result")
    r.update(
        finished=outcome,
        checks=finish["checks"],
        notes=finish["notes"],
        result_text=line[0].strip(),
        candidate=(trial / "candidate.cpp").read_text(encoding="utf-8"),
    )
    if outcome == "giveup" and (trial / "best.cpp").exists():
        r["best"] = (trial / "best.cpp").read_text(encoding="utf-8")
    return r


def serve():
    import msvcrt

    STATE.mkdir(parents=True, exist_ok=True)
    # One dispatcher owns this VM. A second coordinator cannot change inputs under an active job.
    with (
        (STATE / "dispatcher.lock").open("a+b") as lock,
        ThreadPoolExecutor(max_workers=256) as pool,
    ):
        msvcrt.locking(lock.fileno(), msvcrt.LK_NBLCK, 1)
        output = threading.Lock()
        running = []
        ready = False

        def answer(rid, func, *args):
            try:
                reply = dict(value=func(*args))
            except Exception as exc:
                detail = (
                    str(exc)
                    if isinstance(exc, (ValueError, RuntimeError))
                    else type(exc).__name__
                )
                reply = dict(error=detail[:160])
            with output:
                print(json.dumps(dict(reply, id=rid)), flush=True)
            return "error" not in reply

        print(
            "worker_host: serving (pid %d)" % os.getpid(), file=sys.stderr, flush=True
        )
        for raw_line in sys.stdin:
            # over SSH the first line can carry a byte-order mark or arrive blank: skip those; log, never crash on, the rest
            line = raw_line.lstrip("\ufeff").strip()
            if not line:
                continue
            try:
                req = json.loads(line)
            except ValueError:
                print(
                    "worker_host: not a request: %r" % line[:80],
                    file=sys.stderr,
                    flush=True,
                )
                continue
            op, rid = req["op"], req["id"]
            if op == "job" and ready:
                running = [f for f in running if not f.done()]
                running.append(pool.submit(answer, rid, job, req))
            elif op == "cpu":

                def cpu():
                    import psutil

                    times = psutil.cpu_times()
                    return [sum(times), times.idle]

                answer(rid, cpu)
            elif op in ("install_login", "install_key"):
                answer(rid, install_credential, op, req.get("key_env"))
            elif op == "ping":
                answer(rid, lambda: "pong")
            elif op in ("snapshot", "apply"):
                # no drain (2026-11-21): waiting for every running job before a sync left the VM idle for up to 20
                # minutes; jobs run in their own scratch folders and the coordinator re-checks every result
                running = [f for f in running if not f.done()]
                ready = False
                if op == "snapshot":
                    answer(rid, snapshot)
                else:
                    archive = STATE / "update.zip"
                    try:
                        ready = answer(rid, apply, archive, req["head"])
                    finally:
                        archive.unlink(missing_ok=True)
                        (STATE / ".env").unlink(missing_ok=True)
            else:
                with output:
                    print(json.dumps(dict(id=rid, error="sync required")), flush=True)
        print(
            "worker_host: stdin ended, exiting (pid %d)" % os.getpid(),
            file=sys.stderr,
            flush=True,
        )


if __name__ == "__main__":
    sys.path.insert(0, str(REPO / "tools"))
    if sys.argv[1:2] == ["--cli"]:
        from drive_jobs import contain_worker

        contain_worker()
        print(json.dumps(cli_job(json.load(sys.stdin), Path(sys.argv[2]))))
    else:
        serve()
