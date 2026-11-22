"""Coordinator transport. Only this module invokes gcloud. Run 'python tools/cloud/remote.py sync' by hand."""
import argparse
import atexit
import base64
import json
import os
import queue
import shutil
import subprocess
import sys
import tempfile
import threading
import time
import uuid
import zipfile
import zlib
from concurrent.futures import Future
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from cloud import worker_host as host
import daodb

CLOUD = Path(__file__).resolve().parent
GCLOUD = shutil.which('gcloud.cmd') or r'C:\Program Files (x86)\Google\Cloud SDK\google-cloud-sdk\bin\gcloud.cmd'
VM = 'dao-worker-1'
IAP = ['--zone=us-central1-a', '--tunnel-through-iap', '--quiet']
UPLOAD = 'C:/dao/DAODecomp/build/out/vm-worker/'


class RemoteError(RuntimeError):
    pass


TUNNEL_PORT = 2222
_tunnel = None


def tunnel():
    """One IAP tunnel to the VM's port 22 on localhost, started once and restarted if it has died. OpenSSH goes
    through it: gcloud.cmd/plink do not carry a long-lived stdin (2026-11-21)."""
    global _tunnel
    import socket
    global TUNNEL_PORT
    if _tunnel is not None and _tunnel.poll() is None:
        return TUNNEL_PORT
    # gcloud tests the connection when the tunnel starts and exits if the VM's SSH is not answering yet (a VM that
    # has just booted): start it again for up to 5 minutes
    deadline = time.time() + 300
    while True:
        # a free port each time: a stale tunnel on a fixed port made new ones exit and copies hit the dead one
        with socket.socket() as probe:
            probe.bind(('localhost', 0))
            TUNNEL_PORT = probe.getsockname()[1]
        _tunnel = subprocess.Popen([GCLOUD, 'compute', 'start-iap-tunnel', VM, '22',
                                    '--local-host-port=localhost:%d' % TUNNEL_PORT, '--zone=us-central1-a'],
                                   stdin=subprocess.DEVNULL, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL,
                                   creationflags=getattr(subprocess, 'CREATE_NO_WINDOW', 0))
        proc = _tunnel
        atexit.register(lambda: proc.poll() is None and proc.kill())
        for _ in range(60):
            if proc.poll() is not None:
                break
            try:
                socket.create_connection(('localhost', TUNNEL_PORT), timeout=2).close()
                return TUNNEL_PORT
            except OSError:
                time.sleep(1)
        else:
            proc.kill()
        if time.time() > deadline:
            raise RemoteError('IAP tunnel did not open')
        time.sleep(15)


def ssh_base(tool):
    """OpenSSH ssh/scp options for the tunnel: the gcloud key, a known_hosts file under build/, never a prompt."""
    key = os.path.join(os.path.expanduser('~'), '.ssh', 'google_compute_engine')
    known = str(daodb.REPO / 'build' / 'cloud' / 'known_hosts')
    os.makedirs(os.path.dirname(known), exist_ok=True)
    port = ['-P' if tool == 'scp' else '-p', str(tunnel())]
    return [tool, *port, '-i', key, '-o', 'StrictHostKeyChecking=accept-new', '-o', 'UserKnownHostsFile=' + known,
            '-o', 'BatchMode=yes', '-o', 'ServerAliveInterval=30', '-o', 'ConnectTimeout=20']


def user_host():
    return os.environ.get('USERNAME', 'dao') + '@localhost'


def scp(files, dest):
    cmd = [*ssh_base('scp'), *(Path(os.path.relpath(f, daodb.REPO)).as_posix() for f in files), user_host() + ':' + dest]  # OpenSSH scp rejects backslashes
    # Never forward the output. The only credential transfer is an scp of a filtered .env file.
    # a VM that has just started takes a minute or two before its SSH server answers: retry for up to 5 minutes
    for attempt in range(11):
        # a first connection through a tunnel that has only just opened can stall: time it out and retry
        try:
            r = subprocess.run(cmd, cwd=daodb.REPO, stdin=subprocess.DEVNULL, capture_output=True,
                               timeout=600 if attempt else 90)
            if not r.returncode:
                return
            last = r.stderr.decode('utf-8', 'replace').strip().splitlines()[-1:] or ['exit %d' % r.returncode]
        except subprocess.TimeoutExpired:
            last = ['timed out']
        print('scp attempt %d failed: %s' % (attempt + 1, last[0][:200]), file=sys.stderr, flush=True)
        time.sleep(30)
    raise RemoteError('scp failed for ' + dest)


class Pipe:
    """Multiplex ID-tagged JSON requests on one SSH connection. EOF fails every outstanding request."""
    def __init__(self, proc):
        self.proc = proc
        self.lock = threading.Lock()
        self.outgoing = queue.Queue()
        self.pending = {}
        self.dead = False
        threading.Thread(target=self.write, daemon=True).start()
        threading.Thread(target=self.read, daemon=True).start()

    def write(self):
        try:
            for line in iter(self.outgoing.get, None):
                if self.dead:
                    break
                self.proc.stdin.write(line)
                self.proc.stdin.flush()
        except (ValueError, OSError):
            self.fail()
        finally:
            try:
                self.proc.stdin.close()
            except OSError:
                pass

    def fail(self):
        with self.lock:
            self.dead = True
            for f in self.pending.values():
                f.set_exception(RemoteError('IAP dispatcher disconnected'))
            self.pending.clear()

    def read(self):
        try:
            for line in self.proc.stdout:
                r = json.loads(line)
                value = r.get('value')
                if 'value' not in r and 'error' not in r:
                    raise ValueError('malformed dispatcher message')
                with self.lock:
                    f = self.pending.pop(r['id'], None)
                if f:
                    if 'error' in r:
                        f.set_exception(RemoteError('VM: ' + r['error']))
                    else:
                        f.set_result(value)
        except (OSError, ValueError, KeyError, TypeError, AttributeError):
            pass
        finally:
            self.fail()
            self.outgoing.put(None)

    def send(self, op, **data):
        rid = uuid.uuid4().hex
        with self.lock:
            if self.dead:
                raise RemoteError('IAP dispatcher disconnected')
            f = self.pending[rid] = Future()
            self.outgoing.put(json.dumps(dict(data, id=rid, op=op)) + '\n')
        return f

    def close(self):
        self.fail()
        self.outgoing.put(None)
        try:
            self.proc.wait(timeout=5)
        except subprocess.TimeoutExpired:
            self.proc.kill()


def connect():
    scp([CLOUD / 'dispatch.ps1', CLOUD / 'worker_host.py'], './')
    command = 'powershell -NoProfile -ExecutionPolicy Bypass -File dispatch.ps1'
    start = time.perf_counter()
    proc = subprocess.Popen([*ssh_base('ssh'), '-T', user_host(), command], cwd=daodb.REPO, stdin=subprocess.PIPE,
                            stdout=subprocess.PIPE, stderr=subprocess.DEVNULL, text=True, encoding='ascii', bufsize=1)
    pipe = Pipe(proc)
    try:
        pipe.send('ping').result(timeout=90)
    except Exception:
        pipe.close()
        raise
    pipe.ssh_start_seconds = round(time.perf_counter() - start, 3)
    return pipe


def overlay(repo, head):
    roots = ['tools', 'src', 'include', 'docs', 'AGENTS.md', 'CLAUDE.md']
    files = set()
    for args in (['diff', '--name-only', '--no-renames', '-z', head],
                 ['ls-files', '-z', '--others', '--exclude-standard']):
        for rel in host.git(repo, *args, '--', *roots).split('\0'):
            if rel:
                try:
                    host.source_path(repo, rel)
                except ValueError:
                    continue
                files.add(rel)
    return sorted(files)


def make_update(path, repo, roots, remote, cache):
    base = remote['head']
    head = host.git(repo, 'rev-parse', 'refs/heads/master')
    if host.git(repo, 'ls-tree', head, '--', '.env'):
        raise RemoteError('master tracks .env')
    host.git(repo, 'merge-base', '--is-ancestor', base, head)
    files = host.inventory(roots, repo, cache)
    old = json.loads(zlib.decompress(base64.b64decode(remote['files'])))
    put = {k: v for k, v in files.items() if v != old.get(k)}
    plan = dict(base=base, put=put, remove=sorted(old.keys() - files.keys()), overlay=overlay(repo, head))
    with zipfile.ZipFile(path, 'w', zipfile.ZIP_DEFLATED, compresslevel=1) as z:
        if head != base:
            bundle = path.with_suffix('.bundle')
            # bundle exactly the recorded head, not whatever master is by now (the pipeline commits while syncing)
            host.git(repo, 'update-ref', 'refs/dao/vm-sync', head)
            host.git(repo, 'bundle', 'create', str(bundle), 'refs/dao/vm-sync', '^' + base)
            z.write(bundle, 'master.bundle', compress_type=zipfile.ZIP_STORED)
        for name in put:
            z.write(host.input_path(name, roots, repo), 'inputs/' + name)
        for rel in plan['overlay']:
            p = host.source_path(repo, rel)
            if p.exists():
                z.write(p, 'overlay/' + rel)
        z.writestr('plan.json', json.dumps(plan))
    return head


def sync(pipe):
    from drive import dotenv
    repo = daodb.REPO
    host.git(repo, 'check-ignore', '-q', '.env')
    key = dotenv(repo / '.env').get('OPENAI_API_KEY')
    if not key or any(c in key for c in '\n\r\0'):
        raise RemoteError('missing or invalid OPENAI_API_KEY in ignored .env')
    work = repo / 'build/out/vm-worker'
    work.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(dir=work) as d:
        archive = Path(d) / 'update.zip'
        remote = pipe.send('snapshot').result(timeout=3600)
        roots = dict(tables=daodb.ADDRLIB / 'data', exports=daodb.ADDRLIB / 'build/for-decomp',
                     facts=daodb.FACTS, vtables=daodb.VTABLES)
        head = make_update(archive, repo, roots, remote, work / 'hashes.json')
        scp([archive], UPLOAD + 'update.zip')
        secret = Path(d) / '.env'
        secret.write_text('OPENAI_API_KEY=' + key + '\n', encoding='utf-8')
        scp([secret], UPLOAD + '.env')
        return pipe.send('apply', head=head).result(timeout=1200)


class Remote:
    def __init__(self):
        self.lock = threading.Lock()
        self.pipe = None
        self.synced = 0
        self.metrics = {}
        atexit.register(self.close)

    def close(self):
        if self.pipe:
            self.pipe.close()
            self.pipe = None

    def prepare(self, force=False):
        """Called under lock before dispatch. Submit no jobs until both sync and key installation succeed."""
        if self.pipe is None or self.pipe.dead:
            self.close()
            self.synced = 0
            start = time.perf_counter()
            self.pipe = connect()
            self.metrics['ssh_start_seconds'] = self.pipe.ssh_start_seconds
            self.metrics['connect_seconds'] = round(time.perf_counter() - start, 3)
        head = host.git(daodb.REPO, 'rev-parse', 'refs/heads/master')
        # a sync waits for the VM's running jobs, and the pipeline commits every 50 matches: take a moved master at
        # most every 15 minutes, and refresh every 30 regardless (results are re-checked here, so a slightly older
        # packet costs nothing but context)
        age = time.perf_counter() - self.synced
        if force or not self.synced or age >= 1800 or (head != self.metrics.get('head') and age >= 900):
            self.synced = 0
            start = time.perf_counter()
            try:
                self.metrics.update(sync(self.pipe))
            except Exception:
                self.close()
                raise
            self.metrics['sync_seconds'] = round(time.perf_counter() - start, 3)
            self.synced = time.perf_counter()
        return self.metrics

    def run(self, **job):
        with self.lock:
            self.prepare()
            pipe = self.pipe
            reply = pipe.send('job', **job)
        try:
            return reply.result(timeout=job['timeout'] + 60)
        except TimeoutError:
            with self.lock:
                if self.pipe is pipe:
                    self.close()
            raise RemoteError('VM job timed out') from None


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('command', choices=['sync', 'measure'])
    a = p.parse_args()
    r = Remote()
    try:
        metrics = dict(r.prepare())
        if a.command == 'measure':
            start = time.perf_counter()
            for _ in range(5):
                r.pipe.send('ping').result(timeout=60)
            metrics['warm_round_trip_seconds'] = round((time.perf_counter() - start) / 5, 3)
        print(json.dumps(metrics))
    finally:
        r.close()


if __name__ == '__main__':
    main()
