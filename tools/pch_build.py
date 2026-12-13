#!/usr/bin/env python3
"""Per-project Visual C++ 2005 SP1 precompiled header (PCH) builder and cache manager.

Replaces per-file `#pragma hdrstop` stubs with real Visual Studio per-project PCHs:
  - Header:  include/PCH/<Name>PCH.h      (e.g. include/PCH/CorePCH.h)
  - Creator: src/<Subsys>/<Name>PCH.cpp   (e.g. src/Core/CorePCH.cpp)
  - Output:  build/pch/<hash>/<build>/<Name>PCH.pch + <Name>PCH.obj, committed by build/pch/<hash>/current.json

How consumers opt in:
  A consumer .cpp places `#include "PCH/<Name>PCH.h"` as its first non-comment `#include`.
  `pch_build.py` builds ONE `<Name>PCH.pch` + `<Name>PCH.obj` per unique
  `(pch_name, normalized_flags, bucket, toolchain, transitive_headers)` tuple, then supplies:
    - `/YuPCH/<Name>PCH.h /Fp<pch_path>` (plus `/Fd<pdb_path>` only if explicit `/Zi` is used)
      for every consumer .cpp compile
    - `<Name>PCH.obj` paths for `tools/link/pure_link.py` so VC8 `link.exe /DEBUG /OPT:REF /OPT:ICF`
      resolves Bucket B (`/Z7`) `.debug$T` `LF_PRECOMP` records against `.debug$P` cleanly
      with zero LNK2011, zero LNK2001 (PchSym), zero LNK4206, zero LNK4099, and zero C4653.

Cache safety (any number of processes, threads and worktrees at once):
  - Readers take no lock. A build directory is compiled once, committed by atomically replacing
    current.json, and never written again; a forced rebuild makes a new build directory. A reader
    therefore sees a complete committed build or none, never a partial or foreign one.
  - One process at a time compiles a missing entry (<hash>.build.lock, which no reader needs; other
    builders wait for its commit instead of compiling it again). The entry lock <hash>.lock is held only
    to re-check and replace current.json, never while compiling.
  - The key includes the content of the PCH header's whole project-header closure, and a build whose
    headers changed while cl.exe ran is not committed.
  - DAO_PCH_CACHE_ROOT moves the cache (isolated caches for tests: tools/pch_stress.py).

Note on VC8 `/Yl-`:
  Do NOT pass `/Yl-` to VC8 `cl.exe`: in VC8 SP1, `/Yl<symbol>` treats `-` as a literal symbol
  name and injects `___@@_PchSym_...@-` into `.bss`. Omitting `/Yl-` produces zero `PchSym`
  symbols and zero extra `.text`/`.rdata` bytes under `/OPT:REF`.

CLI usage:
  python tools/pch_build.py --list
  python tools/pch_build.py --scan
  python tools/pch_build.py --build CorePCH [--bucket A|B|both] [--flags "..."] [--force]
  python tools/pch_build.py --self-test
"""

import argparse
from concurrent.futures import ThreadPoolExecutor
import contextlib
import hashlib
import json
import os
from pathlib import Path
import re
import shutil
import subprocess
import sys
import tempfile
import threading
import time

if os.name == "nt":
    import msvcrt

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
import daodb  # noqa: E402

PCH_VERSION = "pch_v2"
DEFAULT_FLAGS = os.environ.get("DAO_FLAGS", "/O2 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR")
DEFAULT_MSVC = Path(os.environ.get("DAO_MSVC8_ROOT", r"C:\toolchains\msvc8"))
TOOLCHAINS = {
    "rtm": Path(os.environ.get("DAO_MSVC8_RTM_ROOT", r"C:\toolchains\msvc8-rtm")),
}
NO_WINDOW_LOW = 0x08000000 | 0x00004000
# An entry's build directory is committed by pointing <hash>/current.json at it; superseded builds stay
# readable this long (a reader may still be compiling against one) before _prune_builds removes them.
CURRENT = "current.json"
BUILD_KEEP_SECONDS = 6 * 3600
CL_TIMEOUT = float(os.environ.get("DAO_PCH_CL_TIMEOUT", 1800))
CL_ATTEMPTS = 3  # a cl.exe killed from outside (or that could not start) is run again

PHYSX = Path(
    os.environ.get(
        "DAO_PHYSX_ROOT",
        r"C:\toolchains\physx281\PFiles\NVIDIA Corporation\NVIDIA PhysX SDK\v2.8.1",
    )
)
FMOD = Path(os.environ.get("DAO_FMOD_ROOT", r"C:\toolchains\fmod-4.24.16"))

INCLUDE_RE = re.compile(r'^[ \t]*#[ \t]*include[ \t]*([<"])([^">]+)[">]', re.M)
PCH_INCLUDE_RE = re.compile(r'^(?:PCH/)?([A-Za-z0-9_]+PCH)\.h$')
TOOLCHAIN_RE = re.compile(r"^[ \t]*//[ \t]*TOOLCHAIN:[ \t]*(\w+)[ \t]*$", re.M)
# Leading comment/whitespace stripper for finding the first non-comment #include.
_COMMENT_OR_WS_RE = re.compile(
    r"(?:[ \t\r\n]+|//[^\n]*(?:\n|$)|/\*.*?\*/)+", re.S
)
_FIRST_INCLUDE_RE = re.compile(r'#[ \t]*include[ \t]*"([^"]+)"')
_PER_FILE_FLAG_PREFIXES = (
    "/Fo",
    "/Fa",
    "/FA",
    "/Fp",
    "/Yc",
    "/Yu",
    "/Fd",
    "/Yl",
)
_PER_FILE_EXACT_FLAGS = frozenset(("/c", "/nologo", "/showIncludes"))

# Windows exit codes of a cl.exe that stopped without printing a diagnostic (killed, crashed, or never started)
_EXIT_MEANING = {
    0xFFFFFFFF: "killed by another process: Stop-Process -Force / TerminateProcess",
    0x00000001: "no diagnostic; taskkill /F kills with this code",
    0xC0000005: "access violation",
    0xC0000017: "out of memory (STATUS_NO_MEMORY)",
    0xC000012D: "commit limit reached (STATUS_COMMITMENT_LIMIT)",
    0xC0000135: "a DLL was not found (STATUS_DLL_NOT_FOUND)",
    0xC0000142: "a DLL failed to initialize (STATUS_DLL_INIT_FAILED)",
    0xC000013A: "stopped by Ctrl+C or its console closing (STATUS_CONTROL_C_EXIT)",
    0xC00000FD: "stack overflow",
    0xC0000409: "stack buffer overrun",
    0xC0000374: "heap corruption",
}
# what cl.exe prints for a real error: "error C2065", "fatal error C1083", "Command line error D8016"
_DIAGNOSTIC = re.compile(r"\berror [A-Z]+\d+\b|INTERNAL COMPILER ERROR")


def silent_failure(code, out):
    """True when cl.exe failed without printing an error: it was killed, crashed or never ran, so the
    source was never judged (a real compile error always prints one)."""
    return code != 0 and not any(_DIAGNOSTIC.search(line) for line in out.splitlines())


def explain_exit(code, out, what="cl.exe"):
    """`out` plus a line naming the exit code when a failed compile printed no error of its own,
    so a failure never reports as an empty COMPILE ERROR."""
    if not silent_failure(code, out):
        return out
    u = code & 0xFFFFFFFF
    why = _EXIT_MEANING.get(
        u, "killed or crashed" if u >= 0xC0000000 else "no diagnostic"
    )
    line = "%s exited with code %d (0x%08X: %s) without printing an error" % (
        what,
        u - (1 << 32) if u >= 1 << 31 else u,
        u,
        why,
    )
    return (out + "\n" + line) if out else line


_THREAD_LOCKS_GUARD = threading.Lock()
_THREAD_LOCKS = {}


def _get_thread_lock(key):
    with _THREAD_LOCKS_GUARD:
        lock = _THREAD_LOCKS.get(key)
        if lock is None:
            lock = threading.Lock()
            _THREAD_LOCKS[key] = lock
        return lock


@contextlib.contextmanager
def file_lock(lock_path, timeout=600.0):
    """Cross-thread AND cross-process exclusive lock on `lock_path`; yields True once held.

    With `timeout=0` it only tries: yields False at once when another thread or process holds it.
    The OS drops a dead holder's lock. Entry commit locks are held for milliseconds, so running into
    the timeout means a stuck process, and the TimeoutError names the lock.
    """
    lock_path = Path(lock_path)
    lock_path.parent.mkdir(parents=True, exist_ok=True)
    tlock = _get_thread_lock(str(lock_path).lower())
    deadline = time.monotonic() + timeout

    def expired(who):
        if timeout <= 0:
            return True
        if time.monotonic() >= deadline:
            raise TimeoutError(
                f"PCH lock {lock_path} held by another {who} for over {timeout:.0f} s"
            )
        return False

    while not (
        tlock.acquire(timeout=0.2) if timeout > 0 else tlock.acquire(blocking=False)
    ):
        if expired("thread"):
            yield False
            return
    try:
        fh = open(lock_path, "a+b")
        try:
            if os.name == "nt":
                # Ensure at least 1 byte exists for msvcrt.locking on byte 0.
                fh.seek(0, os.SEEK_END)
                if fh.tell() == 0:
                    fh.write(b"\0")
                    fh.flush()
                while True:
                    try:
                        fh.seek(0)
                        msvcrt.locking(fh.fileno(), msvcrt.LK_NBLCK, 1)
                        break
                    except OSError:
                        if expired("process"):
                            yield False
                            return
                        time.sleep(0.02)
            try:
                yield True
            finally:
                if os.name == "nt":
                    try:
                        fh.seek(0)
                        msvcrt.locking(fh.fileno(), msvcrt.LK_UNLCK, 1)
                    except OSError:
                        pass
        finally:
            fh.close()
    finally:
        tlock.release()


class HeaderDeps:
    """Transitive project-header closure reader (cached per header path)."""

    def __init__(self, root=ROOT, env=None):
        self.root = Path(root).resolve()
        self.inc = self.root / "include"
        overlay = (os.environ if env is None else env).get("DAO_PCH_OVERLAY")
        self.overlay = Path(overlay).resolve() if overlay else None
        self.includes = [self.overlay, self.inc] if self.overlay else [self.inc]
        self.cache = {}
        self.text = {}

    def read(self, p):
        p = Path(p).resolve()
        if p not in self.text:
            try:
                self.text[p] = p.read_bytes()
            except OSError:
                self.text[p] = b""
        return self.text[p]

    def direct(self, p):
        p = Path(p).resolve()
        if p in self.cache:
            return self.cache[p]
        out = []
        for quote, raw_name in INCLUDE_RE.findall(
            self.read(p).decode("utf-8", "replace")
        ):
            name = raw_name.replace("\\", "/")
            dirs = [p.parent, *self.includes] if quote == '"' else self.includes
            cands = (d / name for d in dirs)
            for c in cands:
                if c.is_file():
                    out.append(c.resolve())
                    break
        self.cache[p] = out
        return out

    def closure(self, p):
        seen, stack = set(), [Path(p).resolve()]
        while stack:
            q = stack.pop()
            for d in self.direct(q):
                if d not in seen:
                    seen.add(d)
                    stack.append(d)
        return seen

    def digest(self, entry_paths):
        h = hashlib.sha1()
        all_files = set()
        if self.overlay:
            # Never publish a private /Yc build as a checkout PCH, even for identical files.
            h.update(str(self.overlay).encode("utf-8") + b"\0")
        for ep in entry_paths:
            if ep is None:
                continue
            rp = Path(ep).resolve()
            # discover_pchs records the canonical header even when /I overrides it.
            if self.overlay and rp.is_relative_to(self.inc):
                private = self.overlay / rp.relative_to(self.inc)
                if private.is_file():
                    rp = private.resolve()
            all_files.add(rp)
            all_files.update(self.closure(rp))
        for d in sorted(all_files):
            rel = (
                d.relative_to(self.root).as_posix()
                if self.root in d.parents
                else str(d)
            )
            h.update(rel.encode("utf-8"))
            h.update(b"\0")
            h.update(self.read(d))
            h.update(b"\0")
        return h.hexdigest()


def _sdk_include_dirs():
    physx = [
        p
        for p in (
            PHYSX / "SDKs" / d / "include"
            for d in ("Physics", "Foundation", "PhysXLoader", "NxCharacter", "Cooking")
        )
        if p.is_dir()
    ]
    fmod = [
        p
        for p in (FMOD / "api" / "inc", FMOD / "fmoddesignerapi" / "api" / "inc")
        if p.is_dir()
    ]
    return physx + fmod + daodb.third_party_include()


DXSDK = Path(os.environ.get("DAO_DXSDK_ROOT", r"C:\toolchains\dxsdk-nov2007\x"))


def include_dirs(msvc_root=None, root=ROOT):
    """The ONE definition of the project's compiler include path (every tool that runs cl or clang uses it).

    The checkout's include/, the compiler's headers, the platform SDK, the middleware SDKs, and the DirectX SDK
    LAST: it has headers the platform SDK lacks (dinput.h) and its copies of the platform ones come later, so
    nothing that resolves without it can change."""
    msvc = Path(msvc_root or DEFAULT_MSVC)
    dirs = [
        Path(root).resolve() / "include",
        msvc / "VC" / "INCLUDE",
        msvc / "SDK" / "Include",
    ] + _sdk_include_dirs()
    dx = DXSDK / "Include"
    if dx.is_dir():
        dirs.append(dx)
    return dirs


def compiler_environment(workdir, msvc_root=None, root=ROOT):
    """Build VC8 compiler environment matching tools/daocheck.py without circular imports."""
    msvc = Path(msvc_root or DEFAULT_MSVC)
    env = os.environ.copy()
    inc_dirs = include_dirs(msvc, root)
    env.update(
        INCLUDE=";".join(str(p) for p in inc_dirs),
        LIB=";".join(str(p) for p in (msvc / "VC" / "LIB", msvc / "SDK" / "Lib")),
        PATH=str(msvc / "VC" / "Bin") + os.pathsep + env.get("PATH", ""),
        TMP=str(workdir),
        TEMP=str(workdir),
    )
    return env


def unit_toolchain(text):
    """Resolve `// TOOLCHAIN: <name>` to MSVC root (default: SP1)."""
    m = TOOLCHAIN_RE.search(text or "")
    if not m:
        return DEFAULT_MSVC
    name = m.group(1).lower()
    if name not in TOOLCHAINS:
        raise ValueError(
            "unknown // TOOLCHAIN: %s (known: %s)"
            % (m.group(1), ", ".join(sorted(TOOLCHAINS)))
        )
    return TOOLCHAINS[name]


def discover_pchs(root=ROOT):
    """Discover all registered project PCHs: include/PCH/<Name>PCH.h <-> src/<Subsys>/<Name>PCH.cpp."""
    root = Path(root).resolve()
    pch_inc_dir = root / "include" / "PCH"
    src_dir = root / "src"
    creators = {}
    if src_dir.is_dir():
        for cpp in sorted(src_dir.rglob("*PCH.cpp")):
            if cpp.name.endswith("PCH.cpp"):
                creators.setdefault(cpp.stem, cpp.resolve())
    registry = {}
    if pch_inc_dir.is_dir():
        for hdr in sorted(pch_inc_dir.glob("*PCH.h")):
            if not hdr.name.endswith("PCH.h"):
                continue
            name = hdr.stem
            registry[name] = {
                "name": name,
                "header_rel": f"PCH/{hdr.name}",
                "header_path": hdr.resolve(),
                "creator_cpp": creators.get(name),
            }
    return registry


def is_pch_source(src, root=ROOT):
    """True when `src` is a project PCH creator TU (`src/<Subsys>/<Name>PCH.cpp` matching `include/PCH/<Name>PCH.h`)."""
    p = Path(src)
    if not p.name.endswith("PCH.cpp"):
        return False
    root = Path(root).resolve()
    return (root / "include" / "PCH" / (p.stem + ".h")).is_file()


def is_pch_obj_rel(rel_posix, root=ROOT):
    """True when an objs-relative path (`src/Core/CorePCH.cpp.obj`) corresponds to a PCH creator TU."""
    s = str(rel_posix).replace("\\", "/")
    if not s.endswith("PCH.cpp.obj"):
        return False
    stem = Path(s[:-4]).stem  # strip .obj -> CorePCH.cpp -> CorePCH
    return (Path(root).resolve() / "include" / "PCH" / (stem + ".h")).is_file()


def first_include_after_comments(text):
    """Return the first quoted `#include "..."` directive if it is the first non-comment preprocessor/code line,
    or the first non-comment `#include "..."` directive in the file's leading directive preamble."""
    pos = 0
    n = len(text)
    while pos < n:
        m = _COMMENT_OR_WS_RE.match(text, pos)
        if m:
            pos = m.end()
            continue
        if text.startswith("#", pos):
            inc = _FIRST_INCLUDE_RE.match(text, pos)
            if inc:
                return inc.group(1).replace("\\", "/")
            # Stop at any non-include directive (e.g. #define / #pragma) ONLY after checking if it's an include:
            # Wait: allow leading `#define` / `#undef`? In VC8, `/Yu"PCH/NamePCH.h"` ignores ALL code/directives
            # before `#include "PCH/NamePCH.h"`, so require `#include "PCH/<Name>PCH.h"` to be the first non-comment
            # `#include` (even if preceded by `#pragma once` or nothing, and stop on C++ code).
            nl = text.find("\n", pos)
            if nl < 0:
                break
            pos = nl + 1
            continue
        # Non-comment, non-preprocessor token reached before any #include
        break
    return None


def detect_pch(src, text=None, root=ROOT, registry=None):
    """Detect whether consumer `src` uses a registered project PCH.

    Returns the PCH spec dict `{name, header_rel, header_path, creator_cpp}` or `None`.
    Always returns `None` for PCH creator files (`*PCH.cpp`) themselves.
    """
    src_path = Path(src)
    if is_pch_source(src_path, root=root):
        return None
    if text is None:
        try:
            text = src_path.read_text(encoding="utf-8", errors="replace")
        except OSError:
            return None
    first_inc = first_include_after_comments(text)
    if not first_inc:
        return None
    m = PCH_INCLUDE_RE.match(first_inc)
    if not m:
        return None
    name = m.group(1)
    reg = registry if registry is not None else discover_pchs(root=root)
    spec = reg.get(name)
    if spec is None:
        return None
    # Match canonical `"PCH/<Name>PCH.h"` or registered `"<Name>PCH.h"` (preserve the exact spelling for /Yu).
    out = dict(spec)
    out["include_spelling"] = first_inc
    return out


def normalize_flags(flags):
    """Split and normalize compiler flags for PCH cache keying.

    Returns `(pch_flags, bucket, debug_mode)`:
      - `pch_flags`: list of compiler flags relevant to `.pch` generation (output/PCH/listing flags stripped)
      - `bucket`: `"B"` if `/Z7` or `/Zi` is present, else `"A"`
      - `debug_mode`: `"Z7"`, `"Zi"`, or `"none"`
    """
    toks = flags.split() if isinstance(flags, str) else list(flags)
    out = []
    debug_mode = "none"
    for tok in toks:
        if not tok:
            continue
        if tok in _PER_FILE_EXACT_FLAGS:
            continue
        if any(tok.startswith(pfx) for pfx in _PER_FILE_FLAG_PREFIXES):
            continue
        if tok == "/Z7":
            debug_mode = "Z7"
        elif tok == "/Zi":
            debug_mode = "Zi"
        out.append(tok)
    bucket = "B" if debug_mode in ("Z7", "Zi") else "A"
    return out, bucket, debug_mode


def pch_cache_root(root=ROOT):
    """build/pch of this checkout; DAO_PCH_CACHE_ROOT overrides it (isolated caches for tests)."""
    override = os.environ.get("DAO_PCH_CACHE_ROOT")
    if override:
        return Path(override).resolve()
    return Path(root).resolve() / "build" / "pch"


def compute_pch_plan(spec, flags, toolchain=None, deps=None, root=ROOT):
    """Compute the deterministic cache key and entry paths for a `(spec, flags, toolchain)` PCH build.

    The key covers the full content of the PCH header's project-header closure, so two checkouts (or two
    moments of one checkout) with different PCH header contents never share an entry.
    """
    root = Path(root).resolve()
    msvc = Path(toolchain or DEFAULT_MSVC).resolve()
    pch_flags, bucket, debug_mode = normalize_flags(flags)
    hdeps = deps if deps is not None else HeaderDeps(root)
    entry_paths = [Path(spec["header_path"])]
    if spec.get("creator_cpp") and Path(spec["creator_cpp"]).is_file():
        entry_paths.append(Path(spec["creator_cpp"]))
    header_digest = hdeps.digest(entry_paths)

    h = hashlib.sha1()
    parts = [
        PCH_VERSION,
        spec["name"],
        spec["header_rel"],
        bucket,
        debug_mode,
        " ".join(pch_flags),
        str(msvc).lower(),
        header_digest,
    ]
    h.update("|".join(parts).encode("utf-8"))
    key_hash = h.hexdigest()[:16]

    pch_dir = pch_cache_root(root) / key_hash
    return {
        "hash": key_hash,
        "pch_name": spec["name"],
        "header_rel": spec["header_rel"],
        "header_path": Path(spec["header_path"]),
        "creator_cpp": Path(spec["creator_cpp"]) if spec.get("creator_cpp") else None,
        "entry_paths": entry_paths,
        "bucket": bucket,
        "debug_mode": debug_mode,
        "pch_flags": pch_flags,
        "toolchain": msvc,
        "header_digest": header_digest,
        "root": root,
        "pch_dir": pch_dir,
        "meta_path": pch_dir / CURRENT,
        "lock_path": pch_cache_root(root) / f"{key_hash}.lock",
        "build_lock_path": pch_cache_root(root) / f"{key_hash}.build.lock",
    }


def _file_sha1(path):
    h = hashlib.sha1()
    with open(path, "rb") as f:
        while True:
            chunk = f.read(65536)
            if not chunk:
                break
            h.update(chunk)
    return h.hexdigest()


def _build_files(plan, build_id):
    """`(dir, pch, obj, pdb)` of one immutable build of `plan`'s entry (pdb only under /Zi)."""
    d = plan["pch_dir"] / build_id
    n = plan["pch_name"]
    pdb = d / f"{n}.pdb" if plan["debug_mode"] == "Zi" else None
    return d, d / f"{n}.pch", d / f"{n}.obj", pdb


def _read_json(path, tries=100):
    """The JSON in `path`, or None when it is absent. Retries while a writer's os.replace holds it."""
    for _ in range(tries):
        try:
            return json.loads(Path(path).read_text(encoding="utf-8"))
        except FileNotFoundError:
            return None
        except (PermissionError, ValueError):
            time.sleep(0.02)
    return None


def replace_retry(src, dst, tries=250):
    """os.replace(src, dst), retried while a reader still has `dst` open (Windows refuses the replace
    then); on giving up `src` is removed and the error raised."""
    for attempt in range(tries):
        try:
            os.replace(src, dst)
            return
        except PermissionError:
            if attempt == tries - 1:
                Path(src).unlink(missing_ok=True)
                raise
            time.sleep(0.02)


def _write_json_atomic(path, data):
    """Write `path` whole or not at all (tmp + os.replace; retried while a reader holds the old file)."""
    path = Path(path)
    tmp = path.with_name(f"{path.name}.{os.getpid()}.{threading.get_ident()}.tmp")
    tmp.write_text(json.dumps(data, indent=2) + "\n", encoding="utf-8")
    replace_retry(tmp, path)


def _committed(plan):
    """The committed build of `plan`'s entry (its current.json), or None.

    Lock-free: a committed build directory is never written again and current.json is replaced
    atomically, so a reader sees either the previous complete build or the next one, never a partial
    or foreign one (the sizes recorded at commit must still hold)."""
    meta = _read_json(plan["meta_path"])
    if not isinstance(meta, dict):
        return None
    if (
        meta.get("version") != PCH_VERSION
        or meta.get("hash") != plan["hash"]
        or meta.get("pch_name") != plan["pch_name"]
        or meta.get("header_digest") != plan["header_digest"]
        or not meta.get("build")
    ):
        return None
    _d, pch, obj, pdb = _build_files(plan, meta["build"])
    sizes = meta.get("sizes") or {}
    for key, p in (("pch", pch), ("obj", obj)):
        try:
            if p.stat().st_size != sizes.get(key):
                return None
        except OSError:
            return None
    if pdb is not None and not pdb.is_file():  # consumers write into a /Zi PCH's pdb: no size check
        return None
    return meta


def _result(plan, meta, *, cached, include_spelling):
    _d, pch, obj, pdb = _build_files(plan, meta["build"])
    yu = [f"/Yu{include_spelling}", "/Fp" + str(pch)]
    if pdb is not None:
        yu.append("/Fd" + str(pdb))
    return {
        "ok": True,
        "error": None,
        "cached": cached,
        "hash": plan["hash"],
        "build": meta["build"],
        "pch_name": plan["pch_name"],
        "bucket": plan["bucket"],
        "debug_mode": plan["debug_mode"],
        "header_rel": plan["header_rel"],
        "pch_path": str(pch),
        "obj_path": str(obj),
        "pdb_path": str(pdb) if pdb is not None else None,
        "obj_sha1": meta.get("obj_sha1", ""),
        "yu_flags": yu,
    }


def _failure(plan, error):
    return {
        "ok": False,
        "error": error,
        "cached": False,
        "hash": plan["hash"],
        "build": None,
        "pch_name": plan["pch_name"],
        "bucket": plan["bucket"],
        "debug_mode": plan["debug_mode"],
        "header_rel": plan["header_rel"],
        "pch_path": None,
        "obj_path": None,
        "pdb_path": None,
        "obj_sha1": "",
        "yu_flags": [],
    }


def _compile_build(plan, env, root):
    """Compile `plan`'s PCH into a new build directory of its own (under the build lock only).

    Returns `(meta, None, False)` ready to commit, or `(None, error_text, headers_changed)`. The build
    is compiled straight into the directory it will be used from, because VC8 embeds the /Fo path of <Name>PCH.obj into the .pch
    and into Bucket B (/Z7) consumers' LF_PRECOMP records; committing only points current.json at it.
    """
    build_id = "b%s-%d-%s" % (
        time.strftime("%Y%m%d-%H%M%S"),
        os.getpid(),
        os.urandom(3).hex(),
    )
    bdir, pch, obj, pdb = _build_files(plan, build_id)
    bdir.mkdir(parents=True, exist_ok=False)
    creator = plan["creator_cpp"]
    if creator is None or not creator.is_file():
        creator = bdir / f"{plan['pch_name']}.cpp"
        creator.write_text(f'#include "{plan["header_rel"]}"\n', encoding="utf-8")

    cl = str(plan["toolchain"] / "VC" / "Bin" / "cl.exe")
    if env is None:
        run_env = compiler_environment(bdir, msvc_root=plan["toolchain"], root=root)
    else:
        run_env = dict(env)
        run_env["TMP"] = str(bdir)
        run_env["TEMP"] = str(bdir)

    # IMPORTANT: Do NOT pass /Yl- on VC8 (VC8 treats '-' as a literal PchSym name).
    cmd = [cl, "/nologo", "/c", f"/Yc{plan['header_rel']}", "/Fp" + str(pch), "/Fo" + str(obj)]
    if pdb is not None:
        cmd.append("/Fd" + str(pdb))
    cmd.extend(plan["pch_flags"])
    cmd.append(str(creator))

    def fail(msg, headers_changed=False):
        shutil.rmtree(bdir, ignore_errors=True)
        return None, msg, headers_changed

    what = f"cl.exe /Yc {plan['header_rel']}"
    for attempt in range(1, CL_ATTEMPTS + 1):
        try:
            proc = subprocess.run(
                cmd,
                env=run_env,
                cwd=str(Path(root).resolve()),
                capture_output=True,
                text=True,
                encoding="utf-8",
                errors="replace",
                stdin=subprocess.DEVNULL,
                creationflags=NO_WINDOW_LOW if os.name == "nt" else 0,
                timeout=CL_TIMEOUT,
                check=False,
            )
        except subprocess.TimeoutExpired:
            return fail(f"{what} did not finish in {CL_TIMEOUT:.0f} s")
        except OSError as e:
            code, text, reason = 2, "", f"{what} could not start: {e}"
        else:
            code = proc.returncode
            text = "\n".join(
                line
                for line in (proc.stdout + proc.stderr).splitlines()
                if line.strip() and line.strip() != creator.name
            )
            if code == 0 and pch.is_file() and obj.is_file():
                break
            if not silent_failure(code, text):  # a real error in the headers: report it
                return fail(text + f"\n{what} exited with code {code}")
            reason = explain_exit(code, "", what)
        # killed from outside, crashed or never started: the headers were never judged; run it again
        if attempt == CL_ATTEMPTS:
            return fail((text + "\n" if text else "") + reason)
        for f in (pch, obj, pdb):
            if f is not None:
                f.unlink(missing_ok=True)
        time.sleep(0.5 * attempt)
    # The key promises this content: a header edited while cl.exe ran must not be committed under it.
    now = HeaderDeps(root, run_env).digest(plan["entry_paths"])
    if now != plan["header_digest"]:
        return fail(
            f"{plan['header_rel']} or a header it includes changed while its PCH was built",
            headers_changed=True,
        )
    meta = {
        "version": PCH_VERSION,
        "hash": plan["hash"],
        "build": build_id,
        "pch_name": plan["pch_name"],
        "header_rel": plan["header_rel"],
        "creator_cpp": str(creator),
        "bucket": plan["bucket"],
        "debug_mode": plan["debug_mode"],
        "pch_flags": plan["pch_flags"],
        "toolchain": str(plan["toolchain"]),
        "header_digest": plan["header_digest"],
        "pch_path": str(pch),
        "obj_path": str(obj),
        "pdb_path": str(pdb) if pdb is not None else None,
        "sizes": {"pch": pch.stat().st_size, "obj": obj.stat().st_size},
        "obj_sha1": _file_sha1(obj),
        "built_at": time.time(),
    }
    return meta, None, False


def _prune_builds(plan, keep):
    """Remove an entry's superseded builds (and pre-current.json files) once no reader can still use them."""
    cutoff = time.time() - BUILD_KEEP_SECONDS
    try:
        children = list(plan["pch_dir"].iterdir())
    except OSError:
        return
    for p in children:
        if p.name in (keep, CURRENT) or p.name.startswith(CURRENT + "."):
            continue
        try:
            if p.stat().st_mtime > cutoff:
                continue
            if p.is_dir():
                shutil.rmtree(p, ignore_errors=True)
            else:
                p.unlink()
        except OSError:
            pass


def _commit(plan, meta, force, spelling):
    """Point the entry's current.json at `meta`'s build under the entry lock (held for milliseconds)."""
    try:
        with file_lock(plan["lock_path"]):
            winner = None if force else _committed(plan)
            if winner is None:
                _write_json_atomic(plan["meta_path"], meta)
    except (OSError, TimeoutError) as e:
        shutil.rmtree(_build_files(plan, meta["build"])[0], ignore_errors=True)
        return _failure(
            plan, f"could not commit {plan['meta_path']}: {type(e).__name__}: {e}"
        )
    if winner is not None:  # another process committed this entry first: use that one
        shutil.rmtree(_build_files(plan, meta["build"])[0], ignore_errors=True)
        return _result(plan, winner, cached=True, include_spelling=spelling)
    _prune_builds(plan, keep=meta["build"])
    return _result(plan, meta, cached=False, include_spelling=spelling)


def ensure_pch(
    spec,
    flags,
    toolchain=None,
    *,
    force=False,
    deps=None,
    env=None,
    root=ROOT,
):
    """Ensure a committed `<Name>PCH.pch` + `<Name>PCH.obj` for `(spec, flags, toolchain)` and return it.

    Readers take no lock: an entry's builds (`build/pch/<hash>/<build>/`) are immutable once committed
    and `build/pch/<hash>/current.json` is replaced atomically. A missing entry (or `force`) is compiled
    into a fresh build directory of its own by one process at a time (`<hash>.build.lock`, which no
    reader needs; the others wait for its commit instead of compiling the same PCH again); the entry
    lock `<hash>.lock` is held only to re-check and replace current.json.

    Returns a dict:
      {ok, error, cached, hash, build, pch_name, bucket, debug_mode, header_rel,
       pch_path, obj_path, pdb_path, obj_sha1, yu_flags}
    """
    include_spelling = spec.get("include_spelling")
    if deps is None:
        deps = HeaderDeps(root, env)
    plan = compute_pch_plan(spec, flags, toolchain=toolchain, deps=deps, root=root)
    edits = 0
    waiting_since = None
    while True:
        spelling = include_spelling or plan["header_rel"]
        if not force:
            meta = _committed(plan)
            if meta is not None:
                return _result(plan, meta, cached=True, include_spelling=spelling)
        # A builder's lock dies with it and its cl.exe runs under CL_TIMEOUT, so a wait ends; past that
        # bound the builder is stuck and this process builds anyway (the commit stays safe without it).
        stuck = (
            waiting_since is not None
            and time.monotonic() - waiting_since > CL_TIMEOUT + 600
        )
        with file_lock(plan["build_lock_path"], timeout=0) as building:
            if building or stuck:
                if not force:
                    meta = _committed(plan)
                    if meta is not None:
                        return _result(plan, meta, cached=True, include_spelling=spelling)
                meta, err, headers_changed = _compile_build(plan, env, root)
                if meta is not None:
                    return _commit(plan, meta, force, spelling)
                if not headers_changed or edits >= 2:
                    return _failure(plan, err)
                # headers were edited while cl.exe ran: key and build again from the new content
                edits += 1
                plan = compute_pch_plan(
                    spec, flags, toolchain=toolchain, deps=HeaderDeps(root, env), root=root
                )
                continue
        if waiting_since is None:
            waiting_since = time.monotonic()
        time.sleep(0.2)


def prepare_pch_for_source(
    src, flags, *, toolchain=None, text=None, env=None, root=ROOT
):
    """Single-call helper for `tools/daocheck.py`.

    Returns `(yu_flags, info)`:
      - `([], None)` when `src` does not use a registered project PCH.
      - `(yu_flags, info)` when `src` uses a registered project PCH (`info["ok"]` indicates build success).
    """
    src_path = Path(src)
    if text is None:
        text = src_path.read_text(encoding="utf-8", errors="replace")
    spec = detect_pch(src_path, text=text, root=root)
    if spec is None:
        return [], None
    tc = toolchain if toolchain is not None else unit_toolchain(text)
    info = ensure_pch(spec, flags, toolchain=tc, env=env, root=root)
    return info["yu_flags"], info


def prebuild_for_sources(
    sources,
    flag_fn,
    *,
    toolchain_fn=None,
    jobs=4,
    force=False,
    root=ROOT,
    manifest_path=None,
    merge_manifest=False,
):
    """Pre-build every unique PCH required by `sources` before a parallel `.obj` build.

    Args:
      sources: iterable of `.cpp` Path objects.
      flag_fn: callable `(Path) -> str | list[str]` returning compiler flags for a source.
      toolchain_fn: optional callable `(str_text) -> Path` returning MSVC root.
      jobs: worker threads for building distinct PCH tuples in parallel.
      force: force rebuild of every needed PCH.
      manifest_path: optional path (e.g. `build/link/plain/pch_manifest.json`) to record active PCHs.
      merge_manifest: when True (e.g. `--only` partial builds), merge into existing manifest instead of replacing.

    Returns:
      `(by_source, built_records, errors)`:
        - `by_source`: `{src_rel_posix: result_dict}` for every consumer using a project PCH
        - `built_records`: list of deduplicated PCH result dicts (each with `consumers: [...]`)
        - `errors`: list of `(hash, pch_name, error_text)` for any failed PCH builds
    """
    root = Path(root).resolve()
    reg = discover_pchs(root=root)
    if not reg:
        if manifest_path and not merge_manifest:
            Path(manifest_path).parent.mkdir(parents=True, exist_ok=True)
            Path(manifest_path).write_text("[]\n", encoding="utf-8")
        return {}, [], []

    hdeps = HeaderDeps(root)
    unique_jobs = {}  # hash -> (spec, flags, tc, [src_rel, ...])
    src_to_hash = {}  # src_rel -> (hash, include_spelling)

    for src in sources:
        p = Path(src).resolve()
        if is_pch_source(p, root=root) or daodb.unity_owner(p) is not None:
            continue
        text = hdeps.read(p).decode("utf-8", "replace")
        spec = detect_pch(p, text=text, root=root, registry=reg)
        if spec is None:
            continue
        flags = flag_fn(p)
        tc = toolchain_fn(text) if toolchain_fn is not None else unit_toolchain(text)
        plan = compute_pch_plan(spec, flags, toolchain=tc, deps=hdeps, root=root)
        rel = p.relative_to(root).as_posix() if root in p.parents else str(p)
        key = plan["hash"]
        if key not in unique_jobs:
            unique_jobs[key] = (spec, flags, tc, [])
        unique_jobs[key][3].append(rel)
        src_to_hash[rel] = (key, spec.get("include_spelling") or spec["header_rel"])

    if not unique_jobs:
        if manifest_path and not merge_manifest:
            Path(manifest_path).parent.mkdir(parents=True, exist_ok=True)
            Path(manifest_path).write_text("[]\n", encoding="utf-8")
        return {}, [], []

    def _build_one(item):
        key, (spec, flags, tc, consumers) = item
        res = ensure_pch(spec, flags, toolchain=tc, force=force, deps=hdeps, root=root)
        res["consumers"] = sorted(consumers)
        return key, res

    results_by_hash = {}
    errors = []
    n_workers = max(1, min(int(jobs), len(unique_jobs)))
    if n_workers == 1:
        for item in unique_jobs.items():
            key, res = _build_one(item)
            results_by_hash[key] = res
            if not res["ok"]:
                errors.append((key, res["pch_name"], res["error"]))
    else:
        with ThreadPoolExecutor(n_workers) as pool:
            for key, res in pool.map(_build_one, unique_jobs.items()):
                results_by_hash[key] = res
                if not res["ok"]:
                    errors.append((key, res["pch_name"], res["error"]))

    by_source = {}
    for rel, (key, inc_spell) in src_to_hash.items():
        base_res = results_by_hash[key]
        entry = dict(base_res)
        if entry["ok"]:
            entry["yu_flags"] = [f"/Yu{inc_spell}", "/Fp" + entry["pch_path"]] + (
                ["/Fd" + entry["pdb_path"]]
                if entry["debug_mode"] == "Zi" and entry["pdb_path"]
                else []
            )
        by_source[rel] = entry

    built_records = [results_by_hash[k] for k in sorted(results_by_hash)]

    if manifest_path is not None:
        mpath = Path(manifest_path)
        mpath.parent.mkdir(parents=True, exist_ok=True)
        final_map = {}
        if merge_manifest and mpath.is_file():
            try:
                old = json.loads(mpath.read_text(encoding="utf-8"))
                if isinstance(old, list):
                    for rec in old:
                        if isinstance(rec, dict) and rec.get("hash"):
                            final_map[rec["hash"]] = rec
            except (OSError, ValueError):
                pass
        for rec in built_records:
            if rec.get("ok"):
                final_map[rec["hash"]] = {
                    k: rec[k]
                    for k in (
                        "hash",
                        "pch_name",
                        "bucket",
                        "debug_mode",
                        "header_rel",
                        "pch_path",
                        "obj_path",
                        "pdb_path",
                        "obj_sha1",
                        "consumers",
                    )
                }
        ordered_manifest = [final_map[k] for k in sorted(final_map)]
        tmp = mpath.with_suffix(f".{os.getpid()}.tmp")
        tmp.write_text(json.dumps(ordered_manifest, indent=2) + "\n", encoding="utf-8")
        os.replace(tmp, mpath)

    return by_source, built_records, errors


def collect_pch_objects(manifest_path=None, *, root=ROOT, require_exists=True):
    """Return the deduplicated list of `<Name>PCH.obj` Paths to pass to `link.exe`.

    Reads `build/link/plain/pch_manifest.json` written by `build_objs.py`.
    Returns `[]` cleanly when no PCHs are active.
    """
    mpath = (
        Path(manifest_path)
        if manifest_path is not None
        else Path(root).resolve() / "build" / "link" / "plain" / "pch_manifest.json"
    )
    if not mpath.is_file():
        return []
    try:
        records = json.loads(mpath.read_text(encoding="utf-8"))
    except (OSError, ValueError) as exc:
        raise RuntimeError(f"pch_build: unreadable PCH manifest {mpath}: {exc}") from exc
    if not isinstance(records, list):
        return []

    out = []
    seen = set()
    missing = []
    for rec in records:
        if not isinstance(rec, dict) or not rec.get("obj_path"):
            continue
        p = Path(rec["obj_path"])
        key = str(p).lower()
        if key in seen:
            continue
        seen.add(key)
        if p.is_file():
            out.append(p)
        elif require_exists:
            missing.append(str(p))
    if missing:
        raise FileNotFoundError(
            "pch_build: missing PCH object(s) referenced by "
            f"{mpath}: {', '.join(missing)} "
            "(re-run `python tools/link/build_objs.py --set plain`)"
        )
    return out


def _self_test():
    """End-to-end VC8 cl.exe + link.exe verification for Bucket A, Bucket B (/Z7), and Bucket B (/Zi)."""
    from coff import Coff

    crt_lib = (
        Path(os.environ.get("DAO_CRT_ROOT", r"C:\toolchains\msvc8-kb971090"))
        / "VC"
        / "LIB"
    )
    reg = discover_pchs(ROOT)
    if "CorePCH" not in reg:
        print("FAIL: CorePCH not found under include/PCH/CorePCH.h", file=sys.stderr)
        return 1
    spec = reg["CorePCH"]

    # 1. Build Bucket A, Bucket B (/Z7), and Bucket B (/Zi) PCHs via ensure_pch()
    base_flags = DEFAULT_FLAGS.split()
    res_a = ensure_pch(spec, base_flags, force=True, root=ROOT)
    res_b_z7 = ensure_pch(spec, base_flags + ["/Z7"], force=True, root=ROOT)
    res_b_zi = ensure_pch(spec, base_flags + ["/Zi"], force=True, root=ROOT)
    for label, res in (("Bucket A", res_a), ("Bucket B /Z7", res_b_z7), ("Bucket B /Zi", res_b_zi)):
        if not res["ok"]:
            print(f"FAIL: {label} PCH build failed:\n{res['error']}", file=sys.stderr)
            return 1
        print(
            f"[OK] {label:12s} PCH built -> hash={res['hash']} "
            f"pch={Path(res['pch_path']).stat().st_size:,}B "
            f"obj={Path(res['obj_path']).stat().st_size:,}B"
        )

    # Verify cache hit on second call
    res_b_hit = ensure_pch(spec, base_flags + ["/Z7"], force=False, root=ROOT)
    assert res_b_hit["ok"] and res_b_hit["cached"], "Expected warm cache hit!"
    print(f"[OK] Warm cache hit verified (hash={res_b_hit['hash']})")

    # Verify concurrent --jobs 8 calls don't race
    with ThreadPoolExecutor(8) as pool:
        conc = list(
            pool.map(
                lambda _: ensure_pch(spec, base_flags + ["/Z7"], force=False, root=ROOT),
                range(8),
            )
        )
    assert all(r["ok"] for r in conc), "Concurrent ensure_pch failed!"
    print("[OK] 8-thread concurrent ensure_pch passed")

    # 2. Compile Bucket A + Bucket B (/Z7) + Bucket B (/Zi) consumers & link with /DEBUG /OPT:REF /OPT:ICF
    work = Path(tempfile.mkdtemp(prefix="pch_selftest_", dir=str(ROOT / "build" / "out" / "tmp")))
    try:
        (work / "cons_a.cpp").write_text(
            '#include "PCH/CorePCH.h"\n'
            "struct TagA { int x; int y; };\n"
            "int use_a(int n) { std::vector<TagA> v; TagA t = {n, n + 1}; v.push_back(t); return v[0].x; }\n",
            encoding="utf-8",
        )
        (work / "cons_b.cpp").write_text(
            '#include "PCH/CorePCH.h"\n'
            "struct TagB { int x; int y; };\n"
            "int use_b(int n) { std::vector<TagB> v; TagB t = {n, n + 1}; v.push_back(t); return v[0].x; }\n",
            encoding="utf-8",
        )
        (work / "main.cpp").write_text(
            "int use_a(int n);\n"
            "int use_b(int n);\n"
            "int main() { return use_a(1) + use_b(2); }\n",
            encoding="utf-8",
        )

        env = compiler_environment(work, root=ROOT)
        env["LIB"] = str(crt_lib) + ";" + env["LIB"]
        cl = str(DEFAULT_MSVC / "VC" / "Bin" / "cl.exe")
        link = str(DEFAULT_MSVC / "VC" / "Bin" / "link.exe")

        def run_or_fail(cmd, label):
            r = subprocess.run(
                cmd,
                env=env,
                cwd=str(work),
                capture_output=True,
                text=True,
                check=False,
            )
            bad = [
                line
                for line in (r.stdout + r.stderr).splitlines()
                if re.search(r"\b(LNK2011|LNK2001|LNK4206|C4653|C2858|C2859)\b", line)
                or (
                    "LNK4099" in line
                    and "libcmt.pdb" not in line.lower()
                    and "libcpmt.pdb" not in line.lower()
                )
            ]
            if r.returncode != 0 or bad:
                print(f"FAIL: {label} (rc={r.returncode})", file=sys.stderr)
                print(r.stdout + r.stderr, file=sys.stderr)
                raise RuntimeError(label)
            return r

        run_or_fail(
            [cl, "/nologo", "/c"] + res_a["yu_flags"] + ["/Focons_a.obj"] + base_flags + ["cons_a.cpp"],
            "compile Bucket A consumer",
        )
        run_or_fail(
            [cl, "/nologo", "/c"]
            + res_b_z7["yu_flags"]
            + ["/Focons_b_z7.obj"]
            + base_flags
            + ["/Z7", "cons_b.cpp"],
            "compile Bucket B (/Z7) consumer",
        )
        run_or_fail(
            [cl, "/nologo", "/c"]
            + res_b_zi["yu_flags"]
            + ["/Focons_b_zi.obj"]
            + base_flags
            + ["/Zi", "cons_b.cpp"],
            "compile Bucket B (/Zi) consumer",
        )
        run_or_fail(
            [cl, "/nologo", "/c", "/Fomain.obj"] + base_flags + ["main.cpp"],
            "compile main.cpp",
        )

        # Verify associative .debug$S sections preserved in Bucket B consumer, and zero PchSym anywhere
        for lbl, objp, expect_min_dbgs in (
            ("CorePCH(A)", Path(res_a["obj_path"]), 1),
            ("CorePCH(B /Z7)", Path(res_b_z7["obj_path"]), 1),
            ("cons_a(A)", work / "cons_a.obj", 1),
            ("cons_b(B /Z7)", work / "cons_b_z7.obj", 10),
        ):
            c = Coff(objp)
            dbgs = sum(1 for s in c.sections[1:] if s["name"] == ".debug$S")
            pch_syms = [s["name"] for s in c.symbols.values() if "PchSym" in s["name"]]
            assert not pch_syms, f"Unexpected PchSym in {lbl}: {pch_syms}"
            assert dbgs >= expect_min_dbgs, f"Expected >= {expect_min_dbgs} .debug$S in {lbl}, got {dbgs}"
            print(f"[OK] {lbl:16s}: .debug$S={dbgs:3d}, PchSym=0")

        # Link Bucket A + Bucket B (/Z7)
        run_or_fail(
            [
                link,
                "/NOLOGO",
                "/SUBSYSTEM:CONSOLE",
                "/DEBUG",
                "/OPT:REF",
                "/OPT:ICF",
                "/OUT:test_z7.exe",
                "/MAP:test_z7.map",
                "/PDB:test_z7.pdb",
                "cons_a.obj",
                "cons_b_z7.obj",
                "main.obj",
                res_a["obj_path"],
                res_b_z7["obj_path"],
            ],
            "link Bucket A + Bucket B (/Z7)",
        )

        # Verify EH-bearing std::vector::_Xlen stayed separated between Bucket A and Bucket B
        map_text = (work / "test_z7.map").read_text(encoding="utf-8", errors="replace")
        va_a = va_b = None
        for line in map_text.splitlines():
            parts = line.split()
            if len(parts) < 4:
                continue
            sym_name = parts[1]
            if sym_name.startswith("?_Xlen@?$vector@UTagA@") and "cons_a.obj" in line:
                va_a = parts[2]
            if sym_name.startswith("?_Xlen@?$vector@UTagB@") and "cons_b_z7.obj" in line:
                va_b = parts[2]
        assert va_a and va_b and va_a != va_b, (
            f"Expected separate Bucket A/B EH VAs, got TagA={va_a}, TagB={va_b}"
        )
        print(
            f"[OK] LINK A + B(/Z7): rc=0, 0 LNK2011/LNK2001/LNK4206/LNK4099/C4653, "
            f"EH split preserved (TagA::_Xlen=0x{va_a} != TagB::_Xlen=0x{va_b})"
        )

        # Link Bucket A + Bucket B (/Zi)
        run_or_fail(
            [
                link,
                "/NOLOGO",
                "/SUBSYSTEM:CONSOLE",
                "/DEBUG",
                "/OPT:REF",
                "/OPT:ICF",
                "/OUT:test_zi.exe",
                "/MAP:test_zi.map",
                "/PDB:test_zi.pdb",
                "cons_a.obj",
                "cons_b_zi.obj",
                "main.obj",
                res_a["obj_path"],
                res_b_zi["obj_path"],
            ],
            "link Bucket A + Bucket B (/Zi)",
        )
        print("[OK] LINK A + B(/Zi): rc=0, 0 LNK2011/LNK2001/LNK4206/LNK4099/C4653")
    finally:
        shutil.rmtree(work, ignore_errors=True)

    print("SELF-TEST PASSED")
    return 0


def main():
    ap = argparse.ArgumentParser(
        description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter
    )
    ap.add_argument("--list", action="store_true", help="list registered project PCHs")
    ap.add_argument(
        "--scan",
        action="store_true",
        help="scan src/ for consumers using registered project PCHs",
    )
    ap.add_argument("--build", metavar="NAME", help="build a registered PCH by name (e.g. CorePCH)")
    ap.add_argument(
        "--bucket",
        choices=("A", "B", "both"),
        default="both",
        help="debug-info bucket(s) for --build (default: both)",
    )
    ap.add_argument("--flags", default=DEFAULT_FLAGS, help="base compiler flags for --build")
    ap.add_argument("--force", action="store_true", help="force rebuild even if cached")
    ap.add_argument(
        "--self-test",
        action="store_true",
        help="run end-to-end VC8 cl.exe + link.exe verification for Bucket A & B",
    )
    args = ap.parse_args()

    if args.self_test:
        return _self_test()

    reg = discover_pchs(ROOT)
    if args.list:
        for name, spec in sorted(reg.items()):
            creator = (
                spec["creator_cpp"].relative_to(ROOT).as_posix()
                if spec["creator_cpp"]
                else "(generated)"
            )
            print(f"{name:18s}  include/{spec['header_rel']:24s}  creator={creator}")
        return 0

    if args.scan:
        import daocheck

        sources = sorted((ROOT / "src").rglob("*.cpp"))
        hdeps = HeaderDeps(ROOT)
        groups = {}
        for src in sources:
            if is_pch_source(src, root=ROOT) or daodb.unity_owner(src) is not None:
                continue
            text = hdeps.read(src).decode("utf-8", "replace")
            spec = detect_pch(src, text=text, root=ROOT, registry=reg)
            if spec is None:
                continue
            flags = daocheck.source_flags(src)
            tc = unit_toolchain(text)
            plan = compute_pch_plan(spec, flags, toolchain=tc, deps=hdeps, root=ROOT)
            groups.setdefault(plan["hash"], (plan, []))[1].append(
                src.relative_to(ROOT).as_posix()
            )
        print(f"Registered PCHs: {len(reg)}; active consumer groups: {len(groups)}")
        for key, (plan, files) in sorted(groups.items()):
            print(
                f"  {key}  {plan['pch_name']} (Bucket {plan['bucket']}, {plan['debug_mode']}) "
                f"consumers={len(files)}"
            )
        return 0

    if args.build:
        spec = reg.get(args.build)
        if spec is None:
            print(
                f"Unknown PCH {args.build!r}; registered: {', '.join(sorted(reg)) or '(none)'}",
                file=sys.stderr,
            )
            return 1
        base = args.flags.split()
        buckets = ["A", "B"] if args.bucket == "both" else [args.bucket]
        for b in buckets:
            fl = list(base)
            if b == "B" and "/Z7" not in fl and "/Zi" not in fl:
                fl.append("/Z7")
            elif b == "A":
                fl = [x for x in fl if x not in ("/Z7", "/Zi")]
            res = ensure_pch(spec, fl, force=args.force, root=ROOT)
            status = "CACHED" if res["cached"] else ("BUILT" if res["ok"] else "FAILED")
            print(
                f"[{status}] {res['pch_name']} Bucket {res['bucket']} ({res['debug_mode']}) "
                f"hash={res['hash']} -> {res['pch_path']}"
            )
            if not res["ok"]:
                print(res["error"], file=sys.stderr)
                return 1
        return 0

    ap.print_help()
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
