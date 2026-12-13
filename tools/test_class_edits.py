"""Offline class-edit filings with VC8, the real compare tools, and disposable repository inputs."""

from concurrent.futures import ThreadPoolExecutor
import json
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile
import threading
import unittest
import zipfile
from types import SimpleNamespace
from unittest.mock import Mock, patch

import accept
import class_edits as edits
import daodb
import pch_build
import source_jobs as jobs

ROOT = Path(__file__).resolve().parents[1]
A, B, D = "0x00451990", "0x004519D0", "0x004EADF0"
HEADER = "include/BuildVersion.h"
CLASS = "src/App/BuildVersion.cpp"


# Keep the single-function jobs independent of translation-unit consolidation.
# These use the canonical type declarations and the operations in Vector3f.h,
# ShadowMaps.cpp and Vector3.cpp respectively.
FUNCTIONS = {
    A: """#include "Math/Vector3.h"
#include "Math/Vector4f.h"
#include <math.h>

// FUNCTION: 0x00451990 Vector3::Magnitude
template <class V> float Vector3::Magnitude(const V &v)
{
    return sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
}
template float Vector3::Magnitude(const Math::Vector4f &);
""",
    B: """#include "Math/Vector4f.h"
#include <math.h>

// FUNCTION: 0x004519D0
float __cdecl Math::Vector4f::Distance(const Vector4f &a, const Vector4f &b)
{
    Vector4f d;
    d.v = _mm_sub_ps(a.v, b.v);
    float s = d.y * d.y + d.x * d.x + d.z * d.z;
    return sqrtf(s);
}
""",
    D: """#include "Math/Vector4f.h"

// FUNCTION: 0x004EADF0
float __cdecl Math::Vector4f::DistanceSquaredXY(const Vector4f *a, const Vector4f *b)
{
    Vector4f d;
    d.v = _mm_sub_ps(a->v, b->v);
    d.z = 0.0f;
    return d.x * d.x + d.y * d.y + d.z * d.z;
}
""",
}


class OverlayPCH(unittest.TestCase):
    def test_private_header_resolution(self):
        tmp = tempfile.TemporaryDirectory(dir=ROOT / "scratch")
        self.addCleanup(tmp.cleanup)
        root = Path(tmp.name)
        job = root / "job"
        jobs.put(root / "include/PCH/TestPCH.h", b'#include "nested/A.h"\n')
        jobs.put(root / "include/nested/A.h", b'#include "B.h"\n')
        jobs.put(root / "include/nested/B.h", b"// sibling\n")
        jobs.put(job / "include/B.h", b"// private\n")
        spec = pch_build.discover_pchs(root)["TestPCH"]

        def key(env):
            deps = pch_build.HeaderDeps(root, env)
            return pch_build.compute_pch_plan(spec, [], deps=deps, root=root)["hash"]

        env = edits.environment(job)
        original = key({})
        self.assertNotEqual(key(env), original)
        # The quoted sibling wins over a root-level /I file.
        before = key(env)
        jobs.put(job / "include/B.h", b"// ignored\n")
        self.assertEqual(key(env), before)
        jobs.put(job / "include/nested/A.h", b"#include <B.h>\n")
        private = key(env)
        self.assertNotEqual(private, before)
        jobs.put(job / "include/B.h", b"// changed\n")
        self.assertNotEqual(key(env), private)
        jobs.put(job / "include/PCH/TestPCH.h", b"// private PCH\n")
        replaced = key(env)
        jobs.put(job / "include/B.h", b"// no longer used\n")
        self.assertEqual(key(env), replaced)
        jobs.put(job / "include/PCH/TestPCH.h", b"// changed PCH\n")
        self.assertNotEqual(key(env), replaced)
        self.assertEqual(key({}), original)


class ClassEdits(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory(dir=ROOT / "scratch")
        self.addCleanup(tmp.cleanup)
        self.repo = Path(tmp.name)
        self.enterContext(patch.object(daodb, "REPO", self.repo))
        shutil.copytree(
            ROOT / "tools",
            self.repo / "tools",
            ignore=shutil.ignore_patterns("__pycache__"),
        )
        for rel in [
            HEADER,
            CLASS,
            "include/Math/Vector3.h",
            "include/Math/Vector4f.h",
            "build/consolidate/BuildVersion/classcheck.json",
            "build/symbols.json",
        ]:
            if (ROOT / rel).is_file():
                jobs.put(self.repo / rel, (ROOT / rel).read_bytes())
        hierarchy = json.loads((ROOT / "build/out/hierarchy.json").read_bytes())
        jobs.put(
            self.repo / "build/out/hierarchy.json",
            edits.encode({"BuildVersion": hierarchy["BuildVersion"]}),
        )
        jobs.put(
            self.repo / "build/consolidate/log.jsonl",
            b'{"class":"BuildVersion","verified":true}\n',
        )
        cpp = self.repo / CLASS
        cpp.write_text(cpp.read_text().replace('#include "PCH/AppPCH.h"\n', ""))
        h = self.repo / HEADER
        h.write_text(
            h.read_text().replace("public:", "public:\n    enum { Check = 1 };\n\n")
        )
        jobs.put(
            self.repo / "include/nested/Glass.h", b'#include "../BuildVersion.h"\n'
        )
        jobs.put(self.repo / "include/Facade.h", b'#include "nested/Glass.h"\n')
        self.dependent = Path("src/Rendering", B + "_Distance.cpp")
        dep = FUNCTIONS[B].replace(
            "return sqrtf(s);",
            "if (!BuildVersion::Check) return 0;\n    return sqrtf(s);",
        )
        jobs.put(self.repo / self.dependent, ("#include <Facade.h>\n" + dep).encode())
        self.bases = edits.capture(self.repo, ["BuildVersion"])
        self.before = {
            rel: (self.repo / rel).read_bytes()
            for rel in (HEADER, CLASS, self.dependent)
        }

    def prepare(self, addr, modify):
        folder = self.repo / "scratch" / addr
        edits.checkout(folder, self.bases)
        jobs.put(
            self.repo / "build/work-packets" / addr / "class-bases.json",
            edits.encode(self.bases),
        )
        code = FUNCTIONS[addr]
        h = folder / HEADER
        h.write_text(modify(h.read_text()))
        jobs.put(folder / "candidate.cpp", ("#include <Facade.h>\n" + code).encode())
        return folder

    def finish(self, folder):
        args = [
            str(folder / "candidate.cpp"),
            "--model",
            "fixture",
            "--checks",
            "1",
            "--notes",
            "fixture note",
        ]
        self.assertEqual(accept.main(args), 0)
        return next(
            r
            for r in jobs.records(self.repo / "build/attempts.jsonl")
            if r["address"] == folder.name
        )

    def test_request_another_verified_class(self):
        folder = self.repo / "scratch" / A
        jobs.put(folder / "candidate.cpp", FUNCTIONS[A].encode())
        jobs.put(folder / edits.REQUEST, b"BuildVersion\n")
        run = subprocess.run(
            [
                sys.executable,
                str(self.repo / "tools/job_daocheck.py"),
                str(folder / "candidate.cpp"),
                "--json",
            ],
            capture_output=True,
            text=True,
            check=False,
        )
        self.assertEqual(run.returncode, 0, run.stderr + run.stdout)
        h = folder / HEADER
        self.assertEqual(h.read_bytes(), self.before[HEADER])
        self.assertEqual((folder / CLASS).read_bytes(), self.before[CLASS])
        h.write_text(h.read_text().replace("public:", "public: // requested"))
        self.assertEqual(self.finish(folder)["result"], "match")
        self.assertIn("// requested", (self.repo / HEADER).read_text())

    def test_function_and_class_commit_once(self):
        folder = self.prepare(
            A, lambda h: h.replace("public:", "public:\n    enum { Identity = 1 };")
        )
        p = folder / "candidate.cpp"
        p.write_text(
            p.read_text().replace(
                "return sqrt(",
                "if (!BuildVersion::Identity) return 0;\n    return sqrt(",
            )
        )
        (folder / CLASS).write_text(
            (folder / CLASS).read_text().replace("0x33cf", "13263")
        )
        run = subprocess.run(
            [
                sys.executable,
                str(self.repo / "tools/job_daocheck.py"),
                str(p),
                "--json",
            ],
            capture_output=True,
            text=True,
            check=False,
        )
        self.assertEqual(run.returncode, 0, run.stdout + run.stderr)
        rec = self.finish(folder)
        self.assertEqual(rec["result"], "match", rec["notes"])
        self.assertEqual((self.repo / rec["file"]).read_bytes(), p.read_bytes())
        (row,) = jobs.records(self.repo / edits.LOG)
        self.assertEqual(row["class"], "BuildVersion")
        self.assertEqual(
            row["files"][HEADER]["base"], edits.digest(self.before[HEADER])
        )
        self.assertEqual(
            row["files"][CLASS]["new"], edits.digest((self.repo / CLASS).read_bytes())
        )
        self.assertEqual(
            {(v["file"], v["checker"]) for v in row["rechecked"]},
            {
                (CLASS, "classcheck"),
                (CLASS, "daocheck"),
                (self.dependent.as_posix(), "daocheck"),
                (rec["file"], "daocheck"),
            },
        )

    def test_class_source_must_keep_its_verified_header(self):
        folder = self.prepare(A, lambda h: h)
        cpp = folder / CLASS
        cpp.write_text(
            cpp.read_text().replace(
                '#include "BuildVersion.h"', (folder / HEADER).read_text()
            )
        )
        record = self.finish(folder)
        self.assertEqual(record["result"], "giveup")
        self.assertIn("must include its verified class header", record["notes"])
        self.assertEqual((self.repo / CLASS).read_bytes(), self.before[CLASS])
        self.assertFalse((self.repo / edits.LOG).exists())

    def test_broken_transitive_dependent_reaches_retry(self):
        folder = self.prepare(A, lambda h: h.replace("Check = 1", "Check = 0"))
        record = self.finish(folder)
        self.assertEqual(record["result"], "giveup")
        self.assertIn(self.dependent.as_posix(), record["notes"])
        self.assertIn("score", record["notes"])
        self.assertFalse(list((self.repo / "src").glob("*/" + A + "_*.cpp")))
        self.assertFalse((self.repo / edits.LOG).exists())
        self.assertTrue((self.repo / "build/attempts" / (A + ".cpp")).is_file())
        for rel, before in self.before.items():
            self.assertEqual((self.repo / rel).read_bytes(), before)
        packet = subprocess.run(
            [sys.executable, str(self.repo / "tools/packet.py"), A],
            capture_output=True,
            text=True,
            check=False,
        )
        self.assertEqual(packet.returncode, 0, packet.stderr)
        self.assertIn(self.dependent.as_posix(), (folder / "packet.md").read_text())

    def race(self, conflict):
        first = self.prepare(A, lambda h: h.replace("public:", "public: // first"))
        second = self.prepare(
            D,
            lambda h: (
                h.replace("public:", "public: // second")
                if conflict
                else h.replace("int buildNumber;", "unsigned int buildNumber;")
            ),
        )
        barrier = threading.Barrier(2)

        def finish(folder):
            barrier.wait()
            return self.finish(folder)

        with ThreadPoolExecutor(2) as pool:
            rows = list(pool.map(finish, [first, second]))
        audit = list(jobs.records(self.repo / edits.LOG))
        header = (self.repo / HEADER).read_text()
        if conflict:
            self.assertEqual(len(audit), 1)
            (loser,) = [r for r in rows if r["result"] == "giveup"]
            self.assertIn("merge conflict in " + HEADER, loser["notes"])
            self.assertFalse(
                list((self.repo / "src").glob("*/" + loser["address"] + "_*.cpp"))
            )
        else:
            self.assertEqual([r["result"] for r in rows], ["match", "match"], rows)
            self.assertEqual(len(audit), 2)
            self.assertIn("// first", header)
            self.assertIn("unsigned int buildNumber", header)
            self.assertEqual(
                audit[0]["files"][HEADER]["new"], audit[1]["files"][HEADER]["current"]
            )

    def test_clean_concurrent_rebase(self):
        self.race(False)

    def test_concurrent_conflict(self):
        self.race(True)

    def test_adoption_and_header_edit(self):
        addr = A
        rel = "src/Core/" + addr + "_Magnitude.cpp"
        jobs.put(self.repo / rel, b"struct BuildVersion {};\n" + FUNCTIONS[addr].encode())
        job = "adopt:" + rel
        plan = jobs.prepare(self.repo, job)
        state, folder = jobs.paths(self.repo, job)
        self.assertIn(HEADER, jobs.writable(plan))
        p = folder / rel
        p.write_text(p.read_text().replace("struct BuildVersion {};", ""))
        h = folder / HEADER
        h.write_text(h.read_text().replace("Check = 1", "Check = 0"))
        row = dict(
            address=job,
            result="match",
            when="fixture",
            model="fixture",
            report="adoption notes",
        )
        jobs.finish(self.repo, row, "first")
        self.assertEqual(row["result"], "giveup")
        self.assertIn(self.dependent.as_posix(), row["report"])
        self.assertEqual((self.repo / HEADER).read_bytes(), self.before[HEADER])
        self.assertIn("struct BuildVersion {};", (self.repo / rel).read_text())
        jobs.prepare(self.repo, job)
        self.assertIn(self.dependent.as_posix(), (folder / "packet.md").read_text())
        self.assertIn("Check = 0", h.read_text())
        h.write_text(
            h.read_text()
            .replace("Check = 0", "Check = 1")
            .replace("public:", "public: // adopted")
        )
        row.update(result="match", report="repaired dependent")
        jobs.finish(self.repo, row, "second")
        self.assertEqual(row["result"], "match", row["report"])
        self.assertIn("public: // adopted", (self.repo / HEADER).read_text())
        self.assertNotIn("struct BuildVersion {};", (self.repo / rel).read_text())

    def batch_return(self, reject):
        from cloud import batch

        key = "a" * 32
        self.prepare(A, lambda h: h.replace("public:", "public: // VM proposal"))
        coordinator = batch.Coordinator(self.repo, SimpleNamespace(instance="fixture"))
        context = self.repo / "context.zip"
        with patch.object(edits, "function_bases", return_value=self.bases):
            coordinator.context(context, [A], batch_id=key)
        with tempfile.TemporaryDirectory(dir=ROOT / "scratch") as tmp:
            vmroot = Path(tmp)
            host = batch.protocol.Host(vmroot, vmroot / "profile")
            wave = host.waves / key
            work = wave / "work"
            for name in ("src", "include", "tools", "scratch"):
                shutil.copytree(self.repo / name, work / name)
            state = work / "build/work-packets" / A
            with zipfile.ZipFile(context) as z:
                bases = z.read("function-bases/" + A + ".json")
            for name in ("delivered-bases.json", "class-bases.json"):
                jobs.put(state / name, bases)
            jobs.put(
                wave / "received.json",
                edits.encode(dict(id=key, addresses=[A], received=1)),
            )
            jobs.put(wave / "ready.json", b'{"start":0}')
            with patch.object(daodb, "REPO", work):
                rc = accept.main(
                    [str(work / "scratch" / A / "candidate.cpp"), "--model", "fixture"]
                )
            self.assertEqual(rc, 0)
            self.assertEqual((work / HEADER).read_bytes(), self.before[HEADER])
            self.assertFalse(list((work / "src").glob("*/" + A + "_*.cpp")))
            host.export()
            # Intervening local work lands after the VM check and before receipt.
            h = self.repo / HEADER
            h.write_text(
                h.read_text().replace("int buildNumber;", "unsigned int buildNumber;")
            )
            if reject:
                dep = self.repo / self.dependent
                dep.write_text(dep.read_text().replace("return sqrtf(s);", "return 0;"))
            before_collect = h.read_bytes()
            jobs.put(self.repo / "build/claims" / A, coordinator.label(key).encode())
            with zipfile.ZipFile(host.spool / "results.zip") as z:
                self.assertEqual(
                    coordinator.import_results(
                        z, self.repo, {key: dict(addresses=[A])}, {}
                    ),
                    1,
                )
                self.assertEqual(
                    coordinator.import_results(
                        z, self.repo, {key: dict(addresses=[A])}, {}
                    ),
                    0,
                )
            records = list(jobs.records(self.repo / "build/attempts.jsonl"))
            (record,) = (row for row in records if row["result"] != "note")
            self.assertEqual(len(records), 2 if reject else 1)
            if reject:
                self.assertEqual(h.read_bytes(), before_collect)
                self.assertEqual(record["result"], "giveup")
                self.assertIn(self.dependent.as_posix(), record["notes"])
                self.assertFalse(list((self.repo / "src").glob("*/" + A + "_*.cpp")))
                self.assertFalse((self.repo / edits.LOG).exists())
            else:
                self.assertEqual(record["result"], "match", record["notes"])
                self.assertIn("VM proposal", h.read_text())
                self.assertIn("unsigned int buildNumber", h.read_text())
                self.assertTrue((self.repo / record["file"]).exists())
                self.assertEqual(len(list(jobs.records(self.repo / edits.LOG))), 1)

    def test_direct_vm_worker_proposal(self):
        from cloud import vmjob

        folder = self.prepare(
            A, lambda h: h.replace("public:", "public: // direct worker")
        )
        reply = dict(
            address=A,
            model="fixture",
            runner="api",
            provider="openai",
            checks=1,
            usage={},
            turns=1,
            worker_seconds=1,
            cost_usd=0,
            notes="fixture",
            finished="match",
            result_text="RESULT " + A + " MATCH 1",
            candidate=(folder / "candidate.cpp").read_text(),
            class_edits=edits.proposal(folder),
        )
        h = self.repo / HEADER

        def complete(**dispatch):
            h.write_text(
                h.read_text().replace("int buildNumber;", "unsigned int buildNumber;")
            )
            return reply

        remote = Mock()
        remote.run.side_effect = complete
        with patch.object(edits, "function_bases", return_value={}):
            row = vmjob.run(remote, A, "fixture", "medium", 1, 60, repo=self.repo)
        self.assertEqual(row["result"], "match", row["report"])
        self.assertIn("// direct worker", h.read_text())
        self.assertIn("unsigned int buildNumber", h.read_text())
        self.assertEqual(len(list(jobs.records(self.repo / edits.LOG))), 1)

    def test_vm_rebased_proposal(self):
        self.batch_return(False)

    def test_vm_dependent_broken_here(self):
        self.batch_return(True)

    def test_mid_install_failure_is_atomic(self):
        # An invalid destination after a successful transacted move must abort the first move.
        with tempfile.TemporaryDirectory(dir=self.repo) as tmp:
            with self.assertRaises(OSError):
                edits.install(
                    self.repo,
                    {HEADER: b"changed", CLASS + "/impossible": b"changed"},
                    Path(tmp),
                )
        self.assertEqual((self.repo / HEADER).read_bytes(), self.before[HEADER])
        self.assertEqual((self.repo / CLASS).read_bytes(), self.before[CLASS])


if __name__ == "__main__":
    unittest.main(verbosity=2)
