"""Keep reproducible numerical and structural winners. A manifest is published last."""

from contextlib import contextmanager
import json
import os
import re
import shutil
import subprocess
import sys
import time
from pathlib import Path

import class_edits as edits
from drive_jobs import FileLock, atomic_json

digest = edits.digest


def rank(rows):
    """Lower wins. Discount alignment bytes when measuring body size and coverage."""
    if not rows or any(
        r.get("original_size") is None or "structural_instruction_diffs" not in r
        for r in rows
    ):
        return None
    missing = delta = changed = size = 0
    for r in rows:
        orig = r["original_size"] - r["original_padding"]
        mine = r["size"] - r["compiled_padding"]
        missing += sum(
            1
            for s in r["ranges"]
            if s["kind"] == "ordinary code" and not s["compiled_overlap"]
        )
        delta += abs(orig - mine)
        changed += r["structural_instruction_diffs"]
        size += abs(r["original_size"] - r["size"])
    return [missing, delta, changed, size, sum(r["score"] for r in rows)]


def record_source_check(repo, plan, files, report, *, base=None):
    """Archive both winners before evaluate_failure discards intermediate checks.
    The immutable folder has the same layout as an attempt-NN draft."""
    import source_jobs as jobs

    if jobs.candidate_rank(plan, files, report)[0] != 2:
        return
    rows = jobs.check_result(report)
    if isinstance(rows, dict):
        rows = rows.get("functions", {}).get("results")
    if not rows or sorted(int(r["address"], 16) for r in rows) != plan["expected"]:
        return
    structure = rank(rows)
    if structure is None:
        return  # header-only or legacy checker report
    base = base or jobs.attempts_dir(repo, plan["job"])
    key = jobs.plan_key(plan)
    ranks = dict(numeric=[sum(r["score"] for r in rows)], structural=structure)
    with locked(base):
        index = base / ("rank-" + key[:16] + ".json")
        old = edits.read(index, {})
        wins = [k for k, r in ranks.items() if k not in old or r < old[k]["rank"]]
        if not wins:
            return
        manifest = dict(
            files={p: digest(v) for p, v in files.items()},
            flags=[r.get("flags") for r in rows],
            check_hash=digest(edits.encode(report)),
        )
        identity = digest(edits.encode(manifest))
        folder = base / ("r-" + identity[:16])
        previous = edits.read(folder / "manifest.json")
        if previous and previous != manifest:
            raise ValueError("ranked attempt hash prefix collision")
        for rel, data in files.items():
            jobs.put(edits.safe_member(folder, rel), data)
        jobs.put(folder / "check.json", edits.encode(report))
        jobs.put(
            folder / "class-edits.json", edits.encode(jobs.draft_edits(plan, files))
        )
        jobs.put(folder / "manifest.json", edits.encode(manifest))
        for k in wins:
            old[k] = dict(
                folder=folder.relative_to(base).as_posix(),
                rank=ranks[k],
                plan=key,
                attempt=identity[:12],
                summary=jobs.draft_summary(report, plan["expected"]),
            )
        atomic_json(index, old)


def source_job_winners(repo, plan):
    """Usable directly by source_jobs.continue_from_best and keep_failure.
    Include earlier immutable attempts for which full diagnostics survive."""
    import source_jobs as jobs

    base = jobs.attempts_dir(repo, plan["job"])
    key = jobs.plan_key(plan)
    # Source-job Codex sessions can only write inside their draft directory.
    # Promote complete published snapshots under the coordinator's permissions.
    _, draft_folder = jobs.paths(repo, plan["job"])
    private = draft_folder / ".ranked"
    records = edits.read(private / ("rank-" + key[:16] + ".json"), {})
    for name in {v["folder"] for v in records.values() if v.get("plan") == key}:
        if not re.fullmatch(r"r-[a-f0-9]{16}", name):
            raise ValueError("invalid private ranked folder")
        saved = private / name
        manifest = json.loads((saved / "manifest.json").read_bytes())
        report = json.loads((saved / "check.json").read_bytes())
        files = jobs.draft(plan, saved)
        if (
            name != "r-" + digest(edits.encode(manifest))[:16]
            or manifest["files"] != {rel: digest(data) for rel, data in files.items()}
            or manifest["check_hash"] != digest(edits.encode(report))
        ):
            raise ValueError("private ranked snapshot changed")
        record_source_check(repo, plan, files, report)
    for path in sorted(base.glob("attempt-*/attempt.json")):
        info = jobs.read(path)
        if info and info.get("plan") == key:
            record_source_check(
                repo,
                plan,
                jobs.draft(plan, path.parent),
                jobs.read(path.parent / "check.json"),
            )
    return edits.read(base / ("rank-" + key[:16] + ".json"), {})


def checkpoint(repo, job, path):
    import source_jobs as jobs

    state, folder = jobs.paths(repo, job)
    plan = jobs.read(state / "plan.json")
    files = {
        plan[label]: (path / label).read_bytes()
        for label in ("header", "source")
        if plan.get(label) and (path / label).is_file()
    }
    files.update(
        {
            rel: (path / rel).read_bytes()
            for rel in plan.get("edit_bases", {})
            if (path / rel).is_file()
        }
    )
    private = folder / ".ranked" if os.environ.get("DAO_CHECK_WORK") else None
    record_source_check(repo, plan, files, jobs.read(path / "check.json"), base=private)


def bundle(source, flags, changes):
    text = source.decode("utf-8", errors="surrogateescape")
    for rel, edit in changes.items():
        if digest(edit["base"].encode()) != edit["base_hash"]:
            raise ValueError("incorrect base hash for " + rel)
    return dict(
        source=text,
        flags=flags,
        changes=changes,
        hashes=dict(
            source=digest(source),
            flags=digest(flags.encode()),
            edited={p: digest(e["edited"].encode()) for p, e in changes.items()},
        ),
    )


def load_bundle(path):
    raw = path.read_bytes()
    if digest(raw) != path.stem:
        raise ValueError("incorrect bundle hash")
    b = json.loads(raw)
    if (
        bundle(
            b["source"].encode("utf-8", errors="surrogateescape"),
            b["flags"],
            b["changes"],
        )
        != b
    ):
        raise ValueError("incorrect component hashes")
    return b


def selected(base, key):
    rec = edits.read(base / "ranked.json", {}).get(key)
    if rec:
        if not re.fullmatch("[0-9a-f]{64}", rec["bundle"]):
            raise ValueError("invalid ranked bundle identifier")
        return load_bundle(base / (rec["bundle"] + ".json"))


def archived(repo, path, default_flags):
    """Legacy archives have one coordinator comment followed by the original bytes."""
    if re.fullmatch("[0-9a-f]{64}", path.stem) and path.suffix == ".json":
        return load_bundle(path)
    if path.parent.resolve() != (repo / "build/attempts").resolve():
        return None
    head, _, data = path.read_bytes().partition(b"\n")
    if not head.startswith(b"// best attempt,"):
        return None
    prop = edits.saved_attempt(repo, path)
    changes = prop["changes"] if prop else {}
    if prop and (prop.get("candidate") or "").encode() != data:
        raise ValueError("proposal source differs from saved attempt")
    if b"[class-proposal" in head and not prop:
        raise ValueError("invalid proposal marker")
    # New checks capture even command-line flags. Find the exact ranked input.
    for key in ("numeric", "structural"):
        b = selected(path.with_suffix(""), key)
        if b and b["hashes"]["source"] == digest(data) and b["changes"] == changes:
            return b
    m = re.search(rb"(?m)^\s*//\s*FLAGS:\s*(/[^\r\n]+)", data)
    return bundle(data, m[1].decode().strip() if m else default_flags, changes)


def review_status(repo, address, saved):
    """Filing evidence is independent of a byte match. Compare this exact proposal."""
    if not saved["changes"]:
        return {"status": "no proposal"}
    key = digest(
        edits.encode(dict(candidate=saved["source"], changes=saved["changes"]))
    )
    job = "0x%08X" % address

    def relevant(path):
        if path.exists():
            with path.open(encoding="utf8") as records:
                for line in records:
                    if key in line and job in line:
                        try:
                            yield json.loads(line)
                        except ValueError:
                            continue  # a concurrent append

    for rec in relevant(repo / edits.LOG):
        if rec.get("job") == job and rec.get("event") == job + "/" + key:
            return dict(status="accepted", proposal=key)
    last = dict(status="no recorded review", proposal=key)
    for rec in relevant(repo / "build/attempts.jsonl"):
        if rec.get("address") == job and rec.get("class_proposal") == key:
            note = rec.get("notes", "")
            if note.startswith("Class edit rejected:"):
                last = dict(
                    status="rejected", proposal=key, diagnostic=note.splitlines()[0]
                )
    return last


def materialize(repo, folder, b):
    """Use a private include tree. A quoted include from an unchanged parent
    must also resolve in that tree before VC8 considers repository headers."""
    source = folder / "candidate.cpp"
    folder.mkdir(parents=True, exist_ok=True)
    source.write_bytes(b["source"].encode("utf-8", errors="surrogateescape"))
    if b["changes"]:
        shutil.copytree(repo / "include", folder / "include", dirs_exist_ok=True)
    for rel, edit in b["changes"].items():
        dest = edits.safe_member(folder, rel)
        dest.parent.mkdir(parents=True, exist_ok=True)
        dest.write_bytes(edit["edited"].encode())
    return source


@contextmanager
def locked(base):
    base.mkdir(parents=True, exist_ok=True)
    lock = FileLock(base / "rank.lock")
    while not lock.acquire():
        time.sleep(0.05)
    try:
        yield
    finally:
        lock.close()


def retain(base, rows, b):
    structural = rank(rows)
    if structural is None:
        return
    options = dict(numeric=[sum(r["score"] for r in rows)], structural=structural)
    with locked(base):
        rec = edits.read(base / "ranked.json", {})
        wins = [
            key for key, r in options.items() if key not in rec or r < rec[key]["rank"]
        ]
        if wins:
            raw = edits.encode(b)
            sha = digest(raw)
            edits.jobs.put(base / (sha + ".json"), raw)
            for key in wins:
                rec[key] = dict(
                    rank=options[key], score=options["numeric"][0], bundle=sha
                )
            atomic_json(base / "ranked.json", rec)


def retain_function(repo, address, rows, checked):
    """Seed from the existing filed attempt using the same current comparison.
    A lower newly-observed score must not silently displace unexamined history."""
    base = repo / "build/attempts" / address
    legacy = base.with_suffix(".cpp")
    if legacy.is_file():
        content = legacy.read_bytes()
        stamp = digest(content)
        if edits.read(base / "compared-legacy.json") != stamp:
            run = subprocess.run(
                [
                    sys.executable,
                    str(Path(__file__).with_name("daocheck.py")),
                    str(legacy),
                    "--json",
                ],
                capture_output=True,
                check=False,
            )
            if run.returncode in (0, 1) and legacy.read_bytes() == content:
                try:
                    prior_rows = json.loads(run.stdout)
                except ValueError:
                    prior_rows = []
                if (
                    len(prior_rows) == 1
                    and prior_rows[0]["address"].upper() == address.upper()
                ):
                    prior = archived(repo, legacy, prior_rows[0]["flags"])
                    if prior and prior["hashes"] == prior_rows[0].get(
                        "saved_context", {}
                    ).get("hashes"):
                        retain(base, prior_rows, prior)
                        edits.jobs.put(
                            base / "compared-legacy.json", edits.encode(stamp)
                        )
    retain(base, rows, checked)
