"""Offline integration tests. Run from the repo root with the normal checker toolchain."""

import json
import shutil
import subprocess
import sys
import tempfile
import time
import unittest
import zipfile
from concurrent.futures import Future
from pathlib import Path
from unittest.mock import Mock, patch

TOOLS = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(TOOLS))
import apiworker  # noqa: E402
import daodb  # noqa: E402
import drive  # noqa: E402
from cloud import remote, vmjob, worker_host as host  # noqa: E402

ROOT = Path.cwd()
ADDR = "0x00451990"
MODEL = "gpt-6.1-terra"
GOOD = next((ROOT / "src").glob("*/" + ADDR + "_*.cpp")).read_text()
BAD = GOOD[: GOOD.rfind("return ")] + "return 0;\n}\n"


def result(good=True, **kw):
    finished = "match" if good else "giveup"
    return dict(
        dict(
            address=ADDR,
            model=MODEL,
            candidate=GOOD if good else BAD,
            checks=3,
            notes="finish note",
            finished=finished,
            result_text="RESULT %s %s 3" % (ADDR, finished.upper()),
            usage={},
            turns=4,
            cost_usd=0.04,
            worker_seconds=0.01,
        ),
        **kw,
    )


class PipelineTests(unittest.TestCase):
    def setUp(self):
        scratch = ROOT / "scratch"
        scratch.mkdir(exist_ok=True)
        tmp = tempfile.TemporaryDirectory(dir=scratch)
        self.addCleanup(tmp.cleanup)
        self.repo = r = Path(tmp.name)
        (r / "tools").mkdir()
        for name in (
            "daocheck",
            "daodb",
            "coff",
            "accept",
            "jsonlog",
            "class_edits",
            "source_jobs",
            "drive_jobs",
            "work_id",
            "drive_config",
            "job_daocheck",
        ):
            shutil.copy(ROOT / "tools" / (name + ".py"), r / "tools")
        self.enterContext(patch.object(daodb, "REPO", r))
        self.enterContext(
            patch.multiple(
                drive,
                REPO=r,
                LOG=r / "build/driver.jsonl",
                ATTEMPTS=r / "build/attempts.jsonl",
                CAPS=r / "build/out/caps.json",
                CLAIMS=r / "build/claims",
                CONTROL=r / "build/control.json",
                TRIAGE=r / "build/triage",
                REQUEUE=r / "build/requeue.jsonl",
            )
        )
        self.args = drive.parser().parse_args(
            [
                "--tiers",
                "terra@vm,sol",
                "--backend-parallel",
                "vm=3",
                "--cap-start",
                "1",
                "--commit-every",
                "0",
            ]
        )
        self.p = drive.Pipeline(self.args)
        self.p.vm = Mock()
        self.p.vm_cpu = Mock(return_value=[100, 80])
        self.job = (ADDR, "Vector3::Magnitude", 50, 0)

    def dispatch(self):
        self.p.queue = [self.job]
        self.assertEqual(self.p.next_job(), self.job)
        row = self.p.run(*self.job)
        self.assertFalse((drive.CLAIMS / ADDR).exists())
        return row

    def test_match_local_check_and_filing(self):
        self.p.vm.run.return_value = result()
        self.p.meta[int(ADDR, 16)] = dict(layer=0, budget=7, effort="high")
        row = self.dispatch()
        self.assertEqual(row["result"], "match", row)
        self.p.vm.run.assert_called_once_with(
            address=ADDR,
            model=MODEL,
            effort="high",
            budget=7,
            timeout=1200,
            runner="api",
            provider="openai",
            key_env=None,
            context="",
        )
        self.assertEqual(next((self.repo / "src").rglob("*.cpp")).read_text(), GOOD)
        (rec,) = drive.read_jsonl(drive.ATTEMPTS)
        self.assertEqual(
            (rec["checks"], rec["notes"], rec["model"]),
            (3, "finish note", "vm:" + MODEL),
        )
        self.assertEqual(self.p.done, 1)
        self.assertEqual(drive.read_jsonl(drive.LOG)[0]["auth"], "vm")

    def test_giveup_filed_locally_and_continued(self):
        self.p.vm.run.return_value = result(False)
        row = self.dispatch()
        self.assertEqual(row["result"], "giveup", row)
        self.assertGreater(row["score"], 0)
        self.assertTrue((self.repo / "build/attempts" / (ADDR + ".cpp")).exists())
        self.assertEqual(self.p.front, [self.job])
        self.assertEqual(self.p.meta[int(ADDR, 16)]["kind"], "continue")
        self.assertIn("finish note", vmjob.context(self.repo, ADDR))
        self.assertEqual(drive.tier_of_label("vm:" + MODEL), MODEL + "@vm")

    def test_best_checked_before_filing(self):
        self.p.vm.run.return_value = result(False, best=GOOD)
        row = self.dispatch()
        self.assertEqual(row["result"], "match", row)
        self.assertEqual(
            (self.repo / row["scratch"] / "candidate.cpp").read_text(), BAD
        )

    def test_scratch_only_control(self):
        self.p.vm.run.return_value = result()
        row = vmjob.run(self.p.vm, ADDR, MODEL, "medium", 25, 1200, trial=True)
        self.assertEqual(row["result"], "match", row)
        self.assertIsNone(self.p.vm.run.call_args.kwargs["context"])
        self.assertFalse(drive.ATTEMPTS.exists())
        self.assertFalse((self.repo / "src").exists())

    def test_false_results_and_wrong_address_never_file(self):
        for change in (
            dict(candidate=BAD),
            dict(candidate=GOOD.replace(ADDR, "0x00401000")),
            dict(address="0x00401000"),
            dict(result_text="RESULT " + ADDR + " MATCH 1"),
            dict(model="other"),
        ):
            with self.subTest(change=list(change)):
                self.p.vm.run.return_value = result(**change)
                row = self.dispatch()
                self.assertEqual(row["result"], "error")
                self.assertEqual(self.p.front, [self.job])
                self.assertFalse(drive.ATTEMPTS.exists())
                self.p.front.clear()
                self.p.backend_out.clear()

    def test_repeated_outages_stay_at_same_layer(self):
        for error in (
            TimeoutError(),
            remote.RemoteError("unavailable"),
            BrokenPipeError(),
        ):
            self.p.vm.run.side_effect = error
            row = self.dispatch()
            self.assertEqual(row["result"], "error")
            self.assertEqual(self.p.front, [self.job])
            self.assertFalse(self.p.backend_ready("api@vm"))
            self.assertFalse(drive.TRIAGE.exists())
            self.assertFalse(drive.ATTEMPTS.exists())
            self.p.backend_out.clear()
            self.p.front.clear()

    def test_scaler_and_live_control(self):
        self.assertEqual(self.p.caps["api@vm"], 1)
        self.assertEqual(self.p.choose(0), ("terra@vm", "api@vm"))
        self.assertEqual(self.p.choose(0), (None, None))
        self.p.cap_at = 0
        self.p.autoscale()
        self.assertEqual(self.p.caps["api@vm"], 3)
        self.p.backend_out["api@vm"] = time.time() + 200
        drive.CONTROL.parent.mkdir(exist_ok=True)
        drive.CONTROL.write_text('{"caps":{"vm":0},"available":["vm"]}')
        self.p.read_control()
        self.assertTrue(self.p.backend_ready("api@vm"))
        self.assertEqual(self.p.choose(0), (None, None))
        self.p.done_with(
            "api@vm", self.p.endpoint("vm"), "openai"
        )  # the original reservation finishes before the machine admits another
        drive.CONTROL.write_text('{"caps":{"vm":2}}')
        self.p.read_control()
        self.assertEqual(self.p.choose(0), ("terra@vm", "api@vm"))

    def test_off_by_default(self):
        with patch("cloud.remote.Remote", side_effect=AssertionError):
            p = drive.Pipeline(drive.parser().parse_args([]))
        self.assertNotIn("vm", p.caps)
        self.assertFalse(p.vm_models)

    def test_quota_is_shared_by_openai_routes(self):
        self.p.vm.run.return_value = result(
            finished=None,
            result_text="rate limited: openai usage limit: credits are depleted",
        )
        row = self.dispatch()
        self.assertEqual(row["result"], "error")
        self.assertGreater(self.p.account_out["openai"], time.time() + 300)
        self.assertNotIn("openai", self.p.backend_out)
        self.assertEqual(self.p.front, [self.job])

    def test_recovered_rate_limit_reaches_scaler(self):
        self.p.vm.run.return_value = result(
            rate_limit="rate limited: openai usage limit: HTTP 429, wait 1 s"
        )
        row = self.dispatch()
        self.assertEqual(row["result"], "match")
        self.assertEqual(self.p.ceilings["api@vm"], 1)
        self.assertNotIn("openai", self.p.ceilings)

    def test_blind_control_and_coordinator_history(self):
        prior = self.repo / "prior.md"
        prior.write_text("coordinator hint")

        def packet(args):
            folder = Path(args[-1])
            (folder / "packet.md").write_text(
                "instructions\n## Earlier attempts\nstale hint\n## Already matched\nexample"
            )
            return "", 0

        with (
            patch.object(apiworker, "REPO", self.repo),
            patch.object(apiworker, "run_py", packet),
            patch.object(apiworker, "openai_loop") as loop,
        ):
            for name, ctx in [("open", prior), ("blind", None)]:
                apiworker.work(
                    None,
                    ADDR,
                    "Magnitude",
                    50,
                    MODEL,
                    provider="openai",
                    job_context=ctx,
                    scratch_output=self.repo / "scratch" / name,
                )
                task, messages = loop.call_args.args[1:3]
                message = messages[0]["content"]
                self.assertNotIn("stale hint", message)
                self.assertEqual("coordinator hint" in message, bool(ctx))
                self.assertEqual("example" in message, bool(ctx))
                if ctx:
                    self.assertEqual(
                        task.path("src/ref.cpp"), self.repo / "src/ref.cpp"
                    )
                else:
                    with self.assertRaises(ValueError):
                        task.path("src/ref.cpp")
                with self.assertRaises(ValueError):
                    task.path(".env")

    def test_trial_notes(self):
        with (
            patch.object(apiworker, "REPO", self.repo),
            patch.object(
                apiworker,
                "run_py",
                return_value=(json.dumps([dict(match=True, address=ADDR)]), 0),
            ),
        ):
            t = apiworker.Task(ADDR, MODEL, 25, self.repo / "scratch/trial")
            (t.scratch / "candidate.cpp").write_text(GOOD)
            _, err = t.tool("finish", dict(result="match", notes="proof"))
            self.assertFalse(err)
            self.assertEqual((t.finished, t.notes), ("match", "proof"))
            self.assertFalse(drive.ATTEMPTS.exists())


class SyncTests(unittest.TestCase):
    def test_local_dispatcher_pipe(self):
        # Real PowerShell -File, stdio, dispatcher lock and out-of-order replies. No SSH or SDK.
        with tempfile.TemporaryDirectory(dir=ROOT / "scratch") as tmp:
            d = Path(tmp)
            script = d / "fixture.py"
            script.write_text(
                "import sys,time\nfrom pathlib import Path\n"
                + "sys.path.insert(0, "
                + repr(str(TOOLS / "cloud"))
                + ")\n"
                + "import worker_host as h\nh.STATE=Path(__file__).parent\n"
                + "h.apply=lambda *a: True\n"
                + "def fake(r):\n    time.sleep(r['delay'])\n    return r['address']\n"
                + "h.job=fake\nh.serve()\n"
            )
            wrapper = d / "start.ps1"
            wrapper.write_text(
                "& '"
                + sys.executable.replace("'", "''")
                + "' -u (Join-Path $PSScriptRoot fixture.py)\nexit $LASTEXITCODE\n"
            )

            def launch():
                return subprocess.Popen(
                    [
                        "powershell",
                        "-NoProfile",
                        "-ExecutionPolicy",
                        "Bypass",
                        "-File",
                        str(wrapper),
                    ],
                    stdin=subprocess.PIPE,
                    stdout=subprocess.PIPE,
                    stderr=subprocess.DEVNULL,
                    text=True,
                    encoding="ascii",
                )

            start = time.perf_counter()
            pipe = remote.Pipe(launch())
            try:
                self.assertEqual(pipe.send("ping").result(timeout=10), "pong")
                cold = time.perf_counter() - start
                start = time.perf_counter()
                for _ in range(10):
                    self.assertEqual(pipe.send("ping").result(timeout=5), "pong")
                print(
                    "local PowerShell cold %.3fs, warm %.4fs"
                    % (cold, (time.perf_counter() - start) / 10)
                )
                with self.assertRaises(remote.RemoteError):
                    pipe.send("job").result(timeout=5)
                pipe.send("apply", head="fixture").result(timeout=5)
                slow = pipe.send("job", address="slow", delay=0.3)
                fast = pipe.send("job", address="fast", delay=0)
                self.assertEqual(fast.result(timeout=5), "fast")
                self.assertFalse(slow.done())
                self.assertEqual(slow.result(timeout=5), "slow")
            finally:
                pipe.close()
                pipe.proc.stdout.close()
            dead = remote.Pipe(
                subprocess.Popen(
                    [sys.executable, "-c", "import sys;sys.stdin.readline()"],
                    stdin=subprocess.PIPE,
                    stdout=subprocess.PIPE,
                    text=True,
                )
            )
            try:
                with self.assertRaises(remote.RemoteError):
                    dead.send("job").result(timeout=5)
            finally:
                dead.close()
                dead.proc.stdout.close()

    def test_worker_launches_scratch_only_cli(self):
        with tempfile.TemporaryDirectory(dir=ROOT / "scratch") as tmp:
            repo = Path(tmp)

            def worker(argv, **kwargs):
                self.assertEqual(
                    argv[1:7],
                    [
                        "tools/apiworker.py",
                        ADDR,
                        "--provider",
                        "openai",
                        "--model",
                        MODEL,
                    ],
                )
                target = Path(argv[argv.index("--scratch-output") + 1])
                self.assertEqual(
                    Path(argv[argv.index("--job-context") + 1]).read_text(), "hint"
                )
                self.assertFalse(target.exists())
                self.assertEqual(kwargs["timeout"], 90)
                target.mkdir()
                (target / "candidate.cpp").write_text(BAD)
                (target / "best.cpp").write_text(GOOD)
                r = result(False)
                del r["candidate"]
                return subprocess.CompletedProcess(argv, 0, json.dumps(r).encode(), b"")

            with (
                patch.object(host, "REPO", repo),
                patch.object(host.subprocess, "run", worker),
            ):
                r = host.job(
                    dict(
                        address=ADDR,
                        model=MODEL,
                        timeout=90,
                        budget=8,
                        context="hint",
                        effort="high",
                    )
                )
            self.assertEqual(
                (r["candidate"], r["best"], r["notes"]), (BAD, GOOD, "finish note")
            )
            self.assertEqual(list((repo / "scratch/vm-worker").iterdir()), [])
            self.assertFalse((repo / "build/claims").exists())

    def test_vm_cli_commands_and_reply(self):
        with tempfile.TemporaryDirectory(dir=ROOT / "scratch") as tmp:
            repo = Path(tmp)

            def make_agent(trial, runner, model):
                def agent(cmd, **opts):
                    self.assertEqual(opts["cwd"], trial if runner == "codex" else repo)
                    self.assertNotIn("OPENAI_API_KEY", opts["env"])
                    prompt = opts["input"] or cmd[2]
                    self.assertIn(trial.relative_to(repo).as_posix(), prompt)
                    self.assertNotIn("accept.py", prompt)
                    text = "RESULT " + ADDR + " MATCH 3"
                    if runner == "codex":
                        self.assertIn("--ignore-user-config", cmd)
                        self.assertEqual(cmd[cmd.index("-C") + 1], str(trial))
                        self.assertIn("--ephemeral", cmd)
                        self.assertEqual(cmd[cmd.index("-m") + 1], model)
                        out = dict(
                            type="item.completed",
                            item=dict(type="agent_message", text=text),
                        )
                    elif runner == "agy":
                        self.assertEqual(cmd[cmd.index("--model") + 1], model + "-high")
                        self.assertIn(
                            trial.as_posix(), cmd[cmd.index("--settings") + 1]
                        )
                        out = dict(response=text)
                    else:
                        self.assertIn("--strict-mcp-config", cmd)
                        self.assertEqual(cmd[cmd.index("--model") + 1], model)
                        out = dict(result=text)
                    (trial / "candidate.cpp").write_text(GOOD)
                    (trial / "result.json").write_text(
                        json.dumps(dict(checks=3, giveup=False, notes="verified"))
                    )
                    return subprocess.CompletedProcess(cmd, 0, json.dumps(out), "")

                return agent

            for runner, model in [
                ("codex", MODEL),
                ("claude", "sonnet"),
                ("agy", "gemini-4-neon"),
            ]:
                with self.subTest(runner=runner):
                    trial = repo / "scratch" / runner
                    agent = make_agent(trial, runner, model)

                    with (
                        patch.object(host, "REPO", repo),
                        patch.object(apiworker, "REPO", repo),
                        patch.object(apiworker, "prepare_packet") as packet,
                        patch.object(host.subprocess, "run", agent),
                    ):
                        r = host.cli_job(
                            dict(
                                address=ADDR,
                                runner=runner,
                                model=model,
                                effort="high",
                                timeout=90,
                                context="prior",
                                budget=10,
                            ),
                            trial,
                        )
                    self.assertEqual(packet.call_args.args[2].read_text(), "prior")
                    self.assertEqual(
                        (r["runner"], r["candidate"], r["notes"], r["checks"]),
                        (runner, GOOD, "verified", 3),
                    )
            self.assertFalse((repo / "build/claims").exists())

    def test_cpu_mailbox_freshness_and_named_tunnel(self):
        from drive_vm import cpu_sample, inbox_for
        from drive_jobs import atomic_json

        with tempfile.TemporaryDirectory(dir=ROOT / "scratch") as tmp:
            repo = Path(tmp)
            target = "us-west1-a/test-instance"
            inbox = inbox_for(repo, target)
            inbox.mkdir(parents=True)
            path = inbox / "cpu.json"
            atomic_json(path, dict(at=time.time(), times=[800, 500]))
            self.assertEqual(cpu_sample(repo, target), (800, 500))
            self.assertIsNone(cpu_sample(repo, "test-instance"))
            atomic_json(path, dict(at=time.time() - 60, times=[800, 500]))
            self.assertIsNone(cpu_sample(repo, target))
            with (
                patch.object(daodb, "REPO", repo),
                patch.object(remote, "tunnel", return_value=1234) as tunnel,
            ):
                cmd = remote.ssh_base("scp", target)
                tunnel.assert_called_once_with(target)
                self.assertIn("1234", cmd)
                self.assertIn("HostKeyAlias=us-west1-a.test-instance", cmd)

    def test_credentials_are_separate_scp_transfers_per_instance(self):
        import os
        import contextlib
        import io

        with tempfile.TemporaryDirectory(dir=ROOT / "scratch") as tmp:
            repo = Path(tmp)
            profile = repo / "profile"
            profile.mkdir()
            (profile / "auth.json").write_text("fixture-login-content")
            (repo / "build/out/vm-worker").mkdir(parents=True)
            r = remote.Remote("test-instance")
            r.pipe = Mock()
            moves = []

            def transfer(paths, dest, instance):
                moves.append((paths[0].read_text(), dest, instance))

            output = io.StringIO()
            with (
                patch.object(daodb, "REPO", repo),
                patch.object(remote, "scp", transfer),
                patch.dict(
                    os.environ, CODEX_HOME=str(profile), TEST_KEY="credential-0"
                ),
                contextlib.redirect_stdout(output),
                contextlib.redirect_stderr(output),
            ):
                for _ in range(2):
                    r.credential(dict(runner="codex"))
                    r.credential(
                        dict(runner="api", provider="anthropic", key_env="TEST_KEY")
                    )
            self.assertEqual(
                moves,
                [
                    (
                        "fixture-login-content",
                        "./dao-codex-login.pending",
                        "test-instance",
                    ),
                    ("credential-0", "./dao-key.pending", "test-instance"),
                ],
            )
            for value, _, _ in moves:
                self.assertNotIn(value, str(r.pipe.mock_calls) + output.getvalue())
            self.assertFalse(list((repo / "build").rglob(".env")))
            r.close()

    def test_anthropic_worker_uses_reserved_key_and_returns_notes(self):
        with tempfile.TemporaryDirectory(dir=ROOT / "scratch") as tmp:
            repo = Path(tmp)
            selected = repo / "key"
            selected.write_text("offline")

            def worker(argv, **opts):
                self.assertEqual(argv[argv.index("--provider") + 1], "anthropic")
                self.assertNotIn("offline", argv)
                self.assertEqual(opts["env"]["ANTHROPIC_API_KEY"], "offline")
                trial = Path(argv[argv.index("--scratch-output") + 1])
                trial.mkdir()
                (trial / "candidate.cpp").write_text(GOOD)
                return subprocess.CompletedProcess(
                    argv, 0, json.dumps(result(model="sonnet")).encode(), b""
                )

            with (
                patch.object(host, "REPO", repo),
                patch.object(host, "key_path", return_value=selected) as key,
                patch.object(host.subprocess, "run", worker),
            ):
                r = host.job(
                    dict(
                        address=ADDR,
                        model="sonnet",
                        provider="anthropic",
                        key_env="TEST_KEY_2",
                        timeout=90,
                        budget=8,
                        runner="api",
                    )
                )
            key.assert_called_once_with("TEST_KEY_2")
            self.assertEqual(
                (r["provider"], r["candidate"], r["notes"]),
                ("anthropic", GOOD, "finish note"),
            )

    def test_incremental_bundle_and_changed_inputs(self):
        # Disposable git fixtures with two revisions. No history or refs in the live repo are touched.
        with tempfile.TemporaryDirectory(dir=ROOT / "scratch") as tmp:
            d = Path(tmp)
            src, vm, local, other = [
                d / n for n in ("local", "worker", "facts1", "facts2")
            ]
            for folder in (src, local, other):
                folder.mkdir()
            host.git(src, "init", "-b", "master")
            (src / ".gitignore").write_text(".env\nbuild/\n")
            host.git(src, "add", ".gitignore")

            def revision():
                host.git(
                    src,
                    "-c",
                    "user.name=fixture",
                    "-c",
                    "user.email=fixture@invalid",
                    "commit",
                    "-m",
                    "fixture",
                )

            revision()
            host.git(d, "clone", str(src), str(vm))
            (src / "tools").mkdir()
            (src / "tools/one.py").write_text("old")
            host.git(src, "add", "tools/one.py")
            revision()
            (src / "tools/one.py").write_text("live")
            for folder in (local, other):
                (folder / "equal").write_text("unchanged")
            (other / "obsolete").touch()
            (local / "fresh").write_text("added")
            state = vm / "build/out/vm-worker"
            state.mkdir(parents=True)
            with patch.multiple(host, REPO=vm, ROOTS=dict(facts=other), STATE=state):
                for step in range(2):
                    z = d / "update.zip"
                    target = remote.make_update(
                        z, src, dict(facts=local), host.snapshot(), d / "cache.json"
                    )
                    with zipfile.ZipFile(z) as f:
                        self.assertNotIn("inputs/facts/equal", f.namelist())
                        self.assertEqual("master.bundle" in f.namelist(), step == 0)
                        self.assertEqual(
                            "inputs/facts/fresh" in f.namelist(), step == 0
                        )
                    (state / ".env").write_text("fixture")
                    res = host.apply(z, target)
                    self.assertEqual(res["changed"], int(step == 0))
                    self.assertEqual(
                        (vm / "tools/one.py").read_text(), "live" if not step else "old"
                    )
                    self.assertEqual((other / "fresh").read_text(), "added")
                    self.assertFalse((other / "obsolete").exists())
                    host.git(src, "restore", "tools/one.py")

    def test_key_only_sent_as_separate_scp(self):
        with tempfile.TemporaryDirectory(dir=ROOT / "scratch") as tmp:
            d = Path(tmp)
            (d / ".env").write_text("OPENAI_API_KEY=fixture\nUNRELATED=private\n")
            pipe = Mock()
            response = Future()
            response.set_result({})
            pipe.send.return_value = response
            seen = []

            def copy(paths, dest, instance):
                data = paths[0].read_bytes()
                seen.append(dest)
                if dest.endswith(".env"):
                    self.assertEqual(
                        data,
                        b"OPENAI_API_KEY=fixture\r\n"
                        if sys.platform == "win32"
                        else b"OPENAI_API_KEY=fixture\n",
                    )
                else:
                    self.assertNotIn(b"fixture", data)

            def pack(archive, *args):
                archive.touch()
                return "a" * 40

            with (
                patch.object(daodb, "REPO", d),
                patch.object(host, "git"),
                patch.object(remote, "make_update", pack),
                patch.object(remote, "scp", copy),
            ):
                remote.sync(pipe)
            self.assertEqual(
                seen, [remote.UPLOAD + "update.zip", remote.UPLOAD + ".env"]
            )
            self.assertEqual(list((d / "build").rglob(".env")), [])

    def test_sync_before_work_and_refresh(self):
        pipe = Mock(dead=False)
        f = Future()
        f.set_result({})
        pipe.send.return_value = f
        r = remote.Remote()
        with (
            patch.object(remote, "connect", return_value=pipe),
            patch.object(remote, "sync", return_value={"head": "a"}) as sync,
            patch.object(host, "git", return_value="a") as git,
        ):
            for _ in range(2):
                r.run(timeout=1)
            self.assertEqual(sync.call_count, 1)
            r.synced -= 7300
            r.run(timeout=1)
            self.assertEqual(sync.call_count, 2)
            git.return_value = "b"
            r.run(timeout=1)  # a moved master waits for the 15-minute mark
            self.assertEqual(sync.call_count, 2)
            r.synced -= 2000
            sync.side_effect = remote.RemoteError("sync failed")
            with self.assertRaises(remote.RemoteError):
                r.run(timeout=1)
            self.assertEqual(
                [call.args[0] for call in pipe.send.call_args_list],
                ["job", "job", "job", "job"],
            )


if __name__ == "__main__":
    unittest.main(verbosity=2)
