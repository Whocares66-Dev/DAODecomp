"""Verify the affected translation units of a pinned Git revision and queue forward repairs."""

import argparse
from concurrent.futures import ThreadPoolExecutor
import datetime
import io
import json
import os
from pathlib import Path
import shutil
import subprocess
import tempfile
import time
import zipfile

import adopt_headers
from batch_merge import VERIFIED, baseline, git, rev
import class_edits
from drive_jobs import FileLock, atomic_json, read
import filing
import jsonlog
import source_jobs as jobs
import vm_checks
import work_id
import unit_proofs


def directory(repo):
    path = repo / "build/batch-verification"
    path.mkdir(parents=True, exist_ok=True)
    return path


def repairs_file(repo, job):
    return repo / "build/batch-verification/repairs" / (work_id.filename(job) + ".json")


def repair_request(repo, job):
    rec = read(repairs_file(repo, job))
    return rec if rec and rec["status"] == "queued" else None


def open_repairs(repo):
    path = repo / "build/batch-verification/repairs"
    return [
        r["address"]
        for f in path.glob("*.json")
        if (r := read(f))["status"] == "queued"
    ]


def triage(repo, rec, diagnostic):
    job = rec["address"]
    record = dict(
        address=job,
        name=rec["unit"],
        size=0,
        reason="batch verification: fix-up failed",
        last_report=diagnostic,
        hint=rec["hint"],
        evidence=rec["evidence"],
        attempts=[],
        runs=[],
    )
    dest = repo / "build/triage" / (work_id.filename(job) + ".json")
    dest.parent.mkdir(parents=True, exist_ok=True)
    atomic_json(dest, record)
    rec["status"] = "triage"
    atomic_json(repairs_file(repo, job), rec)


def repair_result(repo, plan, result):
    request = plan["repair"]
    job = plan["job"]
    rec = repair_request(repo, job)
    if not rec or rec["id"] != request["id"]:
        return
    if result["result"] != "match":
        triage(repo, rec, result["notes"])
    else:
        rec.update(status="landed", commit=rev(repo, "HEAD"))
        atomic_json(repairs_file(repo, job), rec)


def changed(repo, first, last):
    output = git(
        repo,
        "diff",
        "--no-renames",
        "--name-only",
        "-z",
        first,
        last,
        "--",
        "src",
        "include",
    ).stdout
    return set(filter(None, output.decode().split("\0")))


def files_at(repo, commit):
    roots = (
        git(repo, "ls-tree", "--name-only", commit, "--", "src", "include")
        .stdout.decode()
        .splitlines()
    )
    if not roots:
        return {}
    data = git(repo, "archive", "--format=zip", commit, "--", *roots).stdout
    with zipfile.ZipFile(io.BytesIO(data)) as z:
        return {p: z.read(p) for p in z.namelist() if not p.endswith("/")}


def save_tree(tree, files):
    for p, data in files.items():
        dest = tree / p
        dest.parent.mkdir(parents=True, exist_ok=True)
        dest.write_bytes(data)


def snapshot_context(repo, tree):
    # Use coordinator checkers and exactly one copy of their tables per batch.
    for name in ("tools", "third_party"):
        if (repo / name).is_dir():
            shutil.copytree(
                repo / name, tree / name, ignore=shutil.ignore_patterns("__pycache__")
            )
    for name in (
        "build/out/hierarchy.json",
        "build/symbols.json",
        "dev/proven-callees.tsv",
        "dev/proven-definitions.tsv",
    ):
        if (repo / name).is_file():
            jobs.put(tree / name, (repo / name).read_bytes())
    (tree / "build/consolidate").mkdir(parents=True, exist_ok=True)


def affected_units(before, after, dirty):
    # Graph is the resolver used by class_edits.include_graph. Use both revisions:
    # deleting a header can remove the only edge back to a still-broken consumer.
    units = set()
    for graph in (before, after):
        headers = {p for p in dirty if not p.endswith(".cpp")}
        units.update(graph.dependents(headers))
        # Some units include another .cpp directly.
        included = {p for p in dirty - headers if p in graph.parents}
        units.update(
            graph.walk(included, lambda p, graph=graph: graph.parents.get(p, ()))
        )
    units.update(p for p in dirty if p.endswith(".cpp"))
    return sorted(
        p
        for p in units
        if p.endswith(".cpp")
        and p in after.files
        and (
            jobs.annotations(after.files[p])
            or jobs.annotations(before.files.get(p, b""))
        )
    )


def fingerprint(graph, rel, spec, context):
    return jobs.digest(
        class_edits.encode(
            [
                rel,
                spec["cls"],
                spec["expected"],
                spec["missing"],
                context,
                graph.signature([rel]),
            ]
        )
    )


def check_unit(tree, rel, spec):
    error = None
    evidence = []
    try:
        if spec.get("missing"):
            raise ValueError(
                "missing previously matched annotations: " + str(spec["missing"])
            )
        report = class_edits.verify_unit(tree, tree, rel, spec["expected"], spec["cls"])
        if spec["cls"]:
            actual = adopt_headers.evidence(report)
            evidence = sorted(actual, key=str)
            lost = {tuple(item) for item in spec["evidence"]} - actual
            if lost:
                raise ValueError(
                    "lost classcheck evidence: " + str(sorted(lost, key=str))
                )
    except ValueError as exc:
        error = jsonlog.scrub(str(exc))
    trace = vm_checks.Trace()
    trace.add(tree, tree, rel)
    return dict(
        error=error, evidence=evidence, inputs=trace.inputs, complete=trace.complete
    )


def reusable(repo, receipt, spec):
    if not receipt or not receipt.get("complete"):
        return False
    if receipt["error"] and receipt.get("required_evidence") != spec["evidence"]:
        return False
    if not receipt["error"] and any(
        list(item) not in receipt.get("evidence", []) for item in spec["evidence"]
    ):
        return False
    try:
        return all(
            vm_checks.file_hash(vm_checks.input_path(repo, p)) == h
            for p, h in receipt["inputs"].items()
        )
    except (KeyError, *vm_checks.TRACE_ERRORS):
        return False


def check_many(tree, specs, workers):
    with ThreadPoolExecutor(max_workers=workers) as pool:
        futures = {
            p: pool.submit(check_unit, tree, p, spec) for p, spec in specs.items()
        }
        return {p: f.result() for p, f in futures.items()}


def run_checks(tree, specs, workers, vm):
    if not specs:
        return {}
    if vm:
        from cloud.batch_verifier import remote_checks

        try:
            results = remote_checks(tree, specs, workers, vm)
            if results is not None:
                return results
        except (OSError, RuntimeError, ValueError, subprocess.SubprocessError) as exc:
            jsonlog.append(
                tree.parent / "errors.log",
                "VM batch unavailable: " + jsonlog.scrub(str(exc)),
            )
    return check_many(tree, specs, workers)


def inverse(repo, tree, rel, suspect, inputs, after, spec, work):
    """Undo only this commit's hunks, including additions and deletions, in the private snapshot."""
    modified = {}
    try:
        for p in changed(repo, suspect + "^", suspect) & inputs:

            def blob(ref, p=p):
                proc = git(repo, "show", ref + ":" + p, check=False)
                return proc.stdout if proc.returncode == 0 else None

            old, new, current = blob(suspect + "^"), blob(suspect), after.files.get(p)
            if current == new:
                data = old
            elif old is None or new is None or current is None:
                return "inconclusive (overlapping add/delete)"
            else:
                try:
                    data = class_edits.merge(p, new, current, old, work)
                except ValueError:
                    return "inconclusive (overlapping hunks)"
            modified[p] = current
            if data is None:
                (tree / p).unlink(missing_ok=True)
            else:
                jobs.put(tree / p, data)
        if not (tree / rel).exists():
            return "unit absent"
        probe = dict(spec)
        restored = jobs.annotations((tree / rel).read_bytes())
        required = set(spec["required"])
        probe.update(expected=restored, missing=sorted(required - set(restored)))
        return "still fails" if check_unit(tree, rel, probe)["error"] else "passes"
    finally:
        for p, data in modified.items():
            if data is None:
                (tree / p).unlink(missing_ok=True)
            else:
                jobs.put(tree / p, data)


def queue_failure(repo, base, tip, rel, diagnostic, probes, culprits, expected):
    job = "adopt:" + rel
    dest = repairs_file(repo, job)
    rec = read(dest)
    if not rec or rec["status"] == "resolved":
        implicated = culprits or list(probes)
        diffs = [
            git(
                repo,
                "show",
                "--format=oneline",
                "--no-renames",
                c,
                "--",
                "src",
                "include",
            ).stdout.decode(errors="replace")
            for c in implicated
        ]
        history = read(directory(repo) / "passing.json", {})
        good = history.get(rel, base)
        original = git(repo, "show", good + ":" + rel, check=False)
        if original.returncode:
            # A new unit may have passed its filing check earlier in this very batch.
            added = (
                git(
                    repo,
                    "log",
                    "--first-parent",
                    "--diff-filter=A",
                    "--format=%H",
                    "--grep=^File ",
                    base + ".." + tip,
                    "--",
                    rel,
                )
                .stdout.decode()
                .splitlines()
            )
            if added:
                good = added[0]
                original = git(repo, "show", good + ":" + rel, check=False)
        saved = (
            original.stdout.decode(errors="replace")
            if not original.returncode
            else "(newly filed unit)"
        )
        hint = "\n\n".join(
            [
                diagnostic,
                "Attribution " + json.dumps(probes),
                *diffs,
                "Last passing source at " + good + "\n" + saved,
            ]
        )
        headers = sorted(
            {
                p
                for c in implicated
                for p in changed(repo, c + "^", c)
                if p.startswith("include/")
            }
        )
        candidate = dict(
            id=jobs.digest((tip + " " + rel).encode()),
            address=job,
            unit=rel,
            status="queued",
            hint=hint,
            headers=headers,
            expected=expected,
            evidence=dict(
                base=base, passing=good, tip=tip, suspects=probes, culprits=culprits
            ),
        )
    else:
        candidate = rec
    with jobs.filing_lock(repo):
        rec = read(dest)
        if rec and rec["status"] == "landed":
            if (
                git(
                    repo, "merge-base", "--is-ancestor", rec["commit"], tip, check=False
                ).returncode
                == 0
            ):
                triage(repo, rec, diagnostic)
            return
        if rec and rec["status"] == "triage":
            return
        if not rec or rec["status"] == "resolved":
            rec = candidate
            dest.parent.mkdir(parents=True, exist_ok=True)
            atomic_json(dest, rec)
    queue = repo / "build/requeue.jsonl"
    if not any(r.get("batch_repair") == rec["id"] for r in jobs.records(queue)):
        jsonlog.append(
            queue,
            json.dumps(
                dict(
                    address=job,
                    kind="retry",
                    layer=1,
                    batch_repair=rec["id"],
                    hint=rec["hint"],
                    when=datetime.datetime.now().isoformat(timespec="microseconds"),
                )
            ),
        )


def verify(repo, *, count=40, minutes=30, workers=2, force=False, vm=None):
    state = directory(repo)
    lock = FileLock(state / "verify.lock")
    if not lock.acquire():
        return "busy"
    try:
        with jobs.filing_lock(repo):
            base, tip = baseline(repo), rev(repo, "HEAD")
        if tip == base:
            return "current"
        if git(repo, "merge-base", "--is-ancestor", base, tip, check=False).returncode:
            raise RuntimeError("verified commit is outside the current history")
        prior = read(state / "last.json", {})
        if not force and prior.get("tip") == tip:
            return "waiting for repair"
        lines = git(
            repo,
            "log",
            "--first-parent",
            "--reverse",
            "--format=%H%x00%ct%x00%s",
            base + ".." + tip,
        ).stdout
        commits = [line.split(b"\0", 2) for line in lines.splitlines()]
        history = [sha.decode() for sha, _, _ in commits]
        merges = sum(subject.startswith(b"File ") for _, _, subject in commits)
        first_time = int(commits[0][1])
        if not force and merges < count and time.time() - first_time < minutes * 60:
            return "below threshold"
        before = filing.Graph(files_at(repo, base), {})
        after = filing.Graph(files_at(repo, tip), {})
        dirty = changed(repo, base, tip)
        units = affected_units(before, after, dirty)
        removed = {
            p
            for p in dirty
            if p.endswith(".cpp") and p in before.files and p not in after.files
        }
        migrated = {
            a
            for p in dirty
            if p.endswith(".cpp")
            for a in jobs.annotations(after.files.get(p, b""))
        }
        missing_units = {
            p: sorted(set(jobs.annotations(before.files[p])) - migrated)
            for p in removed
        }
        owners_path = state / "class-owners.json"
        catalog = jobs._verified(
            repo,
            repo / "build/consolidate",
            available=before.files.keys() | after.files.keys(),
        )
        owners = read(owners_path, {}) | {
            pair["source"]: cls for cls, pair in catalog.items()
        }
        # A crash after the Git commit may precede the class catalog journal.
        trailers = git(
            repo,
            "log",
            "--reverse",
            "--first-parent",
            "--format=%(trailers:key=DAO-Class,valueonly)",
            base + ".." + tip,
        ).stdout.decode()
        for line in trailers.splitlines():
            if line.strip():
                owners.update(json.loads(line))
        with tempfile.TemporaryDirectory(dir=state) as tmp:
            tree = Path(tmp)
            snapshot_context(repo, tree)
            save_tree(tree, after.files)
            # Include checker code, data and configured compiler options in durable result keys.
            context = {
                p.relative_to(tree).as_posix(): vm_checks.file_hash(p)
                for name in ("tools", "third_party", "dev", "build")
                for p in (tree / name).rglob("*")
                if p.is_file()
            }
            context["options"] = [
                os.getenv(k)
                for k in ("DAO_FLAGS", "CL", "_CL_", "DAO_MSVC8_ROOT", "DAO_EXE")
            ]
            specs, receipts, keys = {}, {}, {}
            cache = state / "checks"
            cache.mkdir(exist_ok=True)
            signature = unit_proofs.context(tree)
            context["compiler"] = signature
            evidence_path = state / "class-evidence.json"
            evidence = read(evidence_path, {})
            for rel in units:
                cls = owners.get(rel)
                saved = (
                    read(
                        repo
                        / "build/consolidate"
                        / str(cls).replace("::", "__")
                        / "classcheck.json",
                        {},
                    )
                    if cls
                    else {}
                )
                expected = jobs.annotations(after.files[rel])
                previous = set(jobs.annotations(before.files.get(rel, b"")))
                missing = sorted(previous - set(expected) - migrated)
                spec = dict(
                    cls=cls,
                    expected=expected,
                    missing=missing,
                    required=sorted(set(missing) | previous.intersection(expected)),
                    evidence=sorted(
                        adopt_headers.evidence(saved)
                        | {tuple(x) for x in evidence.get(rel, [])},
                        key=str,
                    ),
                )
                specs[rel] = spec
                key = keys[rel] = fingerprint(after, rel, spec, context)
                cached = read(cache / (key + ".json"))
                if reusable(tree, cached, spec):
                    receipts[rel] = cached
                else:
                    proof = unit_proofs.cached(repo, tree, rel, spec, after, signature)
                    if proof:
                        receipts[rel] = dict(error=None, evidence=proof["evidence"])
            needed = {p: s for p, s in specs.items() if p not in receipts}
            for rel, result in run_checks(tree, needed, workers, vm).items():
                receipts[rel] = result
                result["required_evidence"] = specs[rel]["evidence"]
                atomic_json(cache / (keys[rel] + ".json"), result)
                if (
                    not result["error"]
                    and result.get("complete")
                    and rel.lower() in result["inputs"]
                ):
                    unit_proofs.save(
                        repo,
                        rel,
                        dict(
                            context=signature,
                            cls=specs[rel]["cls"],
                            expected=specs[rel]["expected"],
                            inputs=result["inputs"],
                            names=unit_proofs.names(after, result["inputs"]),
                            evidence=result.get("evidence", []),
                        ),
                    )
            failures = {p: receipts[p]["error"] for p in units if receipts[p]["error"]}
            evidence.update(
                {
                    p: result["evidence"]
                    for p, result in receipts.items()
                    if not result["error"] and specs[p]["cls"] and "evidence" in result
                }
            )
            atomic_json(evidence_path, evidence)
            passing_path = state / "passing.json"
            passing = read(passing_path, {})
            passing.update({p: tip for p in units if p not in failures})
            atomic_json(passing_path, passing)
            for rel, missing in missing_units.items():
                if missing:
                    failures[rel] = (
                        "file deleted without migrating its FUNCTION annotations: "
                        + str(missing)
                    )
            if failures:
                touches = {c: changed(repo, c + "^", c) for c in history}
                for rel, error in failures.items():
                    inputs = after.inputs([rel]) | before.inputs([rel])
                    suspects = [c for c in history if touches[c] & inputs]
                    probes = {c: "sole suspect" for c in suspects}
                    if len(suspects) > 1:
                        spec = specs.get(rel) or dict(
                            cls=owners.get(rel),
                            required=missing_units[rel],
                            evidence=[],
                        )
                        for c in suspects:
                            probes[c] = inverse(
                                repo, tree, rel, c, inputs, after, spec, tree
                            )
                    culprits = (
                        suspects
                        if len(suspects) == 1
                        else [c for c in suspects if probes[c] == "passes"]
                    )
                    expected = (
                        sorted(set(specs[rel]["expected"] + specs[rel]["missing"]))
                        if rel in specs
                        else missing_units[rel]
                    )
                    queue_failure(
                        repo, base, tip, rel, error, probes, culprits, expected
                    )
            # Resolve repairs even if a different unit still holds this batch.
            for path in (state / "repairs").glob("*.json"):
                with jobs.filing_lock(repo):
                    repair = read(path)
                    if repair["unit"] in failures or repair["status"] == "resolved":
                        continue
                    if git(
                        repo,
                        "merge-base",
                        "--is-ancestor",
                        repair.get("commit", repair["evidence"]["tip"]),
                        tip,
                        check=False,
                    ).returncode:
                        continue
                    repair["status"] = "resolved"
                    atomic_json(path, repair)
                    triaged = repo / "build/triage" / path.name
                    held = read(triaged, {})
                    if (
                        held.get("reason") == "batch verification: fix-up failed"
                        and held.get("evidence") == repair["evidence"]
                    ):
                        triaged.unlink(missing_ok=True)
            if not failures:
                atomic_json(
                    owners_path, {p: c for p, c in owners.items() if p in after.files}
                )
                with jobs.filing_lock(repo):
                    if git(
                        repo, "merge-base", "--is-ancestor", tip, "HEAD", check=False
                    ).returncode:
                        raise RuntimeError("batch tip left the current branch")
                    git(repo, "update-ref", VERIFIED, tip, base)
        atomic_json(
            state / "last.json",
            dict(base=base, tip=tip, checked=sorted(needed), failures=failures),
        )
        return "failed" if failures else "verified"
    finally:
        lock.close()


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument(
        "--count", type=int, default=os.getenv("DAO_VERIFY_COUNT", "40")
    )
    parser.add_argument(
        "--minutes", type=float, default=os.getenv("DAO_VERIFY_MINUTES", "30")
    )
    parser.add_argument("--workers", type=int, default=2)
    parser.add_argument("--force", action="store_true")
    parser.add_argument("--local", action="store_true")
    parser.add_argument("--worker", action="store_true", help=argparse.SUPPRESS)
    args = parser.parse_args()
    repo = Path(__file__).resolve().parents[1]
    if args.worker:
        result = check_many(repo, read(repo / "units.json"), args.workers)
        atomic_json(
            repo / "results.json", dict(context=unit_proofs.context(repo), units=result)
        )
        return
    try:
        print(
            verify(
                repo,
                count=args.count,
                minutes=args.minutes,
                workers=args.workers,
                force=args.force,
                vm=None if args.local else os.getenv("DAO_VERIFY_VM", "dao-worker-1"),
            )
        )
    except Exception as exc:
        jsonlog.append(directory(repo) / "errors.log", jsonlog.scrub(str(exc)))
        raise


if __name__ == "__main__":
    main()
