"""MSVC's transitive project includes, cached by translation unit and its inputs."""

from concurrent.futures import ThreadPoolExecutor
import json
import os
import re
from pathlib import Path
import subprocess
import time

import daocheck
import source_jobs as jobs


def inventory(repo):
    files = {}
    for directory in ("include", "src"):
        pending = [repo / directory]
        while pending:
            with os.scandir(pending.pop()) as entries:
                for entry in entries:
                    if entry.is_dir():
                        pending.append(entry.path)
                    elif entry.is_file():
                        stat = entry.stat()
                        rel = os.path.relpath(entry.path, repo).replace("\\", "/")
                        files[rel] = [stat.st_mtime_ns, stat.st_size]
    return files


def compiler_includes(repo, src, include_root=None, *, sdk_recovery=False):
    # /E puts the preprocessed C++ on stdout and /showIncludes on stderr.
    compiler = daocheck.MSVC / "VC/Bin/cl.exe"
    env = daocheck.compiler_environment(repo / "build", repo)
    flags = daocheck.source_flags(src).split()
    if include_root:
        flags.insert(0, "/I" + str(include_root))
    cmd = [str(compiler), "/nologo", *flags, "/showIncludes", "/E", str(src)]
    prefix = "Note: including file:"
    paths, recovered = set(), []
    while True:
        result = subprocess.run(
            cmd,
            cwd=repo,
            env=env,
            stdout=subprocess.DEVNULL,
            stderr=subprocess.PIPE,
            text=True,
            errors="replace",
            timeout=300,
            creationflags=getattr(subprocess, "BELOW_NORMAL_PRIORITY_CLASS", 0),
            check=False,
        )
        lines = result.stderr.splitlines()
        paths.update(
            os.path.normcase(os.path.normpath(line[len(prefix) :].strip()))
            for line in lines
            if line.startswith(prefix)
        )
        if result.returncode == 0 and src.name in lines:
            return paths, recovered
        errors = " ".join(line for line in lines if not line.startswith(prefix))
        missing = re.search(
            r"fatal error C1083: Cannot open include file: '([^']+)'", errors
        )
        # Some filed SDK sources reference sibling tools headers which were present in
        # their original scratch folder. Keep the standard trace, then complete it using
        # the actual SDK file, searched last. Verification always uses the unmodified flags.
        if (
            sdk_recovery
            and missing
            and missing[1] not in recovered
            and Path(missing[1]).name == missing[1]
        ):
            address = re.match(r"0x[0-9a-fA-F]{8}(?=_)", src.name)
            packet = repo / "scratch" / address[0] if address else None
            companion = packet / missing[1] if packet else None
            hits = (
                [companion]
                if companion and companion.is_file()
                else list(daocheck.PHYSX.rglob(missing[1]))
            )
            if len(hits) == 1:
                recovered.append(missing[1])
                env["INCLUDE"] += ";" + str(hits[0].parent)
                continue
        raise ValueError(
            "incomplete MSVC include trace for " + src.name + ": " + errors[-900:]
        )


def trace(repo, rel, names):
    deps, external = set(), set()
    paths, recovered = compiler_includes(repo, repo / rel, sdk_recovery=True)
    for path in paths:
        if path in names:
            deps.add(names[path])
        else:
            external.add(os.path.basename(path))
    return rel, sorted(deps), external, recovered


def refresh(repo, cache=None):
    """Call under the filing lock for a filing decision. Atomic cache writes can also warm it offline."""
    cache = cache or repo / "build/consolidate/include-map.json"
    cache.parent.mkdir(parents=True, exist_ok=True)
    # Worker previews can warm the cache without the filing lock. Only one process
    # should issue the cold compiler scans, and an older snapshot must not win a race.
    lock = jobs.FileLock(cache.with_suffix(".lock"))
    while not lock.acquire():
        time.sleep(0.1)
    try:
        return refresh_locked(repo, cache)
    finally:
        lock.close()


def refresh_locked(repo, cache):
    state = jobs.read(cache, {})
    files = inventory(repo)
    old = state.get("files", {})
    units = {r for r in files if r.startswith("src/") and r.lower().endswith(".cpp")}
    config = [
        2,
        str(repo),
        str(daocheck.MSVC),
        daocheck.DEFAULT_FLAGS,
        list(map(str, daocheck.PHYSX_INCLUDE + daocheck.THIRD_PARTY_INCLUDE)),
        os.environ.get("CL"),
        os.environ.get("_CL_"),
    ]
    changed = {r for r in files if files[r] != old.get(r)} | (old.keys() - files.keys())
    # A newly added file can shadow a previously resolved include on an earlier search path.
    added = files.keys() - old.keys()
    previous = state.get("units", {}) if state.get("config") == config else {}
    external = set(state.get("external", ()))
    added_names = {Path(p).name.lower() for p in added}
    if not external.isdisjoint(added_names):
        previous = {}
    rows = {
        r: deps
        for r, deps in previous.items()
        if r in units
        and r not in changed
        and r not in state.get("sdk_recovery", {})
        and changed.isdisjoint(deps)
        and all(Path(p).name.lower() not in added_names for p in deps)
    }
    dirty = sorted(units - rows.keys())
    recovery = {r: h for r, h in state.get("sdk_recovery", {}).items() if r in rows}
    errors = []
    if dirty:
        names = {os.path.normcase(str(repo / r)): r for r in files}
        with ThreadPoolExecutor(max_workers=12) as pool:
            for future in [pool.submit(trace, repo, r, names) for r in dirty]:
                try:
                    rel, deps, sdk, supplementary = future.result()
                    if supplementary:
                        recovery[rel] = supplementary
                    rows[rel] = deps
                    external.update(sdk)
                except (OSError, ValueError, subprocess.SubprocessError) as exc:
                    errors.append(str(exc))
    if changed or dirty or previous.keys() - units:
        jobs.put(
            cache,
            json.dumps(
                dict(
                    config=config,
                    files=files,
                    units=rows,
                    external=sorted(external),
                    sdk_recovery=recovery,
                ),
                separators=(",", ":"),
            ).encode(),
        )
    if errors:
        raise ValueError("; ".join(errors[:3]))
    return rows
