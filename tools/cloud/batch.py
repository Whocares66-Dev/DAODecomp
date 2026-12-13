"""Transfer durable batches to the independent Windows VM driver. Run from the repository root."""

import argparse
import base64
from concurrent.futures import ThreadPoolExecutor
from functools import partial
import json
import os
import re
from pathlib import Path
import subprocess
import sys
import tempfile
import threading
import time
import uuid
import zipfile

HERE = Path(__file__).resolve().parent
sys.path[:0] = [str(HERE.parent), str(HERE)]
import work_id  # noqa: E402
import source_jobs  # noqa: E402
import class_edits  # noqa: E402
import accept  # noqa: E402
import triage  # noqa: E402
import daodb  # noqa: E402
import drive  # noqa: E402
import jsonlog  # noqa: E402
import batch_host as protocol  # noqa: E402
from cloud import remote  # noqa: E402
from cloud.worker_host import atomic, digest  # noqa: E402
from drive_jobs import FileLock, contain_worker, read  # noqa: E402

VM_DIR = "C:/dao/batch/"
VM_STATUS = "C:/dao/DAODecomp/build/vm-status.json"


def write(path, value):
    protocol.save(path, value)


def clock():
    return time.strftime("%Y-%m-%dT%H:%M:%S%z")


class Transport:
    def __init__(self, instance):
        self.instance = instance

    def command(self, command, timeout=120):
        cmd = [
            *remote.ssh_base("ssh", self.instance),
            "-T",
            remote.user_host(),
            command,
        ]
        r = subprocess.run(
            cmd,
            stdin=subprocess.DEVNULL,
            capture_output=True,
            timeout=timeout,
            check=False,
        )
        if r.returncode:
            raise RuntimeError("VM command exited with status %d" % r.returncode)
        return r.stdout.decode("utf-8-sig").strip()

    def ps(self, script, timeout=120):
        payload = base64.b64encode(
            ("$ErrorActionPreference='Stop'; " + script).encode("utf-16-le")
        ).decode()
        # Avoid echoing a long encoded command in any error.
        try:
            return self.command(
                "powershell -NoProfile -NonInteractive -EncodedCommand " + payload,
                timeout,
            )
        except RuntimeError:
            raise RuntimeError("VM PowerShell setup failed") from None

    def put(self, source, target):
        source = Path(source).resolve()
        cmd = [
            *remote.ssh_base("scp", self.instance),
            source.name,
            remote.user_host() + ":" + target,
        ]
        result = subprocess.run(
            cmd,
            cwd=source.parent,
            stdin=subprocess.DEVNULL,
            capture_output=True,
            timeout=600,
            check=False,
        )
        if result.returncode:
            raise RuntimeError("VM upload failed (SCP exit %d)" % result.returncode)

    def get(self, source, dest, timeout=600):
        r = subprocess.run(
            [
                *remote.ssh_base("scp", self.instance),
                remote.user_host() + ":" + source,
                str(dest),
            ],
            stdin=subprocess.DEVNULL,
            capture_output=True,
            timeout=timeout,
            check=False,
        )
        if r.returncode:
            raise RuntimeError("VM download failed: " + source)

    def bootstrap(self):
        self.ps(
            "New-Item -Force -ItemType Directory C:/dao/batch,(Join-Path $env:USERPROFILE '.dao-batch') | Out-Null"
        )
        self.put(HERE.parent / "work_id.py", VM_DIR + "work_id.py.new")
        self.ps(
            "Move-Item -Force -LiteralPath 'C:/dao/batch/work_id.py.new' -Destination 'C:/dao/batch/work_id.py'"
        )
        for name in ("worker_host.py", "batch_host.py", "batch_task.ps1"):
            self.put(HERE / name, VM_DIR + name + ".new")
            self.ps(
                "Move-Item -Force -LiteralPath 'C:/dao/batch/%s.new' -Destination 'C:/dao/batch/%s'"
                % (name, name)
            )

    def host(self, op, key=""):
        if key:
            protocol.batch_id(key)
        protocol.checked(op, r"snapshot|export|inventory|publish|cancel")
        try:
            return self.ps(
                r"& 'C:\Program Files\Python311\python.exe' -u C:\dao\batch\batch_host.py "
                + op
                + " "
                + key
                + "; if ($LASTEXITCODE) { throw 'VM batch command failed' }",
                timeout=1800,
            )
        except RuntimeError as exc:
            raise RuntimeError("VM " + op + " failed") from exc

    def task(self, action):
        return self.command(
            r"powershell -NoProfile -NonInteractive -ExecutionPolicy Bypass -File C:\dao\batch\batch_task.ps1 "
            + action
        )


def queue_order(repo, policies=None):
    args = drive.parser().parse_args([])
    prior = read(repo / "build/driver-defaults.json", {})
    for k, v in prior.items():
        if k in vars(args):
            setattr(args, k, v)
    p = drive.Pipeline(args)
    p.read_control()
    # The planner can observe exhausted tiers without writing coordinator triage.
    p.to_triage = lambda *args: None
    p.refill()
    state = read(repo / "build/jobs/scheduler.json", {})
    front = [job[0] for job, _ in state.get("front", [])]
    if front:
        import next as picker

        unavailable = picker.matched() | picker.claimed()
        only = (
            {
                work_id.key(x)
                for x in Path(args.only).read_text().splitlines()
                if x.strip()
            }
            if args.only
            else None
        )
        front = [
            job[0]
            for job, _ in state.get("front", [])
            if work_id.selected(job[0], args.work)
            and (
                work_id.kind(job[0]) != "function"
                or args.min <= job[2] <= args.max_size
            )
            and work_id.key(job[0]) not in unavailable
            and (only is None or work_id.key(job[0]) in only)
            and not (repo / "build/claims" / work_id.filename(job[0])).exists()
            and not (
                repo / "build/triage" / (work_id.filename(job[0]) + ".json")
            ).exists()
        ]
    active = {
        s["job"][0]
        for path in (repo / "build/jobs/active").glob("*/job.json")
        if (s := read(path))
    }
    if policies is not None:
        policies.update({k: v for k, v in p.meta.items() if isinstance(k, str)})
        policies.update(
            {
                job[0]: dict(meta, layer=job[3])
                for job, meta in state.get("front", [])
                if work_id.kind(job[0]) != "function"
            }
        )
    return list(
        dict.fromkeys(
            addr
            for addr in [*front, *(job[0] for job in p.queue)]
            if addr not in active
        )
    )


class Coordinator:
    def __init__(self, repo, transport):
        self.repo, self.transport = repo, transport
        self.build = repo / "build"
        self.vm = self.build / "vm"
        self.vm.mkdir(parents=True, exist_ok=True)
        self.plans = self.vm / "batches"
        self.plans.mkdir(exist_ok=True)
        self.name = transport.instance

    def alarm(self, message):
        jsonlog.append(self.vm / "alarms.log", clock() + " ALARM " + message)
        print("ALARM " + message, file=sys.stderr, flush=True)

    def manifests(self):
        return [read(p) for p in self.plans.glob("*.json")]

    def label(self, key):
        return "vm-batch " + self.name + " " + protocol.batch_id(key)

    def owned(self, addr, key):
        try:
            return (
                self.build / "claims" / work_id.filename(addr)
            ).read_text() == self.label(key)
        except FileNotFoundError:
            return False

    def release(self, addr, key):
        if self.owned(addr, key):
            (self.build / "claims" / work_id.filename(addr)).unlink()

    def held(self):
        response = json.loads(self.transport.host("inventory"))
        if not isinstance(response, dict):
            raise ValueError("invalid VM inventory")
        for key, addrs in response.items():
            protocol.batch_id(key)
            if not isinstance(addrs, list) or not addrs:
                raise ValueError("invalid VM batch")
            for addr in addrs:
                protocol.address(addr)
        return response

    def reserve(self, limit):
        path = self.vm / "pending.json"
        pending = read(path)
        claims = self.build / "claims"
        claims.mkdir(exist_ok=True)
        if pending is None:
            key = uuid.uuid4().hex
            # Persist allocation intent first. Hard links publish a complete claim or nothing.
            policies = {}
            pending = dict(
                id=key,
                host=self.name,
                candidates=queue_order(self.repo, policies),
                policies=policies,
                limit=limit,
            )
            write(path, pending)
        if pending["host"] != self.name:
            raise ValueError("pending batch belongs to another VM")
        key = pending["id"]
        if "addresses" in pending:
            return pending
        token = self.vm / (key + ".claim")
        atomic(token, self.label(key).encode("ascii"))
        addresses = []
        for addr in pending["candidates"]:
            protocol.address(addr)
            if not self.owned(addr, key) and (
                (self.build / "triage" / (work_id.filename(addr) + ".json")).exists()
                or work_id.kind(addr) == "function"
                and any((self.repo / "src").glob("*/" + addr + "_*.cpp"))
            ):
                continue
            try:
                os.link(token, claims / work_id.filename(addr))
            except FileExistsError:
                if not self.owned(addr, key):
                    continue
            if work_id.kind(addr) != "function":
                try:
                    source_jobs.prepare(self.repo, addr)
                except (ValueError, FileNotFoundError) as exc:
                    # A stale hierarchy entry or unusable draft cannot block the rest of a delivery.
                    write(
                        self.build / "triage" / (work_id.filename(addr) + ".json"),
                        dict(
                            address=addr,
                            name=addr.split(":", 1)[1],
                            size=0,
                            reason=str(exc),
                            attempts=[],
                            runs=[],
                            **source_jobs.triage_details(self.repo, addr),
                        ),
                    )
                    self.release(addr, key)
                    continue
            addresses.append(addr)
            if len(addresses) == pending["limit"]:
                break
        pending = dict(
            id=key,
            host=self.name,
            addresses=addresses,
            policies={
                a: pending["policies"][a]
                for a in addresses
                if a in pending.get("policies", {})
            },
        )
        write(path, pending)
        token.unlink(missing_ok=True)
        return pending

    def context(self, path, addrs, policies=None, *, batch_id):
        selected = set(addrs)
        pins = self.vm / "dispatch-bases" / batch_id / "verified.json"
        if not pins.exists():
            atomic(pins, class_edits.encode(class_edits.dispatch_hashes(self.repo)))
        with zipfile.ZipFile(path, "w", zipfile.ZIP_DEFLATED) as z:
            for name in ("attempts.jsonl", "requeue.jsonl"):
                rows = [
                    json.dumps(r)
                    for r in drive.read_jsonl(self.build / name)
                    if r["address"] in selected
                ]
                if name == "attempts.jsonl":
                    # A previously adopted file can need another header in this wave.
                    history = {}
                    for r in source_jobs.records(self.build / "consolidate/work.jsonl"):
                        if r["address"] in selected:
                            if r["result"] == "match":
                                history.pop(r["address"], None)
                            else:
                                history.setdefault(r["address"], []).append(
                                    json.dumps(r)
                                )
                    rows.extend(
                        line for attempts in history.values() for line in attempts
                    )
                elif policies:
                    for job, policy in policies.items():
                        rows.append(
                            json.dumps(
                                dict(
                                    address=job,
                                    when=clock(),
                                    layer=policy["layer"],
                                    hint=policy.get("why", ""),
                                    kind=policy.get("kind"),
                                    **policy.get("explicit", {}),
                                )
                            )
                        )
                z.writestr(name, "".join(r + "\n" for r in rows))
            z.writestr("queue-include.txt", "\n".join(addrs))
            for addr in addrs:
                if work_id.kind(addr) != "function":
                    state, folder = source_jobs.paths(self.repo, addr)
                    plan = read(state / "plan.json")
                    prefix = "work/" + work_id.filename(addr) + "/"
                    base = source_jobs.attempts_dir(self.repo, addr)
                    best = source_jobs.best_for(base, plan)
                    if best:
                        saved = base / best.get(
                            "folder", "attempt-%02d" % best["attempt"]
                        )
                        plan["retry_seed"] = [best, read(saved / "check.json", {})]
                    z.writestr(prefix + "plan.json", json.dumps(plan))
                    for rel in ["packet.md", *source_jobs.writable(plan)]:
                        z.write(folder / rel, prefix + rel)
                    continue
                bases = class_edits.function_bases(self.repo, addr)
                # The trusted copy is also needed after a collector restart.
                pin = self.vm / "dispatch-bases" / batch_id / (addr + ".json")
                atomic(pin, class_edits.encode(bases))
                z.write(pin, "function-bases/" + addr + ".json")
                p = self.build / "attempts" / (addr + ".cpp")
                if p.exists():
                    z.write(p, "attempts/" + p.name)
                    marker = re.search(
                        rb" \[class-proposal ([0-9a-f]{64})\]",
                        p.read_bytes().splitlines()[0],
                    )
                    if marker:
                        artifact = marker[1].decode() + ".json"
                        z.write(
                            self.build / "class-proposals" / artifact,
                            "class-proposals/" + artifact,
                        )

    def send(self, n):
        pending_path = self.vm / "pending.json"
        plans = self.manifests()
        outstanding = sum(
            self.owned(addr, m["id"]) for m in plans for addr in m["addresses"]
        )
        if not pending_path.exists() and outstanding >= n / 4:
            status = read(self.vm / "vm-status.json", {})
            if time.time() - status.get("time", 0) > 90:
                try:
                    status = self.health()
                except (OSError, ValueError, RuntimeError, subprocess.SubprocessError):
                    pass
            if "left" not in status or time.time() - status.get("time", 0) > 180:
                return 0
            # Claims include completed results awaiting local verification. Count VM work instead.
            # A heartbeat sampled before a publish cannot include that delivery.
            unseen = sum(
                len(m["addresses"])
                for m in plans
                if (self.plans / (m["id"] + ".json")).stat().st_mtime > status["time"]
            )
            if status["left"] + unseen >= n / 4:
                return 0
        self.transport.bootstrap()
        inventory = self.held()
        if not pending_path.exists() and any(
            m["id"] not in inventory
            and any(self.owned(a, m["id"]) for a in m["addresses"])
            for m in plans
        ):
            raise RuntimeError("VM lost a batch; inspect inventory and run reclaim")
        with tempfile.TemporaryDirectory(dir=self.vm) as tmp:
            d = Path(tmp)
            pending = read(pending_path)
            if not pending or pending["id"] not in inventory:
                self.transport.host("snapshot")
                self.transport.get(VM_DIR + "snapshot.json", d / "snapshot.json")
                pending = self.reserve(n)
                key, addrs = pending["id"], pending["addresses"]
                if not addrs:
                    pending_path.unlink()
                    return 0
                login = (
                    Path(os.environ.get("CODEX_HOME") or Path.home() / ".codex")
                    / "auth.json"
                )
                api = os.environ.get("OPENAI_API_KEY") or drive.dotenv(
                    self.repo / ".env"
                ).get("OPENAI_API_KEY")
                if not login.is_file() or not api or any(c in api for c in "\r\n\0"):
                    raise RuntimeError(
                        "Codex file login and OPENAI_API_KEY are required"
                    )
                roots = dict(
                    tables=daodb.ADDRLIB / "data",
                    exports=daodb.ADDRLIB / "build/for-decomp",
                    facts=daodb.FACTS,
                    vtables=daodb.VTABLES,
                )
                head = remote.make_update(
                    d / "update.zip",
                    self.repo,
                    roots,
                    read(d / "snapshot.json"),
                    self.vm / "hashes.json",
                )
                self.context(
                    d / "context.zip", addrs, pending.get("policies"), batch_id=key
                )
                manifest = dict(
                    pending,
                    head=head,
                    login_version=login.stat().st_mtime_ns,
                    sha256={
                        name: digest(d / name) for name in ("update.zip", "context.zip")
                    },
                )
                write(d / "delivery.json", manifest)
                for name in ("update.zip", "context.zip", "delivery.json"):
                    self.transport.put(d / name, VM_DIR + name)
                # Secrets use separate SCPs. The key-only temporary lives in the user's private temp folder.
                with tempfile.TemporaryDirectory() as private:
                    env = Path(private) / ".env"
                    env.write_text("OPENAI_API_KEY=" + api + "\n", encoding="utf-8")
                    self.transport.put(env, "./.dao-batch/" + key + ".env")
                self.transport.put(login, "./.dao-batch/" + key + ".login")
                self.transport.host("publish", key)
            elif inventory[pending["id"]] != pending["addresses"]:
                raise RuntimeError("VM receipt disagrees with pending reservation")
            self.transport.task("install")
            write(self.plans / (pending["id"] + ".json"), pending)
            pending_path.unlink()
            return len(pending["addresses"])

    def health(self):
        with tempfile.TemporaryDirectory(dir=self.vm) as tmp:
            dest = Path(tmp) / "status.json"
            self.transport.get(VM_STATUS, dest, timeout=35)
            status = read(dest)
            if not isinstance(status, dict) or not isinstance(status.get("tail"), list):
                raise ValueError("invalid heartbeat")
            with protocol.exclusive(self.vm / "health.lock"):
                old = read(self.vm / "vm-status.json", {})
                if status["time"] > old.get("time", 0):
                    atomic(
                        self.vm / "pipeline-tail.log",
                        ("\n".join(status["tail"]) + "\n").encode("utf-8"),
                    )
                    write(self.vm / "vm-status.json", status)
            return status

    def collect(self):
        # A heartbeat failure does not prevent filing durable work.
        try:
            status = self.health()
        except (OSError, ValueError, RuntimeError, subprocess.SubprocessError):
            status = read(self.vm / "vm-status.json", {})
        try:
            self.health_alarms(status)
        except PermissionError:
            pass  # the independent health monitor is publishing the same transition
        cursors = read(self.vm / "cursors.json", {})
        plans = {m["id"]: m for m in self.manifests()}
        with tempfile.TemporaryDirectory(dir=self.vm) as tmp:
            d = Path(tmp)
            write(d / "request.json", cursors)
            self.transport.put(d / "request.json", VM_DIR + "request.json")
            self.transport.host("export")
            self.transport.get(VM_DIR + "results.zip", d / "results.zip")
            with zipfile.ZipFile(d / "results.zip") as z:
                if z.testzip():
                    raise ValueError("corrupt VM result transfer")
                return self.import_results(z, d, plans, cursors)

    def reject(self, path, record):
        """Replay the disposition independently of the result cursor and the accept journal."""
        addr, event = record["address"], record["vm_event"]
        dest = self.build / "triage" / (work_id.filename(addr) + ".json")
        reason = record["reason"].splitlines()[0]
        for prefix in ("Verification/filing failed: ", "Class edit rejected: "):
            reason = reason.removeprefix(prefix)
        if reason.startswith(
            (
                "inputs changed since dispatch",
                "adoption input changed since dispatch",
                "class membership changed since dispatch",
                "adoption input changed during verification",
                "sources changed during verification",
                "verified providers changed since dispatch",
                "header changed during review",
            )
        ):
            conflict = "inputs changed since dispatch"
        elif reason.startswith("merge conflict in "):
            conflict = "merge conflict"
        elif reason.startswith("dependent file "):
            conflict = "dependent file broke"
        else:
            conflict = None
        if record.get("disposed"):
            return
        if conflict:
            prior = next(
                (
                    r
                    for r in source_jobs.records(self.build / "requeue.jsonl")
                    if r["address"] == addr and r.get("vm_conflict") == conflict
                ),
                {},
            )
            if prior.get("vm_event") == event:
                if read(dest, {}).get("vm_event") == event:
                    dest.unlink()
                write(path, dict(record, disposed=True))
                return
        write(dest, record)
        if conflict and not prior:
            hint = "Rebase onto the current files and resubmit. " + reason
            triage.requeue(
                addr,
                None,
                hint,
                repo=self.repo,
                release_claim=False,
                kind="retry",
                layer=1,
                effort="medium",
                budget=15,
                why=hint,
                vm_event=event,
                vm_conflict=conflict,
            )
        else:
            verdict = "MATCH" if work_id.kind(addr) == "function" else "VERIFIED"
            self.alarm(
                "VM "
                + verdict
                + " failed local re-check "
                + addr
                + " batch "
                + event.split("/")[0]
                + ": "
                + reason
            )
        write(path, dict(record, disposed=True))

    def source_match_files(self, z, key, addr, plan):
        prefix = key + "/match/" + work_id.filename(addr) + "."
        return {
            plan[label]: z.read(prefix + label)
            for label in ("source", "header")
            if plan[label] and prefix + label in z.NameToInfo
        }

    def rejected_source(self, row, key, event, data, report):
        addr = row["address"]
        folder = self.vm / "rejected" / key / work_id.filename(addr)
        for rel, content in data.items():
            atomic(folder / rel, content)
        return dict(
            address=addr,
            name=addr.split(":", 1)[1],
            size=0,
            vm_event=event,
            reason=report.splitlines()[0],
            attempts=[row],
            runs=[],
            **source_jobs.triage_details(self.repo, addr),
        )

    def prepare_result(self, z, temp, key, end, row):
        """Run only local checks in the pool. Return the same filing call for the ordered consumer."""
        addr = row["address"]
        event = key + "/" + str(end)
        envelope = self.envelope(z, key, end, row)
        cache = source_jobs.ReturnChecks()
        rejected = self.vm / "rejected" / key
        if work_id.kind(addr) == "function":
            folder = temp / key / str(end)
            folder.mkdir(parents=True, exist_ok=True)
            candidate = folder / (addr + ".cpp")
            content = z.read(key + "/match/" + addr + ".cpp")
            candidate.write_bytes(content)
            if envelope and content != envelope["candidate"].encode():
                raise ValueError("returned function disagrees with class proposal")
            annotations = accept.ANNOT.findall(candidate.read_text(errors="replace"))
            correct = len(annotations) == 1 and int(annotations[0], 16) == int(addr, 16)
            meta = dict(host=self.name, vm_event=event, when=row["when"])
            changes = envelope.get("changes", {})
            pins = self.vm / "dispatch-bases" / key
            bases = class_edits.returned_bases(
                read(pins / (addr + ".json"), {}),
                changes,
                read(pins / "verified.json", {}) if changes else {},
            )
            check = partial(
                accept.main,
                [
                    str(candidate),
                    "--model",
                    row["model"],
                    "--checks",
                    str(row["checks"]),
                    "--notes=" + row.get("notes", ""),
                ],
                provenance=meta,
                changes=changes,
                bases=bases,
            )

            def file_result():
                if correct and not check() and "rejection" not in meta:
                    return
                atomic(rejected / (addr + ".cpp"), content)
                number = int(addr, 16)
                return dict(
                    address=addr,
                    size=daodb.extent(number),
                    name=row.get("name")
                    or daodb.table().get(number, {}).get("name")
                    or "FUN_%08X" % number,
                    reason=meta.get("rejection", "VM MATCH failed local re-check"),
                    attempts=[row],
                    runs=[],
                    best_code=(rejected / (addr + ".cpp"))
                    .relative_to(self.repo)
                    .as_posix(),
                    **meta,
                )
        else:
            state, _ = source_jobs.paths(self.repo, addr)
            plan = read(state / "plan.json")
            reports = None
            if row["result"] == "match":
                data = self.source_match_files(z, key, addr, plan)
            else:
                data = {}
                prefix = key + "/draft/" + str(end) + "/"
                if prefix + "best.json" in z.NameToInfo:
                    reports = (
                        json.loads(z.read(prefix + "best.json")),
                        json.loads(z.read(prefix + "last.json")),
                        json.loads(z.read(prefix + "agent-last.json"))
                        if prefix + "agent-last.json" in z.NameToInfo
                        else None,
                    )
                for label in ("source", "header"):
                    member = prefix + label
                    if plan[label] and member in z.NameToInfo:
                        data[plan[label]] = z.read(member)
            outcome = dict(row, report=row.get("notes", ""))
            check = partial(
                source_jobs.finish,
                self.repo,
                outcome,
                event,
                returned=data,
                returned_checks=reports,
                checks=cache,
                returned_edits=envelope.get("changes"),
                dispatch_hashes=read(
                    self.vm / "dispatch-bases" / key / "verified.json", {}
                )
                if envelope
                else None,
            )
            correct = row["result"] == "match" or reports is None

            def file_result():
                check()
                if row["result"] != "match" or outcome["result"] == "match":
                    return
                return self.rejected_source(row, key, event, data, outcome["report"])

        # accept.main files a candidate immediately and has no preview mode.
        if correct and work_id.kind(addr) != "function":
            try:
                check(preview=True)
            except (ValueError, OSError, subprocess.SubprocessError):
                pass  # Serialize the authoritative disposition against current inputs, including failures.
        return file_result

    def envelope(self, z, key, end, row):
        if not row.get("class_proposal"):
            return {}
        artifact = z.read(key + "/proposals/" + str(end) + ".json")
        if class_edits.digest(artifact) != row["class_proposal"]:
            raise ValueError("corrupt class proposal")
        envelope = json.loads(artifact)
        if not isinstance(envelope["changes"], dict) or not envelope["changes"]:
            raise ValueError("empty class proposal")
        return envelope

    def import_results(self, z, temp, plans, cursors, workers=8):
        (self.build / "consolidate").mkdir(exist_ok=True)
        with ThreadPoolExecutor(max_workers=workers) as pool:
            return self._import_results(z, temp, plans, cursors, pool)

    def _import_results(self, z, temp, plans, cursors, pool):
        filed = {}
        count = 0
        original = json.dumps(cursors, sort_keys=True)
        info = json.loads(z.read("results.json"))
        if any(w["rows"] for w in info):
            for journal in ("attempts.jsonl", "consolidate/work.jsonl"):
                filed.update(
                    (r["vm_event"], r)
                    for r in source_jobs.records(self.build / journal)
                    if r.get("vm_event")
                )
        for wave in info:
            key = protocol.batch_id(wave["id"])
            if (
                key not in plans
            ):  # publication may have raced an interrupted send; resume send first
                continue
            addresses = set(plans[key]["addresses"])
            cursor = cursors.setdefault(key, dict(offset=wave["start"], done=[]))
            if cursor["offset"] != wave["start"]:
                end = wave["rows"][-1][0] if wave["rows"] else wave["start"]
                if end <= cursor["offset"] and set(wave["done"]) <= set(cursor["done"]):
                    continue  # the entire snapshot has already been committed
                raise ValueError("result offset disagrees with coordinator")
            verified = set(cursor.get("verified", []))
            terminal = set(wave["done"])
            if terminal - addresses:
                raise ValueError("terminal address outside batch")
            pending = {}
            last_row = {}
            released = set()
            offset = cursor["offset"]
            for end, row in wave["rows"]:
                addr = protocol.address(row["address"])
                if addr not in addresses or not isinstance(end, int) or end <= offset:
                    raise ValueError("unexpected attempt address or position")
                offset = last_row[addr] = end
                source_job = work_id.kind(addr) != "function"
                if source_job and row["result"] not in (
                    "match",
                    "giveup",
                    "error",
                    "no-result",
                    "refused",
                    "timeout",
                ):
                    raise ValueError("invalid source job result")
                event = key + "/" + str(end)
                if (
                    (source_job or row["result"] == "match")
                    and event not in filed
                    and self.owned(addr, key)
                    and read(
                        self.vm / "rejected" / key / (work_id.filename(addr) + ".json"),
                        {},
                    ).get("vm_event")
                    != event
                ):
                    pending[end] = pool.submit(
                        self.prepare_result, z, temp, key, end, row
                    )
            for end, row in wave["rows"]:
                addr = row["address"]
                event = key + "/" + str(end)
                token = work_id.filename(addr)
                rejected_path = self.vm / "rejected" / key / (token + ".json")
                rejected = read(rejected_path, {})
                previous = filed.get(event, {})
                if (
                    previous.get("result") == "giveup"
                    and row["result"] == "match"
                    and not rejected
                ):
                    # The local filing journal may have reached disk before the quarantine receipt.
                    if work_id.kind(addr) != "function":
                        state, _ = source_jobs.paths(self.repo, addr)
                        data = self.source_match_files(
                            z, key, addr, read(state / "plan.json")
                        )
                        rejected = self.rejected_source(
                            row, key, event, data, previous["notes"]
                        )
                    else:
                        candidate = self.vm / "rejected" / key / (addr + ".cpp")
                        atomic(candidate, z.read(key + "/match/" + addr + ".cpp"))
                        rejected = dict(
                            address=addr,
                            vm_event=event,
                            name=previous["name"],
                            size=daodb.extent(int(addr, 16)),
                            reason=previous["notes"],
                            attempts=[previous],
                            runs=[],
                            best_code=candidate.relative_to(self.repo).as_posix(),
                        )
                    write(rejected_path, rejected)
                if event not in filed and event != rejected.get("vm_event"):
                    if not self.owned(addr, key):
                        raise RuntimeError("lost ownership of " + addr)
                    if end in pending:
                        file_result = pending.pop(end).result()
                        rejected = file_result() or {}
                        if rejected:
                            write(rejected_path, rejected)
                    elif row["result"] in ("giveup", "note"):
                        record = dict(row, vm_event=event, host=self.name)
                        envelope = self.envelope(z, key, end, row)
                        if envelope:
                            class_edits.archive(
                                self.repo,
                                envelope["changes"],
                                envelope.get("candidate"),
                            )
                            atomic(
                                self.build / "work-packets" / addr / "retry-edits.json",
                                class_edits.encode(row["class_proposal"]),
                            )
                        jsonlog.append(
                            self.build / "attempts.jsonl", json.dumps(record)
                        )
                    else:
                        raise ValueError("unknown VM attempt result")
                    count += 1
                if rejected.get("vm_event") == event:
                    self.reject(rejected_path, rejected)
                    if addr in terminal and end == last_row[addr]:
                        # Retry can be picked up during this collect as soon as its evidence is durable.
                        self.import_artifacts(z, key, addr)
                        self.release(addr, key)
                        released.add(addr)
                if row["result"] == "match" and not rejected:
                    verified.add(
                        addr
                    )  # either accepted here or already present in the local attempt journal
                cursor["offset"] = end
            for addr in (terminal | last_row.keys()) - released:
                self.import_artifacts(z, key, addr)
            for addr in terminal - verified:
                if (
                    key + "/triage/" + work_id.filename(addr) + ".json"
                    not in z.NameToInfo
                    and not (
                        self.vm / "rejected" / key / (work_id.filename(addr) + ".json")
                    ).exists()
                ):
                    raise ValueError(
                        "terminal result lacks verified source or triage: " + addr
                    )
            cursor["verified"] = sorted(verified)
            cursor["done"] = sorted(set(cursor["done"]) | terminal)
        if original != json.dumps(cursors, sort_keys=True):
            write(self.vm / "cursors.json", cursors)
        for key, cursor in cursors.items():
            for addr in cursor["done"]:
                self.release(addr, key)
        return count

    def import_artifacts(self, z, key, addr):
        name = key + "/attempts/" + work_id.filename(addr) + ".cpp"
        if name in z.NameToInfo:
            data = z.read(name)
            if work_id.kind(addr) != "function":
                raise ValueError("unexpected function attempt for " + addr)
            dest = self.build / "attempts" / (addr + ".cpp")
            score = re.match(rb"// best attempt, score (\d+)", data)
            previous = (
                re.match(rb"// best attempt, score (\d+)", dest.read_bytes())
                if dest.exists()
                else None
            )
            marker = re.search(
                rb" \[class-proposal ([0-9a-f]{64})\]", data.splitlines()[0]
            )
            if marker:
                artifact = marker[1].decode()
                payload = z.read(key + "/best-proposals/" + artifact + ".json")
                if class_edits.digest(payload) != artifact:
                    raise ValueError("corrupt best class proposal")
                atomic(self.build / "class-proposals" / (artifact + ".json"), payload)
            if not score and not (
                marker and data.startswith(b"// best attempt, score None")
            ):
                raise ValueError("missing best attempt score for " + addr)
            if not previous or (score and int(score[1]) < int(previous[1])):
                atomic(dest, data)
        triage = key + "/triage/" + work_id.filename(addr) + ".json"
        if (
            triage in z.NameToInfo
            and not (
                self.vm / "rejected" / key / (work_id.filename(addr) + ".json")
            ).exists()
        ):
            record = json.loads(z.read(triage))
            if record["address"] != addr:
                raise ValueError("triage address mismatch")
            if work_id.kind(addr) != "function":
                record.update(source_jobs.triage_details(self.repo, addr))
            write(
                self.build / "triage" / (work_id.filename(addr) + ".json"),
                dict(record, host=self.name, vm_batch=key),
            )

    def reclaim(self):
        self.transport.bootstrap()
        path = self.vm / "pending.json"
        pending = read(path)
        if pending:
            self.transport.host("cancel", pending["id"])
        held = self.held()
        count = 0
        for p in (self.build / "claims").iterdir():
            try:
                label = p.read_text()
            except FileNotFoundError:
                continue
            prefix = "vm-batch " + self.name + " "
            if label.startswith(prefix):
                key = protocol.batch_id(label[len(prefix) :])
                if p.name not in {work_id.filename(a) for a in held.get(key, [])}:
                    p.unlink()
                    count += 1
        if pending and pending["id"] not in held:
            path.unlink()
        return count

    def evaluate(self, status, now=None):
        now = time.time() if now is None else now
        issues = []
        if now - status.get("time", 0) > 300:
            issues.append("heartbeat older than 5 minutes")
        if not status:
            return issues
        if status["active"] and not status["alive"]:
            issues.append("pipeline not running")
        incident = status.get("pipeline_exit")
        if incident and now - incident["time"] < 300:
            issues.append("pipeline exited: code " + str(incident["code"]))
        if (
            status["left"]
            and now - max(status.get("work_since") or 0, status["last_result"]) >= 1800
        ):
            issues.append("no results for 30 minutes with work remaining")
        counts = status["results"]["15"]
        if counts.get("error", 0) > 0.3 * sum(counts.values()):
            issues.append("error rate over 30% in 15 minutes")
        if status["breaker_until"] > now:
            issues.append("circuit breaker tripped")
        issues.extend(
            "quota out: " + k for k, v in status["quota_out"].items() if v > now
        )
        if status["free_disk"] < 10 * 1024**3:
            issues.append("disk under 10 GB")
        return issues

    def health_alarms(self, status):
        issues = self.evaluate(status)
        with protocol.exclusive(self.vm / "alarms.lock"):
            path = self.vm / "health-alarms.json"
            previous = read(path, {})
            since = previous.get("since", time.time())
            if not status and time.time() - since < 300:
                issues = []
            for issue in issues:
                if issue not in previous.get("active", []):
                    self.alarm(issue)
            if issues != previous.get("active"):
                write(path, dict(since=since, active=issues))

    def summary(self):
        s = read(self.vm / "vm-status.json", {})
        if not s:
            return "No VM heartbeat collected."
        state = (
            "paused"
            if s["pause"]
            else "running"
            if s["alive"]
            else "stopped"
            if s["active"]
            else "idle"
        )
        lines = [
            "%s  %s  PID %s  heartbeat %.0fs old  %d left"
            % (self.name, state, s["pid"], time.time() - s["time"], s["left"]),
            "Agents %s   CPU %.0f%%   disk %.1f GiB free"
            % (s["running"], s["cpu"], s["free_disk"] / 1024**3),
        ]
        for window in ("15", "60"):
            c = s["results"][window]
            lines.append(
                "%s min: %d MATCH, %d give-up, %d error"
                % (window, c.get("match", 0), c.get("giveup", 0), c.get("error", 0))
            )
        lines.extend(
            "%s %s %s"
            % (e["address"], e["runner"], " ".join(e["report"].split())[:120])
            for e in s["errors"][-3:]
        )
        return "\n".join(lines + self.evaluate(s))

    def operation(self, name, fn):
        started = time.monotonic()
        error = None
        try:
            result = fn()
        except Exception as exc:
            error = str(exc).splitlines()[0][:240] if str(exc) else type(exc).__name__
        elapsed = time.monotonic() - started
        # Send and collect have independent owners. Serialize just the shared counter update.
        lock = FileLock(self.vm / "failures.lock")
        while not lock.acquire():
            time.sleep(0.02)
        try:
            path = self.vm / "failures.json"
            failures = read(path, {})
            if error is not None:
                streak = failures[name] = failures.get(name, 0) + 1
                write(path, failures)
            elif failures.pop(name, None):
                write(path, failures)
        finally:
            lock.close()
        if error is None:
            message = "%s %s" % (name, result)
        else:
            message = "%s failed (%d consecutive): %s" % (name, streak, error)
            if streak == 2:
                self.alarm(message)
        jsonlog.append(
            self.vm / "rounds.log", "%s %s (%.1fs)" % (clock(), message, elapsed)
        )
        return error is None

    def transfer(self, name, fn):
        # Send and export use disjoint VM spool files. A slow export or a local checker
        # must never own the sender's journal, and two collectors must never share a cursor.
        lock = FileLock(
            self.vm / ("collect.lock" if name == "collect" else "transfer.lock")
        )
        if lock.acquire():
            try:
                return self.operation(name, fn)
            finally:
                lock.close()

    def refill(self, n):
        return self.transfer("send", lambda: self.send(n))

    def round(self, n):
        self.refill(n)
        self.transfer("collect", self.collect)

    def periodic_refill(self, check, stop, interval=90):
        deadline = time.monotonic() + interval
        while not stop.wait(max(0, deadline - time.monotonic())):
            deadline = time.monotonic() + interval
            check()

    def run(self, n):
        def monitor():
            # A slow IAP connection can outlast the alarm deadline. Evaluate cached age independently.
            fetch = None
            while True:
                if not fetch or not fetch.is_alive():
                    fetch = threading.Thread(
                        target=subprocess.run,
                        args=(
                            [
                                sys.executable,
                                str(HERE / "batch.py"),
                                "heartbeat",
                                "--instance",
                                self.name,
                            ],
                        ),
                        kwargs=dict(
                            stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL
                        ),
                        daemon=True,
                    )
                    fetch.start()
                try:
                    self.health_alarms(read(self.vm / "vm-status.json", {}))
                except OSError:
                    pass  # a concurrent collect can own the health alarm lock
                time.sleep(45)

        threading.Thread(target=monitor, daemon=True).start()
        stop = threading.Event()
        threading.Thread(
            target=self.periodic_refill,
            args=(lambda: self.child("refill", n), stop),
            daemon=True,
        ).start()
        try:
            self.cycles(n)
        finally:
            stop.set()

    def child(self, command, n):
        # Start with fresh planner caches and contain each transfer's SSH/SCP descendants.
        subprocess.run(
            [
                sys.executable,
                str(HERE / "batch.py"),
                command,
                "--instance",
                self.name,
                "--n",
                str(n),
            ],
            check=False,
        )

    def cycles(self, n):
        while True:
            started = time.monotonic()
            self.child("cycle", n)
            time.sleep(max(1, 600 - (time.monotonic() - started)))


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument(
        "command",
        choices=[
            "send",
            "collect",
            "reclaim",
            "run",
            "status",
            "heartbeat",
            "cycle",
            "refill",
            "start",
            "stop",
            "query",
        ],
    )
    p.add_argument("--n", type=int, default=200)
    p.add_argument("--instance", default=remote.VM)
    a = p.parse_args()
    if a.n < 1:
        p.error("--n must be positive")
    if a.command != "status":
        contain_worker()
    target = Transport(a.instance)
    c = Coordinator(daodb.REPO, target)
    if a.command == "heartbeat":
        c.health()
    elif a.command == "status":
        print(c.summary())
    elif a.command in ("start", "stop", "query"):
        print(target.task(a.command))
    elif a.command == "refill":
        c.refill(a.n)
    elif a.command == "cycle":
        c.round(a.n)
    elif a.command == "run":
        with protocol.exclusive(c.vm / "run.lock"):
            c.run(a.n)
    elif a.command == "reclaim":
        with (
            protocol.exclusive(c.vm / "collect.lock"),
            protocol.exclusive(c.vm / "transfer.lock"),
        ):
            print("reclaim", c.reclaim())
    else:
        lock = "collect.lock" if a.command == "collect" else "transfer.lock"
        with protocol.exclusive(c.vm / lock):
            started = time.monotonic()
            count = c.send(a.n) if a.command == "send" else c.collect()
            print("%s %d (%.1fs)" % (a.command, count, time.monotonic() - started))


if __name__ == "__main__":
    main()
