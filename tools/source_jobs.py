"""Class consolidation and single-file header adoption for the ordinary driver."""
from contextlib import contextmanager
import hashlib
import json
import os
from pathlib import Path
import re
import subprocess
import sys
import tempfile
import time

import jsonlog
import work_id
from drive_jobs import FileLock, atomic_json, read, shared_file

ANNOT = re.compile(rb'//\s*FUNCTION:\s*(?:DAO\s+)?(0x[0-9a-fA-F]+)')
INCLUDES = re.compile(r'^\s*#\s*include\s*[<"]([^">]+)[">]', re.M)


def paths(repo, job):
    key = work_id.filename(job)
    return repo/'build/work-packets'/key, repo/'scratch'/key


def records(path):
    if path.exists():
        with path.open(encoding='utf-8') as f:
            for line in f:
                try:
                    yield json.loads(line)
                except ValueError:
                    continue  # a concurrent writer may still be appending the last record


def verified(repo):
    base = repo/'build/consolidate'
    names = {r['class'] for log in ('log.jsonl', 'agents.jsonl') for r in records(base/log)
             if r.get('verified') or r.get('status') == 'replaced'}
    result = {}
    from consolidate_drive import safe_dir
    for cls in names:
        rec = read(base/safe_dir(cls)/'classcheck.json', {})
        if rec.get('header') and rec.get('source') and (repo/rec['header']).is_file() and (repo/rec['source']).is_file():
            result[cls] = {k:rec[k] for k in ('source','header')}
    return result


def hierarchy_data(repo):
    import hierarchy
    classes = read(repo/'build/out/hierarchy.json')
    if classes is None:
        return hierarchy.build()
    # The hierarchy is a snapshot. Members matched by the function pipeline since then
    # can make a class (and its descendants) ready before the next full hierarchy rebuild.
    if any(e['open'] for e in classes.values()):
        import classdb
        matched = classdb.build()['funcs']
        for e in classes.values():
            remaining = []
            for row in e['open']:
                found = matched.get(int(row['address'],16))
                if found:
                    e['matched'].append(dict(row, file=found[2]))
                else:
                    remaining.append(row)
            e['open'] = remaining
            e['complete'] = not remaining
    return classes


def class_queue(repo, classes, done):
    import daodb
    import hierarchy
    layouts = daodb.structs()
    ordered = hierarchy.order(classes)
    complete = set(ordered)

    def primary(cls):
        name = daodb.strip_templates(cls)
        return name if cls.endswith('>') and cls.startswith(name+'<') else cls

    families = {}
    for cls in classes:
        families.setdefault(primary(cls), []).append(cls)
    candidates = set()
    for name, family in families.items():
        if (name in done or not re.fullmatch(r'[A-Za-z_]\w*(?:::[A-Za-z_]\w*)*', name)
                or not all(cls in complete for cls in family)):
            continue
        token = work_id.filename('class:'+name)+'.json'
        triage = repo/'build/triage'
        if (triage/token).exists() or (triage/'dropped'/token).exists():
            continue  # the base has had its turn, including when its final tier gave up
        if not any(classes[c]['bases'] or classes[c]['vftables'] or c in layouts or name in layouts for c in family):
            continue
        files = {row['file'] for c in family for row in classes[c]['matched']}
        if len({Path(p).parent for p in files}) != 1:
            continue
        if all(Path(p).name.startswith('0x') and (repo/p).is_file() for p in files):
            candidates.add(name)

    # Intermediate bases without source still carry dependencies. All specializations
    # of one primary must be ready before its shared header can be installed.
    ancestors, blocked = {}, set()
    for cls in ordered:
        dependencies = set()
        for base in classes[cls]['bases']:
            parent = base['class']
            dependencies.update(ancestors[parent])
            if primary(parent) in candidates:
                dependencies.add(primary(parent))
        ancestors[cls] = dependencies
        if dependencies - {primary(cls)}:
            blocked.add(primary(cls))
    ready = candidates - blocked
    for name in dict.fromkeys(primary(c) for c in ordered):
        if name in ready:
            yield 'class:' + name


def inventory(repo, mode, only=None, batch=False):
    if batch:
        for job in only or ():
            if isinstance(job, str) and work_id.selected(job, mode):
                yield job
        return
    done = verified(repo)
    if 'class' in work_id.WORK[mode]:
        yield from class_queue(repo, hierarchy_data(repo), done)
    if 'adopt' in work_id.WORK[mode]:
        import classdb
        index = classdb.build()['classes']
        sources = {r['source'] for r in done.values()}
        # A class's dependencies are already published. Order owners by their header include graph.
        headers = {Path(r['header']).relative_to('include').as_posix(): c for c, r in done.items()}
        ranks = {}
        def rank(c, trail):
            if c in trail:
                return 0
            if c not in ranks:
                deps = INCLUDES.findall((repo/done[c]['header']).read_text(encoding='utf-8-sig'))
                ranks[c] = 1 + max((rank(headers[h], trail | {c}) for h in deps if h in headers), default=0)
            return ranks[c]
        priorities = {r['source']: rank(c, set()) for c, r in done.items()}
        files = {rel for cls in done for rel, _ in index.get(cls, ())
                 if rel != done[cls]['source'] and (Path(rel).name.startswith('0x') or rel in sources)}
        for rel in sorted(files, key=lambda p: (priorities.get(p, len(done)+1), p)):
            yield 'adopt:' + rel


def annotations(data):
    return sorted(int(a, 16) for a in ANNOT.findall(data))


def digest(data):
    return hashlib.sha256(data).hexdigest()


def put(path, data):
    path.parent.mkdir(parents=True, exist_ok=True)
    with tempfile.NamedTemporaryFile(dir=path.parent, delete=False) as f:
        f.write(data)
    try:
        shared_file(os.replace, f.name, path)
    finally:
        Path(f.name).unlink(missing_ok=True)


def relative_headers(repo, folder, rel, seen=None):
    """Mirror quoted relative includes that would resolve beside the installed source/header."""
    seen = set() if seen is None else seen
    path = folder/rel
    if path in seen:
        return
    seen.add(path)
    for name in INCLUDES.findall(path.read_text(encoding='utf-8-sig')):
        origin = (repo/rel).parent.joinpath(name).resolve()
        if origin.is_relative_to(repo/'include') and origin.is_file():
            target = origin.relative_to(repo)
            dest = folder/target
            if not dest.exists():
                put(dest, origin.read_bytes())
            relative_headers(repo, folder, target, seen)


def prepare(repo, job, *, delivered=False):
    """Publish a trusted input manifest before the runner starts. Agents edit scratch only."""
    import adopt
    import classdb
    import consolidate_class as cc
    import daodb
    import hierarchy
    state, folder = paths(repo, job)
    prior = read(state/'plan.json')
    kind, target = job.split(':', 1)
    heads = {}
    if kind == 'adopt' and not delivered:
        done = verified(repo)
        defined = {c for c, _ in classdb.scan(repo/target)[0]}
        cls = next((c for c, r in done.items() if r['source'] == target), None)
        heads = {c: r['header'] for c, r in done.items() if c in defined and c != cls}
        if not heads:
            raise ValueError('file has no remaining stand-ins with verified headers')
        if prior and prior['heads'] != heads:
            prior = None
    if prior and (delivered or all((repo/p).is_file() and digest((repo/p).read_bytes()) == h
                                   for p, h in prior['hashes'].items())):
        if (folder/'packet.md').is_file() and all((folder/p).is_file() for p in outputs(prior)):
            if delivered:
                for rel in outputs(prior):
                    relative_headers(repo, folder, rel)
            return prior
    folder.mkdir(parents=True, exist_ok=True)
    state.mkdir(parents=True, exist_ok=True)
    if delivered:
        raise ValueError('incomplete delivered source packet')
    details = []
    if kind == 'class':
        classes = hierarchy_data(repo)
        family = hierarchy.select(classes, target)
        if any(e['open'] for e in family.values()):
            raise ValueError('class has outstanding work')
        files = sorted({r['file'] for e in family.values() for r in e['matched']})
        if not files or any(not Path(p).name.startswith('0x') for p in files):
            raise ValueError('expected individual matched function inputs')
        report_dir = repo/'build/consolidate'/target.replace('::', '__')
        rep = read(report_dir/'classcheck.json', {})
        header = Path('include', *target.split('::')).with_suffix('.h').as_posix()
        source = (Path(files[0]).parent/(target.split('::')[-1]+'.cpp')).as_posix()
        if (sorted(rep.get('inputs', [])) == files and rep.get('source') == source and rep.get('header') == header
                and all((report_dir/p).is_file() for p in (source, header))):
            for rel in (source, header):
                put(folder/rel, (report_dir/rel).read_bytes())
        else:
            source_path, header_path, _, _, variants = cc.generate(target, family, folder)
            source, header = source_path.as_posix(), header_path.as_posix()
            import classcheck
            rep = classcheck.verify(folder/source, target, classes)
            rep['declaration_variants'] = variants
        details.extend([json.dumps(family, indent=2), json.dumps({c: daodb.structs().get(c, []) for c in family}),
                        json.dumps({k: rep[k] for k in ('diagnostic','declaration_variants','size','compile','vftables','rtti') if k in rep})])
        cls = target
    else:
        source, files, header = target, [target], None
        text = (repo/source).read_text(encoding='utf-8-sig')
        for c, rel in heads.items():
            text = adopt.insert_include(text, Path(rel).relative_to('include').as_posix())
            details.append(rel + '\n' + (repo/rel).read_text(encoding='utf-8-sig'))
        put(folder/source, text.encode())
        relative_headers(repo, folder, source)
        details.append(adopt.compile_errors(folder/source)[1])
    originals = {p:(repo/p).read_bytes() for p in files}
    expected = sorted(a for data in originals.values() for a in annotations(data))
    if not expected or len(expected) != len(set(expected)):
        raise ValueError('invalid input annotation set')
    if kind == 'class' and expected != sorted(int(r['address'], 16) for e in family.values() for r in e['matched']):
        raise ValueError('hierarchy and input annotations disagree')
    plan = dict(job=job, source=source, header=header, cls=cls, heads=heads, expected=expected,
                hashes={p:digest(data) for p,data in originals.items()},
                text_hashes={p:digest(data.replace(b'\r\n', b'\n')) for p,data in originals.items()})
    for p in outputs(plan):
        relative_headers(repo, folder, p)
    details.extend('Original ' + p + '\n' + data.decode('utf-8-sig') for p,data in originals.items())
    details.insert(0, 'Edit only ' + ', '.join((folder/p).relative_to(repo).as_posix() for p in outputs(plan)))
    put(folder/'packet.md', ('\n\n'.join([job, *details])+'\n').encode())
    atomic_json(state/'plan.json', plan)
    return plan


def retry_context(repo, job, hint):
    _, folder = paths(repo, job)
    packet = folder/'packet.md'
    original = packet.read_text(encoding='utf-8').split('\n## Coordinator feedback\n',1)[0]
    put(packet,(original+'\n## Coordinator feedback\n'+hint+'\n').encode())


def outputs(plan):
    return [p for p in (plan['source'], plan['header']) if p]


def checker(plan):
    return 'classcheck.py' if plan['cls'] else 'daocheck.py'


def check_args(plan, src):
    args = [str(src), '--json']
    if plan['cls']:
        args.extend(['--class-name',plan['cls']])
    return args


def assignment(repo, job, budget):
    state, folder = paths(repo, job)
    plan = read(state/'plan.json')
    workspace = folder.relative_to(repo).as_posix()
    src = workspace+'/'+plan['source']
    command = subprocess.list2cmdline(['python', 'tools/'+checker(plan), *check_args(plan,src)])
    instructions = (repo/'docs'/('CONSOLIDATE.md' if plan['header'] else 'ADOPT.md')).read_text(encoding='utf-8')
    prompt = (instructions + '\nAssigned job ' + job + '. Budget ' + str(budget) + ' checks. Read ' +
              workspace+'/packet.md. Run from the repository root: '+command+
              '\nEdit only '+', '.join(workspace+'/'+p for p in outputs(plan))+'.')
    return plan, workspace, command, prompt


def verdict(job, text):
    result = re.search(r'^RESULT ' + re.escape(job) + r' (VERIFIED|GIVEUP)\b(?:[ \t]+(\d+)\b)?', text, re.M)
    if result:
        return dict(result='match' if result[1] == 'VERIFIED' else 'giveup', checks=int(result[2] or 0))


def verify(repo, plan, folder):
    import classdb
    src = folder/plan['source']
    if annotations(src.read_bytes()) != plan['expected']:
        raise ValueError('candidate changed the assigned annotation set')
    text = src.read_text(encoding='utf-8-sig')
    includes = INCLUDES.findall(text)
    if plan['header'] and not any((src.parent/h).resolve() == (folder/plan['header']).resolve() for h in includes):
        raise ValueError('class source must include its candidate header')
    if plan['heads']:
        declared = {c for c, _ in classdb.scan(src)[0]}
        for c, rel in plan['heads'].items():
            if c in declared or not any(h == Path(rel).relative_to('include').as_posix() or
                    (repo/plan['source']).parent.joinpath(h).resolve() == repo/rel for h in includes):
                raise ValueError('missing header adoption for '+c)
    cmd = [sys.executable, str(repo/'tools'/checker(plan)), *check_args(plan,src)]
    r = subprocess.run(cmd, cwd=repo, capture_output=True, text=True, errors='replace', timeout=1800)
    if r.returncode:
        raise ValueError(checker(plan)+' rejected candidate: '+(r.stdout or r.stderr)[-1200:])
    result = json.loads(r.stdout)
    ok = (result.get('verified') and result.get('class_name') == plan['cls'] if plan['cls']
          else all(row['match'] for row in result) and sorted(int(row['address'],16) for row in result) == plan['expected'])
    if not ok:
        raise ValueError('local checker did not verify the complete assignment')
    return result


@contextmanager
def filing_lock(repo):
    root = repo/'build/consolidate'
    root.mkdir(parents=True, exist_ok=True)
    lock = FileLock(root/'filing.lock')
    while not lock.acquire():
        time.sleep(.1)
    try:
        yield
    finally:
        lock.close()


def install_class(repo, plan, data):
    import consolidate_class as cc
    import hierarchy
    family = hierarchy.select(hierarchy_data(repo), plan['cls'])
    members = [r for e in family.values() for r in e['matched']]
    if (any(e['open'] for e in family.values()) or sorted(int(r['address'],16) for r in members) != plan['expected']
            or {r['file'] for r in members} != set(plan['hashes'])):
        raise ValueError('class membership changed since dispatch')
    for attempt in range(3):
        try:
            cc.stage([Path(p) for p in plan['hashes']], {Path(p):b for p,b in data.items()},
                     {Path(p):h for p,h in plan['hashes'].items()})
            return
        except subprocess.CalledProcessError as exc:
            diagnostic = exc.stderr.decode(errors='replace')
            if 'index.lock' not in diagnostic or attempt == 2:
                raise ValueError('Git could not install class: '+diagnostic[:600]) from exc
            time.sleep(1 + attempt)


def finish(repo, row, event, *, batch=False, returned=None):
    """Serialize local/collected filings. Journal intent so replay after installation is idempotent."""
    job = row['address']
    state, folder = paths(repo, job)
    plan = read(state/'plan.json')
    root = repo/'build/consolidate'
    with filing_lock(repo):
        journal = repo/'build/attempts.jsonl' if batch else root/'work.jsonl'
        old = next((r for r in records(journal) if r.get('event') == event), None)
        if old:
            row.update(result=old['result'], report=old['notes'])
            return
        rec = dict(address=job, event=event, model=row['model'], checks=row.get('checks') or 0, when=row['when'],
                   layer=row.get('layer', 0), result=row['result'], notes=row.get('report','')[:3000])
        if returned is not None:
            rec['vm_event'] = event
        if rec['result'] == 'match':
            installed = False
            try:
                data = returned if returned is not None else {p:(folder/p).read_bytes() for p in outputs(plan)}
                if set(data) != set(outputs(plan)):
                    raise ValueError('incomplete candidate')
                intent = state/('filing-'+hashlib.sha256(event.encode()).hexdigest()+'.json')
                def installed_digest(content):
                    # git apply --index writes checkout line endings. Adoption installs the original bytes.
                    return digest(content.replace(b'\r\n',b'\n') if plan['header'] else content)
                hashes = {p:installed_digest(v) for p,v in data.items()}
                replay = (not batch and read(intent) == hashes and
                          all((repo/p).exists() and installed_digest((repo/p).read_bytes()) == h for p,h in hashes.items()) and
                          (not plan['header'] or all(not (repo/p).exists() for p in plan['hashes'])))
                # Git may choose a different checkout EOL on the VM. The coordinator pins the exact bytes.
                hashes_to_check = plan['text_hashes'] if batch else plan['hashes']
                def unchanged(rel, expected):
                    if not (repo/rel).is_file():
                        return False
                    data = (repo/rel).read_bytes()
                    return digest(data.replace(b'\r\n', b'\n') if batch else data) == expected
                if not replay and not all(unchanged(rel, h) for rel, h in hashes_to_check.items()):
                    raise ValueError('inputs changed since dispatch')
                with tempfile.TemporaryDirectory(dir=root) as tmp:
                    clean = Path(tmp)
                    for p, content in data.items():
                        put(clean/p, content)
                    for p in data:
                        relative_headers(repo, clean, p)
                    report = verify(repo, plan, clean)
                if batch:
                    for p, content in data.items():
                        put(state/'result'/p, content)
                else:
                    if not replay:
                        atomic_json(intent, hashes)
                        if plan['header']:
                            install_class(repo, plan, data)
                        else:
                            src = repo/plan['source']
                            if digest(src.read_bytes()) != plan['hashes'][plan['source']]:
                                raise ValueError('adoption input changed during verification')
                            put(src, data[plan['source']])
                    installed = True
                    if plan['header']:
                        report.update(source=plan['source'], header=plan['header'], inputs=list(plan['hashes']))
                        review = root/plan['cls'].replace('::','__')
                        review.mkdir(exist_ok=True)
                        atomic_json(review/'classcheck.json', report)
                        for p, content in data.items():
                            put(review/p, content)
                        if not any(r.get('event') == event for r in records(root/'agents.jsonl')):
                            jsonlog.append(root/'agents.jsonl', json.dumps(dict(rec, **{'class':plan['cls']},
                                           verified=True, applied=True)))
                        if not any(r.get('event') == event for r in records(root/'log.jsonl')):
                            jsonlog.append(root/'log.jsonl', json.dumps(dict(event=event, **{'class':plan['cls']},
                                           status='replaced', verified=True, when=rec['when'])))
            except (ValueError, FileNotFoundError, subprocess.SubprocessError) as exc:
                if installed:
                    raise  # retry publishing the receipt after a successful installation
                rec.update(result='giveup', notes='Verification/filing failed: '+str(exc)[:1500])
        if batch and rec['result'] == 'giveup' and plan:
            # Export this attempt's own draft even if the next tier is already changing the workspace.
            for label in ('source','header'):
                rel = plan[label]
                if rel and (folder/rel).is_file():
                    put(state/'attempts'/event/label, (folder/rel).read_bytes())
        jsonlog.append(journal, json.dumps(rec))
        row.update(result=rec['result'], report=rec['notes'])
