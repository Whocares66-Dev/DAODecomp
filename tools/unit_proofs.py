"""Portable, per-translation-unit pass receipts shared by fast filings and batch verification."""

from functools import lru_cache
import os
from pathlib import Path

import class_edits
from drive_jobs import atomic_json, read
import source_jobs as jobs
import vm_checks


@lru_cache(maxsize=256)
def _hash(path, modified, size):
    return vm_checks.file_hash(path)


def file_hash(path):
    stat = path.stat()
    return _hash(path, stat.st_mtime_ns, stat.st_size)


def context(repo):
    import daocheck

    paths = {
        name: repo / "tools" / name
        for name in (
            *vm_checks.CHECKERS,
            "check_diagnostics.py",
            "function_body.py",
            "include_map.py",
            "source_jobs.py",
            "adopt_headers.py",
            "class_edits.py",
            "unit_proofs.py",
        )
    }
    paths.update(
        {
            name: repo / name
            for name in (
                "build/out/hierarchy.json",
                "build/symbols.json",
                "dev/proven-definitions.tsv",
                "dev/proven-callees.tsv",
            )
        }
    )
    for name in ("addresses.csv", "ghidra_fixes.csv", "structs.csv", "notes.csv"):
        paths[name] = daocheck.daodb.ADDRLIB / "data" / name
    paths.update(
        exe=daocheck.daodb.EXE,
        compiler=daocheck.MSVC / "VC/Bin/cl.exe",
        frontend=daocheck.MSVC / "VC/Bin/c1xx.dll",
    )
    result = {name: file_hash(path) for name, path in paths.items() if path.is_file()}
    result["flags"] = [
        daocheck.DEFAULT_FLAGS,
        *[os.getenv(k) for k in ("DAO_FLAGS", "CL", "_CL_")],
    ]
    return jobs.digest(class_edits.encode(result))


def names(graph, inputs):
    leaves = {Path(p).name.lower() for p in inputs}
    return sorted(
        {
            rel.lower()
            for leaf in leaves
            for rel in graph.by_name.get(os.path.normcase(leaf), ())
        }
    )


def path_for(repo, rel):
    return (
        repo / "build/batch-verification/proofs" / (jobs.digest(rel.encode()) + ".json")
    )


def record(repo, tree, rel, cls, report, graph, expected, trace=None):
    import adopt_headers

    shared = trace is not None
    trace = trace or vm_checks.Trace()
    inputs = trace.add(repo, tree, rel)
    if inputs is None or not trace.complete:
        return
    receipt = dict(
        context=context(repo),
        cls=cls,
        expected=expected,
        inputs=inputs,
        names=names(graph, inputs),
        evidence=sorted(adopt_headers.evidence(report), key=str) if cls else [],
    )
    if shared:
        trace.proofs[rel] = receipt
    else:
        save(repo, rel, receipt)


def save(repo, rel, receipt):
    path = path_for(repo, rel)
    path.parent.mkdir(parents=True, exist_ok=True)
    atomic_json(path, receipt)


def import_verified(repo, receipt, units):
    """Retain individual passes only after the coordinator validates the aggregate VM fingerprint."""
    inputs = receipt["fingerprint"]["inputs"]
    for rel, proof in receipt.get("proofs", {}).items():
        if (
            rel in units
            and isinstance(proof, dict)
            and proof.get("cls") == units[rel]
            and isinstance(proof.get("inputs"), dict)
            and rel.lower() in proof["inputs"]
            and proof.get("context") == context(repo)
            and "expected" in proof
            and "evidence" in proof
            and "names" in proof
            and all(inputs.get(p) == h for p, h in proof["inputs"].items())
        ):
            save(repo, rel, proof)


def cached(repo, tree, rel, spec, graph, signature):
    receipt = read(path_for(repo, rel))
    if (
        not receipt
        or spec["missing"]
        or receipt["context"] != signature
        or receipt["cls"] != spec["cls"]
        or receipt["expected"] != spec["expected"]
        or names(graph, receipt["inputs"]) != receipt["names"]
        or not all(e in receipt["evidence"] for e in map(list, spec["evidence"]))
    ):
        return False
    try:
        if all(
            vm_checks.file_hash(vm_checks.input_path(tree, p)) == h
            for p, h in receipt["inputs"].items()
        ):
            return receipt
        return None
    except vm_checks.TRACE_ERRORS:
        return False
