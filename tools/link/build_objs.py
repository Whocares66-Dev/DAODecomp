"""Compile every src unit into objects for the whole-program link, incrementally.

  plain  the per-file build: each unit through tools/daocheck.py --json --keep, so its object comes with the checker's
         results (each annotated function's decorated symbol, MATCH or not, and the references its matched code proves:
         the bindings the plain link renames by). Output: build/link/plain/objs/<src>.obj

Also built as a unit: build/generated/keys.cpp, the data that src/ names by `// KEYDATA` and the exe holds
(tools/extract_keys.py writes it from the user's exe first; it stays in the ignored build/).
Flags are the game's (tools/daocheck.py DEFAULT_FLAGS), or the unit's own `// FLAGS:` line, plus `/Z7` for
Bucket B units from dev/debug-info-buckets.tsv (all combined by daocheck.source_flags).
A unit is rebuilt only when its content hash changes: the flags (including `/Z7` bucket membership), the source,
and every project header it includes, transitively (read from its #include lines, resolved as cl does against
the including file's folder and include/; conservative: a header named under a false #if still counts). The
checker itself is hashed too.
The set keeps build/link/plain/manifest.json: {src: {hash, ok, error, [results]}}.
Objects are shared between worktrees: a unit compiled anywhere is kept in the main checkout's build/objcache under its
content hash plus the address library's data (the checker's results depend on it), and taken from there instead of
compiled again (--no-cache: always compile). Builders of one unit never compile it twice at once: the first claims
it (build/objcache/claims/<key>.lock) and publishes object and row atomically; the others wait for that (or for the
claimer to fail or die) instead of compiling in lockstep (cached_compile; tools/link/objcache_claim_test.py).
DAO_OBJCACHE_DIR moves the cache (isolated caches for tests).

usage: python tools/link/build_objs.py [--set plain] [--jobs 12] [--only REGEX] [--force]
Every compile runs without a console window at below-normal priority.
"""

import argparse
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
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools"))
import daocheck  # noqa: E402
import daodb  # noqa: E402
import extract_keys  # noqa: E402
import nonmatching  # noqa: E402
import pch_build  # noqa: E402

LINK = ROOT / "build" / "link"
NO_WINDOW_LOW = (
    0x08000000 | 0x00004000
)  # CREATE_NO_WINDOW | BELOW_NORMAL_PRIORITY_CLASS (children inherit both)
INCLUDE_RE = re.compile(r'^[ \t]*#[ \t]*include[ \t]*([<"])([^">]+)[">]', re.M)
CHECKER_FILES = ("daocheck.py", "coff.py", "daodb.py", "nonmatching.py")


class Deps:
    """Transitive project-header closure of a file, by its #include lines (cached per header)."""

    def __init__(self, root):
        self.root = Path(root).resolve()
        self.inc = self.root / "include"
        self.cache = {}
        self.text = {}

    def _read(self, p):
        if p not in self.text:
            try:
                self.text[p] = p.read_bytes()
            except OSError:
                self.text[p] = b""
        return self.text[p]

    def _direct(self, p):
        if p in self.cache:
            return self.cache[p]
        out = []
        for quote, raw_name in INCLUDE_RE.findall(
            self._read(p).decode("utf-8", "replace")
        ):
            name = raw_name.replace("\\", "/")
            cands = ([p.parent / name] if quote == '"' else []) + [self.inc / name]
            for c in cands:
                if c.is_file():
                    out.append(c.resolve())
                    break
        self.cache[p] = out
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
            h.update(
                str(d.relative_to(self.root) if self.root in d.parents else d).encode()
            )
            h.update(self._read(d))
        return h.hexdigest()


def cache_dir():
    """build/objcache of the main checkout (git's common dir), shared by every worktree."""
    override = os.environ.get("DAO_OBJCACHE_DIR")  # an isolated cache, for tests
    if override:
        d = Path(override)
        d.mkdir(parents=True, exist_ok=True)
        return d
    try:
        common = subprocess.run(
            ["git", "rev-parse", "--git-common-dir"],
            cwd=str(ROOT),
            capture_output=True,
            text=True,
            creationflags=NO_WINDOW_LOW,
            check=False,
        ).stdout.strip()
        main = (ROOT / common).resolve().parent if common else ROOT
    except OSError:
        main = ROOT
    d = main / "build" / "objcache"
    d.mkdir(parents=True, exist_ok=True)
    return d


def library_stamp():
    """The address library's data files by content: the checker's names and results depend on them."""
    h = hashlib.sha1()
    data = daocheck.daodb.ADDRLIB / "data"
    for f in sorted(data.glob("*.csv")) if data.is_dir() else []:
        h.update(f.name.encode())
        h.update(f.read_bytes())
    return h.hexdigest()


def _compact_results(results):
    """Store a unit's learned bindings once on results[0] instead of repeating the full
    unit-wide dict on every function in results (cuts manifest.json ~60x: ~1 GB -> ~17 MB)."""
    if not isinstance(results, list) or len(results) <= 1:
        return results
    merged = {}
    for r in results:
        if isinstance(r, dict):
            learned = r.pop("learned", None)
            if learned:
                merged.update(learned)
    if merged and isinstance(results[0], dict):
        results[0]["learned"] = merged
    return results


def cache_get(cdir, key, out_obj):
    """A cached object and its row for this key, copied to out_obj; None when there is none."""
    meta, obj = cdir / (key + ".json"), cdir / (key + ".obj")
    if not (meta.exists() and obj.exists()):
        return None
    try:
        row = json.loads(meta.read_text(encoding="utf-8"))
        if isinstance(row, dict) and row.get("results"):
            _compact_results(row["results"])
        out_obj.parent.mkdir(parents=True, exist_ok=True)
        shutil.copyfile(obj, out_obj)
        return row
    except (OSError, ValueError):
        return None


def cache_put(cdir, key, out_obj, row):
    """Keep a successfully built unit (object first, then its row: a reader never sees a row without an object)."""
    try:
        tmp = cdir / ("%s.%d.%d.tmp" % (key, os.getpid(), threading.get_ident()))
        shutil.copyfile(out_obj, tmp)
        pch_build.replace_retry(tmp, cdir / (key + ".obj"))
        tmp.write_text(
            json.dumps({k: v for k, v in row.items() if k != "hash"}), encoding="utf-8"
        )
        pch_build.replace_retry(tmp, cdir / (key + ".json"))
    except OSError:
        pass


# How long a builder waits for another builder's claim on the same unit before compiling it itself. A
# claim is an OS file lock, so it ends when its holder exits or dies; this bound only covers a hung one.
CLAIM_WAIT = float(os.environ.get("DAO_OBJCACHE_CLAIM_WAIT", 1800))


def cached_compile(cdir, key, out_obj, compile_fn):
    """`(row, reused)`: the unit's row from the shared cache, or from compile_fn() published to it.

    Builders of one cache key never compile it twice at once (worktrees starting build_objs together
    used to compile every missed unit in lockstep): the first takes the key's claim
    (claims/<key>.lock, an OS lock no cache reader needs) and compiles; the others poll the cache until
    the row appears or the claim is free (the claimer published, failed or died), then use the row or
    claim and compile it themselves. The object and row are published atomically before the claim is
    released."""
    row = cache_get(cdir, key, out_obj)
    if row is not None:
        return row, True
    claim = cdir / "claims" / (key + ".lock")
    deadline = time.monotonic() + CLAIM_WAIT
    while True:
        with pch_build.file_lock(claim, timeout=0) as mine:
            if mine or time.monotonic() > deadline:
                row = cache_get(cdir, key, out_obj)  # published while this builder waited
                if row is not None:
                    return row, True
                row = compile_fn()
                if row.get("ok") and out_obj.exists():
                    cache_put(cdir, key, out_obj, row)
                return row, False
        row = cache_get(cdir, key, out_obj)
        if row is not None:
            return row, True
        time.sleep(0.5)


def _parse_json_list(stdout):
    """Parse the JSON list printed by daocheck.py --json, tolerating leading NOT FOUND lines."""
    s = stdout.strip()
    if s.startswith("["):
        try:
            got = json.loads(s)
            if isinstance(got, list):
                return got
        except ValueError:
            pass
    pos = stdout.rfind("\n[")
    while pos >= 0:
        try:
            got = json.loads(stdout[pos + 1 :])
            if isinstance(got, list):
                return got
        except ValueError:
            pass
        pos = stdout.rfind("\n[", 0, pos)
    return None


def compile_plain(src, rel, out_obj, work):
    """daocheck --json --keep: the unit's object and the checker's results for it."""
    wd = Path(tempfile.mkdtemp(prefix="plain", dir=str(work)))
    try:
        r = subprocess.run(
            [
                sys.executable,
                str(ROOT / "tools" / "daocheck.py"),
                str(src),
                "--json",
                "--keep",
                str(wd),
            ],
            cwd=str(ROOT),
            capture_output=True,
            text=True,
            encoding="utf-8",
            errors="replace",
            creationflags=NO_WINDOW_LOW,
            check=False,
        )
        obj = wd / "unit.obj"
        if not obj.exists():
            text = (r.stdout + r.stderr).strip()
            return dict(
                ok=False,
                error=text[-600:]
                + "\n(daocheck exit code %d (0x%08X))"
                % (r.returncode, r.returncode & 0xFFFFFFFF),
            )
        results = _parse_json_list(r.stdout)
        if results is None:
            return dict(
                ok=False,
                error="checker output unreadable: "
                + (r.stdout + r.stderr).strip()[-300:],
                results=None,
            )
        out_obj.parent.mkdir(parents=True, exist_ok=True)
        shutil.copyfile(obj, out_obj)
        _compact_results(results)
        return dict(ok=True, error=None, results=results)
    finally:
        shutil.rmtree(wd, ignore_errors=True)


def pch_obj_id(pch_info):
    """The <Name>PCH.obj a Bucket B consumer is compiled against: its path and content."""
    return "%s:%s" % (pch_info.get("obj_path", ""), pch_info.get("obj_sha1", ""))


# rel -> content signature (source + project-header closure bytes) that plan() hashed; compile checks it
# again after compiling (a unit edited meanwhile is never published under the hash of its old content).
PLAN_SIG = {}


def content_sig(src):
    """Digest of the bytes a compile of src reads: the source and its project-header closure, read now."""
    return Deps(ROOT).digest(src, "")


def guarded_compile(fn, f, rel, out_obj, work):
    """fn(f, rel, out_obj, work), but a unit whose source or header changed while compiling is a failed
    build (no object kept, nothing published to the cache, the next run builds it again)."""
    row = fn(f, rel, out_obj, work)
    want = PLAN_SIG.get(rel)
    if want is not None and content_sig(f) != want:
        out_obj.unlink(missing_ok=True)
        return dict(
            ok=False,
            error="source or header changed while compiling; not recorded (rebuild)",
        )
    return row


def plan(kind, manifest, only=None, force=False):
    """(files, {file: rel}, [(file, rel, hash)] to build): the units whose object is missing, failed, or older than
    their content hash (the flags, the source, every project header it includes, the checker). The one rule
    tools/link/measure_link.py checks its objects by (stale())."""
    objs = LINK / kind / "objs"
    deps = Deps(ROOT)
    checker = ""
    nm_stamp = ""
    if kind == "plain":
        checker = hashlib.sha1(
            b"".join((ROOT / "tools" / f).read_bytes() for f in CHECKER_FILES)
        ).hexdigest()
        nm_path = nonmatching.registry_path()
        if nm_path.exists():
            nm_stamp = hashlib.sha1(nm_path.read_bytes()).hexdigest()
    # the src units (excluding project PCH creator TUs built by tools/pch_build.py),
    # and the data the build reads from the exe (tools/extract_keys.py: build/generated/keys.cpp)
    src_files = [
        f
        for f in sorted((ROOT / "src").rglob("*.cpp"))
        if not pch_build.is_pch_source(f, ROOT) and daodb.unity_owner(f) is None
    ]
    files = src_files + extract_keys.generate()
    rels = {f: f.relative_to(ROOT).as_posix() for f in files}
    if only:
        files = [f for f in files if re.search(only, rels[f])]
    pch_reg = pch_build.discover_pchs(ROOT)
    pch_deps = pch_build.HeaderDeps(ROOT) if pch_reg else None
    todo = []
    for f in files:
        rel = rels[f]
        flags = daocheck.source_flags(f)
        extra = kind + "|" + flags + "|" + checker
        raw = deps._read(f)
        if nm_stamp and b"NONMATCHING" in raw:
            extra += "|nm:" + nm_stamp
        if pch_reg and b"PCH" in raw:
            text = raw.decode("utf-8", "replace")
            spec = pch_build.detect_pch(f, text=text, root=ROOT, registry=pch_reg)
            if spec is not None:
                pplan = pch_build.compute_pch_plan(
                    spec,
                    flags,
                    toolchain=pch_build.unit_toolchain(text),
                    deps=pch_deps,
                    root=ROOT,
                )
                extra += "|pch:" + pplan["hash"]
        h = deps.digest(f, extra)
        PLAN_SIG[rel] = deps.digest(f, "")
        row = manifest.get(rel)
        if (
            force
            or not row
            or not row.get("ok")
            or row.get("hash") != h
            or not (objs / (rel + ".obj")).exists()
        ):
            todo.append((f, rel, h))
    return files, rels, todo


def stale(kind="plain", only=None):
    """The units (src-relative paths) whose object does not match the current sources and headers, and the units
    whose object is gone from the tree (a deleted source still in the manifest)."""
    mpath = LINK / kind / "manifest.json"
    manifest = json.loads(mpath.read_text(encoding="utf-8")) if mpath.exists() else {}
    files, rels, todo = plan(kind, manifest, only)
    live = set(rels.values())
    return sorted(rel for _f, rel, _h in todo) + sorted(
        r for r in manifest if r not in live
    )


def build(kind, jobs, only, force, use_cache=True):
    base = LINK / kind
    objs, work = base / "objs", base / "work"
    work.mkdir(parents=True, exist_ok=True)
    mpath = base / "manifest.json"
    manifest = json.loads(mpath.read_text(encoding="utf-8")) if mpath.exists() else {}
    for row in manifest.values():
        if isinstance(row, dict) and row.get("results"):
            _compact_results(row["results"])
    files, rels, todo = plan(kind, manifest, only, force)
    live = set(rels.values())
    for rel in [
        r for r in manifest if r not in live
    ]:  # a source that is gone: its object goes too
        (objs / (rel + ".obj")).unlink(missing_ok=True)
        del manifest[rel]

    # Pre-build every needed per-project PCH before the parallel .obj pool so workers
    # run at full speed with zero lock contention and pure_link.py gets pch_manifest.json.
    pch_by_src, pch_records, pch_errors = pch_build.prebuild_for_sources(
        files,
        daocheck.source_flags,
        jobs=min(jobs, 8),
        force=force,
        root=ROOT,
        manifest_path=base / "pch_manifest.json",
        merge_manifest=bool(only),
    )
    if pch_records:
        n_cached = sum(1 for r in pch_records if r.get("cached"))
        print(
            "[%s] PCH: %d ready (%d cached, %d built, %d failed)"
            % (
                kind,
                len(pch_records),
                n_cached,
                len(pch_records) - n_cached - len(pch_errors),
                len(pch_errors),
            ),
            flush=True,
        )
    if pch_errors:
        for khash, pname, err in pch_errors:
            print(
                "[%s] PCH FAIL %s (%s):\n%s" % (kind, pname, khash, err),
                file=sys.stderr,
                flush=True,
            )
        raise SystemExit(1)

    # A Bucket B (/Z7 or /Zi) consumer's .debug$T LF_PRECOMP names the exact <Name>PCH.obj (path and
    # signature) it was compiled against, and each PCH build is its own directory: a consumer whose row
    # records another build than the committed one (rebuilt here, forced by another process, or built
    # by an older tools/pch_build.py) is compiled again, or pure_link.py would hit LNK4206.
    todo_rels = {rel for _f, rel, _h in todo}
    file_by_rel = {rel: f for f, rel in rels.items()}
    for rel, info in sorted(pch_by_src.items()):
        if info.get("bucket") != "B" or rel in todo_rels or rel not in file_by_rel:
            continue
        row = manifest.get(rel) or {}
        if row.get("hash") and row.get("pch_obj") != pch_obj_id(info):
            todo.append((file_by_rel[rel], rel, row["hash"]))

    print(
        "[%s] %d units, %d to build (%d jobs)" % (kind, len(files), len(todo), jobs),
        flush=True,
    )
    fn = compile_plain
    t0, done, failed, reused = time.time(), 0, 0, 0
    cdir = cache_dir() if use_cache and not force else None
    stamp = library_stamp() if cdir else ""

    def one(item):
        f, rel, h = item
        out = objs / (rel + ".obj")
        out.unlink(missing_ok=True)
        cache_extra = ""
        pch_info = pch_by_src.get(rel)
        if pch_info and pch_info.get("bucket") == "B":
            # Bucket B (/Z7 or /Zi) consumer objects embed the exact path and build signature
            # of <Name>PCH.obj; include both in the shared objcache key to prevent LNK4206.
            cache_extra = "|pchobj:" + pch_obj_id(pch_info)
        # VC8's output depends on the length of the checkout's path (cl gets absolute paths; the order of some
        # COMDATs, e.g. adjustor thunks, follows its heap layout): one unit compiled in checkouts whose paths
        # differ in length gives different objects. Only share objects between checkouts of equal path length.
        cache_extra += "|rootlen:%d" % len(str(ROOT))
        key = (
            hashlib.sha1((h + "|" + stamp + cache_extra).encode()).hexdigest()
            if cdir
            else None
        )
        if cdir:
            row, reused = cached_compile(
                cdir, key, out, lambda: guarded_compile(fn, f, rel, out, work)
            )
        else:
            row, reused = guarded_compile(fn, f, rel, out, work), False
        row["hash"] = h
        row["cached"] = reused
        if pch_info and pch_info.get("bucket") == "B":
            row["pch_obj"] = pch_obj_id(pch_info)
        return rel, row

    with ThreadPoolExecutor(jobs) as ex:
        for rel, row in ex.map(one, todo):
            reused += bool(row.pop("cached", False))
            manifest[rel] = row
            done += 1
            failed += not row["ok"]
            if done % 500 == 0:
                mpath.write_text(json.dumps(manifest), encoding="utf-8")
                print(
                    "  [%s] %d/%d (%d failed) %.0f s"
                    % (kind, done, len(todo), failed, time.time() - t0),
                    flush=True,
                )
    mpath.write_text(json.dumps(manifest), encoding="utf-8")
    ok = sum(1 for r in manifest.values() if r.get("ok"))
    print(
        "[%s] built %d (%d failed, %d from the shared cache) in %.0f s; %d of %d units have an object"
        % (kind, done, failed, reused, time.time() - t0, ok, len(manifest)),
        flush=True,
    )
    return manifest


def main():
    ap = argparse.ArgumentParser(
        description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter
    )
    ap.add_argument("--set", default="plain", choices=["plain"])
    ap.add_argument("--jobs", type=int, default=18)
    ap.add_argument(
        "--only", help="a regex on src paths: build only those (for trials)"
    )
    ap.add_argument(
        "--force",
        action="store_true",
        help="rebuild even when the hash is unchanged (no cache)",
    )
    ap.add_argument(
        "--no-cache",
        action="store_true",
        help="compile every unit to build; neither read nor fill the cache",
    )
    a = ap.parse_args()
    manifest = build(a.set, max(1, a.jobs), a.only, a.force, use_cache=not a.no_cache)
    failed = sorted(
        rel
        for rel, r in manifest.items()
        if (not a.only or re.search(a.only, rel)) and not r.get("ok")
    )
    if failed:
        print(
            "[%s] FAIL: %d unit(s) failed to build: %s"
            % (a.set, len(failed), ", ".join(failed[:20])),
            file=sys.stderr,
            flush=True,
        )
        sys.exit(1)


if __name__ == "__main__":
    main()
