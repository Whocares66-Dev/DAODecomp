#!/usr/bin/env python3
"""The consolidation pipeline: complete classes into verified class files, then GPT agents for what the script
cannot settle.

usage: python tools/consolidate_drive.py script [--limit N]      the script pass (no model): every complete class in
                                                                  hierarchy order, consolidated where it verifies
       python tools/consolidate_drive.py status                  what the log says so far

Script pass: `tools/hierarchy.py --order` lists complete classes, bases before derived classes. For each one with
matched functions, `tools/consolidate_class.py <Class>` builds its header and class .cpp and runs the 4-part class
check (functions, vftables, RTTI, size); only on a full pass does it replace the class's function files (staged in
git; the decompilation pipeline's next commit carries it). A class that fails is left as it is, with its draft and
classcheck.json under build/consolidate/<Class>/, for the agent pass. One line per class in
build/consolidate/log.jsonl. Sequential, since the tool stages files in git while the pipeline commits too.
"""
import argparse
import collections
import datetime
import json
import re
import subprocess
import sys
import time
from pathlib import Path

REPO = Path(__file__).resolve().parent.parent
LOG = REPO / 'build' / 'consolidate' / 'log.jsonl'
LOW = getattr(subprocess, 'BELOW_NORMAL_PRIORITY_CLASS', 0)


def done_classes():
    out = {}
    if LOG.exists():
        for l in LOG.read_text(encoding='utf-8').splitlines():
            try:
                r = json.loads(l)
                out[r['class']] = r
            except (ValueError, KeyError):
                pass
    return out


def safe_dir(cls):
    return cls.replace('::', '__').replace('<', '_').replace('>', '_').replace(',', '_').replace(' ', '')


def one(cls):
    for attempt in range(3):
        t0 = time.time()
        r = subprocess.run([sys.executable, str(REPO / 'tools' / 'consolidate_class.py'), cls], cwd=REPO,
                           capture_output=True, text=True, timeout=1800, creationflags=LOW)
        out = (r.stdout + r.stderr).strip()
        if 'index.lock' in out and attempt < 2:
            time.sleep(10)  # the pipeline is committing: try again
            continue
        rep = {}
        p = REPO / 'build' / 'consolidate' / safe_dir(cls) / 'classcheck.json'
        try:
            rep = json.loads(p.read_text(encoding='utf-8'))
        except (OSError, ValueError):
            pass
        funcs = rep.get('functions') or {}
        return dict(cls=cls, status='replaced' if r.returncode == 0 else 'failed',
                    verified=bool(rep.get('verified')), compile=(rep.get('compile') or {}).get('status'),
                    functions=funcs.get('status') if isinstance(funcs, dict) else str(funcs)[:40],
                    summary=out.splitlines()[0][:200] if out else '', seconds=round(time.time() - t0))
    return dict(cls=cls, status='failed', summary='git index locked three times')


def script_pass(limit=None):
    order = subprocess.run([sys.executable, str(REPO / 'tools' / 'hierarchy.py'), '--order'], cwd=REPO,
                           capture_output=True, text=True, timeout=1800).stdout.splitlines()
    seen = done_classes()
    # real classes only: a vftable, a base, or a known layout (a namespace of free functions is not a class)
    sys.path.insert(0, str(REPO / 'tools'))
    import daodb
    h = json.loads((REPO / 'build' / 'out' / 'hierarchy.json').read_text(encoding='utf-8'))
    layouts = set(daodb.structs())
    def is_class(c):
        e = h.get(c) or {}
        return bool(e.get('vftables') or e.get('bases') or c in layouts)
    todo = [c.strip() for c in order if c.strip() and not c.startswith(('.?', '?')) and c.strip() not in seen
            and is_class(c.strip())]
    if limit:
        todo = todo[:limit]
    print('%d classes to try' % len(todo), flush=True)
    LOG.parent.mkdir(parents=True, exist_ok=True)
    n = collections.Counter()
    for cls in todo:
        rec = one(cls)
        rec = dict(**{'class': rec.pop('cls')}, **rec, when=datetime.datetime.now().isoformat(timespec='seconds'))
        with open(LOG, 'a', encoding='utf-8') as f:
            f.write(json.dumps(rec) + '\n')
        n[rec['status']] += 1
        print('%-8s %-50s %s' % (rec['status'], rec['class'][:50], rec.get('summary', '')[:90]), flush=True)
    print(dict(n))


def status():
    rs = list(done_classes().values())
    c = collections.Counter(r['status'] for r in rs)
    why = collections.Counter('compile' if r.get('compile') not in ('pass', None) else 'checks' for r in rs
                              if r['status'] == 'failed')
    print('%d classes tried: %s; failures: %s' % (len(rs), dict(c), dict(why)))



# ---------- the agent pass: GPT agents for the classes the script cannot settle ----------

AGENTS_LOG = REPO / 'build' / 'consolidate' / 'agents.jsonl'
PROMPT = '''You are consolidating one C++ class of a byte-matching decompilation of Dragon Age: Origins (C:\\project\\DAODecomp,
VC++ 2005 SP1). The class is {cls}. Its member functions are already decompiled and each matches the original exe in
its own file under src/, with its own stand-in declarations. They must now compile together, from one shared header,
and still match.

Your files (edit only these): {draft_cpp} and {draft_h}. They are a first draft generated from the matched files.
Its check report is {report}: its "diagnostic" is the compiler's or checker's message, "inputs" lists the original
function files (each one matches on its own: read them, their declarations are proven where they mattered), and
"declaration_variants" lists the types the files declared differently.

The task: make one consistent header (the class with its real members, bases and virtual functions in slot order,
plus the types it needs), and a .cpp holding every member function exactly as in its original file (keep each
`// FUNCTION: 0x...` annotation line). Where files disagree on a type, choose what every function's code is consistent
with; a member a function never uses may be declared any way that keeps the offsets.

Check: `python tools/classcheck.py {draft_cpp} --json`. It passes when every function matches and the vftables, RTTI and
size agree with the exe. Budget: about 25 checks. Rules: do not edit anything outside {draft_dir}; do not edit src/,
include/ or tools/; work only with these commands. Your run ends the moment you reply without a command: keep running
commands until the check passes or the budget is spent, then reply with one line: `RESULT {cls} VERIFIED` or
`RESULT {cls} GIVEUP <what still fails>`.
'''


def agent_targets(model='terra'):
    """Classes for this model: never tried by it, and (for an escalation model) already failed on a cheaper one."""
    tried, failed_cheaper = set(), set()
    order = ['terra', 'sol', 'astra']
    if AGENTS_LOG.exists():
        for l in AGENTS_LOG.read_text(encoding='utf-8').splitlines():
            try:
                r = json.loads(l)
            except ValueError:
                continue
            if r.get('verified'):
                tried.add(r['class'])
            elif r.get('model') == model:
                tried.add(r['class'])
            elif model in order and r.get('model') in order[:order.index(model)]:
                failed_cheaper.add(r['class'])
    sys.path.insert(0, str(REPO / 'tools'))
    import daodb
    h = json.loads((REPO / 'build' / 'out' / 'hierarchy.json').read_text(encoding='utf-8'))
    layouts = set(daodb.structs())
    out = []
    for cls, r in done_classes().items():
        if r['status'] != 'failed' or cls in tried:
            continue
        if model != 'terra' and cls not in failed_cheaper:
            continue  # an escalation model takes only what a cheaper one could not settle
        e = h.get(cls) or {}
        if not (e.get('vftables') or e.get('bases') or cls in layouts):
            continue  # a namespace of free functions, not a class
        rep_p = REPO / 'build' / 'consolidate' / safe_dir(cls) / 'classcheck.json'
        try:
            rep = json.loads(rep_p.read_text(encoding='utf-8'))
        except (OSError, ValueError):
            continue  # refused before a draft existed (template name, outstanding work...)
        if not rep.get('source') or not rep.get('inputs'):
            continue
        out.append((len(rep['inputs']), cls, rep))
    return sorted(out)  # small classes first


def apply_draft(cls, rep):
    """Replace the class's function files with its verified draft (staged; the pipeline's next commit carries it)."""
    d = REPO / 'build' / 'consolidate' / safe_dir(cls)
    import shutil
    for rel in (rep['header'], rep['source']):
        dest = REPO / rel
        dest.parent.mkdir(parents=True, exist_ok=True)
        shutil.copyfile(d / rel, dest)
    subprocess.run(['git', 'rm', '-q', '--cached', '--ignore-unmatch'] + rep['inputs'], cwd=REPO, capture_output=True)
    for rel in rep['inputs']:
        (REPO / rel).unlink(missing_ok=True)
    subprocess.run(['git', 'add', rep['header'], rep['source']], cwd=REPO, capture_output=True)


def run_agent(cls, rep, model, effort):
    sys.path.insert(0, str(REPO / 'tools'))
    import drive
    import shutil
    d = REPO / 'build' / 'consolidate' / safe_dir(cls)
    draft_cpp = (d / rep['source']).relative_to(REPO).as_posix()
    draft_h = (d / rep['header']).relative_to(REPO).as_posix()
    prompt = PROMPT.format(cls=cls, draft_cpp=draft_cpp, draft_h=draft_h, draft_dir=d.relative_to(REPO).as_posix(),
                           report=(d / 'classcheck.json').relative_to(REPO).as_posix())
    cmd = [shutil.which('codex') or 'codex', 'exec', '-m', drive.CODEX_ALIASES.get(model, model), '-c',
           'model_reasoning_effort=' + effort, *drive.codex_no_mcp(), '-s', 'workspace-write',
           '--skip-git-repo-check', '--ephemeral', '--json', '-C', str(REPO), '-']
    t0 = time.time()
    try:
        r = subprocess.run(cmd, input=prompt, capture_output=True, text=True, encoding='utf-8', errors='replace',
                           timeout=2700, cwd=REPO, creationflags=LOW)
        out = r.stdout
    except subprocess.TimeoutExpired:
        out = 'timed out'
    # the judge is the check itself, never the agent's word
    chk = subprocess.run([sys.executable, str(REPO / 'tools' / 'classcheck.py'), str(REPO / draft_cpp), '--json'],
                         cwd=REPO, capture_output=True, text=True, timeout=1800, creationflags=LOW)
    try:
        res = json.loads(chk.stdout[chk.stdout.index('{'):])
    except ValueError:
        res = {}
    verified = bool(res.get('verified'))
    if verified:
        apply_draft(cls, rep)
    limit = re.search(r'usage limit|try again at', out, re.I) is not None
    fn = res.get('functions') or {}
    return dict(**{'class': cls}, model=model, verified=verified, applied=verified, limited=limit,
                functions='%s/%s' % (fn.get('matched'), fn.get('total')) if isinstance(fn, dict) else None,
                seconds=round(time.time() - t0), when=datetime.datetime.now().isoformat(timespec='seconds'))


def agent_pass(parallel, model, effort, limit):
    import concurrent.futures as cf
    todo = agent_targets(model)
    if limit:
        todo = todo[:limit]
    print('%d classes for agents (%s, %s), %d at a time' % (len(todo), model, effort, parallel), flush=True)
    n = collections.Counter()
    with cf.ThreadPoolExecutor(parallel) as ex:
        futs = {ex.submit(run_agent, cls, rep, model, effort): cls for _, cls, rep in todo}
        for fu in cf.as_completed(futs):
            try:
                rec = fu.result()
            except Exception as e:  # noqa: BLE001
                rec = {'class': futs[fu], 'model': model, 'verified': False, 'error': repr(e)[:200]}
            with open(AGENTS_LOG, 'a', encoding='utf-8') as f:
                f.write(json.dumps(rec) + '\n')
            n['verified' if rec.get('verified') else 'limited' if rec.get('limited') else 'not yet'] += 1
            print('%-9s %-50s %s' % ('VERIFIED' if rec.get('verified') else 'failed', rec['class'][:50],
                                     rec.get('functions')), flush=True)
            if rec.get('limited'):
                print('GPT usage limit reached: stopping', flush=True)
                break
    print(dict(n))



def recheck_pass():
    """Re-check every failed draft that compiled (only the extra checks failed) with the current classcheck, and
    replace the ones that verify now (no model: after a classcheck fix)."""
    seen = done_classes()
    agents = {}
    if AGENTS_LOG.exists():
        for l in AGENTS_LOG.read_text(encoding='utf-8').splitlines():
            try:
                r = json.loads(l)
                agents[r['class']] = r
            except (ValueError, KeyError):
                pass
    todo = [c for c, r in seen.items() if r['status'] == 'failed' and not (c in agents and agents[c].get('verified'))]
    n = collections.Counter()
    for cls in todo:
        d = REPO / 'build' / 'consolidate' / safe_dir(cls)
        try:
            rep = json.loads((d / 'classcheck.json').read_text(encoding='utf-8'))
        except (OSError, ValueError):
            continue
        if not rep.get('source') or (rep.get('compile') or {}).get('status') != 'pass':
            continue
        if any(not (REPO / p).exists() for p in rep.get('inputs') or []):
            continue  # its function files changed meanwhile
        chk = subprocess.run([sys.executable, str(REPO / 'tools' / 'classcheck.py'), str(d / rep['source']), '--json'],
                             cwd=REPO, capture_output=True, text=True, timeout=1800, creationflags=LOW)
        try:
            res = json.loads(chk.stdout[chk.stdout.index('{'):])
        except ValueError:
            continue
        if res.get('verified'):
            apply_draft(cls, rep)
            n['replaced'] += 1
            with open(LOG, 'a', encoding='utf-8') as f:
                f.write(json.dumps({'class': cls, 'status': 'replaced', 'verified': True, 'summary': 'recheck after classcheck v2',
                                    'when': datetime.datetime.now().isoformat(timespec='seconds')}) + '\n')
            print('replaced', cls, flush=True)
        else:
            n['still failing'] += 1
    print(dict(n))



def cycle(every, parallel, model, effort):
    """Forever: newly complete classes go through the script pass, failed drafts are re-checked, and the rest go to
    agents; then wait --every seconds. Each verified class's header reaches the decompilation packets at once
    (tools/packet_extras.verified_headers reads the logs)."""
    while True:
        t0 = time.time()
        print('[%s] cycle: hierarchy, script pass, recheck, agents' % time.strftime('%H:%M:%S'), flush=True)
        try:
            subprocess.run([sys.executable, str(REPO / 'tools' / 'hierarchy.py')], cwd=REPO, capture_output=True,
                           timeout=3600, creationflags=LOW)  # refresh: classes completed since the last cycle
            script_pass()
            recheck_pass()
            agent_pass(parallel, model, effort, None)
            agent_pass(parallel, 'sol', 'high', None)  # once each, for what Terra could not settle
            # adoption: files using a verified class include its header instead of their stand-in (tools/adopt.py;
            # kept only where the file still matches). Each file is tried once per class (adopt.jsonl).
            subprocess.run([sys.executable, str(REPO / 'tools' / 'adopt.py'), '--all', '--min-files', '2'], cwd=REPO,
                           timeout=6 * 3600, creationflags=LOW)
        except Exception as e:  # noqa: BLE001  (a failed cycle waits for the next)
            print('cycle failed: %r' % e, flush=True)
        time.sleep(max(60, every - (time.time() - t0)))


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('mode', choices=['script', 'agents', 'recheck', 'cycle', 'status'])
    ap.add_argument('--parallel', type=int, default=4)
    ap.add_argument('--every', type=int, default=3600, help='cycle: seconds between cycles')
    ap.add_argument('--model', default='terra')
    ap.add_argument('--effort', default='medium')
    ap.add_argument('--limit', type=int)
    a = ap.parse_args()
    if a.mode == 'script':
        script_pass(a.limit)
    elif a.mode == 'cycle':
        cycle(a.every, a.parallel, a.model, a.effort)
    elif a.mode == 'recheck':
        recheck_pass()
    elif a.mode == 'agents':
        agent_pass(a.parallel, a.model, a.effort, a.limit)
    else:
        status()


if __name__ == '__main__':
    raise SystemExit(main())

