"""Coordinator acceptance run: five blind controls or ten exclusive open claims, all through the VM backend."""

import argparse
import json
import subprocess
import sys
import tempfile
import time
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import daodb
import drive
import jsonlog
import next as picker
from cloud import vmjob

CONTROLS = ("0x00451990", "0x004519D0", "0x004010C0", "0x00482290", "0x00413220")


def baseline(addr, budget, effort, blind, timeout):
    root = daodb.REPO / "scratch/vm-baselines"
    root.mkdir(parents=True, exist_ok=True)
    folder = Path(tempfile.mkdtemp(dir=root))
    args = [
        sys.executable,
        "tools/apiworker.py",
        addr,
        "--provider",
        "openai",
        "--model",
        "terra",
        "--budget",
        str(budget),
        "--effort",
        effort,
        "--scratch-output",
        str(folder / "trial"),
        "--json",
    ]
    if not blind:
        prior = folder / "extra.md"
        prior.write_text(vmjob.context(daodb.REPO, addr), encoding="utf-8")
        args += ["--job-context", str(prior)]
    start = time.perf_counter()
    p = subprocess.run(
        args, cwd=daodb.REPO, capture_output=True, timeout=timeout, check=False
    )
    if p.returncode not in (0, 1):
        raise RuntimeError("local API baseline failed")
    row = json.loads(p.stdout)
    return dict(
        local_seconds=round(time.perf_counter() - start, 3),
        local_cost_usd=row["cost_usd"],
        local_result=row["finished"] or "no-result",
    )


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("group", choices=["matched", "open"])
    ap.add_argument(
        "--compare-local",
        action="store_true",
        help="also buy a scratch-only local API run per address",
    )
    a = ap.parse_args()
    p = drive.Pipeline(
        drive.parser().parse_args(
            [
                "--tiers",
                "luna|flash,terra@vm,sol|neon,astra",
                "--start-layer",
                "1",
                "--haiku-max",
                "0",
                "--commit-every",
                "0",
            ]
        )
    )
    matched = a.group == "matched"
    output = (
        daodb.REPO / "build/out" / ("vm-trial-%s-%d.jsonl" % (a.group, time.time_ns()))
    )
    print("Per-function results ->", output.relative_to(daodb.REPO), flush=True)
    p.vm.prepare()
    rows = (
        []
        if matched
        else sorted(
            r
            for r in picker.candidates(8, 4000)
            if not (drive.TRIAGE / ("0x%08X.json" % r[1])).exists()
        )
    )
    seen = set()
    try:
        for i in range(5 if matched else 10):
            if matched:
                addr = CONTROLS[i]
                if not any((daodb.REPO / "src").glob("*/%s_*.cpp" % addr)):
                    raise RuntimeError("control is no longer filed: " + addr)
            else:
                addr = picker.claim(
                    (
                        r
                        for r in rows
                        if r[1] not in seen
                        and not any((daodb.REPO / "src").glob("*/0x%08X_*.cpp" % r[1]))
                    ),
                    "vm-acceptance",
                )
                if not addr:
                    raise RuntimeError("no open claim available")
            filed = False
            try:
                n = int(addr, 16)
                seen.add(n)
                size = daodb.extent(n) or 0
                name = daodb.table()[n].get("name") or ("FUN_%08X" % n)
                budget = 40 if size > 200 else 25
                comparison = (
                    baseline(addr, budget, "medium", matched, 1200)
                    if a.compare_local
                    else {}
                )
                if matched:
                    row = vmjob.run(
                        p.vm,
                        addr,
                        p.vm_models["terra@vm"],
                        "medium",
                        budget,
                        1200,
                        trial=True,
                    )
                else:
                    p.meta[n] = dict(
                        layer=1, kind="decompile", effort="medium", budget=budget
                    )
                    row = p.run(addr, name, size, 1)
                    filed = (
                        row is not None
                    )  # after() handled the claim, including infrastructure retries
                row.update(address=addr, **comparison)
                if comparison:
                    row["vm_minus_local_seconds"] = round(
                        row["seconds"] - row["local_seconds"], 3
                    )
                jsonlog.append(output, json.dumps(row))
                print(
                    json.dumps(
                        {
                            k: v
                            for k, v in row.items()
                            if k
                            in (
                                "address",
                                "result",
                                "seconds",
                                "worker_seconds",
                                "overhead_seconds",
                                "cost_usd",
                                "local_seconds",
                                "local_cost_usd",
                                "local_result",
                                "vm_minus_local_seconds",
                            )
                        }
                    ),
                    flush=True,
                )
                if row["result"] == "error":
                    raise RuntimeError(row["report"])
            finally:
                if not matched and not filed:
                    claim = drive.CLAIMS / addr
                    if claim.exists() and claim.read_text() == "vm-acceptance":
                        claim.unlink(missing_ok=True)
    finally:
        p.vm.close()


if __name__ == "__main__":
    main()
