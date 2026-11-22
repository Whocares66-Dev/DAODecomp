"""Offline class and adoption run with real VC8 and filesystem batch transport."""
import json
import os
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile
import time
import unittest
from unittest.mock import patch

from test_batch import FolderTransport, wait_for
import batch
from batch import drive, daodb, protocol, read, write
import work_id

ROOT = Path.cwd()
TOOLS = Path(__file__).resolve().parents[1]
CLASSES = ('BuildVersion', 'AttackRecord', 'Animation::ControllerEntryVector')
A, B = '0x00451990', '0x004519D0'
CONTROL = {'tiers':'terra:api', 'min':1, 'parallel':4, 'max-parallel':4, 'ramp-start':4,
           'cap-start':4, 'idle-seconds':1, 'refill-seconds':2, 'sync-minutes':0, 'commit-every':0,
           'kind-budgets':{'class':3,'adopt':2}}
RUNNER = """
import json, subprocess, sys, time
from daodb import REPO
from source_jobs import assignment, paths, checker
def resolve_openai(m): return m
def openai_client(key): return None
def work(client, addr, name, size, model, budget, **kwargs):
    plan, _, command, prompt = assignment(REPO,addr,budget)
    state, folder = paths(REPO,addr)
    source = folder/plan['source']
    if addr.startswith('class:') and (REPO/'hold-classes').exists():
        until=time.monotonic()+75
        while not (REPO/'resume-classes').exists():
            if time.monotonic() > until: raise AssertionError('takeover gate timed out')
            time.sleep(.1)
    if addr.startswith('adopt:'):
        started = REPO/'build'/('started-'+state.name)
        started.touch()
        if (REPO/'wait-for-overlap').exists():
            until=time.monotonic()+30
            while len(list(started.parent.glob('started-adopt-*'))) < 2:
                if time.monotonic() > until: raise AssertionError('no overlapping adoption')
                time.sleep(.1)
        text = source.read_text().replace('struct BuildVersion {};','')
        if '0x004519D0' in addr:
            text += '\\n#error false VERIFIED fixture\\n'
        source.write_text(text)
    assert budget == (3 if addr.startswith('class:') else 2), budget
    result=subprocess.run([sys.executable,'tools/'+checker(plan),str(source),'--json'],capture_output=True)
    if result.returncode and '0x004519D0' not in addr:
        raise ValueError(result.stdout.decode(errors='replace')[-1800:])
    return dict(result_text='RESULT '+addr+' VERIFIED 1',checks=1,usage={},cost_usd=0,turns=1)
"""


def write_source(repo, rel, data):
    path = repo/rel
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_bytes(data)


def seed(repo):
    git = protocol.sync.git
    git(repo,'init','-b','master')
    (repo/'.gitignore').write_text('build/\n.env\nscratch/\n__pycache__/\n')
    shutil.copytree(TOOLS,repo/'tools',ignore=shutil.ignore_patterns('__pycache__'))
    for name in ('CONSOLIDATE.md','ADOPT.md'):
        write_source(repo,'docs/'+name,(TOOLS.parent/'docs'/name).read_bytes())
    (repo/'tools/apiworker.py').write_text(RUNNER)
    hierarchy = read(ROOT/'build/out/hierarchy.json')
    subset = {}
    # Force BuildVersion through the ordinary draft generator using its real layout/definition evidence.
    for filename in ('proven-layouts.tsv','proven-definitions.tsv','member-type-decisions.tsv'):
        path = ROOT/'dev'/filename
        if path.exists():
            with path.open('rb') as f:
                write_source(repo,'dev/'+filename,f.readline()+b''.join(line for line in f if b'BuildVersion' in line))
    for c in CLASSES:
        review = Path('build/consolidate',c.replace('::','__'))
        rep = read(ROOT/review/'classcheck.json')
        cpp = (ROOT/rep['source']).read_text()
        header = (ROOT/rep['header']).read_bytes()
        if c == 'AttackRecord':
            cpp = cpp.replace('// From','struct BuildVersion {};\n\n// From',1)
        original = header + b'\n' + cpp.split('\n',1)[1].encode()
        write_source(repo,rep['inputs'][0],original)
        subset[c] = dict(hierarchy[c],matched=[dict(hierarchy[c]['matched'][0],file=rep['inputs'][0])])
        write(repo/review/'classcheck.json', rep)
        if c != 'BuildVersion':
            write_source(repo,review/rep['source'],cpp.encode())
        write_source(repo,review/rep['header'],header)
    write(repo/'build/out/hierarchy.json',subset)
    if (ROOT/'build/symbols.json').exists():
        shutil.copyfile(ROOT/'build/symbols.json',repo/'build/symbols.json')
    for a in (A,B):
        p = next((ROOT/'src').glob('*/'+a+'_*.cpp'))
        write_source(repo,p.relative_to(ROOT),b'struct BuildVersion {};\n'+p.read_bytes())
    git(repo,'add','.')
    git(repo,'-c','user.name=Fixture','-c','user.email=fixture@invalid','commit','-qm','fixture inputs')
    return ['class:'+c for c in CLASSES] + ['adopt:src/Game/AttackRecord.cpp'] + [
        'adopt:'+next((repo/'src').glob('*/'+a+'_*.cpp')).relative_to(repo).as_posix() for a in (A,B)]


def command(repo, args, **kwargs):
    return subprocess.run([sys.executable,*args],cwd=repo,timeout=150,check=True,**kwargs)


def batch_round(repo, base, mode):
    """Invoked with the disposable coordinator's modules so checker caches and the Git index stay local."""
    transport = FolderTransport(base)
    vm = transport.vm
    c = batch.Coordinator(repo,transport)
    if not vm.repo.exists():
        protocol.sync.git(repo,'clone',str(repo),str(vm.repo))
    # Use the installed DB/exe for the offline wave. Transport still builds a real incremental update.
    roots = base/'transfer-inputs'
    for name in ('data','build/for-decomp','facts','vtables'):
        (roots/name).mkdir(parents=True, exist_ok=True)
    for path in protocol.sync.ROOTS.values():
        path.mkdir(parents=True,exist_ok=True)
    make_update = batch.remote.make_update
    transfer_roots = dict(tables=roots/'data',exports=roots/'build/for-decomp',facts=roots/'facts',vtables=roots/'vtables')
    def fixture_update(path, repo, _installed, snapshot, cache):
        return make_update(path,repo,transfer_roots,snapshot,cache)
    with patch.object(batch.remote,'make_update',fixture_update):
        count = c.send(10)
    assert count == 3, (count, list((repo/'build/triage').glob('*.json')))
    m = vm.manifests()[-1]
    vm.activate(m)
    wave = vm.waves/m['id']
    work = wave/'work'
    write(work/'build/control.json',dict(CONTROL,work=mode))
    command(work,['tools/drive.py','--batch-worker','--only',str(wave/'only.txt'),'--work',mode])
    assert vm.terminal(m) == set(m['addresses']), (vm.terminal(m), m)
    if mode == 'classes':
        assert all(not (work/'include'/name).exists() for name in ('BuildVersion.h','AttackRecord.h'))
    if mode == 'classes':
        # Corrupt the returned artifact after successful VM verification.
        job = 'class:Animation::ControllerEntryVector'
        folder = work/'build/work-packets'/work_id.filename(job)
        path = folder/'result'/read(folder/'plan.json')['source']
        assert path.exists(), list(drive.read_jsonl(work/'build/attempts.jsonl'))
        with path.open('ab') as f:
            f.write(b'\n#error damaged after remote check\n')
    vm.heartbeat()
    assert c.collect() == count
    assert c.collect() == 0
    assert not list((repo/'build/claims').iterdir())


class SourceTests(unittest.TestCase):
    def test_runner_context(self):
        import apiworker
        import source_jobs
        with tempfile.TemporaryDirectory(dir=ROOT/'scratch') as tmp:
            repo = Path(tmp)
            job = 'class:Animation::ControllerEntryVector'
            state, folder = source_jobs.paths(repo,job)
            source, header = 'src/Animation/ControllerEntryVector.cpp','include/Animation/ControllerEntryVector.h'
            write(state/'plan.json',dict(source=source,header=header,cls=job[6:]))
            write_source(repo,'docs/CONSOLIDATE.md',(TOOLS.parent/'docs/CONSOLIDATE.md').read_bytes())
            write_source(repo,folder/'packet.md',b'fixture packet')
            with patch.object(apiworker,'REPO',repo):
                task = apiworker.Task(job,'fixture',1)
                self.assertIn('Consolidate one class',apiworker.system_prompt(task))
                self.assertEqual(apiworker.prepare_packet(task,job,None),'fixture packet')
                self.assertTrue(task.tool('write_file',dict(path=header,content='invalid'))[1])
                for rel in (source,header):
                    self.assertFalse(task.tool('write_file',dict(path=str(folder/rel),content='draft'))[1])
                with patch.object(apiworker,'run_py',return_value=('verified',0)) as run:
                    self.assertFalse(task.tool('check',dict(full=True))[1])
                    self.assertEqual(Path(run.call_args.args[0][0]).name,'classcheck.py')
                    self.assertTrue(task.tool('check',dict(full=True))[1])
                self.assertTrue(task.tool('finish',dict(result='verified',notes='ok'))[0].startswith('RESULT '+job+' VERIFIED'))
            plan, workspace, cmd, prompt = source_jobs.assignment(repo,job,1)
            for backend in ('codex','agy','claude'):
                argv, stdin = drive.cli_command(backend,'terra','medium',60,repo,workspace,prompt,[cmd],
                                                ['Read','Bash('+cmd+')'],writable=source_jobs.outputs(plan))
                self.assertIn(cmd,stdin or ' '.join(argv))
                self.assertNotIn('accept.py',stdin or ' '.join(argv))
                if backend == 'codex':
                    self.assertEqual(Path(argv[argv.index('-C')+1]),repo)  # the repo root: one sandbox setup, not one per job
                if backend == 'agy':
                    self.assertIn(header,argv[argv.index('--settings')+1])

    def test_order(self):
        import source_jobs
        with tempfile.TemporaryDirectory(dir=ROOT/'scratch') as tmp:
            repo = Path(tmp)
            classes = {}
            for c,base in [('AA','ZZ'),('ZZ',None),('Independent',None)]:
                path = 'src/Test/0x1_'+c+'.cpp'
                write_source(repo,path,b'fixture')
                classes[c] = dict(complete=True,open=[],vftables=[{}],matched=[dict(file=path)],
                                  bases=[{'class':base}] if base else [])
            self.assertEqual(set(source_jobs.class_queue(repo,classes,{})),{'class:ZZ','class:Independent'})
            self.assertIn('class:AA',source_jobs.class_queue(repo,classes,{'ZZ':True}))
            write(repo/'build/triage'/(work_id.filename('class:ZZ')+'.json'),dict(address='class:ZZ'))
            self.assertIn('class:AA',source_jobs.class_queue(repo,classes,{}))

    def exercise(self, remote):
        with tempfile.TemporaryDirectory(dir=ROOT/'scratch') as tmp:
            base = Path(tmp)
            repo = base/'local'
            repo.mkdir()
            ids = seed(repo)
            (repo/'only.txt').write_text('\n'.join(ids))
            before = (repo/ids[-1].split(':',1)[1]).read_bytes()
            config = repo/'build/control.json'
            home = base/'dummy-login'
            home.mkdir()
            (home/'auth.json').write_text('{}')
            with patch.dict(os.environ,{'CODEX_HOME':str(home),'OPENAI_API_KEY':'offline-only'}):
                if remote:
                    for mode in ('classes','adopt'):
                        write(config,dict(CONTROL,work=mode))
                        command(repo,['tools/cloud/test_source_jobs.py','round',str(base),mode])
                else:
                    write(config,dict(CONTROL,work='classes',forever=True))
                    (repo/'wait-for-overlap').touch()
                    (repo/'hold-classes').touch()
                    log = base/'driver.log'
                    with log.open('w') as f:
                        p = subprocess.Popen([sys.executable,'-u','tools/drive.py','--only',str(repo/'only.txt')],
                                             cwd=repo,stdout=f,stderr=subprocess.STDOUT)
                    try:
                        wait_for(lambda: len(list((repo/'build/jobs/active').glob('*/child.json'))) == 3,
                                 'three active class jobs',log)
                        with log.open('a') as f:
                            successor = subprocess.Popen([sys.executable,'-u','tools/drive.py','--takeover'],
                                             cwd=repo,stdout=f,stderr=subprocess.STDOUT)
                        self.assertEqual(p.wait(timeout=20),0)
                        p = successor
                        (repo/'resume-classes').touch()
                        wait_for(lambda:len(drive.read_jsonl(repo/'build/consolidate/work.jsonl')) >= 3,'class filing',log)
                        write(config,dict(CONTROL,work='adopt'))
                        self.assertEqual(p.wait(timeout=100),0,log.read_text())
                    finally:
                        if p.poll() is None:
                            p.kill()
                            p.wait()
            rows = {r['address']:r for r in drive.read_jsonl(repo/'build/consolidate/work.jsonl')}
            for job in ids:
                expected = 'giveup' if job==ids[-1] or remote and job==ids[2] else 'match'
                self.assertEqual(rows.get(job,{}).get('result'),expected,rows)
            for job in ids[3:-1]:
                data = (repo/job.split(':',1)[1]).read_text()
                self.assertIn('#include "BuildVersion.h"', data)
                self.assertNotIn('struct BuildVersion {};', data)
            self.assertEqual(before,(repo/ids[-1].split(':',1)[1]).read_bytes())
            self.assertEqual((repo/'include/Animation/ControllerEntryVector.h').exists(),not remote)

    def test_local(self):
        self.exercise(False)

    def test_batch(self):
        self.exercise(True)


if __name__ == '__main__':
    if sys.argv[1:2] == ['round']:
        batch_round(ROOT,Path(sys.argv[2]),sys.argv[3])
    else:
        unittest.main(verbosity=2)
