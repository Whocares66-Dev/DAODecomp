"""Single-owner scheduler and durable per-agent mailboxes. Only the owner runs Pipeline.after()."""

import copy
from concurrent.futures import Future
import contextlib
import errno
import json
from itertools import chain
import os
import secrets
import subprocess
import sys
import threading
import time
from pathlib import Path

import work_id
import drive_config as config
import jsonlog
import psutil


def shared_file(operation, *args):
    # Windows briefly denies a rename when another process has the old file open for reading.
    for attempt in range(9):
        try:
            return operation(*args)
        except PermissionError:
            if os.name != "nt" or attempt == 8:
                raise
            time.sleep(0.01 * (attempt + 1))


def read(path, default=None):
    try:
        return json.loads(shared_file(path.read_text, "utf-8"))
    except FileNotFoundError:
        return default


def atomic_json(path, obj):
    tmp = path.with_name(path.name + "." + secrets.token_hex(8) + ".tmp")
    with tmp.open("w", encoding="utf-8") as f:
        json.dump(obj, f, allow_nan=False)
        f.flush()
        os.fsync(f.fileno())
    shared_file(os.replace, tmp, path)


class FileLock:
    """Never unlink the lock inode. The kernel releases ownership on process exit."""

    def __init__(self, path):
        self.path = path
        self.file = None

    def acquire(self):
        f = self.path.open("a+b")
        f.seek(0)
        try:
            if os.name == "nt":
                import msvcrt

                msvcrt.locking(f.fileno(), msvcrt.LK_NBLCK, 1)
            else:
                import fcntl

                fcntl.flock(f, fcntl.LOCK_EX | fcntl.LOCK_NB)
        except OSError as exc:
            f.close()
            if exc.errno in (errno.EACCES, errno.EAGAIN, errno.EDEADLK):
                return False
            raise
        self.file = f
        return True

    def close(self):
        if self.file:
            self.file.close()
            self.file = None


class DriverRole:
    def __init__(self, build, takeover):
        self.build = build
        self.takeover = takeover
        self.token = secrets.token_hex(16)
        self.lock = FileLock(build / "driver.lock")
        self.owner = build / "driver-owner.json"
        self.request = build / "driver-handoff.json"

    def __enter__(self):
        self.build.mkdir(parents=True, exist_ok=True)
        first_start = not (self.build / "driver-defaults.json").exists()
        requested = None
        while not self.lock.acquire():
            if not self.takeover:
                raise RuntimeError(
                    "another driver owns the repository (use --takeover)"
                )
            owner = read(self.owner)
            if owner and owner != requested:
                if requested and alive(requested):
                    raise RuntimeError("driver owner changed during takeover")
                atomic_json(self.request, owner["token"])
                requested = owner
            time.sleep(0.15)
        try:
            if first_start:
                self.check_legacy_driver()
            atomic_json(self.owner, dict(token=self.token, **identity(os.getpid())))
        except BaseException:
            self.lock.close()
            raise
        return self

    def check_legacy_driver(self):
        # Drivers from before the role lock cannot be signalled or adopted. Detect that first migration.
        script = (self.build.parent / "tools/drive.py").resolve()
        for proc in psutil.process_iter(["pid", "name"]):
            if (
                proc.pid == os.getpid()
                or "python" not in (proc.info["name"] or "").lower()
            ):
                continue
            try:
                cmd = proc.cmdline()
            except (psutil.NoSuchProcess, psutil.AccessDenied):
                continue
            if len(cmd) < 2 or "--run-job" in cmd or "--takeover" in cmd:
                continue
            for arg in cmd[1:]:
                if Path(arg).name.lower() != "drive.py":
                    continue
                try:
                    other = (Path(proc.cwd()) / arg).resolve()
                    if other == script and proc.create_time() < script.stat().st_mtime:
                        raise RuntimeError(
                            "legacy driver still running; let it drain once before first adoption"
                        )
                except (psutil.NoSuchProcess, psutil.AccessDenied):
                    pass

    def requested(self):
        return read(self.request) == self.token

    def __exit__(self, *exc):
        try:
            self.owner.unlink(missing_ok=True)
        finally:
            self.lock.close()


def identity(pid):
    return dict(pid=pid, birth=psutil.Process(pid).create_time())


def alive(who):
    if not who:
        return False
    try:
        proc = psutil.Process(who["pid"])
        return (
            proc.create_time() == who["birth"] and proc.status() != psutil.STATUS_ZOMBIE
        )
    except psutil.NoSuchProcess:
        return False


def detach(args, repo):
    opts = dict(
        cwd=repo,
        close_fds=True,
        stdin=subprocess.DEVNULL,
        stdout=subprocess.DEVNULL,
        stderr=subprocess.DEVNULL,
    )
    if os.name == "nt":
        # CREATE_NO_WINDOW, not DETACHED_PROCESS: a detached runner has no console, so every console program it
        # starts (codex, python, cl) opened a visible window of its own (2026-11-21: dozens of codex.exe windows; a
        # click in one froze that agent). A hidden console is inherited by the children and stays just as independent.
        opts["creationflags"] = (
            subprocess.CREATE_NO_WINDOW | subprocess.CREATE_NEW_PROCESS_GROUP
        )
        try:
            return subprocess.Popen(
                args,
                **dict(
                    opts,
                    creationflags=opts["creationflags"]
                    | subprocess.CREATE_BREAKAWAY_FROM_JOB,
                ),
            )
        except PermissionError:
            pass  # a host job may prohibit explicit breakaway
    else:
        opts["start_new_session"] = True
    return subprocess.Popen(args, **opts)


def contain_worker():
    """On Windows the wrapper owns its compiler/CLI descendants, even if the wrapper crashes.
    The driver holds no handle to this job. The VM transport broker has its own lifetime."""
    if os.name != "nt":
        return
    import ctypes
    from ctypes import wintypes

    kernel = ctypes.WinDLL("kernel32", use_last_error=True)
    size = ctypes.c_size_t

    class BasicLimits(ctypes.Structure):
        _fields_ = [
            ("process_time", ctypes.c_int64),
            ("job_time", ctypes.c_int64),
            ("flags", wintypes.DWORD),
            ("min_ws", size),
            ("max_ws", size),
            ("processes", wintypes.DWORD),
            ("affinity", size),
            ("priority", wintypes.DWORD),
            ("scheduling", wintypes.DWORD),
        ]

    class ExtendedLimits(ctypes.Structure):
        _fields_ = [
            ("basic", BasicLimits),
            ("io_counters", ctypes.c_uint64 * 6),
            ("memory_limits", size * 4),
        ]

    kernel.CreateJobObjectW.restype = wintypes.HANDLE
    kernel.SetInformationJobObject.argtypes = [
        wintypes.HANDLE,
        ctypes.c_int,
        ctypes.c_void_p,
        wintypes.DWORD,
    ]
    kernel.AssignProcessToJobObject.argtypes = [wintypes.HANDLE, wintypes.HANDLE]
    kernel.CloseHandle.argtypes = [wintypes.HANDLE]
    job = kernel.CreateJobObjectW(None, None)
    limits = ExtendedLimits()
    # KILL_ON_JOB_CLOSE, and BREAKAWAY_OK so a process started with CREATE_BREAKAWAY_FROM_JOB really leaves the job:
    # without it the shared VM broker, started by whichever VM job needed it first, stayed in that job and died when
    # that job ended, disconnecting every other VM job (2026-11-21, 20:37)
    limits.basic.flags = (
        0x2000 | 0x800
    )  # JOB_OBJECT_LIMIT_KILL_ON_JOB_CLOSE | JOB_OBJECT_LIMIT_BREAKAWAY_OK
    if not job:
        raise ctypes.WinError(ctypes.get_last_error())
    if not (
        kernel.SetInformationJobObject(
            job, 9, ctypes.byref(limits), ctypes.sizeof(limits)
        )
        and kernel.AssignProcessToJobObject(job, wintypes.HANDLE(-1))
    ):
        err = ctypes.get_last_error()
        kernel.CloseHandle(job)
        raise ctypes.WinError(err)
    # Leave the non-inheritable handle open until this process exits.


def surviving_group(who):
    """POSIX workers start a fresh session. Give any surviving CLI a chance to finish filing."""
    if not who or os.name == "nt":
        return False
    try:
        os.killpg(who["pid"], 0)
    except ProcessLookupError:
        return False
    try:
        if psutil.Process(who["pid"]).create_time() != who["birth"]:
            return False
    except psutil.NoSuchProcess:
        pass
    for proc in psutil.process_iter(["pid", "status"]):
        try:
            if (
                proc.info["status"] != psutil.STATUS_ZOMBIE
                and os.getpgid(proc.pid) == who["pid"]
            ):
                return True
        except ProcessLookupError:
            continue
    return False


def attempt_since(path, offset, addr):
    last = None
    if path.exists():
        with path.open("rb") as f:
            f.seek(offset)
            for line in f:
                try:
                    r = json.loads(line)
                    if r.get("address") == addr and r.get("result") in (
                        "match",
                        "giveup",
                    ):
                        last = r
                except ValueError:
                    continue
    return last


def error_row(spec, report):
    addr, name, size, _ = spec["job"]
    return dict(
        address=addr,
        name=name,
        size=size,
        model=config.split_effort(spec["member"])[0],
        backend=spec["backend"],
        when=spec["started"],
        result="error",
        auth="vm"
        if config.backend(spec["backend"]).split("@")[-1] != "local"
        else spec["backend"],
        cost_usd=0,
        seconds=round(time.time() - spec["start_time"]),
        checks=0,
        score=None,
        report=report,
        effort=spec["meta"]["effort"],
        kind=spec["meta"].get("kind"),
    )


def run_child(folder, pipeline, make_parser):
    # Popen and the manifest cannot be committed in one syscall. No child may touch a
    # claim, an API or a tool before its parent has durably published its PID and birth time.
    who = identity(os.getpid())
    until = time.monotonic() + 30
    while read(folder / "child.json") != who:
        if not folder.exists() or time.monotonic() > until:
            return 1
        time.sleep(0.05)
    spec = read(folder / "job.json")
    addr, name, size, _ = spec["job"]
    try:
        remote_host = config.backend(spec["backend"]).partition("@")[2]
        if remote_host == "local":
            contain_worker()
        a = make_parser().parse_args([])
        a.tiers = spec["member"]
        a.batch_worker = spec.get("batch_worker", False)
        a.subscription_timeout = spec["timeout"]
        a.api_key_env = spec["key_env"]
        a.hosts = spec.get("hosts", config.DEFAULT_HOSTS)
        p = pipeline(a)
        p.subscription = spec["subscription"]
        p.configure_tiers()
        if remote_host != "local":
            from drive_vm import SharedRemote

            p.remotes[p.endpoint(remote_host)] = SharedRemote(
                folder, a.hosts[remote_host]
            )
        p.openai_wait = lambda msg: atomic_json(
            folder / "rate.json", dict(at=time.time(), report=msg)
        )
        p.attempt_offset = spec["attempt_offset"]
        row = p.run_agent(
            addr, name, size, spec["member"], spec["meta"], spec["key"], folder.name
        )
    except Exception as exc:
        detail = str(exc) if work_id.kind(addr) != "function" else ""
        row = error_row(
            spec,
            "worker error: " + type(exc).__name__ + (" - " + detail if detail else ""),
        )
    # A worker may have filed successfully just before an exception.
    if row["result"] not in ("match", "giveup"):
        attempt = attempt_since(
            folder.parents[2] / "attempts.jsonl", spec["attempt_offset"], addr
        )
        if attempt:
            row.update(
                result=attempt["result"],
                score=attempt.get("score"),
                checks=attempt.get("checks"),
            )
    try:
        p.prepare_result(row)
    except Exception as exc:
        print("result inspection failed: " + type(exc).__name__, file=sys.stderr)
    atomic_json(folder / "result.json", json.loads(jsonlog.scrub(json.dumps(row))))
    return 0


STATE = (
    "cost",
    "done",
    "launched",
    "started",
    "stats",
    "since_commit",
    "errors",
    "recent",
    "paused_until",
    "backend_out",
    "account_out",
    "host_health",
    "cpu_states",
    "slot_rests",
    "backed_off",
    "signatures",
    "rr",
    "resting",
    "commit_held",
)


class Scheduler:
    def __init__(self, pipeline, role):
        self.p, self.role = pipeline, role
        self.build = role.build
        self.repo = self.build.parent
        self.root = self.build / "jobs"
        self.active = self.root / "active"
        self.finished = self.root / "finished"
        for path in (self.active, self.finished):
            path.mkdir(parents=True, exist_ok=True)
        self.pending = {}
        self.procs = {}
        self.state = self.root / "scheduler.json"
        self.last_completed = None
        self.handoff_seen = False
        self.last_sync = self.last_config = self.last_scan = 0
        self.need_refill = True
        self.refilling = None
        self.next_collect = 0
        self.idle = None
        self.received_rate = {}
        self.stopping = False
        self.next_verify = 0
        self.verifier = None
        # gitsync may wait for a network push. It owns a separate lock and survives a role handoff.
        self.p.commit = self.request_commit
        self.only = (
            {
                work_id.key(line)
                for line in Path(pipeline.a.only).read_text().splitlines()
                if line.strip()
            }
            if getattr(pipeline.a, "only", None)
            else None
        )
        self.previewed = set()
        self.restore()
        self.restored = True
        self.save()

    def save(self, fresh=False):
        p = self.p
        state = {} if fresh else {k: getattr(p, k) for k in STATE}
        if not fresh:
            state.update(
                exhausted=sorted(p.exhausted),
                caps=p.caps,
                ceilings=p.ceilings,
                overrides=p.settings.overrides,
            )
        state.update(
            front=[(job, p.meta.get(work_id.key(job[0]), {})) for job in p.front],
            last_completed=self.last_completed,
            handoff_seen=self.handoff_seen,
        )
        atomic_json(self.state, state)

    def restore(self):
        p = self.p
        state = read(self.state, {})
        prior = state.get("overrides", {})
        settings = p.settings
        for key in prior.keys() & settings.defaults.keys():
            settings.overrides[key] = prior[key]
            settings.current[key] = prior[key]
        p.apply_control(
            {k: (settings.defaults[k], v) for k, v in settings.overrides.items()}
        )
        for k in STATE:
            if k in state:
                setattr(p, k, state[k])
        p.stop.clear()
        p.exhausted.update(state.get("exhausted", ()))
        p.configure_keys()
        p.refresh_routes()
        # Old CLI backends put subscription-wide quota expiry in the per-backend map.
        for name in ("codex", "agy", "claude", "gemini-api"):
            if name in p.backend_out:
                p.account_out[name] = max(
                    p.account_out.get(name, 0), p.backend_out.pop(name)
                )
        for attr in ("backend_out", "backed_off"):
            setattr(
                p, attr, {config.backend(k): v for k, v in getattr(p, attr).items()}
            )
        p.ceilings.update(p.canonical_caps(state.get("ceilings", {})))
        for b, cap in p.canonical_caps(state.get("caps", {})).items():
            if b in p.caps:
                p.caps[b] = min(cap, p.limit_of(b))
        for job, meta in state.get("front", ()):
            p.front.append(tuple(job))
            p.meta[work_id.key(job[0])] = meta
        self.last_completed = state.get("last_completed")
        self.handoff_seen = state.get("handoff_seen", False)
        self.control()
        for folder in sorted(self.active.iterdir()):
            spec = read(folder / "job.json")
            if not spec:
                continue  # no claim or child can exist before publication
            if folder.name == self.last_completed:
                self.archive(folder)
                continue
            addr = spec["job"][0]
            p.front = [j for j in p.front if j[0] != addr]
            p.meta[work_id.key(addr)] = spec.get("policy", spec["meta"])
            p.taken.add(work_id.key(addr))
            p.launched = max(p.launched, spec["sequence"])
            self.pending[folder] = spec
            b = spec["backend"]
            if "@" not in b:
                b = (
                    "api@local"
                    if b == "claude" and not spec["subscription"]
                    else config.backend(b)
                )
                spec["backend"] = b
            key = spec["key"]
            route = config.resolve(spec["member"], spec["subscription"])
            spec.setdefault("account", route.account)
            spec.setdefault("provider", route.provider)
            if "endpoint" not in spec:
                target = spec.get("hosts", config.DEFAULT_HOSTS).get(route.host)
                spec["endpoint"] = (
                    "/".join(config.vm_target(target)) if target else "local"
                )
            p.reserve(b, spec["endpoint"], spec["provider"])
            if key is not None:
                p.busy[key] = p.busy.get(key, 0) + 1
        if self.pending:
            print("adopted %d job(s)" % len(self.pending), flush=True)

    def archive(self, folder):
        shared_file(folder.rename, self.finished / folder.name)

    def control(self):
        p = self.p
        changes = p.read_control()
        self.last_config = time.monotonic()
        if {
            "work",
            "min",
            "max_size",
            "requeued_only",
            "requeue_skip_haiku",
            "haiku_max",
            "sonnet_max",
            "retry_penalty",
            "start_layer",
            "deep_retry",
            "deep_layer",
            "deep_retries",
            "dry_run",
        } & changes.keys():
            self.need_refill = True
            p.queue.clear()
        if "dry_run" in changes:
            p.taken.difference_update(self.previewed)
            self.previewed.clear()
        if "tiers" in changes:
            # Keep queued layer assignments; newly discovered work is classified against the new tiers.
            if self.refilling:
                self.need_refill = True
            for queue in (p.front, p.queue):
                queue[:] = [(*job[:3], min(job[3], len(p.tiers) - 1)) for job in queue]
        if not p.control.get("handoff") and self.handoff_seen:
            self.handoff_seen = False
        if changes and getattr(self, "restored", False):
            self.save()

    def handoff(self):
        if self.p.control.get("handoff") and not self.handoff_seen:
            self.handoff_seen = True
            return True
        return self.role.requested()

    def launch(self, job, member, backend):
        p = self.p
        addr, name, size, tier = job
        route = p.routes[member]
        key = p.pick_key() if route.provider == "anthropic" else None
        folder = self.active / secrets.token_hex(16)
        folder.mkdir()
        attempt_log = self.build / "attempts.jsonl"
        spec = dict(
            job=job,
            batch_worker=p.a.batch_worker,
            member=member,
            backend=backend,
            hosts=p.a.hosts,
            account=route.account,
            endpoint=p.endpoint(route.host),
            provider=route.provider,
            meta=p.dispatch_meta(p.meta.get(work_id.key(addr), {}), member, tier, size),
            key=key,
            key_env=p.a.api_key_env,
            subscription=p.subscription,
            policy=p.meta.get(work_id.key(addr), {}),
            started=time.strftime("%Y-%m-%dT%H:%M:%S"),
            start_time=time.time(),
            claim=work_id.filename(addr),
            timeout=p.a.subscription_timeout,
            sequence=p.launched + 1,
            attempt_offset=attempt_log.stat().st_size if attempt_log.exists() else 0,
        )
        atomic_json(folder / "job.json", spec)
        claims = self.build / "claims"
        claims.mkdir(exist_ok=True)
        # Hard-link a fully written token; recovery can distinguish an interrupted launch from another owner's claim.
        token = folder / "claim"
        token.write_text(folder.name, encoding="ascii")
        try:
            os.link(token, claims / spec["claim"])
        except FileExistsError:
            p.done_with(backend, spec["endpoint"], spec["provider"])
            p.free(key)
            (folder / "job.json").unlink()
            token.unlink()
            folder.rmdir()
            return
        self.pending[folder] = spec
        p.launched += 1
        p.taken.add(work_id.key(addr))
        try:
            proc = detach(
                [
                    sys.executable,
                    str(self.repo / "tools/drive.py"),
                    "--run-job",
                    str(folder),
                ],
                self.repo,
            )
            self.procs[folder] = proc
            atomic_json(folder / "child.json", identity(proc.pid))
        except (OSError, psutil.NoSuchProcess) as exc:
            print("launch %s failed: %s" % (addr, type(exc).__name__), flush=True)

    def dispatch(self):
        p = self.p
        if p.should_stop() or p.control.get("pause") or time.time() < p.paused_until:
            return False
        p.resting = [end for end in p.resting if end > time.time()]
        if len(self.pending) + len(p.resting) >= p.effective():
            # When total capacity equals the sum of caps, choose() never sees the next waiting
            # job. Record demand at saturated backends so the scaler can grow out of that state.
            full = {
                b
                for b in p.active_backends
                if p.backend_busy.get(b, 0) >= p.cap_for(b)
                and p.backend_ready(b)
                and p.caps[b] < p.limit_of(b)
                and not p.wanted.get(b)
            }
            if full:
                for job in chain(p.front, p.queue):
                    group = p.groups[min(job[3], len(p.groups) - 1)]
                    for member in group:
                        backend = p.member_backend(member)
                        if backend in full:
                            p.wanted[backend] = True
                            full.remove(backend)
                    if not full:
                        break
            return False
        blocked = set()
        for queue in (p.front, p.queue):
            i = 0
            while i < len(queue):
                addr, name, size, layer = queue[i]
                if not work_id.selected(addr, p.a.work):
                    i += 1
                    continue
                if self.only is not None and work_id.key(addr) not in self.only:
                    queue.pop(i)
                    continue
                tier = min(max(0, layer), len(p.tiers) - 1)
                if queue is p.front and (
                    (
                        work_id.kind(addr) == "function"
                        and not p.a.min <= size <= p.a.max_size
                    )
                    or work_id.key(addr) in self.previewed
                ):
                    i += 1
                    continue  # preserve explicit continuations while the size filter or preview is in effect
                if (
                    work_id.kind(addr) == "function"
                    and not p.a.min <= size <= p.a.max_size
                ) or work_id.key(addr) in p.taken:
                    queue.pop(i)
                    continue
                if (tier, work_id.kind(addr)) in blocked:
                    i += 1
                    continue
                job = (addr, name, size, tier)
                if not p.startable(addr):
                    queue.pop(i)
                    continue
                if p.a.dry_run:
                    if queue is not p.front:
                        queue.pop(i)
                    print(
                        "[dry-run] %s %s (%s, %d bytes)"
                        % (p.tiers[tier], addr, name, size),
                        flush=True,
                    )
                    self.previewed.add(work_id.key(addr))
                    p.done += 1
                    p.launched += 1
                    p.taken.add(work_id.key(addr))
                    return True
                member, backend = p.choose(tier, addr)
                if member is None:
                    blocked.add((tier, work_id.kind(addr)))
                    i += 1
                    continue
                queue.pop(i)
                self.launch(job, member, backend)
                return True
        return False

    def complete(self, folder, spec, row):
        p = self.p
        addr, name, size, layer = spec["job"]
        tier = min(layer, len(p.tiers) - 1)
        if row is None:
            attempt = attempt_since(
                self.build / "attempts.jsonl", spec["attempt_offset"], addr
            )
            if attempt:
                row = error_row(spec, "recovered filed attempt after worker exit")
                row.update(
                    result=attempt["result"],
                    score=attempt.get("score"),
                    checks=attempt.get("checks"),
                )
                atomic_json(folder / "result.json", row)
        started = False
        if work_id.kind(addr) != "function":
            import source_jobs

            state, _ = source_jobs.paths(self.repo, addr)
            started = read(state / "active-attempt.json") == folder.name
            if started and row is None:
                row = error_row(spec, "worker exited without a result")
        if row is None and spec["backend"].partition("@")[2] != "local":
            row = error_row(spec, "VM job error: worker exited without a result")
            row["transport_error"] = True
        if row is None:
            print("requeuing %s: worker exited without a result" % addr, flush=True)
            p.front.append((addr, name, size, tier))
            p.taken.discard(work_id.key(addr))
        else:
            log = self.build / "driver.jsonl"
            row["job_id"] = folder.name
            row["backend"] = spec["backend"]
            row["start_time"] = spec["start_time"]
            row["account"] = spec["account"]
            row["endpoint"] = spec["endpoint"]
            if work_id.kind(addr) != "function" and (
                started or row["result"] in ("match", "giveup")
            ):
                row["layer"] = tier
                source_jobs.finish(self.repo, row, folder.name, batch=p.a.batch_worker)
                if row["result"] == "match":
                    self.need_refill = True
            receipt = folder / "filing.json"
            offset = read(receipt)
            if offset is None:
                offset = log.stat().st_size if log.exists() else 0
                atomic_json(receipt, offset)
            recorded = False
            if log.exists():
                with log.open("rb") as f:
                    f.seek(offset)
                    for line in f:
                        try:
                            if json.loads(line).get("job_id") == folder.name:
                                recorded = True
                                break
                        except ValueError:
                            continue
            if not recorded:
                jsonlog.append(log, json.dumps(row))
            if row.get("vm_rate_limit"):
                p.hit_limit(spec["backend"], row["vm_rate_limit"], row["account"])
            p.filing = folder
            try:
                p.after(row, tier, spec["key"])
            finally:
                p.filing = None
        if work_id.kind(addr) != "function":
            # Inventory can rediscover this same file when a new header becomes available.
            p.taken.discard(work_id.key(addr))
            p.queue[:] = [job for job in p.queue if job[0] != addr]
            self.need_refill = True
        claim = self.build / "claims" / spec["claim"]
        if claim.exists() and claim.read_text() == folder.name:
            claim.unlink()
        p.free(spec["key"])
        p.done_with(spec["backend"], spec["endpoint"], spec["provider"])
        # Save routing, accounting and receipt together. On crash after this replace, adoption only archives.
        self.last_completed = folder.name
        self.save()
        self.archive(folder)
        del self.pending[folder]
        self.received_rate.pop(folder, None)
        proc = self.procs.pop(folder, None)
        if proc:
            proc.poll()

    def collect(self):
        for folder, spec in list(self.pending.items()):
            if time.monotonic() - self.last_config >= 2:
                self.control()
            if (
                self.role.requested()
                or self.p.control.get("handoff")
                and not self.handoff_seen
            ):
                break
            event = read(folder / "rate.json")
            if event and self.received_rate.get(folder) != event:
                self.received_rate[folder] = event
                self.p.openai_wait(event["report"])
            row = read(folder / "result.json")
            if row is None:
                proc = self.procs.get(folder)
                who = read(folder / "child.json")
                running = proc.poll() is None if proc else alive(who)
                if running or surviving_group(who):
                    continue
            # Re-read after observing exit: the final write can race the first read.
            self.complete(folder, spec, row or read(folder / "result.json"))

    def request_commit(self):
        if getattr(self.p.a, "batch_worker", False):
            return
        self.check_commit()
        if (
            (self.root / "commit-request.json").exists()
            or self.p.commit_held
            or self.p.a.dry_run
        ):
            return
        request = dict(id=secrets.token_hex(16), push=self.p.a.push)
        atomic_json(self.root / "commit-request.json", request)
        self.start_maintenance("commit")

    def start_maintenance(self, name):
        lock = FileLock(self.root / (name + ".lock"))
        if lock.acquire():
            lock.close()
            detach(
                [sys.executable, str(self.repo / "tools/drive_jobs.py"), "--" + name],
                self.repo,
            )

    def check_commit(self):
        if getattr(self.p.a, "batch_worker", False):
            return
        request = read(self.root / "commit-request.json")
        if not request:
            return
        result = read(self.root / "commit-result.json", {})
        if result.get("id") == request["id"]:
            self.p.commit_held = result["status"] == "held"
            (self.root / "commit-request.json").unlink(missing_ok=True)
        else:
            self.start_maintenance("commit")

    def sync(self):
        p = self.p
        if getattr(p.a, "batch_worker", False) or not p.a.sync_minutes or p.a.dry_run:
            return
        stamp = self.root / "sync.json"
        done = read(stamp, {})
        if done.get("changed") and done.get("end", 0) > self.last_scan:
            self.need_refill = True
            self.last_scan = done["end"]
        now = time.time()
        if now - max(done.get("end", 0), self.last_sync) >= p.a.sync_minutes * 60:
            self.start_maintenance("sync")
            self.last_sync = now

    def refill(self):
        # Inventory can take minutes. The read-only scan is disposable during handoff.
        # Only the owner publishes its queue or triage, after excluding jobs claimed since the scan.
        p = self.p
        if self.refilling:
            if not self.refilling.done():
                return
            try:
                snapshot, triage = self.refilling.result()
                if not self.need_refill:
                    skip = p.taken | {work_id.key(j[0]) for j in p.front}
                    for item in triage:
                        if self.role.requested():
                            return
                        if time.monotonic() - self.last_config >= 2:
                            self.control()
                            if (
                                self.need_refill
                                or p.control.get("handoff")
                                and not self.handoff_seen
                            ):
                                self.refilling = None
                                self.need_refill = True
                                return
                        if not p.a.dry_run and work_id.key(item[0]) not in skip:
                            p.to_triage(*item)
                    p.queue = [
                        j for j in snapshot.queue if work_id.key(j[0]) not in skip
                    ]
                    p.meta.update(
                        {
                            work_id.key(j[0]): snapshot.meta[work_id.key(j[0])]
                            for j in p.queue
                        }
                    )
            except Exception as exc:
                print("queue scan failed: %r" % exc, flush=True)
            self.refilling = None
            p.last_refill = time.time()
        if (
            p.requeued_since_refill()
            or not p.queue
            and time.time() - p.last_refill > p.a.refill_seconds
        ):
            self.need_refill = True
        if not self.need_refill:
            return
        self.need_refill = False
        snapshot = copy.copy(p)
        snapshot.a, snapshot.front, snapshot.taken = (
            copy.copy(p.a),
            list(p.front),
            set(p.taken),
        )
        snapshot.queue, snapshot.meta, triage = [], {}, []
        snapshot.to_triage = lambda *args: triage.append(args)
        future = self.refilling = Future()

        def scan():
            try:
                snapshot.refill()
                future.set_result((snapshot, triage))
            except Exception as exc:
                future.set_exception(exc)

        threading.Thread(target=scan, daemon=True).start()

    def serve(self):
        p = self.p
        print(
            "driver ready: tiers %s, %d adopted job(s)"
            % (p.a.tiers, len(self.pending)),
            flush=True,
        )
        while True:
            try:
                if time.monotonic() - self.last_config >= 2:
                    self.control()
                if self.handoff():
                    self.save()
                    print("handed off %d active job(s)" % len(self.pending), flush=True)
                    return
                if time.monotonic() >= self.next_collect:
                    if (
                        (self.repo / ".git").exists()
                        and not p.a.batch_worker
                        and not p.a.dry_run
                        and time.monotonic() >= self.next_verify
                        and (self.verifier is None or self.verifier.poll() is not None)
                    ):
                        self.next_verify = time.monotonic() + 15
                        self.verifier = detach(
                            [sys.executable, str(self.repo / "tools/batch_verify.py")],
                            self.repo,
                        )
                    self.check_commit()
                    self.collect()
                    self.next_collect = time.monotonic() + 0.4
                if p.should_stop() or self.stopping:
                    if not self.pending:
                        break
                else:
                    self.sync()
                    self.refill()
                    if (
                        self.role.requested()
                        or p.control.get("handoff")
                        and not self.handoff_seen
                    ):
                        continue
                    if self.dispatch():
                        self.idle = None
                        continue
                    eligible_front = any(
                        work_id.selected(job[0], p.a.work)
                        and (
                            work_id.kind(job[0]) != "function"
                            or p.a.min <= job[2] <= p.a.max_size
                        )
                        and work_id.key(job[0]) not in self.previewed
                        for job in p.front
                    )
                    if p.last_refill and not (
                        eligible_front
                        or p.queue
                        or self.pending
                        or p.a.forever
                        or p.control.get("pause")
                    ):
                        self.idle = self.idle or time.monotonic()
                        if (
                            not self.refilling
                            and time.monotonic() - self.idle >= p.a.idle_seconds
                        ):
                            break
                    else:
                        self.idle = None
                time.sleep(0.35)
            except KeyboardInterrupt:
                if self.stopping:
                    self.save()
                    return
                self.stopping = True
        if p.a.commit_every and not p.a.dry_run:
            p.commit()
        self.save(fresh=True)
        p.summary()


def sync_once():
    from daodb import REPO
    import sync_upstream

    root = REPO / "build/jobs"
    lock = FileLock(root / "sync.lock")
    if lock.acquire():
        changed = False
        try:
            with (
                (root / "sync.log").open("a", encoding="utf-8") as f,
                contextlib.redirect_stdout(f),
            ):
                try:
                    changed = sync_upstream.run().get("changed")
                except Exception as exc:
                    print("upstream sync failed: %r" % exc, flush=True)
                    changed = False
        finally:
            atomic_json(
                root / "sync.json", dict(end=time.time(), changed=bool(changed))
            )
            lock.close()


def commit_once():
    from daodb import REPO
    import gitsync

    root = REPO / "build/jobs"
    lock = FileLock(root / "commit.lock")
    if not lock.acquire():
        return
    try:
        with (root / "commit.log").open("a", encoding="utf-8") as log:
            while True:
                request = read(root / "commit-request.json")
                if (
                    not request
                    or read(root / "commit-result.json", {}).get("id") == request["id"]
                ):
                    return
                try:
                    status = gitsync.commit_and_push(
                        push=request["push"],
                        log=lambda m: print(m, file=log, flush=True),
                    )
                except Exception as exc:
                    print("commit failed: %r" % exc, file=log, flush=True)
                    status = "failed"
                atomic_json(
                    root / "commit-result.json", dict(id=request["id"], status=status)
                )
                if status == "held":
                    return
    finally:
        lock.close()


if __name__ == "__main__":
    if sys.argv[1:] == ["--sync"]:
        sync_once()
    elif sys.argv[1:] == ["--commit"]:
        commit_once()
