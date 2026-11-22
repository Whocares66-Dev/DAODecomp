"""Windows end of the coordinator's IAP pipe. Runs one scratch-only subprocess per request."""
import base64
import hashlib
import json
import os
import re
import shutil
import subprocess
import sys
import tempfile
import threading
import time
import uuid
import zipfile
import zlib
from concurrent.futures import ThreadPoolExecutor, wait
from pathlib import Path

REPO = Path(r'C:\dao\DAODecomp')
STATE = REPO / 'build/out/vm-worker'
ROOTS = {
    'tables': Path(r'C:\dao\DAOAddressLibrary\data'),
    'exports': Path(r'C:\dao\DAOAddressLibrary\build\for-decomp'),
    'facts': Path(r'C:\dao\paragon-chain\facts'),
    'vtables': Path(r'C:\dao\paragon-chain\vtables'),
}
PACKET_FILES = ('build/symbols.json', 'build/out/hierarchy.json',
                'dev/proven-layouts.tsv', 'dev/member-type-decisions.tsv', 'dev/proven-definitions.tsv',
                'build/consolidate/log.jsonl', 'build/consolidate/agents.jsonl',
                'build/consolidate/*/classcheck.json')


def git(repo, *args):
    """git in repo; a failure raises with git's own message, so the coordinator sees why."""
    r = subprocess.run(['git', '-C', str(repo), *args], capture_output=True, timeout=300)
    if r.returncode:
        raise RuntimeError('git %s: %s' % (args[0], r.stderr.decode('utf-8', 'replace').strip()[-160:]))
    return r.stdout.decode('utf-8').strip()


def inputs(roots, repo):
    for prefix, root in roots.items():
        if not root.is_dir():
            raise ValueError('missing input directory ' + prefix)
        for path in root.rglob('*'):
            if path.is_file():
                yield prefix + '/' + path.relative_to(root).as_posix(), path
    for pattern in PACKET_FILES:
        for path in repo.glob(pattern):
            yield 'packet/' + path.relative_to(repo).as_posix(), path


def digest(path):
    with path.open('rb') as f:
        return hashlib.file_digest(f, 'sha256').hexdigest()


def atomic(path, data):
    path.parent.mkdir(parents=True, exist_ok=True)
    tmp = path.with_name(path.name + '.' + uuid.uuid4().hex + '.tmp')
    try:
        tmp.write_bytes(data)
        os.replace(tmp, path)
    finally:
        tmp.unlink(missing_ok=True)


def inventory(roots, repo, cache):
    try:
        old = json.loads(cache.read_bytes())
    except (OSError, ValueError):
        old = {}
    rows = {}
    for name, path in inputs(roots, repo):
        st = path.stat()
        stamp = [st.st_size, st.st_mtime_ns]
        prev = old.get(name)
        rows[name] = prev if prev and prev[:2] == stamp else [*stamp, digest(path)]
    atomic(cache, json.dumps(rows).encode())
    return {name: row[2] for name, row in rows.items()}


def safe_path(root, rel):
    path = (root / rel).resolve()
    if root.resolve() not in path.parents or any(s in rel for s in (':', '\\', '..')):
        raise ValueError('invalid sync path')
    return path


def source_path(repo, rel):
    # The uncommitted worker and the same source/headers used by packet.py before the next pipeline commit.
    if rel not in ('AGENTS.md', 'CLAUDE.md') and not (
        rel.partition('/')[0] in ('tools', 'src', 'include', 'docs') and
        Path(rel).suffix.lower() in ('.py', '.ps1', '.cpp', '.h', '.hpp', '.md')):
        raise ValueError('invalid source overlay')
    return safe_path(repo, rel)


def input_path(name, roots, repo):
    prefix, rel = name.split('/', 1)
    if prefix == 'packet':
        if not any(Path(rel).match(pat) for pat in PACKET_FILES):
            raise ValueError('invalid packet input')
        return safe_path(repo, rel)
    return safe_path(roots[prefix], rel)


def snapshot():
    if git(REPO, 'branch', '--show-current') != 'master':
        raise ValueError('VM checkout is not master')
    git(REPO, 'check-ignore', '-q', '.env')
    git(REPO, 'check-ignore', '-q', 'build/out/vm-worker/.env')
    files = inventory(ROOTS, REPO, STATE / 'hashes.json')
    packed = base64.b64encode(zlib.compress(json.dumps(files).encode())).decode()
    return dict(head=git(REPO, 'rev-parse', 'HEAD'), files=packed)


def apply(upload, head):
    # Only our explicitly journalled working-tree overlay is removed before a fast-forward.
    # If an update is interrupted, the next sync surveys actual input files and replays the journal.
    journal = STATE / 'overlay.json'
    old = json.loads(journal.read_bytes()) if journal.exists() else []
    with zipfile.ZipFile(upload) as z:
        plan = json.loads(z.read('plan.json'))
        if git(REPO, 'rev-parse', 'HEAD') != plan['base']:
            raise ValueError('VM head changed during sync')
        if 'master.bundle' in z.namelist():
            bundle = STATE / 'master.bundle'
            with z.open('master.bundle') as source, bundle.open('wb') as dest:
                shutil.copyfileobj(source, dest)
            git(REPO, 'fetch', '--no-tags', str(bundle), 'refs/heads/master')
            if git(REPO, 'rev-parse', 'FETCH_HEAD') != head:
                raise ValueError('bundle target changed')
        tracked = set(git(REPO, 'ls-files', '-z').split('\0'))
        restore = []
        for rel in old:
            path = source_path(REPO, rel)
            if rel in tracked:
                restore.append(rel)
            else:
                path.unlink(missing_ok=True)
        for i in range(0, len(restore), 50):
            git(REPO, 'restore', '--worktree', '--', *restore[i:i + 50])
        if plan['base'] != head:
            git(REPO, 'merge', '--ff-only', head)
        if git(REPO, 'rev-parse', 'HEAD') != head:
            raise ValueError('VM did not reach master')
        git(REPO, 'check-ignore', '-q', '.env')
        atomic(journal, json.dumps(plan['overlay']).encode())
        for rel in plan['overlay']:
            path = source_path(REPO, rel)
            if 'overlay/' + rel in z.NameToInfo:
                atomic(path, z.read('overlay/' + rel))
            else:
                path.unlink(missing_ok=True)
        if any(name.startswith('vtables/') for name in (*plan['put'], *plan['remove'])):
            (REPO / 'build/out/slot_names.json').unlink(missing_ok=True)
        for name in plan['remove']:
            input_path(name, ROOTS, REPO).unlink(missing_ok=True)
        for name, sha in plan['put'].items():
            data = z.read('inputs/' + name)
            if hashlib.sha256(data).hexdigest() != sha:
                raise ValueError('input changed during transfer')
            atomic(input_path(name, ROOTS, REPO), data)
    os.replace(STATE / '.env', REPO / '.env')
    return dict(head=head, changed=len(plan['put']), removed=len(plan['remove']))


def job(req):
    addr = req['address']
    if not re.fullmatch(r'0x[0-9A-F]{8}', addr):
        raise ValueError('invalid function address')
    # A fresh directory for each invocation also isolates late completions after a connection loss.
    parent = REPO / 'scratch/vm-worker'
    parent.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(dir=parent) as tmp:
        trial = Path(tmp) / 'trial'
        args = [sys.executable, 'tools/apiworker.py', addr, '--provider', 'openai', '--model', req['model'],
                '--budget', str(req['budget']), '--scratch-output', str(trial), '--json']
        if req.get('effort'):
            args += ['--effort', req['effort']]
        if req.get('context') is not None:
            prior = Path(tmp) / 'prior.md'
            prior.write_text(req['context'], encoding='utf-8')
            args += ['--job-context', str(prior)]
        start = time.perf_counter()
        proc = subprocess.run(args, cwd=REPO, capture_output=True, timeout=req['timeout'])
        # Never forward arbitrary stderr, SDK exceptions, or incomplete model output to the coordinator.
        if proc.returncode not in (0, 1):
            raise RuntimeError('apiworker startup failed')
        r = json.loads(proc.stdout)
        limits = re.findall(rb'^rate limited: openai usage limit: HTTP 429, wait [0-9.e+-]+ s\s*$',
                            proc.stderr, re.M)
        if limits:
            r['rate_limit'] = limits[-1].strip().decode('ascii')
        r['worker_seconds'] = round(time.perf_counter() - start, 3)
        if not r.get('finished'):
            msg = r.get('result_text', '')
            r['result_text'] = msg if re.fullmatch(
                r'rate limited: openai usage limit: (credits are depleted|HTTP 429(, wait [\d.e+-]+ s)?)', msg) else 'apiworker ended without RESULT'
            return r
        if proc.returncode:
            raise RuntimeError('apiworker exit disagrees with RESULT')
        r['candidate'] = (trial / 'candidate.cpp').read_text(encoding='utf-8')
        best = trial / 'best.cpp'
        if best.exists() and r['finished'] == 'giveup':
            r['best'] = best.read_text(encoding='utf-8')
        return r


def serve():
    import msvcrt
    STATE.mkdir(parents=True, exist_ok=True)
    # One dispatcher owns this VM. A second coordinator cannot change inputs under an active job.
    with (STATE / 'dispatcher.lock').open('a+b') as lock, ThreadPoolExecutor(max_workers=128) as pool:
        msvcrt.locking(lock.fileno(), msvcrt.LK_NBLCK, 1)
        output = threading.Lock()
        running = []
        ready = False

        def answer(rid, func, *args):
            try:
                reply = dict(value=func(*args))
            except Exception as exc:
                detail = str(exc) if isinstance(exc, (ValueError, RuntimeError)) else type(exc).__name__
                reply = dict(error=detail[:160])
            with output:
                print(json.dumps(dict(reply, id=rid)), flush=True)
            return 'error' not in reply

        for line in sys.stdin:
            # over SSH the first line can carry a byte-order mark or arrive blank: skip those; log, never crash on, the rest
            line = line.lstrip('﻿').strip()
            if not line:
                continue
            try:
                req = json.loads(line)
            except ValueError:
                print('worker_host: not a request: %r' % line[:80], file=sys.stderr, flush=True)
                continue
            op, rid = req['op'], req['id']
            if op == 'job' and ready:
                running = [f for f in running if not f.done()]
                running.append(pool.submit(answer, rid, job, req))
            elif op == 'ping':
                answer(rid, lambda: 'pong')
            elif op in ('snapshot', 'apply'):
                wait(running)
                running.clear()
                ready = False
                if op == 'snapshot':
                    answer(rid, snapshot)
                else:
                    archive = STATE / 'update.zip'
                    try:
                        ready = answer(rid, apply, archive, req['head'])
                    finally:
                        archive.unlink(missing_ok=True)
                        (STATE / '.env').unlink(missing_ok=True)
            else:
                with output:
                    print(json.dumps(dict(id=rid, error='sync required')), flush=True)


if __name__ == '__main__':
    serve()
