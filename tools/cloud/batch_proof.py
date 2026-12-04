"""Coordinator-only fault injection using a VM export and disposable filing directories."""

import argparse
import base64
import os
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile
import time
import uuid

import batch


# The VM creates two isolated snapshots of one of its own MATCH rows. Its live source and journal stay intact.
MAKE_FIXTURES = r"""
import json, os, zipfile
from pathlib import Path
root = Path(folder)
with zipfile.ZipFile(root/'results.zip') as src:
    waves = json.loads(src.read('results.json'))
    wave = next(w for w in waves if w['id']==key)
    end, row = next((end,r) for end,r in wave['rows'] if r['result']=='match')
    addr = row['address']
    name = key+'/match/'+addr+'.cpp'
    code = src.read(name)
    info = [dict(id=key,start=0,rows=[[end,row]],done=[addr])]
    for suffix in ('good','bad'):
        with zipfile.ZipFile(root/(tag+'-'+suffix+'.zip'),'w') as z:
            z.writestr('results.json',json.dumps(info))
            z.writestr(name,code if suffix=='good' else code+b'\n#error intentional_VM_verification_test\n')
            if suffix=='good':
                z.writestr('proof-padding',bytes(1024*1024))
print(addr)
"""


class Snapshot(batch.Transport):
    def __init__(self, instance, filename, interrupt=False):
        super().__init__(instance)
        self.filename, self.interrupt = filename, interrupt

    def host(self, op, key=""):
        assert op == "export"

    def put(self, src, target):
        assert target == batch.VM_DIR + "request.json"

    def get(self, source, dest, **kwargs):
        if source != batch.VM_DIR + "results.zip":
            return super().get(source, dest, **kwargs)
        if not self.interrupt:
            return super().get(self.filename, dest)
        cmd = [
            *batch.remote.ssh_base("scp", self.instance),
            "-l",
            "256",
            batch.remote.user_host() + ":" + self.filename,
            str(dest),
        ]
        with subprocess.Popen(
            cmd,
            stdin=subprocess.DEVNULL,
            stdout=subprocess.DEVNULL,
            stderr=subprocess.DEVNULL,
        ) as scp:
            try:
                deadline = time.monotonic() + 120
                while time.monotonic() < deadline and scp.poll() is None:
                    if dest.exists() and 0 < dest.stat().st_size < 1024 * 1024:
                        print(
                            "Interrupted SCP after %d bytes" % dest.stat().st_size,
                            flush=True,
                        )
                        scp.kill()
                        scp.wait()
                        os._exit(71)
                    time.sleep(0.03)
                raise RuntimeError("could not observe a partial SCP")
            finally:
                if scp.poll() is None:
                    scp.kill()


def proof(instance, key):
    repo = batch.daodb.REPO
    transport = batch.Transport(instance)
    c = batch.Coordinator(repo, transport)
    key = batch.protocol.batch_id(key)
    manifest = batch.read(c.plans / (key + ".json"))
    if not manifest or manifest["host"] != instance:
        raise ValueError("select a published batch for this VM")
    tag = "proof-" + uuid.uuid4().hex
    with tempfile.TemporaryDirectory(dir=repo / "scratch") as tmp:
        root = Path(tmp)
        request = batch.read(c.vm / "cursors.json", {})
        request.pop(key, None)
        batch.write(root / "request.json", request)
        with batch.protocol.exclusive(c.vm / "transfer.lock"):
            transport.put(root / "request.json", batch.VM_DIR + "request.json")
            transport.host("export")
            script = (
                "folder="
                + repr(batch.VM_DIR)
                + "\nkey="
                + repr(key)
                + "\ntag="
                + repr(tag)
                + "\n"
                + MAKE_FIXTURES
            )
            payload = base64.b64encode(script.encode()).decode()
            addr = batch.protocol.address(
                transport.ps(
                    r"""& 'C:\Program Files\Python311\python.exe' -c "import base64;exec(base64.b64decode('"""
                    + payload
                    + """')))"
if ($LASTEXITCODE) { throw 'The batch needs a completed VM match' }"""
                )
            )
        try:
            for variant in ("good", "bad"):
                work = root / variant
                (work / "tools").mkdir(parents=True)
                for name in ("daocheck", "daodb", "coff"):
                    shutil.copyfile(
                        repo / "tools" / (name + ".py"), work / "tools" / (name + ".py")
                    )
                shutil.copytree(repo / "include", work / "include")
                source = batch.VM_DIR + tag + "-" + variant + ".zip"
                shadow = batch.Coordinator(work, Snapshot(instance, source))
                batch.write(
                    shadow.plans / (key + ".json"),
                    dict(id=key, host=instance, addresses=[addr]),
                )
                (shadow.build / "claims").mkdir()
                (shadow.build / "claims" / addr).write_text(shadow.label(key))
                if (repo / "build/symbols.json").exists():
                    shutil.copyfile(
                        repo / "build/symbols.json", shadow.build / "symbols.json"
                    )
                known = repo / "build/cloud/known_hosts"
                (shadow.build / "cloud").mkdir(exist_ok=True)
                shutil.copyfile(known, shadow.build / "cloud/known_hosts")
                batch.daodb.REPO = work
                if variant == "good":
                    killed = subprocess.run(
                        [
                            sys.executable,
                            str(Path(__file__).resolve()),
                            "--child",
                            str(work),
                            "--instance",
                            instance,
                            "--snapshot",
                            source,
                        ],
                        check=False,
                    )
                    if (
                        killed.returncode != 71
                        or (shadow.build / "attempts.jsonl").exists()
                    ):
                        raise RuntimeError(
                            "collector interruption did not precede filing"
                        )
                if shadow.collect() != 1 or shadow.collect() != 0:
                    raise RuntimeError("unexpected replay result")
                rows = batch.drive.read_jsonl(shadow.build / "attempts.jsonl")
                if variant == "good":
                    if (
                        len(rows) != 1
                        or rows[0]["result"] != "match"
                        or shadow.owned(addr, key)
                    ):
                        raise RuntimeError("could not recover VM MATCH exactly once")
                elif (
                    rows
                    or not (shadow.vm / "rejected" / key / (addr + ".cpp")).exists()
                    or "failed local re-check"
                    not in (shadow.vm / "alarms.log").read_text()
                ):
                    raise RuntimeError("bad MATCH escaped verification")
            print(
                "PASS: interrupted real SCP recovered exactly once; forced VM MATCH rejected and alarmed",
                addr,
            )
        finally:
            batch.daodb.REPO = repo
            transport.ps(
                "Remove-Item -ErrorAction SilentlyContinue -LiteralPath '%s%s-good.zip','%s%s-bad.zip'"
                % (batch.VM_DIR, tag, batch.VM_DIR, tag)
            )


if __name__ == "__main__":
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("--instance", default=batch.remote.VM)
    p.add_argument("--batch")
    p.add_argument("--child", help=argparse.SUPPRESS)
    p.add_argument("--snapshot", help=argparse.SUPPRESS)
    a = p.parse_args()
    batch.contain_worker()
    if a.child:
        batch.daodb.REPO = Path(a.child)
        batch.Coordinator(
            Path(a.child), Snapshot(a.instance, a.snapshot, interrupt=True)
        ).collect()
    elif a.batch:
        proof(a.instance, a.batch)
    else:
        p.error("--batch is required")
