"""Use the existing batch transport for a private, disposable verification tree."""

import json
from pathlib import Path
import subprocess
import tempfile
import uuid
import zipfile

from cloud import batch, remote
import unit_proofs
import vm_checks
from drive_config import vm_target


def remote_checks(tree, specs, workers, instance):
    zone, name = vm_target(instance)
    try:
        state = subprocess.run(
            [
                remote.GCLOUD,
                "compute",
                "instances",
                "describe",
                name,
                "--zone",
                zone,
                "--format=value(status)",
                "--quiet",
            ],
            capture_output=True,
            timeout=20,
            text=True,
            check=False,
        )
    except (OSError, subprocess.TimeoutExpired):
        return None
    if state.returncode or state.stdout.strip() != "RUNNING":
        return None
    transport = batch.Transport(instance)
    target = "C:/dao/batch/verify-" + uuid.uuid4().hex
    with tempfile.TemporaryDirectory(dir=tree.parent) as tmp:
        archive = Path(tmp) / "inputs.zip"
        with zipfile.ZipFile(archive, "w", zipfile.ZIP_DEFLATED, compresslevel=1) as z:
            for p in tree.rglob("*"):
                if p.is_file():
                    z.write(p, p.relative_to(tree).as_posix())
            z.writestr("units.json", json.dumps(specs))
        transport.ps("New-Item -ItemType Directory -Path '" + target + "' | Out-Null")
        try:
            transport.put(archive, target + "/inputs.zip")
            script = (
                "Set-Location -LiteralPath '" + target + "'; "
                "$env:DAO_ADDRLIB='C:/dao/DAOAddressLibrary'; $env:DAO_EXE='C:/dao/game/DAOrigins.exe'; "
                "$env:CHAIN_CACHE='C:/dao/paragon-chain'; "
                "$python='C:/Program Files/Python311/python.exe'; "
                "& $python -m zipfile -e inputs.zip .; if ($LASTEXITCODE) {exit $LASTEXITCODE}; "
                "& $python tools/batch_verify.py --worker --workers "
                + str(int(workers))
                + "; exit $LASTEXITCODE"
            )
            transport.ps(script, timeout=7200)
            output = Path(tmp) / "results.json"
            transport.get(target + "/results.json", output)
            returned = json.loads(output.read_bytes())
            if returned["context"] != unit_proofs.context(tree):
                return None  # Different checker, game, compiler or flags: use the local worker.
            result = returned["units"]
            if set(result) != set(specs) or any(
                not isinstance(r, dict)
                or "error" not in r
                or not isinstance(r.get("inputs"), dict)
                for r in result.values()
            ):
                raise ValueError("incomplete VM batch verification")
            for rel, unit in result.items():
                if not unit.get("complete") or rel.lower() not in unit["inputs"]:
                    return None
                try:
                    if any(
                        vm_checks.file_hash(vm_checks.input_path(tree, p)) != h
                        for p, h in unit["inputs"].items()
                    ):
                        return None
                except vm_checks.TRACE_ERRORS:
                    return None
            return result
        finally:
            transport.ps(
                "$p=(Resolve-Path -LiteralPath '" + target + "').Path; "
                "if ($p -eq '"
                + target.replace("/", chr(92))
                + "') {Remove-Item -LiteralPath $p -Recurse -Force}"
            )
