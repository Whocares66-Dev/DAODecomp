"""Portable evidence for a successful source-job verification. Filing confirms the receipt inputs at commit."""

import hashlib
import os
import re
from pathlib import Path
import subprocess
import tempfile
import threading

import class_edits
import daocheck
import include_map
import jsonlog
import source_jobs as jobs


CHECKERS = (
    "daocheck.py",
    "classcheck.py",
    "class_size.py",
    "coff.py",
    "daodb.py",
    "class_generated.py",
)
TRACE_ERRORS = (OSError, ValueError, subprocess.SubprocessError)


def sampled(event):
    return int(jobs.digest(event.encode()), 16) % 20 == 0


def file_hash(path):
    with path.open("rb") as f:
        return hashlib.file_digest(f, "sha256").hexdigest()


def roots(repo):
    return {
        "include": repo / "include",
        "src": repo / "src",
        "third_party": repo / "third_party",
        "@msvc": daocheck.MSVC,
        "@physx": daocheck.PHYSX,
    }


def input_path(repo, name):
    root, sep, tail = name.partition("/")
    if (
        not sep
        or root not in roots(repo)
        or not tail
        or any(p in ("", ".", "..") for p in tail.split("/"))
        or any(c in tail for c in ":\\")
    ):
        raise ValueError("invalid verification input")
    base = roots(repo)[root].resolve()
    dest = (base / tail).resolve()
    if not dest.is_relative_to(base):
        raise ValueError("verification input outside root")
    return dest


def project_names(repo, updates, inputs):
    # A new header earlier in the include search path can shadow an unchanged traced file.
    names = {Path(rel).name.lower() for rel in inputs}
    hits = {rel.lower() for rel in updates if Path(rel).name.lower() in names}
    for root in ("src", "include"):
        hits.update(
            Path(e.path).relative_to(repo).as_posix().lower()
            for e in class_edits._walk(repo / root)
            if e.name.lower() in names
        )
    return jobs.digest(class_edits.encode(sorted(hits)))


class Trace:
    """Hash a translation unit and its /showIncludes paths in the actual checker overlay."""

    def __init__(self):
        self.inputs = {}
        self.baseline = {}
        self.units = set()
        self.proofs = {}
        self.complete = True
        self.lock = threading.Lock()
        self.hashes = {}  # immutable tree, shared by dependent checks in this review

    def add(self, repo, tree, rel, paths=None, *, baseline=False):
        try:
            src = tree / rel
            if paths is None:
                paths, _ = include_map.compiler_includes(
                    repo, src, tree / "include" if (tree / "include").is_dir() else None
                )
            hashes = {}
            search = [
                ("include", tree / "include"),
                ("src", tree / "src"),
                *roots(repo).items(),
            ]
            for p in [src, *map(Path, paths)]:
                for label, base in search:
                    if p.is_relative_to(base):
                        key = label + "/" + p.relative_to(base).as_posix().lower()
                        with self.lock:
                            if p not in self.hashes:
                                self.hashes[p] = file_hash(p)
                            h = self.hashes[p]
                            if key in hashes and hashes[key] != h:
                                self.complete = False
                            hashes[key] = h
                        break
                else:
                    raise ValueError("unmapped compiler input")
            with self.lock:
                dest = self.baseline if baseline else self.inputs
                if any(k in dest and dest[k] != h for k, h in hashes.items()):
                    self.complete = False
                dest.update(hashes)
                if not baseline:
                    self.units.add(rel)
            return hashes
        except TRACE_ERRORS:
            self.complete = False
            return None


def context(repo, plan, updates, units, affected):
    # The plan's original hashes can differ by checkout EOL. Bind the actual bytes.
    original = {
        p: file_hash(repo / p)
        for p in set(plan["hashes"]) | set(updates)
        if (repo / p).is_file()
    }
    flags = {}
    for rel in units:
        if rel.startswith("include/"):
            owner_src = next(
                (
                    s
                    for s in units
                    if s.startswith("src/") and units[rel] and units[s] == units[rel]
                ),
                None,
            )
            flags[rel] = (
                daocheck.source_flags(repo / owner_src)
                if owner_src
                else daocheck.DEFAULT_FLAGS
            )
        elif rel in updates:
            flag = re.search(rb"^\s*//\s*FLAGS:\s*(/[^\r\n]+?)\s*$", updates[rel], re.M)
            flags[rel] = flag[1].decode() if flag else daocheck.DEFAULT_FLAGS
        else:
            flags[rel] = daocheck.source_flags(repo / rel)
    return dict(
        version=1,
        plan={
            k: plan.get(k)
            for k in ("job", "source", "header", "cls", "heads", "expected", "owner")
        },
        dependents=sorted(affected),
        units=units,
        original=original,
        changed={p: jobs.digest(b) for p, b in updates.items()},
        flags=flags,
        defaults=[
            daocheck.DEFAULT_FLAGS,
            os.environ.get("DAO_FLAGS"),
            os.environ.get("CL"),
            os.environ.get("_CL_"),
        ],
        checkers={n: file_hash(repo / "tools" / n) for n in CHECKERS},
        tables={
            p: file_hash(repo / p)
            for p in ("build/out/hierarchy.json", "build/symbols.json")
            if (repo / p).exists()
        },
    )


def current(repo, updates, fingerprint, expected):
    if not isinstance(fingerprint, dict) or fingerprint.get("complete") is not True:
        return False
    if any(fingerprint.get(k) != v for k, v in expected.items()):
        return False
    proposed = {p.lower(): jobs.digest(b) for p, b in updates.items()}
    inputs = fingerprint.get("inputs")
    baseline = fingerprint.get("baseline")
    if not isinstance(inputs, dict) or not isinstance(baseline, dict):
        return False
    if (
        sorted(expected["units"]) != fingerprint.get("traced")
        or not set(proposed) <= inputs.keys()
    ):
        return False
    if not all(rel.lower() in inputs for rel in expected["units"]):
        return False
    for group, overlay in ((inputs, proposed), (baseline, {})):
        for rel, h in group.items():
            if not isinstance(rel, str):
                return False
            actual = (
                overlay[rel] if rel in overlay else file_hash(input_path(repo, rel))
            )
            if actual != h:
                return False
    return project_names(
        repo, updates, inputs.keys() | baseline.keys()
    ) == fingerprint.get("names")


class Verification:
    def __init__(self, event, *, recording=False, receipt=None, legacy=None):
        self.event = event
        self.recording = recording
        self.receipt = receipt
        self.legacy = legacy
        self.journal = {}
        self.attempt = None

    def run(self, repo, plan, updates, units, affected, verify):
        """Verify the post-merge overlay or validate a portable compiler receipt."""
        if self.recording:
            trace = Trace()
            result = verify(trace)
            try:
                fp = context(repo, plan, updates, units, affected)
                fp.update(
                    inputs=trace.inputs,
                    baseline=trace.baseline,
                    traced=sorted(trace.units),
                    complete=trace.complete,
                    names=project_names(
                        repo, updates, trace.inputs.keys() | trace.baseline.keys()
                    ),
                )
                self.receipt = dict(fingerprint=fp, result=result, proofs=trace.proofs)
            except TRACE_ERRORS:
                # Failure to collect evidence cannot change a successful compiler verdict.
                self.receipt = None
            return result
        disabled = repo / "build/vm/reuse-disabled.json"
        if self.attempt is not None:
            self.attempt.extra[disabled] = (
                bytes.fromhex(file_hash(disabled)) if disabled.exists() else None
            )
        if disabled.exists():
            return verify(None)
        try:
            receipt = self.receipt
            expected = context(repo, plan, updates, units, affected)
            if receipt is None and self.legacy:
                receipt = legacy_receipt(
                    repo, plan, updates, units, affected, expected, self.legacy
                )
            reuse = (
                isinstance(receipt, dict)
                and "result" in receipt
                and current(repo, updates, receipt.get("fingerprint"), expected)
            )
        except TRACE_ERRORS:
            reuse = False
        if not reuse:
            return verify(None)
        fp = receipt["fingerprint"]
        if self.attempt is not None:
            # Receipt inputs can include SDK files and compiler-resolved macro includes.
            # Compare their exact recorded bytes again alongside the local graph pins.
            proposed = {p.lower() for p in updates}
            for group, overlay in ((fp["inputs"], proposed), (fp["baseline"], set())):
                for rel, h in group.items():
                    if rel not in overlay:
                        self.attempt.extra[input_path(repo, rel)] = bytes.fromhex(h)
            # project_names also guards a newly added local shadow of an external header.
            self.attempt.require_clean_tree = True
        if sampled(self.event):
            try:
                result = verify(None)
            except ValueError as exc:
                alert = dict(
                    event=self.event,
                    job=plan["job"],
                    reason=jsonlog.scrub(str(exc))[:1000],
                )

                def alarm():
                    jobs.put(disabled, class_edits.encode(alert))

                if self.attempt is None:
                    alarm()
                else:
                    self.attempt.on_failure.append(alarm)
                raise
            self.journal = dict(verification="vm-spot-checked", fingerprint=fp)
            return result
        self.journal = dict(verification="vm-reused", fingerprint=fp)
        import unit_proofs

        unit_proofs.import_verified(repo, receipt, units)
        return receipt["result"]


def dispatch_tree(repo, saved, pins):
    if not isinstance(saved, dict) or not isinstance(saved.get("overlay"), dict):
        return None
    head = saved.get("head")
    if not isinstance(head, str) or not re.fullmatch(r"[0-9a-f]{40}", head):
        return None
    try:

        def git(*args):
            return subprocess.check_output(
                ["git", "-C", repo, *args], stderr=subprocess.DEVNULL
            )

        entries = git("ls-tree", "-rz", head, "--", "src", "include", "tools").split(
            b"\0"
        )
        blobs = {}
        names = set()
        for entry in filter(None, entries):
            meta, path = entry.split(b"\t", 1)
            rel = path.decode().lower()
            names.add(rel)
            if meta.startswith(b"100644 blob "):
                blobs[rel] = meta.split()[2].decode()
        # Under this repository's tracked attributes an untouched text blob is
        # checked out with LF. Do not assume that for arbitrary filter rules.
        try:
            attrs = [
                r.strip()
                for r in git("show", head + ":.gitattributes").splitlines()
                if r.strip() and not r.startswith(b"#")
            ]
        except subprocess.CalledProcessError:
            attrs = []
        if attrs != [b"* text=auto eol=lf", b"*.exe binary"] or any(
            Path(p).name == ".gitattributes" for p in names
        ):
            blobs.clear()
        raw = {p.lower(): h for p, h in saved["overlay"].items()}
        for p, h in raw.items():
            blobs.pop(p, None)
            if h is None:
                names.discard(p)
            else:
                names.add(p)
        return dict(
            raw=raw,
            blobs=blobs,
            names=names,
            normalized={p.lower(): h for p, h in jobs.read(pins, {}).items()},
        )
    except (OSError, ValueError, KeyError, subprocess.SubprocessError):
        return None


def legacy_receipt(repo, plan, updates, units, affected, expected, snapshot):
    """Recover only checks the old worker performed, using batch-bound raw hashes."""
    rel = plan["source"]
    header = rel.startswith("include/")

    def pinned(name, path, h):
        name = name.lower()
        if name in snapshot["raw"]:
            return snapshot["raw"][name] == h
        blob = snapshot["blobs"].get(name)
        if not blob:
            return False
        data = path.read_bytes()
        return (
            hashlib.sha1(b"blob " + str(len(data)).encode() + b"\0" + data).hexdigest()
            == blob
            and jobs.digest(data) == h
        )

    if set(updates) != {rel} or plan["header"]:
        return None  # old class exports do not carry their classcheck report or merged tree
    if any(
        not pinned("tools/" + n, repo / "tools" / n, h)
        for n, h in expected["checkers"].items()
    ):
        return None
    if any(not pinned(p, repo / p, h) for p, h in expected["original"].items()):
        return None
    checked = snapshot["rechecked"]
    sources = set(units) - {rel}
    if sources or checked:
        # Some old workers checked just the header and owner. A VERIFIED label
        # alone cannot stand in for the additional per-dependent/baseline checks.
        if not header or not isinstance(checked, list):
            return None
        passed = {
            r["file"]
            for r in checked
            if isinstance(r, dict)
            and r.get("file") in sources
            and r.get("passed")
            and r.get("checker") == ("classcheck" if units[r["file"]] else "daocheck")
            and (not units[r["file"]] or r.get("baseline_checked"))
        }
        if passed != sources or len(checked) != len(sources):
            return None

    # Discover actual post-edit inputs with VC8's preprocessor. The generated probe
    # is deterministic from the assigned header and the owning source's flags.
    with tempfile.TemporaryDirectory(dir=repo / "build/consolidate") as tmp:
        tree = Path(tmp)
        if header:
            import adopt_headers

            adopt_headers.sync_headers(repo, tree, {})
        jobs.put(tree / rel, updates[rel])
        jobs.relative_headers(repo, tree, rel)
        trace = Trace()
        if header:
            probe = tree / "probe.cpp"
            probe.write_text(
                "// FLAGS: "
                + expected["flags"][rel]
                + '\n#include "'
                + (tree / rel).as_posix()
                + '"\n'
            )
            paths, _ = include_map.compiler_includes(repo, probe, tree / "include")
            trace.add(repo, tree, rel, paths)
            # Determine source-side sibling includes from the dispatch-equivalent
            # baseline, then trace the proposed header for each checked unit.
            for src in sorted(sources):
                paths, _ = include_map.compiler_includes(repo, repo / src)
                for p in map(Path, paths):
                    if p.is_relative_to(repo / "src"):
                        jobs.put(tree / p.relative_to(repo), p.read_bytes())
                if units[src]:
                    trace.add(repo, repo, src, paths, baseline=True)
                jobs.put(tree / src, (repo / src).read_bytes())
                trace.add(repo, tree, src)
        else:
            trace.add(repo, tree, rel)
    if not trace.complete:
        return None
    for paths in (trace.baseline, trace.inputs):
        for p, h in paths.items():
            if p == rel.lower() and paths is trace.inputs:
                continue
            if not pinned(p, input_path(repo, p), h):
                return None
            normalized = snapshot["normalized"].get(p)
            if (
                normalized
                and jobs.digest(
                    input_path(repo, p).read_bytes().replace(b"\r\n", b"\n")
                )
                != normalized
            ):
                return None
    fp = dict(
        expected,
        inputs=trace.inputs,
        baseline=trace.baseline,
        traced=sorted(trace.units),
        complete=True,
        origin="dispatch",
        names=project_names(repo, updates, trace.inputs.keys() | trace.baseline.keys()),
    )
    names = {Path(p).name.lower() for p in trace.inputs.keys() | trace.baseline.keys()}
    old = sorted(
        p
        for p in snapshot["names"]
        if p.startswith(("src/", "include/")) and Path(p).name in names
    )
    if jobs.digest(class_edits.encode(old)) != fp["names"]:
        return None
    return dict(fingerprint=fp, result=checked)
