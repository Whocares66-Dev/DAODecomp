#!/usr/bin/env python3
"""Per-project Visual C++ 2005 SP1 precompiled header (PCH) builder and cache manager.

Replaces per-file `#pragma hdrstop` stubs with real Visual Studio per-project PCHs:
  - Header:  include/PCH/<Name>PCH.h      (e.g. include/PCH/CorePCH.h)
  - Creator: src/<Subsys>/<Name>PCH.cpp   (e.g. src/Core/CorePCH.cpp)
  - Output:  build/pch/<hash>/<Name>PCH.pch + <Name>PCH.obj

How consumers opt in:
  A consumer .cpp places `#include "PCH/<Name>PCH.h"` as its first non-comment `#include`.
  `pch_build.py` builds ONE `<Name>PCH.pch` + `<Name>PCH.obj` per unique
  `(pch_name, normalized_flags, bucket, toolchain, transitive_headers)` tuple under a
  process- and thread-safe file lock, then supplies:
    - `/YuPCH/<Name>PCH.h /Fp<pch_path>` (plus `/Fd<pdb_path>` only if explicit `/Zi` is used)
      for every consumer .cpp compile
    - `<Name>PCH.obj` paths for `tools/link/pure_link.py` so VC8 `link.exe /DEBUG /OPT:REF /OPT:ICF`
      resolves Bucket B (`/Z7`) `.debug$T` `LF_PRECOMP` records against `.debug$P` cleanly
      with zero LNK2011, zero LNK2001 (PchSym), zero LNK4206, zero LNK4099, and zero C4653.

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

PCH_VERSION = "pch_v1"
DEFAULT_FLAGS = os.environ.get("DAO_FLAGS", "/O2 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR")
DEFAULT_MSVC = Path(os.environ.get("DAO_MSVC8_ROOT", r"C:\toolchains\msvc8"))
TOOLCHAINS = {
    "rtm": Path(os.environ.get("DAO_MSVC8_RTM_ROOT", r"C:\toolchains\msvc8-rtm")),
}
NO_WINDOW_LOW = 0x08000000 | 0x00004000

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
def _pch_lock(lock_path, timeout=180.0):
    """Cross-thread AND cross-process exclusive lock for a single PCH cache entry."""
    lock_path = Path(lock_path)
    lock_path.parent.mkdir(parents=True, exist_ok=True)
    tlock = _get_thread_lock(str(lock_path).lower())
    with tlock:
        fh = open(lock_path, "a+b")
        try:
            if os.name == "nt":
                # Ensure at least 1 byte exists for msvcrt.locking on byte 0.
                fh.seek(0, os.SEEK_END)
                if fh.tell() == 0:
                    fh.write(b"\0")
                    fh.flush()
                deadline = time.monotonic() + timeout
                while True:
                    try:
                        fh.seek(0)
                        msvcrt.locking(fh.fileno(), msvcrt.LK_NBLCK, 1)
                        break
                    except OSError:
                        if time.monotonic() >= deadline:
                            raise TimeoutError(
                                f"Timed out waiting for PCH lock: {lock_path}"
                            )
                        time.sleep(0.05)
            try:
                yield
            finally:
                if os.name == "nt":
                    try:
                        fh.seek(0)
                        msvcrt.locking(fh.fileno(), msvcrt.LK_UNLCK, 1)
                    except OSError:
                        pass
        finally:
            fh.close()


class HeaderDeps:
    """Transitive project-header closure reader (cached per header path)."""

    def __init__(self, root=ROOT):
        self.root = Path(root).resolve()
        self.inc = self.root / "include"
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
            cands = ([p.parent / name] if quote == '"' else []) + [self.inc / name]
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
        for ep in entry_paths:
            if ep is None:
                continue
            rp = Path(ep).resolve()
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
    tinyxml = [
        p for p in (daodb.third_party("src", "tinyxml-2.5.3", "tinyxml"),) if p.is_dir()
    ]
    return physx + fmod + tinyxml


def compiler_environment(workdir, msvc_root=None, root=ROOT):
    """Build VC8 compiler environment matching tools/daocheck.py without circular imports."""
    msvc = Path(msvc_root or DEFAULT_MSVC)
    root = Path(root).resolve()
    env = os.environ.copy()
    inc_dirs = [
        root / "include",
        msvc / "VC" / "INCLUDE",
        msvc / "SDK" / "Include",
    ] + _sdk_include_dirs()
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
    return Path(root).resolve() / "build" / "pch"


def compute_pch_plan(spec, flags, toolchain=None, deps=None, root=ROOT):
    """Compute the deterministic cache key and output paths for a `(spec, flags, toolchain)` PCH build."""
    root = Path(root).resolve()
    msvc = Path(toolchain or DEFAULT_MSVC).resolve()
    pch_flags, bucket, debug_mode = normalize_flags(flags)
    hdeps = deps if deps is not None else HeaderDeps(root)
    entry_paths = [spec["header_path"]]
    if spec.get("creator_cpp") and Path(spec["creator_cpp"]).is_file():
        entry_paths.append(spec["creator_cpp"])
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
    name = spec["name"]
    pch_path = pch_dir / f"{name}.pch"
    obj_path = pch_dir / f"{name}.obj"
    pdb_path = pch_dir / f"{name}.pdb" if debug_mode == "Zi" else None
    meta_path = pch_dir / "meta.json"
    lock_path = pch_cache_root(root) / f"{key_hash}.lock"

    return {
        "hash": key_hash,
        "pch_name": name,
        "header_rel": spec["header_rel"],
        "header_path": Path(spec["header_path"]),
        "creator_cpp": Path(spec["creator_cpp"]) if spec.get("creator_cpp") else None,
        "bucket": bucket,
        "debug_mode": debug_mode,
        "pch_flags": pch_flags,
        "toolchain": msvc,
        "header_digest": header_digest,
        "pch_dir": pch_dir,
        "pch_path": pch_path,
        "obj_path": obj_path,
        "pdb_path": pdb_path,
        "meta_path": meta_path,
        "lock_path": lock_path,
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


def _valid_cached_meta(plan):
    meta_path = plan["meta_path"]
    if not (
        meta_path.is_file()
        and plan["pch_path"].is_file()
        and plan["obj_path"].is_file()
    ):
        return None
    if plan["pdb_path"] is not None and not plan["pdb_path"].is_file():
        return None
    try:
        meta = json.loads(meta_path.read_text(encoding="utf-8"))
    except (OSError, ValueError):
        return None
    if (
        meta.get("version") != PCH_VERSION
        or meta.get("hash") != plan["hash"]
        or meta.get("pch_name") != plan["pch_name"]
    ):
        return None
    return meta


def yu_flags_for_plan(plan, include_spelling=None):
    """Return the exact VC8 `cl.exe` argv flags for a consumer `.cpp` using `plan`."""
    hdr = include_spelling or plan["header_rel"]
    args = [f"/Yu{hdr}", "/Fp" + str(plan["pch_path"])]
    if plan["debug_mode"] == "Zi" and plan["pdb_path"] is not None:
        args.append("/Fd" + str(plan["pdb_path"]))
    return args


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
    """Ensure `<Name>PCH.pch` and `<Name>PCH.obj` exist in `build/pch/<hash>/`, building once under lock.

    Returns a dict:
      {ok, error, cached, hash, pch_name, bucket, debug_mode, header_rel,
       pch_path, obj_path, pdb_path, obj_sha1, yu_flags}
    """
    plan = compute_pch_plan(spec, flags, toolchain=toolchain, deps=deps, root=root)
    include_spelling = spec.get("include_spelling") or plan["header_rel"]

    if not force:
        meta = _valid_cached_meta(plan)
        if meta is not None:
            return {
                "ok": True,
                "error": None,
                "cached": True,
                "hash": plan["hash"],
                "pch_name": plan["pch_name"],
                "bucket": plan["bucket"],
                "debug_mode": plan["debug_mode"],
                "header_rel": plan["header_rel"],
                "pch_path": str(plan["pch_path"]),
                "obj_path": str(plan["obj_path"]),
                "pdb_path": str(plan["pdb_path"]) if plan["pdb_path"] else None,
                "obj_sha1": meta.get("obj_sha1", ""),
                "yu_flags": yu_flags_for_plan(plan, include_spelling),
            }

    with _pch_lock(plan["lock_path"]):
        if not force:
            meta = _valid_cached_meta(plan)
            if meta is not None:
                return {
                    "ok": True,
                    "error": None,
                    "cached": True,
                    "hash": plan["hash"],
                    "pch_name": plan["pch_name"],
                    "bucket": plan["bucket"],
                    "debug_mode": plan["debug_mode"],
                    "header_rel": plan["header_rel"],
                    "pch_path": str(plan["pch_path"]),
                    "obj_path": str(plan["obj_path"]),
                    "pdb_path": str(plan["pdb_path"]) if plan["pdb_path"] else None,
                    "obj_sha1": meta.get("obj_sha1", ""),
                    "yu_flags": yu_flags_for_plan(plan, include_spelling),
                }

        pch_dir = plan["pch_dir"]
        pch_dir.mkdir(parents=True, exist_ok=True)
        # Invalidate old meta before rebuilding so concurrent fast-path readers wait on lock.
        plan["meta_path"].unlink(missing_ok=True)

        creator = plan["creator_cpp"]
        if creator is None or not creator.is_file():
            creator = pch_dir / f"{plan['pch_name']}.cpp"
            creator.write_text(f'#include "{plan["header_rel"]}"\n', encoding="utf-8")

        cl = str(plan["toolchain"] / "VC" / "Bin" / "cl.exe")
        if env is None:
            run_env = compiler_environment(pch_dir, msvc_root=plan["toolchain"], root=root)
        else:
            run_env = dict(env)
            run_env["TMP"] = str(pch_dir)
            run_env["TEMP"] = str(pch_dir)

        # IMPORTANT: Do NOT pass /Yl- on VC8 (VC8 treats '-' as a literal PchSym name).
        # Compile directly to the final /Fo path because VC8 embeds the exact /Fo path of
        # <Name>PCH.obj into <Name>PCH.pch and into Bucket B (/Z7) consumers' LF_PRECOMP records.
        cmd = [
            cl,
            "/nologo",
            "/c",
            f"/Yc{plan['header_rel']}",
            "/Fp" + str(plan["pch_path"]),
            "/Fo" + str(plan["obj_path"]),
        ]
        if plan["debug_mode"] == "Zi" and plan["pdb_path"] is not None:
            cmd.append("/Fd" + str(plan["pdb_path"]))
        cmd.extend(plan["pch_flags"])
        cmd.append(str(creator))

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
            check=False,
        )
        if (
            proc.returncode != 0
            or not plan["pch_path"].is_file()
            or not plan["obj_path"].is_file()
        ):
            plan["pch_path"].unlink(missing_ok=True)
            plan["obj_path"].unlink(missing_ok=True)
            if plan["pdb_path"] is not None:
                plan["pdb_path"].unlink(missing_ok=True)
            err = "\n".join(
                line
                for line in (proc.stdout + proc.stderr).splitlines()
                if line.strip() and line.strip() != creator.name
            )
            return {
                "ok": False,
                "error": err or f"cl.exe failed with exit code {proc.returncode}",
                "cached": False,
                "hash": plan["hash"],
                "pch_name": plan["pch_name"],
                "bucket": plan["bucket"],
                "debug_mode": plan["debug_mode"],
                "header_rel": plan["header_rel"],
                "pch_path": str(plan["pch_path"]),
                "obj_path": str(plan["obj_path"]),
                "pdb_path": str(plan["pdb_path"]) if plan["pdb_path"] else None,
                "obj_sha1": "",
                "yu_flags": [],
            }

        obj_sha1 = _file_sha1(plan["obj_path"])
        meta = {
            "version": PCH_VERSION,
            "hash": plan["hash"],
            "pch_name": plan["pch_name"],
            "header_rel": plan["header_rel"],
            "creator_cpp": str(creator),
            "bucket": plan["bucket"],
            "debug_mode": plan["debug_mode"],
            "pch_flags": plan["pch_flags"],
            "toolchain": str(plan["toolchain"]),
            "header_digest": plan["header_digest"],
            "pch_path": str(plan["pch_path"]),
            "obj_path": str(plan["obj_path"]),
            "pdb_path": str(plan["pdb_path"]) if plan["pdb_path"] else None,
            "obj_sha1": obj_sha1,
            "built_at": time.time(),
        }
        tmp_meta = pch_dir / f"meta.{os.getpid()}.{threading.get_ident()}.tmp"
        tmp_meta.write_text(json.dumps(meta, indent=2) + "\n", encoding="utf-8")
        os.replace(tmp_meta, plan["meta_path"])

        return {
            "ok": True,
            "error": None,
            "cached": False,
            "hash": plan["hash"],
            "pch_name": plan["pch_name"],
            "bucket": plan["bucket"],
            "debug_mode": plan["debug_mode"],
            "header_rel": plan["header_rel"],
            "pch_path": str(plan["pch_path"]),
            "obj_path": str(plan["obj_path"]),
            "pdb_path": str(plan["pdb_path"]) if plan["pdb_path"] else None,
            "obj_sha1": obj_sha1,
            "yu_flags": yu_flags_for_plan(plan, include_spelling),
        }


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
        if is_pch_source(p, root=root):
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
            if is_pch_source(src, root=ROOT):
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
