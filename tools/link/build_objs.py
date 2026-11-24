"""Compile every src unit into objects for the whole-program link: two object sets, incrementally.

  plain  the per-file build: each unit through tools/daocheck.py --json --keep, so its object comes with the checker's
         results (each annotated function's decorated symbol, MATCH or not, and the references its matched code proves:
         the bindings the plain link renames by). Output: build/link/plain/objs/<src>.obj
  gl     the same units compiled /GL (link-time code generation: the objects hold intermediate language; code is made
         at the /LTCG link). Output: build/link/gl/objs/<src>.obj

Flags are the game's (tools/daocheck.py DEFAULT_FLAGS), or the unit's own `// FLAGS:` line (daocheck.source_flags).
A unit is rebuilt only when its content hash changes: the flags, the source, and every project header it includes,
transitively (read from its #include lines, resolved as cl does against the including file's folder and include/;
conservative: a header named under a false #if still counts). The plain set also hashes the checker itself.
Each set keeps build/link/<set>/manifest.json: {src: {hash, ok, error, [results]}}.

usage: python tools/link/build_objs.py [--set plain|gl|both] [--jobs 12] [--only REGEX] [--force]
Every compile runs without a console window at below-normal priority.
"""
import argparse
import hashlib
import json
import re
import shutil
import subprocess
import sys
import tempfile
import time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools'))
import daocheck  # noqa: E402

LINK = ROOT / 'build' / 'link'
NO_WINDOW_LOW = 0x08000000 | 0x00004000  # CREATE_NO_WINDOW | BELOW_NORMAL_PRIORITY_CLASS (children inherit both)
INCLUDE_RE = re.compile(r'^[ \t]*#[ \t]*include[ \t]*([<"])([^">]+)[">]', re.M)
CHECKER_FILES = ('daocheck.py', 'coff.py', 'daodb.py')


class Deps:
    """Transitive project-header closure of a file, by its #include lines (cached per header)."""

    def __init__(self, root):
        self.inc = root / 'include'
        self.cache = {}
        self.text = {}

    def _read(self, p):
        if p not in self.text:
            try:
                self.text[p] = p.read_bytes()
            except OSError:
                self.text[p] = b''
        return self.text[p]

    def _direct(self, p):
        out = []
        for quote, name in INCLUDE_RE.findall(self._read(p).decode('utf-8', 'replace')):
            name = name.replace('\\', '/')
            cands = ([p.parent / name] if quote == '"' else []) + [self.inc / name]
            for c in cands:
                if c.is_file():
                    out.append(c.resolve())
                    break
        return out

    def closure(self, p):
        seen, stack = set(), [p]
        while stack:
            q = stack.pop()
            for d in self._direct(q):
                if d not in seen:
                    seen.add(d)
                    stack.append(d)
        return seen

    def digest(self, src, extra):
        h = hashlib.sha1(extra.encode())
        h.update(self._read(src))
        for d in sorted(self.closure(src)):
            h.update(str(d.relative_to(ROOT) if ROOT in d.parents else d).encode())
            h.update(self._read(d))
        return h.hexdigest()


def compile_plain(src, rel, out_obj, work):
    """daocheck --json --keep: the unit's object and the checker's results for it."""
    wd = Path(tempfile.mkdtemp(prefix='plain', dir=str(work)))
    try:
        r = subprocess.run([sys.executable, str(ROOT / 'tools' / 'daocheck.py'), str(src), '--json', '--keep', str(wd)],
                           cwd=str(ROOT), capture_output=True, text=True, encoding='utf-8', errors='replace',
                           creationflags=NO_WINDOW_LOW)
        obj = wd / 'unit.obj'
        if not obj.exists():
            return dict(ok=False, error=(r.stdout + r.stderr).strip()[-600:])
        try:
            results = json.loads(r.stdout[r.stdout.index('['):])
        except ValueError:
            results = None
        out_obj.parent.mkdir(parents=True, exist_ok=True)
        shutil.copyfile(obj, out_obj)
        row = dict(ok=True, error=None, results=results)
        if results is None:
            row['error'] = 'checker output unreadable: ' + (r.stdout + r.stderr).strip()[-300:]
        return row
    finally:
        shutil.rmtree(wd, ignore_errors=True)


def compile_gl(src, rel, out_obj, work):
    """cl with the unit's flags plus /GL (no listing: /GL objects hold no code)."""
    wd = Path(tempfile.mkdtemp(prefix='gl', dir=str(work)))
    try:
        obj = wd / 'unit.obj'
        cmd = [str(daocheck.MSVC / 'VC' / 'Bin' / 'cl.exe'), '/nologo', '/c', '/Fo' + str(obj)] + \
            daocheck.source_flags(src).split() + ['/GL', str(src)]
        p = subprocess.run(cmd, env=daocheck.compiler_environment(wd, ROOT), capture_output=True, text=True,
                           errors='replace', stdin=subprocess.DEVNULL, creationflags=NO_WINDOW_LOW)
        if p.returncode != 0 or not obj.exists():
            out = [l for l in (p.stdout + p.stderr).splitlines() if l.strip() and l.strip() != src.name]
            return dict(ok=False, error='\n'.join(out)[-600:])
        out_obj.parent.mkdir(parents=True, exist_ok=True)
        shutil.copyfile(obj, out_obj)
        return dict(ok=True, error=None)
    finally:
        shutil.rmtree(wd, ignore_errors=True)


def build(kind, jobs, only, force):
    base = LINK / kind
    objs, work = base / 'objs', base / 'work'
    work.mkdir(parents=True, exist_ok=True)
    mpath = base / 'manifest.json'
    manifest = json.loads(mpath.read_text(encoding='utf-8')) if mpath.exists() else {}
    deps = Deps(ROOT)
    checker = ''
    if kind == 'plain':
        checker = hashlib.sha1(b''.join((ROOT / 'tools' / f).read_bytes() for f in CHECKER_FILES)).hexdigest()
    files = sorted((ROOT / 'src').rglob('*.cpp'))
    rels = {f: f.relative_to(ROOT).as_posix() for f in files}
    live = set(rels.values())
    for rel in [r for r in manifest if r not in live]:  # a source that is gone: its object goes too
        (objs / (rel + '.obj')).unlink(missing_ok=True)
        del manifest[rel]
    if only:
        files = [f for f in files if re.search(only, rels[f])]
    todo = []
    for f in files:
        rel = rels[f]
        h = deps.digest(f, kind + '|' + daocheck.source_flags(f) + '|' + checker)
        row = manifest.get(rel)
        if force or not row or not row.get('ok') or row.get('hash') != h or not (objs / (rel + '.obj')).exists():
            todo.append((f, rel, h))
    print('[%s] %d units, %d to build (%d jobs)' % (kind, len(files), len(todo), jobs), flush=True)
    fn = compile_plain if kind == 'plain' else compile_gl
    t0, done, failed = time.time(), 0, 0

    def one(item):
        f, rel, h = item
        out = objs / (rel + '.obj')
        out.unlink(missing_ok=True)
        row = fn(f, rel, out, work)
        row['hash'] = h
        return rel, row

    with ThreadPoolExecutor(jobs) as ex:
        for rel, row in ex.map(one, todo):
            manifest[rel] = row
            done += 1
            failed += not row['ok']
            if done % 500 == 0:
                mpath.write_text(json.dumps(manifest), encoding='utf-8')
                print('  [%s] %d/%d (%d failed) %.0f s' % (kind, done, len(todo), failed, time.time() - t0), flush=True)
    mpath.write_text(json.dumps(manifest), encoding='utf-8')
    ok = sum(1 for r in manifest.values() if r.get('ok'))
    print('[%s] built %d (%d failed) in %.0f s; %d of %d units have an object' % (
        kind, done, failed, time.time() - t0, ok, len(manifest)), flush=True)
    return manifest


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--set', default='both', choices=['plain', 'gl', 'both'])
    ap.add_argument('--jobs', type=int, default=12)
    ap.add_argument('--only', help='a regex on src paths: build only those (for trials)')
    ap.add_argument('--force', action='store_true', help='rebuild even when the hash is unchanged')
    a = ap.parse_args()
    for kind in (['plain', 'gl'] if a.set == 'both' else [a.set]):
        build(kind, min(a.jobs, 12), a.only, a.force)


if __name__ == '__main__':
    main()
