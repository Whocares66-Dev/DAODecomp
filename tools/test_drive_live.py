"""Offline driver regressions. All processes, tools, claims and control files belong to disposable scratch repos."""

import contextlib
import io
import json
import os
import shutil
import subprocess
import sys
import tempfile
import time
import unittest
from pathlib import Path
from unittest.mock import patch

import psutil
import drive
import drive_config as config
import drive_jobs as jobs

TOOLS = Path(__file__).resolve().parent
SCRATCH = TOOLS.parent / "scratch"
ADDR = "0x00000010"
FAKE_DB = """from pathlib import Path
REPO = Path(__file__).resolve().parents[1]
def facts(addr): return {}
"""
FAKE_NEXT = """import json
from daodb import REPO
def candidates(lo, hi):
    for addr in json.loads((REPO/'input.json').read_text()):
        if not (REPO/'build/claims'/addr).exists():
            yield (0, int(addr,16), 32, 'fake', 'test')
"""
FAKE_API = """import json, os, time
from daodb import REPO
import jsonlog
MODELS = {}
PRICES = {"gpt-terra": (1,1,1,1)}
def resolve_openai(alias):
    if alias not in ('terra','gpt-terra'): raise ValueError('unknown test model')
    return 'gpt-terra'
def openai_client(key): return None
def work(client, addr, name, size, model, budget, effort, **kw):
    p = REPO/'build'
    jsonlog.append(p/'starts.jsonl', json.dumps(dict(addr=addr, model=model, budget=budget, effort=effort)))
    while not (p/(addr+'.finish')).exists(): time.sleep(.04)
    outcome = (p/(addr+'.finish')).read_text()
    if outcome == 'dead': os._exit(12)
    close = outcome == 'close'
    filed_only = outcome == 'filed-only'
    if close:
        outcome = 'giveup'
        candidate = REPO/'scratch'/addr/'candidate.cpp'
        candidate.parent.mkdir(parents=True, exist_ok=True)
        candidate.write_text('// FUNCTION: ' + addr)
    if filed_only: outcome = 'match'
    if outcome != 'error':
        if outcome == 'match':
            path=REPO/'src/fake'/(addr+'_fn.cpp')
            path.parent.mkdir(parents=True, exist_ok=True)
            path.touch()
        jsonlog.append(p/'attempts.jsonl', json.dumps(dict(address=addr, result=outcome, model=model,
                       when=time.strftime('%Y-%m-%dT%H:%M:%S'), notes='near miss' if close else 'SAMEUNIT: fixture', score=8 if close else 0, checks=1)))
        (p/'claims'/addr).unlink(missing_ok=True)
    if filed_only: os._exit(22)
    return dict(result_text='finished', cost_usd=.25, usage={}, turns=1, checks=1)
"""
FAKE_REMOTE = """from daodb import REPO
import jsonlog
class RemoteError(Exception): pass
class Remote:
    def __init__(self, instance):
        import os
        from drive_jobs import atomic_json, identity
        atomic_json(REPO/'build/broker-pid.json',identity(os.getpid()))
        jsonlog.append(REPO/'build/brokers.jsonl', __import__('json').dumps(instance))
    def cpu(self): return [100, 80]
    def close(self): pass
    def run(self, **kw):
        from apiworker import work
        return work(None,kw['address'],'',32,kw['model'],kw['budget'],kw['effort'])
"""
FAKE_VM_JOB = """def run(remote, addr, model, effort, budget, timeout, **route):
    r=remote.run(address=addr,model=model,effort=effort,budget=budget)
    return dict(result='match',score=0,cost_usd=r['cost_usd'],seconds=1,auth='vm',report='fake VM')
"""


def wait_for(condition, timeout=18):
    deadline = time.monotonic() + timeout
    while time.monotonic() < deadline:
        value = condition()
        if value:
            return value
        time.sleep(0.06)
    raise AssertionError("timed out waiting for " + str(condition))


class Sandbox(unittest.TestCase):
    def setUp(self):
        SCRATCH.mkdir(exist_ok=True)
        temp = tempfile.TemporaryDirectory(dir=SCRATCH)
        self.addCleanup(temp.cleanup)
        self.repo = Path(temp.name)
        self.build = self.repo / "build"
        self.build.mkdir()
        jobs.atomic_json(
            self.build / "driver-defaults.json", {}
        )  # disposable, already lock-aware repository
        self.tools = self.repo / "tools"
        self.tools.mkdir()
        for name in (
            "drive",
            "drive_jobs",
            "work_id",
            "drive_config",
            "drive_vm",
            "jsonlog",
        ):
            shutil.copy(TOOLS / (name + ".py"), self.tools)
        cloud = self.tools / "cloud"
        cloud.mkdir()
        for name, body in [
            ("daodb", FAKE_DB),
            ("next", FAKE_NEXT),
            ("apiworker", FAKE_API),
            ("anthropic", "class Anthropic:\n    def __init__(self, **kw): pass\n"),
            ("geminiworker", "from apiworker import work"),
            ("daocheck", 'print(\'[{"match": false, "byte_diffs": 8}]\')'),
            ("cloud/remote", FAKE_REMOTE),
            ("cloud/vmjob", FAKE_VM_JOB),
        ]:
            (self.tools / (name + ".py")).write_text(body)
        self.path = self.build / "control.json"
        self.procs = []
        self.addCleanup(self.shutdown)
        self.enterContext(
            patch.multiple(
                drive,
                REPO=self.repo,
                LOG=self.build / "driver.jsonl",
                ATTEMPTS=self.build / "attempts.jsonl",
                CAPS=self.build / "out/caps.json",
                CONTROL=self.path,
                CLAIMS=self.build / "claims",
                TRIAGE=self.build / "triage",
                REQUEUE=self.build / "requeue.jsonl",
            )
        )
        self.enterContext(patch.object(drive.daodb, "facts", return_value={}))
        self.env = dict(
            os.environ, PYTHONDONTWRITEBYTECODE="1", TEST_PIPELINE_KEY="offline"
        )
        self.env.pop("PYTHONPATH", None)
        self.env.pop("OPENAI_API_KEY", None)
        self.env["PATH"] = str(Path(sys.executable).parent)
        self.env["USERPROFILE"] = self.env["HOME"] = str(self.repo)

    def shutdown(self):
        for proc in self.procs:
            if proc.poll() is None:
                proc.kill()
            proc.wait()
        for path in (self.build / "jobs/active").glob("*/child.json"):
            who = jobs.read(path)
            if jobs.alive(who):
                psutil.Process(who["pid"]).kill()
        who = jobs.read(self.build / "broker-pid.json")
        if jobs.alive(who):
            proc = psutil.Process(who["pid"])
            proc.kill()
            proc.wait(5)

    def start(self, *args):
        with (self.repo / ("driver-%s.log" % len(self.procs))).open("w") as f:
            proc = subprocess.Popen(
                [sys.executable, self.tools / "drive.py", *args],
                cwd=self.repo,
                env=self.env,
                stdin=subprocess.DEVNULL,
                stdout=f,
                stderr=subprocess.STDOUT,
            )
        self.procs.append(proc)
        return proc

    def control(self, **values):
        jobs.atomic_json(self.path, values)

    def records(self, name):
        return drive.read_jsonl(self.build / name)

    @staticmethod
    def options():
        return dict(
            work="classes",
            hosts={"vm": "dao-worker-1", "second": "dao-worker-2"},
            parallel=7,
            count=10,
            hours=0.5,
            budget_usd=5.5,
            forever=True,
            tiers="luna|terra@vm,sol",
            haiku_max=3,
            sonnet_max=160,
            requeue_skip_haiku=True,
            min=16,
            max_size=140,
            effort="low",
            api_key_env="TEST_PIPELINE_KEY",
            keys="failover",
            per_key=2,
            commit_every=0,
            push=False,
            defer=True,
            systemic=7,
            breaker_window=2,
            breaker_rate=0.1,
            breaker_pause=0.5,
            dry_run=True,
            subscription_fallback=False,
            requeued_only=True,
            limit_hours=0.25,
            retry_penalty=4.5,
            cpu_high=84.5,
            cpu_low=53.5,
            start_layer=1,
            cap_start=1,
            cap_max=8,
            backend_parallel={"vm": 4},
            ramp_start=4,
            ramp_step=1,
            ramp_seconds=0.5,
            max_parallel=9,
            subscription_parallel=2,
            subscription_timeout=0.5,
            sync_minutes=0,
            deep_retry=False,
            deep_layer=0,
            deep_budget=50,
            deep_effort="high",
            deep_retries=2,
            rate_pause=12.0,
            subscription_rate_pause=30.0,
            systemic_minutes=8.0,
            idle_seconds=5.0,
            refill_seconds=3.0,
            agent_errors=4,
            continue_score=30,
            continue_checks=10,
            kind_efforts={"deep": "max"},
            layer_efforts={"0": "low"},
            kind_budgets={"deep": 51},
            layer_budgets={"0": 5},
            pause=True,
            stop=True,
            handoff=True,
            caps={"vm": 2},
            max={"vm": 3},
            available=["vm"],
        )

    def test_option_inventory_and_reload(self):
        p = drive.Pipeline(drive.parser().parse_args([]))
        opts = self.options()
        self.assertEqual(
            set(opts), set(vars(p.a)) - config.STARTUP | config.EXTRA.keys()
        )
        # Simulate a reserved slot before reload. All settings change in one poll, including the backend topology.
        held = p.choose(0)
        p.backend_out["api@vm"] = time.time() + 60
        self.control(**{k.replace("_", "-"): v for k, v in opts.items()})
        log = io.StringIO()
        with contextlib.redirect_stdout(log):
            self.assertEqual(set(p.read_control()), set(opts))
            self.assertEqual(p.read_control(), {})
        for key in opts:
            self.assertEqual(
                log.getvalue().count("control: " + key.replace("_", "-") + ": "), 1, key
            )
            self.assertEqual(p.settings.current[key], opts[key])
        self.assertEqual(p.backend_busy[held[1]], 1)
        self.assertEqual(p.active_backends, {"api@vm", "codex@local"})
        self.assertTrue(p.stop.is_set())
        self.assertEqual(p.caps["api@vm"], 2)
        self.assertEqual(p.cap_max["api@vm"], 3)
        self.assertNotIn("api@vm", p.backend_out)
        self.assertEqual(p.deep_layer(), None)
        self.assertEqual(p.dispatch_meta({"kind": "deep"}, "luna", 0, 40)["budget"], 51)
        self.assertEqual(
            p.dispatch_meta({"kind": "deep"}, "luna", 0, 40)["effort"], "max"
        )
        self.assertEqual(p.dispatch_meta({"kind": "retry"}, "luna", 0, 40)["budget"], 5)
        self.path.unlink()
        p.read_control()
        self.assertEqual(p.settings.current, p.settings.defaults)

    def test_member_defaults_and_live_named_host(self):
        p = drive.Pipeline(
            drive.parser().parse_args(["--tiers", "terra,terra@api,terra@vm:high"])
        )
        self.assertEqual(
            [(r.slug, r.backend) for r in p.routes.values()],
            [("gpt-6.1-terra", b) for b in ("codex@local", "api@local", "api@vm")],
        )
        self.assertEqual(p.dispatch_meta({}, "terra@vm:high", 2, 32)["effort"], "high")
        self.control(
            hosts={"second": "test-instance"},
            tiers="terra:codex@second|flash:agy@second",
            caps={"codex@second": 0, "agy@second": 1},
        )
        p.read_control()
        self.assertEqual(p.choose(0), ("flash:agy@second", "agy@second"))
        self.assertEqual(p.choose(0), (None, None))
        self.control(
            hosts={"second": "test-instance"}, tiers="terra:codex@missing", parallel=2
        )
        p.read_control()
        self.assertIn("flash:agy@second", p.routes)
        self.assertEqual(p.a.parallel, 2)

    def test_quota_and_key_slots_across_hosts(self):
        with patch.dict(os.environ, TEST_KEY="offline"):
            p = drive.Pipeline(
                drive.parser().parse_args(
                    [
                        "--api-key-env",
                        "TEST_KEY",
                        "--per-key",
                        "1",
                        "--tiers",
                        "terra:codex,terra:codex@vm,terra:api@vm,sonnet:api,sonnet:api@vm",
                    ]
                )
            )
        p.hit_limit("codex@vm", "quota reached", "codex")
        self.assertFalse(p.available("terra:codex"))
        self.assertFalse(p.available("terra:codex@vm"))
        self.assertTrue(p.available("terra:api@vm"))
        self.assertEqual(p.pick_key(), "TEST_KEY")
        self.assertFalse(p.available("sonnet:api@vm"))
        p.free("TEST_KEY")
        self.assertTrue(p.available("sonnet:api@vm"))
        self.control(available=["codex@local"])
        p.read_control()
        self.assertTrue(p.available("terra:codex@vm"))

    def test_unpriced_api_model_with_dollar_budget(self):
        p = drive.Pipeline(
            drive.parser().parse_args(["--tiers", "gpt-custom:api@vm,terra"])
        )
        self.assertTrue(p.available("gpt-custom:api@vm"))
        self.control(budget_usd=1)
        p.read_control()
        self.assertFalse(p.available("gpt-custom:api@vm"))
        self.assertTrue(p.available("terra"))

    def test_adopt_pre_upgrade_mixed_manifests(self):
        args = drive.parser().parse_args(
            ["--tiers", "terra:codex@local,terra:codex@vm"]
        )
        p = drive.Pipeline(args)
        with jobs.DriverRole(self.build, False) as role:
            scheduler = jobs.Scheduler(p, role)
            for i, (member, backend, key) in enumerate(
                [
                    ("terra", "codex", None),
                    ("terra@vm", "vm", None),
                    ("sonnet", "claude", "TEST_KEY"),
                ]
            ):
                folder = scheduler.active / ("legacy-%d" % i)
                folder.mkdir()
                jobs.atomic_json(
                    folder / "job.json",
                    dict(
                        member=member,
                        backend=backend,
                        key=key,
                        subscription=False,
                        meta={},
                        sequence=i + 1,
                        job=["0x%08X" % i, "fake", 32, 0],
                    ),
                )
            successor = drive.Pipeline(args)
            adopted = jobs.Scheduler(successor, role)
            self.assertEqual(len(adopted.pending), 3)
            self.assertEqual(
                successor.backend_busy, {"codex@local": 1, "api@vm": 1, "api@local": 1}
            )
            self.assertEqual(
                successor.machine_busy, {successor.endpoint("vm"): 1, "local": 2}
            )
            self.assertEqual(successor.busy, {"TEST_KEY": 1})

    def test_vm_cpu_shares_capacity_and_failing_host_cannot_grow(self):
        p = drive.Pipeline(
            drive.parser().parse_args(
                [
                    "--tiers",
                    "terra:codex@vm|flash:agy@vm,terra",
                    "--cap-start",
                    "4",
                    "--ramp-step",
                    "1",
                    "--breaker-window",
                    "1",
                    "--commit-every",
                    "0",
                ]
            )
        )
        p.backend_busy.update({"codex@vm": 2, "agy@vm": 2})
        endpoint = p.endpoint("vm")
        p.machine_busy[endpoint] = 4
        samples = iter(
            (
                [100, 10],
                [200, 10],
                [300, 10],
                [400, 110],
                [500, 210],
                [600, 310],
                [700, 410],
            )
        )
        with patch.object(p, "vm_cpu", side_effect=lambda _: next(samples)):
            for lim in (4, 4, 3):
                p.cpu_states.setdefault(endpoint, {})["at"] = 0
                self.assertEqual(p.host_limit("vm"), lim)
            self.assertEqual(p.choose(0), (None, None))
            self.assertEqual(p.choose(1)[1], "codex@local")
            row = dict(
                address=ADDR,
                model="terra:codex@vm",
                backend="codex@vm",
                result="error",
                auth="vm",
                report="VM job error: disconnect",
                name="f",
                size=32,
                cost_usd=0,
                score=None,
                seconds=1,
            )
            p.after(row, 0, None)
            self.assertEqual((p.recent, p.paused_until, p.errors), ([], 0, {}))
            self.assertTrue(p.backend_ready("codex@local"))
            self.assertFalse(p.backend_ready("agy@vm"))
            p.backend_out.clear()
            for _ in range(4):
                p.cpu_states[endpoint]["at"] = 0
                self.assertLessEqual(p.host_limit("vm"), 3)
            p.cap_at = 0
            p.wanted.update({"agy@vm": True, "codex@vm": True})
            p.autoscale()
            self.assertEqual(p.caps["agy@vm"], 4)
        with patch.object(p, "vm_cpu", return_value=[800, 510]):
            p.host_health.clear()
            p.cpu_states[endpoint]["at"] = 0
            self.assertEqual(p.host_limit("vm"), 4)

    def test_caps_grow_with_waiting_work(self):
        p = drive.Pipeline(
            drive.parser().parse_args(
                ["--tiers", "terra", "--cap-start", "1", "--cap-max", "5"]
            )
        )
        with jobs.DriverRole(self.build, False) as role:
            scheduler = jobs.Scheduler(p, role)
            p.backend_busy["codex@local"] = 1
            scheduler.pending[Path("fixture")] = {}
            p.queue = [(ADDR, "test", 32, 0)]
            self.assertFalse(scheduler.dispatch())
            self.assertTrue(p.wanted["codex@local"])
            p.cap_at = 0
            p.autoscale()
            self.assertEqual(p.caps["codex@local"], 5)

    def test_empty_inventory_exits_across_periodic_refills(self):
        jobs.atomic_json(self.repo / "input.json", [])
        driver = self.start(
            "--refill-seconds",
            ".4",
            "--idle-seconds",
            "1.2",
            "--commit-every",
            "0",
            "--sync-minutes",
            "0",
        )
        self.assertEqual(driver.wait(10), 0)
        self.assertFalse(self.records("starts.jsonl"))

    def test_handoff_during_guarded_commit_and_sync(self):
        fake = """from daodb import REPO
import time
def wait(name):
    build = REPO/'build'
    with (build/(name+'.started')).open('a') as f: f.write('started\\n')
    while not (build/'maintenance.finish').exists(): time.sleep(.05)
"""
        (self.tools / "gitsync.py").write_text(
            fake
            + "def commit_and_push(push,log):\n    wait('commit')\n    return 'held'\n"
        )
        (self.tools / "sync_upstream.py").write_text(
            fake + "def run():\n    wait('sync')\n    return {}\n"
        )
        jobs.atomic_json(self.repo / "input.json", [ADDR])
        (self.build / (ADDR + ".finish")).write_text("match")
        old = self.start(
            "--tiers",
            "haiku",
            "--api-key-env",
            "TEST_PIPELINE_KEY",
            "--forever",
            "--commit-every",
            "1",
            "--sync-minutes",
            "1",
        )
        try:
            wait_for(
                lambda: all(
                    (self.build / (n + ".started")).exists() for n in ("commit", "sync")
                )
            )
            new = self.start("--takeover")
            self.assertEqual(old.wait(6), 0)
            self.control(stop=True, **{"sync-minutes": 0, "commit-every": 0})
            (self.build / "maintenance.finish").touch()
            self.assertEqual(new.wait(10), 0)
            wait_for(
                lambda: (
                    jobs.read(self.build / "jobs/commit-result.json", {}).get("status")
                    == "held"
                )
            )
            wait_for((self.build / "jobs/sync.json").exists)
            for n in ("commit", "sync"):
                self.assertEqual(
                    (self.build / (n + ".started")).read_text().splitlines(),
                    ["started"],
                )
        finally:
            (self.build / "maintenance.finish").touch()

    def test_every_control_in_a_running_driver(self):
        self.env["FIRST_FIXTURE_KEY"] = "offline"
        jobs.atomic_json(self.repo / "input.json", [ADDR])
        old = self.start(
            "--tiers",
            "haiku",
            "--api-key-env",
            "FIRST_FIXTURE_KEY",
            "--sync-minutes",
            "0",
            "--commit-every",
            "0",
        )
        wait_for(lambda: len(self.records("starts.jsonl")) == 1)
        opts = dict(self.options(), sync_minutes=3, commit_every=3)
        self.control(**opts)
        self.assertEqual(old.wait(10), 0)
        output = (self.repo / "driver-0.log").read_text()
        for key in opts:
            self.assertEqual(
                output.count("control: " + key.replace("_", "-") + ": "), 1, key
            )
        # This agent outlives the handoff and files before there is another driver.
        (self.build / (ADDR + ".finish")).write_text("match")
        wait_for(lambda: list((self.build / "jobs/active").glob("*/result.json")))
        self.control(stop=True)
        successor = self.start("--takeover")
        self.assertEqual(successor.wait(10), 0)
        (row,) = self.records("driver.jsonl")
        self.assertEqual((row["result"], row["model"]), ("match", "haiku"))

    def test_bad_documents_and_independent_fields(self):
        p = drive.Pipeline(drive.parser().parse_args(["--parallel", "4"]))
        self.control(parallel=8, tiers="sol")
        p.read_control()
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            for raw in ("{", "[]", "null"):
                self.path.write_text(raw)
                p.read_control()
                p.read_control()
                self.assertEqual((p.a.parallel, p.a.tiers), (8, "sol"))
            self.control(
                tiers="sol,",
                parallel=True,
                caps={"wrong": 4},
                max=[],
                available=3,
                unknown=False,
                **{"kind-budgets": {"deep": False}, "cpu-low": 95, "ramp-step": 2},
            )
            p.read_control()
            before = out.getvalue()
            p.read_control()
            self.assertEqual(out.getvalue(), before)
        self.assertEqual(p.a.parallel, 8)
        self.assertEqual(p.a.tiers, "sol")
        self.assertEqual(p.a.ramp_step, 2)
        self.assertEqual(p.a.cpu_low, 75)
        self.assertIn("ignored unknown", before)

    def test_removed_layers_and_routing(self):
        p = drive.Pipeline(
            drive.parser().parse_args(
                ["--tiers", "luna,terra,sol,astra", "--commit-every", "0"]
            )
        )
        with jobs.DriverRole(self.build, False) as role:
            scheduler = jobs.Scheduler(p, role)
            job = (ADDR, "test", 48, 3)
            p.front = [job]
            p.queue = [("0x00000020", "other", 40, 2)]
            self.control(tiers="terra|sol,astra")
            scheduler.control()
            self.assertEqual(p.front[0][3], 1)
            self.assertEqual(p.queue[0][3], 1)
            self.assertEqual(p.classify(16, 48, -1, {"layer": 8})["layer"], 1)
            self.control(
                tiers="terra,sol,astra",
                **{"deep-layer": 1, "deep-effort": "max", "deep-budget": 39},
            )
            scheduler.control()
            p.front.clear()
            row = dict(
                address=ADDR,
                name="test",
                size=48,
                result="giveup",
                report="",
                auth="codex",
                inspection=["hard", "bytes differ"],
                cost_usd=0,
                model="sol",
                score=50,
                seconds=1,
            )
            p.after(row, 1, None)
            self.assertEqual(p.front.pop()[3], 1)
            self.assertEqual(p.meta[16]["kind"], "deep")
            self.assertEqual(p.dispatch_meta(p.meta[16], "sol", 1, 48)["budget"], 39)
            p.after(row, 1, None)
            self.assertEqual(p.front.pop()[3], 2)
            self.assertEqual(p.meta[16]["kind"], "escalate")
            self.control(tiers="terra", defer=True)
            scheduler.control()
            p.after(row, 0, None)
            self.assertIn(
                "deferred",
                jobs.read(self.build / "triage" / (ADDR + ".json"))["reason"],
            )

    def test_each_backend_publishes_a_result(self):
        # Keep the real CLI prompt/argument/row code. Replace only subprocess.run at the provider boundary.
        fixture = r"""import sys
if '--run-job' in sys.argv:
    from pathlib import Path
    import subprocess, json, re
    from apiworker import work
    real = subprocess.run
    def run(argv, **kwargs):
        backend = Path(argv[0]).stem.lower()
        if backend not in ('codex','agy','claude'): return real(argv, **kwargs)
        prompt = kwargs.get('input') or argv[2]
        addr = re.search(r'Your function is (0x[0-9A-F]+)',prompt).group(1)
        budget = int(re.search(r'about (\d+) daocheck',prompt).group(1))
        assert kwargs['timeout'] == 90
        assert 'OPENAI_API_KEY' not in kwargs['env']
        work(None,addr,'',32,backend,budget,'fixture')
        return subprocess.CompletedProcess(argv,0,'{}','')
    subprocess.run = run
"""
        (self.tools / "sitecustomize.py").write_text(fixture)
        self.env.update(
            PYTHONPATH=str(self.tools), USERPROFILE=str(self.repo), HOME=str(self.repo)
        )
        models = [
            "terra",
            "flash",
            "haiku:claude",
            "terra@api",
            "neon-api",
            "terra@vm",
            "terra:codex@vm",
            "flash:agy@vm",
            "sonnet:claude@vm",
            "haiku:api@vm",
            "sonnet:api@local",
        ]
        addrs = ["0x%08X" % i for i in range(100, 100 + len(models))]
        jobs.atomic_json(self.repo / "input.json", addrs)
        for i, addr in enumerate(addrs):
            drive.jsonlog.append(
                self.build / "requeue.jsonl",
                json.dumps(dict(address=addr, when="2099", layer=i)),
            )
            (self.build / (addr + ".finish")).write_text("match")
        self.control(
            **{
                "layer-budgets": {str(i): 5 + i for i in range(len(models))},
                "subscription-timeout": 1.5,
            }
        )
        proc = self.start(
            "--tiers",
            ",".join(models),
            "--count",
            str(len(models)),
            "--api-key-env",
            "TEST_PIPELINE_KEY",
            "--commit-every",
            "0",
            "--sync-minutes",
            "0",
        )
        self.assertEqual(proc.wait(20), 0)
        rows = self.records("driver.jsonl")
        self.assertEqual(len(rows), len(models))
        self.assertEqual(
            {r["auth"] for r in rows},
            {"codex", "agy", "subscription", "openai", "gemini-api", "vm", "api-key-1"},
        )
        self.assertTrue(all(r["result"] == "match" for r in rows), rows)
        for folder in (self.build / "jobs/finished").iterdir():
            spec = jobs.read(folder / "job.json")
            row = jobs.read(folder / "result.json")
            self.assertEqual(spec["claim"], row["address"])
            self.assertEqual(row["model"], models[spec["job"][3]])
            self.assertEqual(spec["meta"]["budget"], 5 + spec["job"][3])
            self.assertGreater(jobs.read(folder / "child.json")["pid"], 0)

    def test_crash_mid_filing_replays_continuation_once(self):
        fixture = """import sys, os
if '--run-job' not in sys.argv:
    import drive_jobs as j
    original = j.atomic_json
    def write(path, value):
        if path.name == 'scheduler.json' and value.get('last_completed') and (path.parent/'crash').exists():
            (path.parent/'crash').unlink()
            os._exit(71)
        return original(path, value)
    j.atomic_json = write
"""
        (self.tools / "sitecustomize.py").write_text(fixture)
        self.env["PYTHONPATH"] = str(self.tools)
        jobs.atomic_json(self.repo / "input.json", [ADDR])
        (self.build / "jobs").mkdir()
        (self.build / "jobs/crash").touch()
        (self.build / (ADDR + ".finish")).write_text("close")
        old = self.start(
            "--tiers",
            "haiku",
            "--count",
            "2",
            "--api-key-env",
            "TEST_PIPELINE_KEY",
            "--sync-minutes",
            "0",
            "--commit-every",
            "0",
        )
        self.assertEqual(old.wait(15), 71)
        self.assertEqual(len(self.records("driver.jsonl")), 1)
        (self.build / (ADDR + ".finish")).write_text("filed-only")
        new = self.start("--takeover")
        self.assertEqual(new.wait(15), 0)
        rows = self.records("driver.jsonl")
        self.assertEqual([r["result"] for r in rows], ["giveup", "match"])
        self.assertEqual(rows[1]["kind"], "continue")
        notes = [r for r in self.records("attempts.jsonl") if r["result"] == "note"]
        self.assertEqual(len(notes), 1)
        self.assertTrue(notes[0]["notes"].startswith("CONTINUE"))
        self.assertFalse(list((self.build / "claims").iterdir()))

    def test_takeover_and_crash_windows(self):
        addrs = ["0x%08X" % i for i in range(16, 19)]
        jobs.atomic_json(self.repo / "input.json", addrs)
        old = self.start(
            "--api-key-env",
            "TEST_PIPELINE_KEY",
            "--tiers",
            "haiku",
            "--count",
            "4",
            "--sync-minutes",
            "0",
            "--commit-every",
            "0",
            "--parallel",
            "3",
        )
        wait_for(lambda: len(self.records("starts.jsonl")) == 3)
        blocked = self.start()
        self.assertEqual(blocked.wait(8), 2)
        ctl = psutil.Process(old.pid)
        ctl.suspend()
        try:
            self.control(pause=True)
            (self.build / (addrs[1] + ".finish")).write_text("giveup")
            (self.build / (addrs[2] + ".finish")).write_text("dead")
            active = self.build / "jobs/active"
            wait_for(lambda: len(list(active.glob("*/result.json"))) == 1)
            dead = next(
                f
                for f in active.iterdir()
                if jobs.read(f / "job.json")["claim"] == addrs[2]
            )
            wait_for(lambda: not jobs.alive(jobs.read(dead / "child.json")))
            new = self.start("--takeover")
            wait_for((self.build / "driver-handoff.json").exists)
            self.assertIsNone(new.poll())
        finally:
            ctl.resume()
        self.assertEqual(old.wait(8), 0)
        wait_for(lambda: len(list((self.build / "jobs/finished").iterdir())) == 2)
        self.assertFalse((self.build / "claims" / addrs[2]).exists())
        self.assertTrue((self.build / "claims" / addrs[0]).exists())
        self.assertEqual(len(self.records("driver.jsonl")), 1)
        self.assertIn(
            "SAMEUNIT",
            jobs.read(self.build / "triage" / (addrs[1] + ".json"))["reason"],
        )
        self.assertEqual(len(self.records("starts.jsonl")), 3)
        self.control(tiers="sonnet", **{"kind-budgets": {"decompile": 8}})
        (self.build / (addrs[2] + ".finish")).write_text("match")
        wait_for(lambda: len(self.records("starts.jsonl")) == 4)
        (self.build / (addrs[0] + ".finish")).write_text("match")
        self.assertEqual(new.wait(15), 0)
        rows = self.records("driver.jsonl")
        self.assertEqual(sorted(r["address"] for r in rows), addrs)
        self.assertEqual(len({r["job_id"] for r in rows}), 3)
        self.assertEqual(self.records("starts.jsonl")[-1]["budget"], 8)
        self.assertEqual(self.records("starts.jsonl")[-1]["model"], "sonnet")
        self.assertEqual(
            [r["model"] for r in rows if r["address"] == addrs[0]], ["haiku"]
        )
        self.assertEqual(list((self.build / "claims").iterdir()), [])

    def test_vm_added_removed_and_handoff_control(self):
        addrs = ["0x%08X" % i for i in range(32, 36)]
        jobs.atomic_json(self.repo / "input.json", addrs)
        self.control(parallel=1)
        old = self.start(
            "--tiers",
            "haiku",
            "--api-key-env",
            "TEST_PIPELINE_KEY",
            "--count",
            "4",
            "--ramp-seconds",
            ".03",
            "--commit-every",
            "0",
            "--sync-minutes",
            "0",
        )
        wait_for(lambda: len(self.records("starts.jsonl")) == 1)
        self.control(
            parallel=3,
            hosts={"second": "us-west1-a/test-instance"},
            tiers="terra:codex@second",
        )
        wait_for(lambda: len(self.records("starts.jsonl")) == 3)
        self.assertEqual(self.records("brokers.jsonl"), ["us-west1-a/test-instance"])
        self.control(parallel=4, tiers="sonnet", handoff=True)
        self.assertEqual(old.wait(8), 0)
        self.assertEqual(len(self.records("starts.jsonl")), 3)
        new = self.start("--takeover")
        wait_for(lambda: len(self.records("starts.jsonl")) == 4)
        self.assertEqual(
            [r["model"] for r in self.records("starts.jsonl")],
            ["haiku", "gpt-6.1-terra", "gpt-6.1-terra", "sonnet"],
        )
        for addr in addrs:
            (self.build / (addr + ".finish")).write_text("match")
        self.assertEqual(new.wait(15), 0)
        rows = self.records("driver.jsonl")
        self.assertEqual([r["model"] for r in rows].count("terra:codex@second"), 2)
        self.assertEqual(len({r["job_id"] for r in rows}), 4)
        self.assertFalse(list((self.build / "claims").iterdir()))


if __name__ == "__main__":
    unittest.main(verbosity=2)
