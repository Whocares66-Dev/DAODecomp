"""Offline batch integration. Run at repo root with the normal VC8 toolchain. All mutable state is disposable."""

import csv
import json
import os
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile
import threading
import time
import unittest
from unittest.mock import patch
import zipfile

import batch
from batch import protocol, drive, daodb, read, write

ROOT = Path.cwd()
A, B, C, D = "0x00451990", "0x004519D0", "0x004010C0", "0x00413220"
TOOLS = Path(batch.__file__).resolve().parents[1]
FIXTURE_RUNNER = """
from pathlib import Path
import json, subprocess, sys, time
import jsonlog
from daodb import REPO
def resolve_openai(model): return 'gpt-6.1-terra'
def openai_client(key): return None
def work(client, addr, name, size, model, **kwargs):
    build = REPO/'build'
    (build/(addr+'.started')).touch()
    until = time.time()+180
    while not (build/(addr+'.go')).exists():
        if time.time()>until: raise RuntimeError('fixture timed out')
        time.sleep(.1)
    path = REPO/'fixtures'/(addr+'.cpp')
    if addr == '0x004010C0':
        dest=REPO/'src/Core'/(addr+'_bad.cpp')
        dest.parent.mkdir(parents=True,exist_ok=True)
        dest.write_bytes(path.read_bytes())
        jsonlog.append(build/'attempts.jsonl', json.dumps(dict(address=addr, model=model, checks=1,
            when=time.strftime('%Y-%m-%dT%H:%M:%S'), result='match', notes='forced bad match',file=dest.relative_to(REPO).as_posix())))
    else:
        cmd=[sys.executable,'tools/accept.py',str(path),'--model',model,'--checks','2']
        if addr=='0x004519D0': cmd+=['--giveup','--notes','SAMEUNIT: fixture']
        subprocess.run(cmd,check=True)
    return dict(checks=2, usage={},cost_usd=0,turns=1,result_text='finished')
"""


class FolderTransport:
    instance = "offline-vm"

    def __init__(self, base, kill_copy=False):
        self.vm = protocol.Host(base / "dao", base / "profile")
        self.kill_copy = kill_copy
        self.lose_receipt = False
        self.starts = 0

    def bootstrap(self):
        pass

    def task(self, action):
        assert action == "install"
        self.starts += 1

    def host(self, op, key=""):
        if op == "inventory":
            return json.dumps(self.vm.inventory())
        if op == "cancel":
            return self.vm.cancel(key)
        if op == "publish":
            self.vm.publish(key)
            if self.lose_receipt:
                self.lose_receipt = False
                raise ConnectionError("lost acknowledgement")
        else:
            getattr(self.vm, op)()

    def path(self, path):
        if path.startswith("./.dao-batch/"):
            return self.vm.secret / path.split("/")[-1]
        if path == batch.VM_STATUS:
            return self.vm.repo / "build/vm-status.json"
        return self.vm.spool / path.removeprefix(batch.VM_DIR)

    def put(self, source, target):
        shutil.copyfile(source, self.path(target))

    def get(self, source, dest, **kw):
        if self.kill_copy and source.endswith("results.zip"):
            data = self.path(source).read_bytes()
            with dest.open("wb") as f:
                f.write(data[: len(data) // 2])
                f.flush()
                os.fsync(f.fileno())
                os._exit(71)
        shutil.copyfile(self.path(source), dest)


def wait_for(predicate, message, log=None):
    end = time.monotonic() + 100
    while time.monotonic() < end:
        if predicate():
            return
        time.sleep(0.2)
    raise AssertionError(
        message
        + (
            "\n" + log.read_text(errors="replace")[-5000:]
            if log and log.exists()
            else ""
        )
    )


class BatchTests(unittest.TestCase):
    def test_round_trip(self):
        scratch = ROOT / "scratch"
        with tempfile.TemporaryDirectory(dir=scratch) as tmp:
            base = Path(tmp)
            repo = base / "local"
            repo.mkdir()
            build = repo / "build"
            build.mkdir()
            transport = FolderTransport(base)
            vm = transport.vm
            git = protocol.sync.git
            git(repo, "init", "-b", "master")
            (repo / ".gitignore").write_text("build/\n.env\nscratch/\n__pycache__/\n")
            git(repo, "add", ".gitignore")

            def revision():
                git(
                    repo,
                    "-c",
                    "user.name=fixture",
                    "-c",
                    "user.email=fixture@invalid",
                    "commit",
                    "-m",
                    "offline fixture",
                )

            revision()
            git(repo, "clone", str(repo), str(vm.repo))
            shutil.copytree(
                TOOLS, repo / "tools", ignore=shutil.ignore_patterns("__pycache__")
            )
            (repo / "tools/apiworker.py").write_text(FIXTURE_RUNNER)
            fixtures = repo / "fixtures"
            fixtures.mkdir()
            for addr in (A, B, C, D):
                # by file name, or by its FUNCTION line once consolidated into a class file
                path = next((ROOT / "src").glob("*/" + addr + "_*.cpp"), None) or next(
                    p
                    for p in (ROOT / "src").rglob("*.cpp")
                    if ("// FUNCTION: " + addr) in p.read_text(errors="replace")
                )
                source = path.read_text()
                if addr == B:
                    source = source.replace("return sqrtf(s);", "return 0;")
                if addr == C:
                    source = "// FUNCTION: " + C + "\nint wrong() {return 0;}\n"
                (fixtures / (addr + ".cpp")).write_text(source)
            git(repo, "add", "tools", "fixtures")
            revision()
            (repo / "tools/overlay.py").write_text("# working-tree overlay\n")
            db, cache = base / "db", base / "cache"
            for f in (
                db / "data",
                db / "build/for-decomp",
                cache / "facts",
                cache / "vtables",
                *protocol.sync.ROOTS.values(),
            ):
                f.mkdir(parents=True, exist_ok=True)
            addrs = (A, B, C, D)
            for addr in addrs:
                shutil.copy(daodb.FACTS / (addr + ".json"), cache / "facts")
            # Only the four fixture functions are eligible. Compiler and exe are the real ones.
            with (daodb.ADDRLIB / "data/addresses.csv").open(encoding="utf-8") as src:
                rows = [
                    r
                    for r in csv.DictReader(src)
                    if r["gog-1.05"].upper() in {a.upper() for a in addrs}
                ]
            with (db / "data/addresses.csv").open("w", newline="") as dst:
                out = csv.DictWriter(dst, fieldnames=rows[0].keys())
                out.writeheader()
                out.writerows(rows)
            (db / "data/subsystems.csv").write_text(
                "id,subsystem,class,how\n"
                + "".join(r["id"] + ",Core,,test\n" for r in rows)
            )
            (vm.root / "game").mkdir()
            shutil.copyfile(daodb.EXE, vm.root / "game/DAOrigins.exe")
            # Reserve D locally until the first batch is complete.
            (build / "claims").mkdir()
            (build / "claims" / D).write_text("other owner")
            (cache / "vtables/example.json").write_text("{}")
            home = base / "dummy-login"
            home.mkdir()
            (home / "auth.json").write_text('{"fixture":true}')
            env = dict(
                OPENAI_API_KEY="offline-only",
                CODEX_HOME=str(home),
                DAO_ADDRLIB=str(db),
                DAO_EXE=str(daodb.EXE),
                CHAIN_CACHE=str(cache),
            )
            with (
                patch.dict(os.environ, env),
                patch.multiple(
                    daodb,
                    REPO=repo,
                    ADDRLIB=db,
                    FACTS=cache / "facts",
                    VTABLES=cache / "vtables",
                ),
                patch.multiple(
                    drive,
                    REPO=repo,
                    LOG=build / "driver.jsonl",
                    ATTEMPTS=build / "attempts.jsonl",
                    CLAIMS=build / "claims",
                    TRIAGE=build / "triage",
                    REQUEUE=build / "requeue.jsonl",
                    CONTROL=build / "control.json",
                    CAPS=build / "out/caps.json",
                ),
            ):
                self.exercise(base, repo, transport)

    def exercise(self, base, repo, transport):
        c = batch.Coordinator(repo, transport)
        vm = transport.vm
        expected = batch.queue_order(repo)
        self.assertEqual(set(expected), {A, B, C})
        # A missing acknowledgement leaves a recoverable reservation and one published delivery.
        transport.lose_receipt = True
        with self.assertRaises(ConnectionError):
            c.send(3)
        self.assertEqual(c.send(3), 3)
        self.assertEqual(c.send(3), 0)
        (m,) = vm.manifests()
        key = m["id"]
        self.assertEqual(m["addresses"], expected)
        self.assertEqual(batch.queue_order(repo), [])
        wave = vm.waves / key
        with zipfile.ZipFile(wave / "update.zip") as z:
            self.assertIn("master.bundle", z.namelist())
            self.assertIn("inputs/vtables/example.json", z.namelist())
            for p in z.namelist():
                self.assertNotIn(b"offline-only", z.read(p))
        # Start the actual supervisor out of process. Its only paid-provider interface is replaced.
        write(
            vm.repo / "build/control.json",
            {
                "tiers": "terra:api",
                "parallel": 3,
                "ramp-start": 3,
                "max-parallel": 3,
                "commit-every": 1,
                "sync-minutes": 1,
                "idle-seconds": 1,
            },
        )
        proc = subprocess.Popen(
            [sys.executable, str(Path(__file__).resolve()), "supervise", str(base)],
            stdin=subprocess.DEVNULL,
            stdout=subprocess.DEVNULL,
            stderr=subprocess.PIPE,
        )
        work = wave / "work"
        b = work / "build"
        log = vm.spool / "pipeline.log"
        try:
            wait_for(
                lambda: all((b / (a + ".started")).exists() for a in (A, B, C)),
                "three runners failed to start",
                log,
            )
            self.assertFalse((b / (D + ".started")).exists())
            self.assertTrue((work / "tools/overlay.py").exists())
            self.assertFalse((work / ".env").exists())
            self.assertEqual(
                (vm.secret / "api.env").read_text().strip(),
                "OPENAI_API_KEY=offline-only",
            )
            (b / (A + ".go")).touch()
            wait_for(lambda: A in vm.terminal(m), "VM match missing", log)
            status = vm.heartbeat()
            self.assertTrue(status["alive"])
            self.assertGreaterEqual(sum(status["running"].values()), 2)
            self.assertEqual(status["left"], 2)
            # Kill an actual coordinator process with half a downloaded zip on disk, then resume.
            killer = subprocess.run(
                [
                    sys.executable,
                    str(Path(__file__).resolve()),
                    "interrupt-copy",
                    str(base),
                ],
                check=False,
            )
            self.assertEqual(killer.returncode, 71)
            self.assertFalse((c.build / "attempts.jsonl").exists())
            # Interrupt after accept appended its row but before cursor publication as well.
            original_write = batch.write

            def interrupt(path, obj):
                if path.name == "cursors.json":
                    raise InterruptedError("crash after filing")
                original_write(path, obj)

            with (
                patch.object(batch, "write", interrupt),
                self.assertRaises(InterruptedError),
            ):
                c.collect()
            self.assertEqual(c.collect(), 0)
            self.assertFalse(c.owned(A, key))
            self.assertTrue(c.owned(B, key))
            self.assertTrue(c.owned(C, key))
            self.assertIn("running", c.summary())
            # Kill only the disposable driver. The task companion publishes its death and a new
            # companion (as at boot) adopts the two detached workers using the ordinary job records.
            import psutil

            old_driver = psutil.Process(status["pid"])
            old_driver.kill()
            old_driver.wait(timeout=10)
            wait_for((vm.spool / "last-exit.json").exists, "missing driver exit")
            wait_for(
                lambda: read(vm.repo / "build/vm-status.json").get("alive") is False,
                "missing down heartbeat",
            )
            c.collect()
            self.assertIn("pipeline not running", (c.vm / "alarms.log").read_text())
            proc.kill()
            proc.wait()
            proc.stderr.close()
            proc = subprocess.Popen(
                [sys.executable, str(Path(__file__).resolve()), "supervise", str(base)],
                stdin=subprocess.DEVNULL,
                stdout=subprocess.DEVNULL,
                stderr=subprocess.PIPE,
            )
            wait_for(
                lambda: protocol.alive(read(b / "driver-owner.json")),
                "driver was not adopted after restart",
                log,
            )
            self.assertNotEqual(read(b / "driver-owner.json")["pid"], status["pid"])
            # At two remaining, a target of eight holds, and a target of twelve refills.
            (c.build / "claims" / D).unlink()
            self.assertEqual(c.send(8), 0)
            (daodb.VTABLES / "example.json").write_text('{"changed":true}')
            c.round(12)
            second = next(m for m in c.manifests() if m["id"] != key)
            self.assertEqual(second["addresses"], [D])
            self.assertFalse((vm.waves / second["id"] / "ready.json").exists())
            (b / (B + ".go")).touch()
            (b / (C + ".go")).touch()
            wait_for((wave / "finished.json").exists, "VM did not finish", log)
            wait_for(
                (vm.waves / second["id"] / "work/build" / (D + ".started")).exists,
                "queued refill did not start autonomously",
                log,
            )
            vm.heartbeat()
            self.assertEqual(c.collect(), 2)
            attempts = c.build / "attempts.jsonl"
            before = (attempts.read_bytes(), (c.vm / "cursors.json").read_bytes())
            self.assertEqual(c.collect(), 0)
            self.assertEqual(
                before, (attempts.read_bytes(), (c.vm / "cursors.json").read_bytes())
            )
            # Exercise the exact two archives produced by the coordinator's VM proof script.
            import batch_proof

            write(vm.spool / "request.json", {})
            vm.export()
            exec(
                batch_proof.MAKE_FIXTURES,
                dict(folder=str(vm.spool), key=key, tag="proof-fixture"),
            )
            for variant in ("good", "bad"):
                with zipfile.ZipFile(
                    vm.spool / ("proof-fixture-" + variant + ".zip")
                ) as z:
                    shadow = batch.Coordinator(base / ("proof-" + variant), transport)
                    manifest = {key: dict(addresses=[A])}
                    proof_addr = json.loads(z.read("results.json"))[0]["done"][0]
                    # Either finished MATCH may lead the archive. Select the locally verified one for this proof.
                    self.assertEqual(proof_addr, A)
                    claims = shadow.build / "claims"
                    claims.mkdir()
                    (claims / A).write_text(shadow.label(key))
                    shutil.copytree(repo / "tools", shadow.repo / "tools")
                    with patch.object(daodb, "REPO", shadow.repo):
                        self.assertEqual(
                            shadow.import_results(z, base, manifest, {}), 1
                        )
                        self.assertEqual(
                            shadow.import_results(
                                z, base, manifest, read(shadow.vm / "cursors.json")
                            ),
                            0,
                        )
                    self.assertEqual(
                        (shadow.vm / "rejected" / key / (A + ".cpp")).exists(),
                        variant == "bad",
                    )
            rows = drive.read_jsonl(attempts)
            self.assertEqual(
                {(r["address"], r["result"]) for r in rows},
                {(A, "match"), (B, "giveup")},
            )
            self.assertEqual(len(rows), 2)
            self.assertTrue(all(r["host"] == transport.instance for r in rows))
            self.assertTrue((c.build / "attempts" / (B + ".cpp")).exists())
            self.assertEqual(
                read(c.build / "triage" / (B + ".json"))["host"], transport.instance
            )
            self.assertTrue((c.vm / "rejected" / key / (C + ".cpp")).exists())
            self.assertFalse(list((repo / "src").glob("*/" + C + "_*.cpp")))
            self.assertIn(
                "VM MATCH failed local re-check " + C, (c.vm / "alarms.log").read_text()
            )
            self.assertFalse((c.build / "requeue.jsonl").exists())
            self.assertEqual([p.name for p in (c.build / "claims").iterdir()], [D])
            self.assertFalse((b / "jobs/commit-request.json").exists())
            self.assertFalse((b / "jobs/sync.json").exists())
            self.assertEqual(protocol.sync.git(work, "rev-parse", "HEAD"), m["head"])
        finally:
            proc.kill()
            proc.wait()
            proc.stderr.close()
            # On assertion failure the test also owns any detached drivers in this fixture.
            for p in [
                *vm.waves.glob("*/work/build/driver-owner.json"),
                *vm.waves.glob("*/work/build/jobs/active/*/child.json"),
            ]:
                who = read(p)
                if protocol.alive(who):
                    import psutil

                    child = psutil.Process(who["pid"])
                    child.kill()
                    child.wait(timeout=20)
        # Reclaim after a simulated rebuild keeps unrelated claims.
        self.assertEqual(c.reclaim(), 0)
        with zipfile.ZipFile(vm.waves / second["id"] / "update.zip") as z:
            plan = json.loads(z.read("plan.json"))
            self.assertEqual(list(plan["put"]), ["vtables/example.json"])
            self.assertNotIn("master.bundle", z.namelist())
        os.rename(vm.waves, vm.spool / "previous-waves")
        vm.waves.mkdir()
        foreign = c.build / "claims" / A
        foreign.write_text("other owner")
        self.assertEqual(c.reclaim(), 1)
        self.assertEqual(c.reclaim(), 0)
        self.assertEqual(foreign.read_text(), "other owner")
        print(
            "verified overlapping runners, interrupted transfer and filing, retry, re-check, quarantine, refill and reclaim"
        )

    def test_refill_during_collect(self):
        with tempfile.TemporaryDirectory(dir=ROOT / "scratch") as tmp:
            base = Path(tmp)
            c = batch.Coordinator(base / "local", FolderTransport(base))
            key = "a" * 32
            claims = c.build / "claims"
            claims.mkdir()
            write(c.plans / (key + ".json"), dict(id=key, addresses=[A, B, C]))
            for addr in (A, B, C):
                (claims / addr).write_text(c.label(key))
            write(c.vm / "vm-status.json", dict(time=time.time(), left=3))
            collecting, sent, stop = (threading.Event() for _ in range(3))
            calls = []

            def collect():
                calls.append("collect")
                write(c.vm / "vm-status.json", dict(time=time.time(), left=0))
                collecting.set()
                if not sent.wait(10):
                    raise AssertionError("no refill during collect")
                return 3

            def reserve(n):
                self.assertTrue(collecting.is_set())
                calls.append("reserve")
                sent.set()
                pending = dict(id="b" * 32, addresses=[])
                write(c.vm / "pending.json", pending)
                return pending

            real_send = c.send

            def send(n):
                calls.append("send")
                return real_send(n)

            with (
                patch.object(c, "collect", collect),
                patch.object(c, "send", send),
                patch.object(c, "reserve", reserve),
                patch.object(
                    c.transport,
                    "host",
                    side_effect=lambda op: json.dumps({key: [A, B, C]}),
                ),
                patch.object(
                    c.transport, "get", side_effect=lambda source, dest: write(dest, {})
                ),
            ):
                cycle = threading.Thread(target=c.round, args=(8,))
                cycle.start()
                try:
                    self.assertTrue(collecting.wait(5))
                    sender = threading.Thread(
                        target=c.periodic_refill, args=(lambda: c.refill(8), stop, 0.02)
                    )
                    sender.start()
                    try:
                        self.assertTrue(sent.wait(5))
                    finally:
                        stop.set()
                        sender.join(5)
                finally:
                    sent.set()
                    cycle.join(5)
            self.assertEqual(calls[:4], ["send", "collect", "send", "reserve"])
            self.assertRegex(
                (c.vm / "rounds.log").read_text(), r"collect 3 \(\d+\.\ds\)"
            )

    def test_parallel_recheck_files_serial_results(self):
        from io import BytesIO

        key = "c" * 32
        addrs = [A, B, C]
        rows = [
            [
                i,
                dict(
                    address=a,
                    model="fixture",
                    checks=1,
                    when="2026-01-01",
                    result="match",
                ),
            ]
            for i, a in enumerate(addrs, 1)
        ]

        def run(base, workers):
            c = batch.Coordinator(base, FolderTransport(base))
            (c.build / "claims").mkdir()
            archive = BytesIO()
            with zipfile.ZipFile(archive, "w") as z:
                z.writestr(
                    "results.json",
                    json.dumps([dict(id=key, start=0, rows=rows, done=addrs)]),
                )
                for addr in addrs:
                    z.writestr(
                        key + "/match/" + addr + ".cpp",
                        "// FUNCTION: " + addr + "\nint f() { return 1; }",
                    )
                    (c.build / "claims" / addr).write_text(c.label(key))
            barrier = threading.Barrier(len(addrs)) if workers > 1 else None
            checked = []

            def compare(src, addr, env=None):
                checked.append(addr)
                if barrier:
                    barrier.wait(8)
                return dict(match=addr != int(C, 16), score=int(addr == int(C, 16)))

            with (
                patch.object(daodb, "REPO", base),
                patch.object(batch.accept, "compare", compare),
                zipfile.ZipFile(archive) as z,
            ):
                self.assertEqual(
                    c.import_results(
                        z, base, {key: dict(addresses=addrs)}, {}, workers
                    ),
                    3,
                )
            self.assertCountEqual(checked, [int(a, 16) for a in addrs])
            self.assertEqual(list((c.build / "claims").iterdir()), [])
            files = {
                p.relative_to(base): p.read_bytes()
                for p in (base / "src").rglob("*.cpp")
            }
            return (
                drive.read_jsonl(c.build / "attempts.jsonl"),
                files,
                read(c.vm / "cursors.json"),
                read(c.build / "triage" / (C + ".json")),
                (c.vm / "rejected" / key / (C + ".cpp")).read_bytes(),
            )

        with tempfile.TemporaryDirectory(dir=ROOT / "scratch") as tmp:
            root = Path(tmp)
            self.assertEqual(run(root / "parallel", 8), run(root / "serial", 1))

    def test_recheck_uses_current_header(self):
        with tempfile.TemporaryDirectory(dir=ROOT / "scratch") as tmp:
            repo = Path(tmp)
            (repo / "build").mkdir()
            folder = repo / "candidate"
            source = folder / "unit.cpp"
            header = repo / "include/Shared.h"
            batch.source_jobs.put(header, b"#define VALUE 1")
            batch.source_jobs.put(
                source, b"#include <Shared.h>\nint f() { return VALUE; }"
            )
            checks = batch.source_jobs.ReturnChecks()
            compiled = []

            def compile_source():
                compiled.append(header.read_bytes())
                return compiled[-1]

            def check():
                return checks.run(
                    repo, folder, "candidate", compile_source, source=source
                )

            self.assertEqual(check(), b"#define VALUE 1")
            self.assertEqual(check(), b"#define VALUE 1")
            previous = header.stat()
            header.write_bytes(b"#define VALUE 2")
            os.utime(header, ns=(previous.st_atime_ns, previous.st_mtime_ns))
            self.assertEqual(check(), b"#define VALUE 2")
            self.assertEqual(len(compiled), 2)

    def test_conflict_requeues_once_and_survives_replay(self):
        from io import BytesIO

        jobs = batch.source_jobs
        job = "adopt:src/Test/Example.cpp"
        rel = job[6:]
        token = batch.work_id.filename(job)
        with tempfile.TemporaryDirectory(dir=ROOT / "scratch") as tmp:
            base = Path(tmp)
            c = batch.Coordinator(base / "local", FolderTransport(base))
            jobs.put(c.repo / rel, b"changed since dispatch")
            state, _ = jobs.paths(c.repo, job)
            write(
                state / "plan.json",
                dict(
                    job=job,
                    source=rel,
                    header=None,
                    cls=None,
                    heads={},
                    expected=[1],
                    hashes={rel: "stale"},
                    text_hashes={rel: "stale"},
                ),
            )
            for idx in (1, 2):
                key = str(idx) * 32
                jobs.put(c.build / "claims" / token, c.label(key).encode())
                row = dict(
                    address=job,
                    result="match",
                    model="fixture",
                    checks=1,
                    when="2026-01-01",
                    notes="",
                )
                archive = BytesIO()
                with zipfile.ZipFile(archive, "w") as z:
                    z.writestr(
                        "results.json",
                        json.dumps(
                            [dict(id=key, start=0, rows=[[1, row]], done=[job])]
                        ),
                    )
                    z.writestr(
                        key + "/match/" + token + ".source",
                        "// FUNCTION: 0x01\nint f() {return 1;}",
                    )
                with (
                    zipfile.ZipFile(archive) as z,
                    patch.object(
                        jobs,
                        "check_draft",
                        return_value=([dict(address="0x01", score=0, match=True)], 0),
                    ),
                ):

                    def collect(_z=z, _key=key):
                        return c.import_results(
                            _z, base, {_key: dict(addresses=[job])}, {}
                        )

                    if idx == 1:
                        original_write = batch.write

                        def interrupt(path, record, _write=original_write):
                            if record.get("disposed"):
                                raise InterruptedError("lost disposition receipt")
                            _write(path, record)

                        with (
                            patch.object(batch, "write", interrupt),
                            self.assertRaises(InterruptedError),
                        ):
                            collect()
                    else:
                        self.assertEqual(collect(), 1)
                    self.assertEqual(collect(), 0)
                self.assertFalse((c.build / "claims" / token).exists())
                (retry,) = drive.read_jsonl(c.build / "requeue.jsonl")
                self.assertEqual(
                    [retry[k] for k in ("kind", "layer", "effort", "budget")],
                    ["retry", 1, "medium", 15],
                )
                self.assertIn(
                    "Rebase onto the current files and resubmit", retry["hint"]
                )
                self.assertIn("inputs changed since dispatch", retry["hint"])
                self.assertEqual(
                    (c.build / "triage" / (token + ".json")).exists(), idx == 2
                )
                self.assertEqual((c.vm / "alarms.log").exists(), idx == 2)

    def test_scp_arguments(self):
        with tempfile.TemporaryDirectory(dir=ROOT / "scratch") as tmp:
            root = Path(tmp)
            copy = root / "fake scp.py"
            copy.write_text(
                "import shutil,sys\nfrom pathlib import Path\n"
                "a,b=[p.removeprefix('worker:') for p in sys.argv[-2:]]\n"
                "shutil.copyfile(a,b)\n"
            )
            (root / "source directory").mkdir()
            source = root / "source directory/.env"
            source.write_text("OPENAI_API_KEY=fixture")
            target = root / "uploaded credential"
            with (
                patch.object(
                    batch.remote, "ssh_base", return_value=[sys.executable, str(copy)]
                ),
                patch.object(batch.remote, "user_host", return_value="worker"),
            ):
                ssh = batch.Transport("offline-vm")
                ssh.put(source, target.as_posix())
                ssh.get(target.as_posix(), root / "download")
            self.assertEqual((root / "download").read_bytes(), source.read_bytes())

    def test_cancel_unpublished_delivery(self):
        with tempfile.TemporaryDirectory(dir=ROOT / "scratch") as tmp:
            base = Path(tmp)
            transport = FolderTransport(base)
            c = batch.Coordinator(base / "local", transport)
            key = "0" * 32
            write(
                c.vm / "pending.json",
                dict(id=key, host=transport.instance, addresses=[A]),
            )
            (c.build / "claims").mkdir()
            (c.build / "claims" / A).write_text(c.label(key))
            self.assertEqual(c.reclaim(), 1)
            with self.assertRaisesRegex(ValueError, "reclaimed"):
                transport.vm.publish(key)
            self.assertFalse((c.vm / "pending.json").exists())

    def test_alarms(self):
        with tempfile.TemporaryDirectory(dir=ROOT / "scratch") as tmp:
            base = Path(tmp)
            c = batch.Coordinator(base, FolderTransport(base))
            s = dict(
                time=100,
                active="batch",
                alive=False,
                left=1,
                work_since=100,
                last_result=110,
                results={"15": {"match": 2, "error": 1}},
                breaker_until=3000,
                quota_out={"codex": 3000},
                free_disk=9 * 1024**3,
            )
            self.assertEqual(len(c.evaluate(s, 2200)), 7)
            for name in ("collect", "send"):
                for _ in range(2):
                    self.assertFalse(c.operation(name, lambda: 1 / 0))
                self.assertTrue(c.operation(name, lambda: 0))
            self.assertEqual((c.vm / "alarms.log").read_text().count("consecutive"), 2)


if __name__ == "__main__":
    if len(sys.argv) == 3 and sys.argv[1] in ("supervise", "interrupt-copy"):
        base = Path(sys.argv[2])
        t = FolderTransport(base, kill_copy=True)
        if sys.argv[1] == "supervise":
            t.vm.supervise()
        else:
            c = batch.Coordinator(base / "local", t)
            with protocol.exclusive(c.vm / "collect.lock"):
                c.collect()
    else:
        unittest.main(verbosity=2)
