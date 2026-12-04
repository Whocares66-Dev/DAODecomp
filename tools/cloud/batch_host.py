"""VM-side batch inbox, snapshot export and boot-task supervisor. No network operations."""

import argparse
import contextlib
import json
import os
from pathlib import Path
import re
import shutil
import subprocess
import sys
import threading
import time
import tempfile
import traceback
import zipfile
from collections import Counter, deque

import psutil

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import work_id
import worker_host as sync


def load(path, default=None):
    try:
        return json.loads(path.read_bytes())
    except FileNotFoundError:
        return default


def save(path, data):
    sync.atomic(path, json.dumps(data, ensure_ascii=True).encode())


def checked(value, pattern):
    if not isinstance(value, str) or not re.fullmatch(pattern, value):
        raise ValueError("invalid batch identifier or address")
    return value


def address(value):
    return work_id.validate(value)


def batch_id(value):
    return checked(value, r"[0-9a-f]{32}")


@contextlib.contextmanager
def exclusive(path):
    """A kernel lock is released on process death, including mid-transfer."""
    import msvcrt

    path.parent.mkdir(parents=True, exist_ok=True)
    with path.open("a+b") as f:
        f.seek(0)
        msvcrt.locking(f.fileno(), msvcrt.LK_NBLCK, 1)
        try:
            yield
        finally:
            f.seek(0)
            msvcrt.locking(f.fileno(), msvcrt.LK_UNLCK, 1)


def records(path, offset=0):
    """Byte positions only advance over complete, valid JSONL records."""
    if not path.exists():
        if offset:
            raise ValueError("attempt log disappeared")
        return
    with path.open("rb") as stream:
        stream.seek(0, 2)
        if offset > stream.tell():
            raise ValueError("attempt log shrank")
        stream.seek(offset)
        for line in stream:
            if not line.endswith(b"\n"):
                return
            yield stream.tell(), json.loads(line)


def alive(identity):
    if not identity:
        return False
    try:
        return psutil.Process(identity["pid"]).create_time() == identity["birth"]
    except psutil.NoSuchProcess:
        return False


def tail(path, n):
    if not path.exists():
        return []
    with path.open("rb") as f:
        f.seek(0, 2)
        position = f.tell()
        blocks = []
        lines = 0
        while position and lines <= n:
            count = min(position, 32768)
            position -= count
            f.seek(position)
            data = f.read(count)
            blocks.append(data)
            lines += data.count(b"\n")
    return b"".join(reversed(blocks)).decode("utf-8", "replace").splitlines()[-n:]


class Host:
    def __init__(self, root, home):
        self.root = root
        self.repo = root / "DAODecomp"
        self.spool = root / "batch"
        self.secret = home / ".dao-batch"
        self.waves = self.spool / "waves"
        self.waves.mkdir(parents=True, exist_ok=True)
        self.secret.mkdir(parents=True, exist_ok=True)
        sync.REPO = self.repo
        sync.STATE = self.repo / "build/out/vm-worker"
        sync.ROOTS = dict(
            tables=root / "DAOAddressLibrary/data",
            exports=root / "DAOAddressLibrary/build/for-decomp",
            facts=root / "paragon-chain/facts",
            vtables=root / "paragon-chain/vtables",
        )

    def manifests(self):
        return sorted(
            (load(p) for p in self.waves.glob("*/received.json")),
            key=lambda m: m["received"],
        )

    def inventory(self):
        return {m["id"]: m["addresses"] for m in self.manifests()}

    def snapshot(self):
        with exclusive(self.spool / "activation.lock"):
            if any(
                not (self.waves / m["id"] / "ready.json").exists()
                for m in self.manifests()
            ):
                raise RuntimeError("a received batch is awaiting activation")
            save(self.spool / "snapshot.json", sync.snapshot())

    def publish(self, key):
        with exclusive(self.spool / "publish.lock"):
            self._publish(key)

    def cancel(self, key):
        wave = self.waves / batch_id(key)
        with exclusive(self.spool / "publish.lock"):
            if not (wave / "received.json").exists():
                save(wave / "cancelled.json", True)

    def _publish(self, key):
        wave = self.waves / batch_id(key)
        if (wave / "cancelled.json").exists():
            raise ValueError("reservation has been reclaimed")
        if (wave / "received.json").exists():
            return
        manifest = load(self.spool / "delivery.json")
        if manifest["id"] != key or not manifest["addresses"]:
            raise ValueError("unexpected delivery")
        for addr in manifest["addresses"]:
            address(addr)
        wave.mkdir(exist_ok=True)
        for name in ("update.zip", "context.zip"):
            dest = wave / name
            if not dest.exists():
                src = self.spool / name
                if sync.digest(src) != manifest["sha256"][name]:
                    raise ValueError("incomplete upload")
                os.replace(src, dest)
            elif sync.digest(dest) != manifest["sha256"][name]:
                # A retry may have regenerated the archive before publication.
                src = self.spool / name
                if sync.digest(src) != manifest["sha256"][name]:
                    raise ValueError("inconsistent retry")
                os.replace(src, dest)
        for suffix in ("env", "login"):
            if not (self.secret / (key + "." + suffix)).is_file():
                raise ValueError("batch credential transfer incomplete")
        manifest["received"] = time.time()
        save(wave / "received.json", manifest)

    def activate(self, m):
        wave = self.waves / m["id"]
        work = wave / "work"
        with exclusive(self.spool / "activation.lock"):
            # The mirror has no agent outputs. Only the supervisor changes it, between batches.
            sync.STATE.mkdir(parents=True, exist_ok=True)
            sync.apply(wave / "update.zip", m["head"], resume=True, install_env=False)
            if not work.exists():
                with tempfile.TemporaryDirectory(dir=wave) as tmp:
                    checkout = Path(tmp) / "checkout"
                    sync.git(
                        self.repo,
                        "clone",
                        "--shared",
                        "--branch",
                        "master",
                        str(self.repo),
                        str(checkout),
                    )
                    os.replace(checkout, work)
            with zipfile.ZipFile(wave / "update.zip") as z:
                for rel in json.loads(z.read("plan.json"))["overlay"]:
                    dest = sync.source_path(work, rel)
                    if (self.repo / rel).is_file():
                        sync.atomic(dest, (self.repo / rel).read_bytes())
                    else:
                        dest.unlink(missing_ok=True)
            for pattern in sync.PACKET_FILES:
                for p in self.repo.glob(pattern):
                    sync.atomic(work / p.relative_to(self.repo), p.read_bytes())
            build = work / "build"
            build.mkdir(exist_ok=True)
            with zipfile.ZipFile(wave / "context.zip") as z:
                for name in z.namelist():
                    if re.fullmatch(r"class-proposals/[0-9a-f]{64}\.json", name):
                        sync.atomic(build / name, z.read(name))
                        continue
                    if name.startswith("function-bases/"):
                        token = name[len("function-bases/") : -5]
                        if (
                            not name.endswith(".json")
                            or address(token) not in m["addresses"]
                            or work_id.kind(token) != "function"
                        ):
                            raise ValueError("unexpected function checkout")
                        sync.atomic(
                            build / "work-packets" / token / "delivered-bases.json",
                            z.read(name),
                        )
                        continue
                    if name.startswith("work/"):
                        _, token, rel = name.split("/", 2)
                        jobs = {
                            work_id.filename(j): j
                            for j in m["addresses"]
                            if work_id.kind(j) != "function"
                        }
                        if token not in jobs:
                            raise ValueError("unexpected work packet")
                        base = build / "work-packets" / token
                        if rel == "plan.json":
                            payload = z.read(name)
                            sync.atomic(base / rel, payload)
                            bases = json.loads(payload).get("edit_bases")
                            if bases:
                                save(
                                    work / "scratch" / token / ".class-bases.json",
                                    bases,
                                )
                        else:
                            dest = sync.safe_path(work / "scratch" / token, rel)
                            if rel != "packet.md" and dest.suffix not in (
                                ".cpp",
                                ".h",
                                ".hpp",
                            ):
                                raise ValueError("invalid draft path")
                            sync.atomic(dest, z.read(name))
                        continue
                    if name not in (
                        "requeue.jsonl",
                        "attempts.jsonl",
                        "queue-include.txt",
                    ) and not re.fullmatch(r"attempts/0x[0-9A-F]{8}\.cpp", name):
                        raise ValueError("invalid queue context")
                    sync.atomic(build / name, z.read(name))
            # An upstream match can land between reservation and the git snapshot, including in a consolidated file.
            selected = set(m["addresses"])
            for source in (work / "src").rglob("*.cpp"):
                for raw in re.findall(
                    rb"//\s*FUNCTION:\s*(0x[0-9a-fA-F]+)", source.read_bytes()
                ):
                    addr = "0x%08X" % int(raw, 16)
                    if addr in selected:
                        save(
                            build / "triage" / (addr + ".json"),
                            dict(
                                address=addr,
                                name=source.stem,
                                size=None,
                                reason="already matched in delivered source",
                                best_code=source.relative_to(work).as_posix(),
                                attempts=[],
                                runs=[],
                            ),
                        )
            sync.atomic(
                self.secret / "api.env", (self.secret / (m["id"] + ".env")).read_bytes()
            )
            login = self.secret / (m["id"] + ".login")
            auth = self.secret / "codex/auth.json"
            if (
                not auth.exists()
                or load(self.spool / "login-version.json") != m["login_version"]
            ):
                sync.atomic(auth, login.read_bytes())
                save(self.spool / "login-version.json", m["login_version"])
            sync.atomic(wave / "only.txt", ("\n".join(m["addresses"]) + "\n").encode())
            attempts = build / "attempts.jsonl"
            save(
                wave / "ready.json",
                dict(start=attempts.stat().st_size if attempts.exists() else 0),
            )
        for suffix in ("env", "login"):
            (self.secret / (m["id"] + "." + suffix)).unlink(missing_ok=True)

    def terminal(self, m):
        wave = self.waves / m["id"]
        ready = load(wave / "ready.json")
        if ready is None:
            return set()
        build = wave / "work/build"
        matched = {
            r["address"]
            for _, r in records(build / "attempts.jsonl", ready["start"])
            if r["result"] == "match"
        }
        triaged = {
            a
            for a in m["addresses"]
            if (build / "triage" / (work_id.filename(a) + ".json")).exists()
        }
        active = {
            s["job"][0]
            for path in (build / "jobs/active").glob("*/job.json")
            if (s := load(path))
        }
        return (set(m["addresses"]) & (matched | triaged)) - active

    def export(self):
        cursors = load(self.spool / "request.json", {})
        dest = self.spool / "results.zip"
        info = []
        with zipfile.ZipFile(dest.with_suffix(".part"), "w", zipfile.ZIP_DEFLATED) as z:
            for m in self.manifests():
                key = m["id"]
                wave = self.waves / key
                work = wave / "work"
                ready = load(wave / "ready.json")
                if ready is None:
                    continue
                cursor = cursors.get(key, {})
                done = self.terminal(m) - set(cursor.get("done", []))
                start = cursor.get("offset", ready["start"])
                if start < ready["start"]:
                    raise ValueError("cursor points into seed history")
                rows = []
                for end, r in records(work / "build/attempts.jsonl", start):
                    if address(r["address"]) in m["addresses"]:
                        rows.append((end, r))
                    else:  # e.g. a twin filed along the way: not the VM's to report (2026-11-22 01:11)
                        print(
                            "export: skipping %s, outside batch %s"
                            % (r["address"], key),
                            file=sys.stderr,
                            flush=True,
                        )
                for end, r in rows:
                    addr = address(r["address"])
                    if addr not in m["addresses"]:
                        # e.g. a twin filed along the way: not claimed for the VM, so never filed from here; one such
                        # row used to fail the whole export and block every result (2026-11-22 01:11)
                        print(
                            "export: skipping %s, outside batch %s" % (addr, key),
                            file=sys.stderr,
                            flush=True,
                        )
                        continue
                    envelope = {}
                    if r.get("class_proposal"):
                        digest = checked(r["class_proposal"], r"[0-9a-f]{64}")
                        payload = (
                            work / "build/class-proposals" / (digest + ".json")
                        ).read_bytes()
                        z.writestr(key + "/proposals/" + str(end) + ".json", payload)
                        envelope = json.loads(payload)
                    if (
                        work_id.kind(addr) != "function"
                        and r["result"] != "match"
                        and r.get("event")
                    ):
                        state = work / "build/work-packets" / work_id.filename(addr)
                        attempt = state / "attempts" / batch_id(r["event"])
                        plan = load(state / "plan.json", {})
                        prefix = key + "/draft/" + str(end) + "/"
                        if r.get("archive_attempt"):
                            archive = (
                                work
                                / "build/consolidate/attempts"
                                / state.name
                                / ("attempt-%02d" % r["archive_attempt"])
                            )
                            for label in ("source", "header"):
                                if (
                                    plan.get(label)
                                    and (
                                        path := sync.safe_path(archive, plan[label])
                                    ).is_file()
                                ):
                                    z.write(path, prefix + label)
                            # a missing file in one job's archive must not abort the whole export (2026-11-22 14:43:
                            # a header job with no classcheck.json stopped every collect)
                            # header adoption jobs write their last check as source_check.json
                            last = next(
                                (
                                    archive / n
                                    for n in (
                                        (
                                            "classcheck.json"
                                            if plan.get("cls")
                                            else "daocheck.json"
                                        ),
                                        "source_check.json",
                                    )
                                    if (archive / n).is_file()
                                ),
                                None,
                            )
                            for src, dst in (
                                (archive / "check.json", "best.json"),
                                (archive / "agent-last.json", "agent-last.json"),
                                (last, "last.json"),
                            ):
                                if src is not None and src.is_file():
                                    z.write(src, prefix + dst)
                        else:  # wave produced by the earlier worker
                            for label in ("source", "header"):
                                if (
                                    plan.get(label)
                                    and (path := attempt / label).is_file()
                                ):
                                    z.write(path, prefix + label)
                    if r["result"] == "match":
                        if work_id.kind(addr) != "function":
                            token = work_id.filename(addr)
                            state = work / "build/work-packets" / token
                            plan = load(state / "plan.json")
                            for label in ("source", "header"):
                                if plan[label]:
                                    z.write(
                                        sync.safe_path(state / "result", plan[label]),
                                        key + "/match/" + token + "." + label,
                                    )
                            continue
                        if envelope:
                            z.writestr(
                                key + "/match/" + addr + ".cpp",
                                envelope["candidate"].encode("utf-8"),
                            )
                            continue
                        path = sync.safe_path(work, r["file"])
                        if (
                            not path.is_relative_to(work / "src")
                            or path.suffix != ".cpp"
                        ):
                            raise ValueError("invalid matched source")
                        name = key + "/match/" + addr + ".cpp"
                        if name not in z.NameToInfo:
                            z.write(path, name)
                for addr in done | {r["address"] for _, r in rows}:
                    for kind, filename in [
                        ("attempts", work_id.filename(addr) + ".cpp"),
                        ("triage", work_id.filename(addr) + ".json"),
                    ]:
                        p = work / "build" / kind / filename
                        if p.exists():
                            z.write(p, key + "/" + kind + "/" + filename)
                            if kind == "attempts":
                                marker = re.search(
                                    rb" \[class-proposal ([0-9a-f]{64})\]",
                                    p.read_bytes().splitlines()[0],
                                )
                                if marker:
                                    artifact = marker[1].decode() + ".json"
                                    name = key + "/best-proposals/" + artifact
                                    if name not in z.NameToInfo:
                                        z.write(
                                            work / "build/class-proposals" / artifact,
                                            name,
                                        )
                info.append(dict(id=key, start=start, rows=rows, done=sorted(done)))
            z.writestr("results.json", json.dumps(info))
        os.replace(dest.with_suffix(".part"), dest)

    WAVES = 2  # waves run at once: the next starts while the current one finishes its slow tail (2026-11-22)

    def running_waves(self):
        return [
            m
            for m in self.manifests()
            if not (self.waves / m["id"] / "finished.json").exists()
        ][: self.WAVES]

    def active(self):
        manifests = self.manifests()
        return next(
            (
                m
                for m in manifests
                if not (self.waves / m["id"] / "finished.json").exists()
            ),
            None,
        )

    def heartbeat(self):
        now = time.time()
        manifests = self.manifests()
        active = self.active()
        counts = {15: Counter(), 60: Counter()}
        errors = deque(maxlen=20)
        last_result = 0
        left = 0
        running = Counter()
        accounts = {}
        work_since = None
        log = self.spool / "pipeline.log"
        for m in manifests:
            wave = self.waves / m["id"]
            build = wave / "work/build"
            remaining = len(m["addresses"]) - len(self.terminal(m))
            left += remaining
            if remaining and work_since is None:
                work_since = m["received"]
            for _, row in records(build / "driver.jsonl"):
                end = row.get("start_time", 0) + (row.get("seconds") or 0)
                last_result = max(last_result, end)
                result = (
                    row["result"] if row["result"] in ("match", "giveup") else "error"
                )
                if row.get("backend") and row.get("account"):
                    accounts[row["backend"]] = row["account"]
                if result == "error":
                    errors.append(
                        dict(
                            time=end,
                            address=row["address"],
                            runner=row.get("backend"),
                            report=row.get("report") or "",
                        )
                    )
                for minutes in counts:
                    if end >= now - minutes * 60:
                        counts[minutes][result] += 1
        state, owner = {}, None
        if active:
            build = self.waves / active["id"] / "work/build"
            state = load(build / "jobs/scheduler.json", {})
            owner = load(build / "driver-owner.json")
        for m in (
            self.running_waves()
        ):  # every wave that is running, not only the oldest (two may overlap)
            for p in (self.waves / m["id"] / "work/build/jobs/active").glob(
                "*/job.json"
            ):
                spec = load(p)
                if spec and alive(load(p.with_name("child.json"))):
                    running[spec["backend"]] += 1
                    accounts[spec["backend"]] = spec.get("account")
        breaker = state.get("paused_until", 0)
        quota = {
            k: v
            for key in ("backend_out", "account_out")
            for k, v in state.get(key, {}).items()
            if v > now
        }
        runner_quota = {
            b: max(quota.get(account, 0), quota.get(b, 0))
            for b, account in accounts.items()
        }
        control = state.get("overrides", {})
        status = dict(
            time=now,
            active=active and active["id"],
            pid=(owner or {}).get("pid"),
            alive=alive(owner),
            running=running,
            results=counts,
            errors=list(errors),
            left=left,
            last_result=last_result,
            work_since=work_since,
            breaker_until=breaker,
            pause=bool(
                control.get("pause")
                or control.get("stop")
                or (self.spool / "stopped").exists()
            ),
            quota_out=quota,
            quota_by_runner=runner_quota,
            cpu=psutil.cpu_percent(interval=0.1),
            free_disk=shutil.disk_usage(self.root).free,
            pipeline_exit=load(self.spool / "last-exit.json"),
            tail=tail(log, 200),
        )
        save(self.repo / "build/vm-status.json", status)
        return status

    def supervise(self):
        def monitor():
            while True:
                try:
                    self.heartbeat()
                except Exception as exc:
                    print("heartbeat failed:", type(exc).__name__, flush=True)
                time.sleep(55)

        threading.Thread(target=monitor, daemon=True).start()
        with exclusive(self.spool / "supervisor.lock"):
            procs = {}  # wave id -> Popen of its driver
            retry_after = {}  # wave id -> time: after a crash, wait 2 minutes (the heartbeat shows it down, the alarm fires)
            while True:
                if (self.spool / "stopped").exists():
                    time.sleep(3)
                    continue
                for m in self.running_waves():
                    wave = self.waves / m["id"]
                    if not (wave / "ready.json").exists():
                        self.activate(m)
                    work = wave / "work"
                    p = procs.get(m["id"])
                    if p is not None and p.poll() is None:
                        continue
                    if time.time() < retry_after.get(m["id"], 0):
                        continue
                    if p is not None:  # its driver exited
                        procs.pop(m["id"])
                        rc = p.returncode
                        if not (self.spool / "stopped").exists() and (
                            rc or self.terminal(m) != set(m["addresses"])
                        ):
                            save(
                                self.spool / "last-exit.json",
                                dict(time=time.time(), batch=m["id"], code=rc),
                            )
                            self.heartbeat()
                            retry_after[m["id"]] = time.time() + 120
                            continue
                    if alive(load(work / "build/driver-owner.json")):
                        continue  # a driver from before a supervisor restart still owns it
                    if self.terminal(m) == set(m["addresses"]) and not any(
                        (work / "build/jobs/active").glob("*/job.json")
                    ):
                        save(wave / "finished.json", time.time())
                        continue
                    env = dict(
                        os.environ,
                        DAO_ADDRLIB=str(self.root / "DAOAddressLibrary"),
                        DAO_EXE=str(self.root / "game/DAOrigins.exe"),
                        CHAIN_CACHE=str(self.root / "paragon-chain"),
                        CODEX_HOME=str(self.secret / "codex"),
                        OPENAI_API_KEY=(self.secret / "api.env")
                        .read_text()
                        .strip()
                        .removeprefix("OPENAI_API_KEY="),
                        DAO_BATCH_DRAIN=str(self.spool / "stopped"),
                        PYTHONIOENCODING="utf-8",
                    )
                    cap = str(min(8, os.cpu_count() or 1))
                    kinds = {work_id.kind(job) for job in m["addresses"]}
                    selection = (
                        ["--work", "adopt"]
                        if "adopt" in kinds
                        else ["--work", "both" if "function" in kinds else "classes"]
                        if "class" in kinds
                        else []
                    )
                    cmd = [
                        sys.executable,
                        "-u",
                        "tools/drive.py",
                        "--only",
                        str(wave / "only.txt"),
                        "--batch-worker",
                        *selection,
                        "--tiers",
                        "terra|terra:api,sol|sol:api,astra",
                        "--parallel",
                        cap,
                        "--max-parallel",
                        cap,
                        "--min",
                        "1",
                        "--max-size",
                        "2147483647",
                        "--ramp-start",
                        "2",
                        "--ramp-step",
                        "1",
                        "--idle-seconds",
                        "5",
                        "--refill-seconds",
                        "15",
                        "--control",
                        str(self.repo / "build/control.json"),
                        "--commit-every",
                        "0",
                        "--no-push",
                        "--sync-minutes",
                        "0",
                    ]
                    log = (self.spool / "pipeline.log").open("ab")
                    procs[m["id"]] = subprocess.Popen(
                        cmd,
                        cwd=work,
                        env=env,
                        stdin=subprocess.DEVNULL,
                        stdout=log,
                        stderr=log,
                    )
                    log.close()
                time.sleep(3)


def main():
    p = argparse.ArgumentParser()
    p.add_argument(
        "op", choices=["snapshot", "inventory", "publish", "cancel", "export", "serve"]
    )
    p.add_argument("key", nargs="?")
    a = p.parse_args()
    root = Path(r"C:\dao")
    os.environ["PATH"] = os.pathsep.join(
        [
            str(root / "cli"),
            r"C:\Program Files\nodejs",
            r"C:\Program Files\Python311",
            r"C:\Program Files\Git\cmd",
            os.environ["PATH"],
        ]
    )
    os.environ.update(
        GIT_CONFIG_COUNT="1",
        GIT_CONFIG_KEY_0="safe.directory",
        GIT_CONFIG_VALUE_0=(root / "DAODecomp").as_posix(),
    )
    h = Host(root, Path.home())
    if a.op == "inventory":
        print(json.dumps(h.inventory()))
    elif a.op in ("publish", "cancel"):
        getattr(h, a.op)(a.key)
    elif a.op == "export":
        with exclusive(h.spool / "export.lock"):
            h.export()
    elif a.op == "serve":
        with (h.spool / "supervisor.log").open(
            "a", encoding="utf-8", buffering=1
        ) as log:
            with contextlib.redirect_stdout(log), contextlib.redirect_stderr(log):
                try:
                    h.supervise()
                except Exception:
                    traceback.print_exc()
                    raise SystemExit(1) from None
    else:
        getattr(h, a.op)()


if __name__ == "__main__":
    main()
