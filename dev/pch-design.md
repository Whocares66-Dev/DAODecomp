# Per-Project Visual Studio Precompiled Header (PCH) Infrastructure

This document describes DAODecomp's real per-project Visual C++ 2005 SP1 (VC8 SP1) precompiled header system (`tools/pch_build.py`), its integration with `tools/link/build_objs.py`, `tools/link/pure_link.py`, and `tools/daocheck.py`, and the empirically verified `CorePCH` pilot.

---

## 1. Motivation

Previously, 655 translation units used per-file `#pragma hdrstop` workarounds inside `tools/daocheck.py`:
- Every `.cpp` spawned an extra `cl.exe /Yc` compile of a synthetic `_pch_stub.cpp` + throwaway `unit.pch` + `_pch.obj` (and switched Bucket B `/Z7` units to `/Zi` with a per-workdir temp `.pdb` to avoid `LNK2011` against the discarded `_pch.obj`).
- That doubled the number of `cl.exe` invocations per build and left temporary per-file PCH workarounds instead of Visual Studio's real per-project `<Project>PCH.h` + `<Project>PCH.cpp` layout.

With `tools/pch_build.py`, each project compiles **one** `<Name>PCH.pch` + `<Name>PCH.obj` per `(pch_name, flags, bucket, toolchain, headers_digest)` tuple into `build/pch/<hash>/`, reuses it across every consumer `.cpp` via `/Yu"PCH/<Name>PCH.h" /Fp<pch>`, and links `<Name>PCH.obj` cleanly in `tools/link/pure_link.py`.

---

## 2. File & Naming Convention

Every project PCH consists of two committed files:

| Role | Path | Purpose |
|---|---|---|
| PCH Header | `include/PCH/<Name>PCH.h` | Shared, macro-clean project headers (`#pragma once`, no `<windows.h>` / `<xmmintrin.h>` unless project-wide) |
| PCH Creator TU | `src/<Subsys>/<Name>PCH.cpp` | Contains only `#include "PCH/<Name>PCH.h"`; compiled once per `(flags, bucket)` via `/Yc"PCH/<Name>PCH.h"` |

Examples:
- `include/PCH/CorePCH.h` + `src/Core/CorePCH.cpp` (implemented pilot)
- `include/PCH/GraphicsPCH.h` + `src/Rendering/GraphicsPCH.cpp` (future)
- `include/PCH/GamePCH.h` + `src/Game/GamePCH.cpp` (future)

### Consumer Opt-In

A consumer `.cpp` opts in simply by making `#include "PCH/<Name>PCH.h"` its **first non-comment `#include`** (and removing any legacy `#pragma hdrstop`):

```cpp
#include "PCH/CorePCH.h"
#include "Eclipse/DAThreadManager.h"
...
```

- `tools/pch_build.py`'s `detect_pch(src)` inspects leading comments/whitespace and preprocessor preamble, matches the first `#include "PCH/<Name>PCH.h"` against `discover_pchs()`, and never treats `*PCH.cpp` creator TUs as consumers.
- Legacy `#pragma hdrstop` files continue to work unchanged during incremental migration.

---

## 3. Architecture & Cache Design (`tools/pch_build.py`)

### Cache Key & Layout

Each unique PCH build is keyed by a 16-hex SHA-1 of:
1. `PCH_VERSION` (`"pch_v2"`)
2. `pch_name` (e.g. `"CorePCH"`) and `header_rel` (`"PCH/CorePCH.h"`)
3. `bucket` (`"A"` or `"B"`) and `debug_mode` (`"none"`, `"Z7"`, or `"Zi"`)
4. Normalized compiler flags (per-file `/Fo`, `/Fa`, `/FA`, `/Fp`, `/Yc`, `/Yu`, `/Fd`, `/Yl`, `/c`, `/nologo`, `/showIncludes` stripped)
5. Resolved toolchain root (VC8 SP1 vs VC8 RTM via `// TOOLCHAIN: rtm`)
6. Full transitive project-header content digest of `include/PCH/<Name>PCH.h` and `src/<Subsys>/<Name>PCH.cpp`

For jobs with a private `include/`, `class_edits.environment()` passes the same directory to VC8 through `/I` and to the dependency scan through `DAO_PCH_OVERLAY`. The digest includes that directory's path and resolves the PCH header and transitive includes against the job before falling back to the checkout. Quoted includes still search the including file's directory first.

Each worktree has its own cache, `build/pch/` (`DAO_PCH_CACHE_ROOT` moves it; tests use that to stay isolated). An entry `build/pch/<hash>/` holds:
- `<build>/` — one immutable build directory (`b<date>-<time>-<pid>-<thread>`) with:
  - `<Name>PCH.pch` — VC8 precompiled header
  - `<Name>PCH.obj` — companion COFF object (holds `.debug$P` precompiled type table for Bucket B `/Z7`)
  - `<Name>PCH.pdb` — only when explicit `/Zi` is requested
- `current.json` — the commit record: which build is live, the sizes of its `.pch`/`.obj`, `obj_sha1`; replaced atomically (`tmp -> os.replace`, retried while a reader holds the old file)

### Concurrency Safety (any number of processes and worktrees)

`ensure_pch()`:
1. **Readers take no lock.** They read `current.json` and check its build's files have the recorded sizes. A committed build directory is never written again, so a reader sees a complete build or none.
2. **One builder per entry, in a directory of its own.** A missing entry (or `force`) is compiled by whichever process takes `build/pch/<hash>.build.lock` (a try-lock no reader ever needs); other builders poll `current.json` until it commits instead of compiling the same PCH again (the OS drops a dead builder's lock and its `cl.exe` runs under a timeout, so the wait always ends; then the next process builds). The build goes into a fresh build directory: VC8 embeds the exact `/Fo` path of `<Name>PCH.obj` into `<Name>PCH.pch` and into Bucket B (`/Z7`) consumers' `.debug$T` `LF_PRECOMP` records, so a build is compiled where it will be used and never renamed.
3. **The entry lock is held only to commit.** `build/pch/<hash>.lock` (in-process `threading.Lock` + cross-process `msvcrt.locking`) is taken to re-check `current.json` and replace it: milliseconds, never while compiling, so its waiters cannot time out behind a slow build. If two builds of one entry ever finish together, the first commit wins and the other build is deleted.
4. A forced rebuild commits a new build directory; readers still compiling against the old one are unaffected. Superseded builds are pruned 6 hours later.
5. The key covers the content of the PCH header's whole project-header closure; a build whose headers changed while `cl.exe` ran is not committed (it is keyed and built again from the new content).
6. Every failure says why: a PCH build failure carries cl's text and exit code, and `daocheck.py` names the exit code (and the PCH used) when `cl.exe` fails without printing an error.
7. A `cl.exe` that fails without printing an error (killed from outside, crashed, or CreateProcess failed) never judged the source, so `daocheck.py` and the PCH builder run it again, up to 3 times; a real compile error is never retried. The intermittent empty `COMPILE ERROR`s of 2026-12-05 (7 `src/World` units in one worktree, 3 `src/GUI` units in another, PCH and non-PCH alike, all at 16:04:14) were another session's `Get-Process cl | Stop-Process -Force`, which kills every worktree's compiles: `cl.exe` dies with exit code -1 and prints nothing. Stop only your own processes (filter by command line / worktree path).

`python tools/pch_stress.py` (with `DAO_PCH_CACHE_ROOT` set to an isolated cache) runs many compiling worker processes, optionally with `--cold` and `--rebuilders N` forcing rebuilds of the PCHs they read, and `--kill-every S` killing one of its own `cl.exe` every S seconds, and reports every failed compile with its exit code.

### Build & Link Pipeline Integration

1. **`tools/link/build_objs.py`**:
   - Excludes `*PCH.cpp` creator files (`pch_build.is_pch_source()`) from the normal annotated-TU build and `manifest.json`.
   - Appends `|pch:<pch_hash>` to each PCH consumer's content hash in `plan()` (non-PCH units' hashes remain 100% unchanged, so zero existing cache entries are invalidated).
   - Calls `pch_build.prebuild_for_sources()` **before** starting the `ThreadPoolExecutor` pool, so parallel workers hit a warm `build/pch/<hash>/` cache with zero contention, and writes `build/link/plain/pch_manifest.json`.
   - If a Bucket B (`/Z7`/`/Zi`) PCH was freshly built (new build signature), automatically schedules its consumers for rebuild and includes `|pchobj:<obj_path>:<obj_sha1>` in their `build/objcache` key so `objcache` can never serve a consumer `.obj` with a stale `LF_PRECOMP` signature.
2. **`tools/link/pure_link.py`**:
   - Filters out any legacy `*PCH.cpp.obj` under `build/link/plain/objs/`.
   - Reads active `<Name>PCH.obj` paths from `build/link/plain/pch_manifest.json` via `pch_build.collect_pch_objects()` and appends them to the `link.exe` response file after the exe-ordered TU objects (preserving `.CRT$XCU` static initializer order and normal TU COMDAT ownership).

---

## 4. Exact `tools/daocheck.py` Integration Snippet

> **Note:** `tools/daocheck.py` is intentionally unmodified on branch `agy/w17-pch-infrastructure` to avoid merge conflicts with concurrent `daocheck.py` work. Apply the two tiny edits below once both branches merge.

1. Add the import next to `nonmatching` near line 44 of `tools/daocheck.py`:

```python
import pch_build  # noqa: E402
```

2. Replace lines 134–136 in `compile_unit(src, flags, workdir)` (`hm = HDRSTOP.search(text)` / `pch_args = []` / `if hm:`):

```python
    pch_args, pch_info = pch_build.prepare_pch_for_source(
        src, flags, toolchain=MSVC, text=text, env=env
    )
    if pch_info is not None:
        if not pch_info["ok"]:
            return 2, pch_info["error"], obj, asm
        if pch_info["debug_mode"] == "Zi":
            flags = [f for f in flags if not f.startswith("/Fd")]
        hm = None  # project PCH supersedes legacy #pragma hdrstop
    else:
        hm = HDRSTOP.search(text)
    if hm:
```

That is the entire `tools/daocheck.py` integration: standalone `python tools/daocheck.py <file.cpp>`, `tools/job_daocheck.py`, and `tools/link/build_objs.py` all automatically use the committed `build/pch/<hash>/<build>/<Name>PCH.pch` when a `.cpp` begins with `#include "PCH/<Name>PCH.h"`, while legacy `#pragma hdrstop` TUs continue working untouched.

---

## 5. Empirical VC8 SP1 Verification (`/Yc` + `/Yu` + `/Z7` & `/Zi`)

All behavior below was verified directly against VC8 SP1 (`cl.exe` 14.00.50727.762 + `link.exe /DEBUG /OPT:REF /OPT:ICF`) and automated in `python tools/pch_build.py --self-test`:

1. **Never pass `/Yl-` on VC8 SP1:**
   - In VC8 SP1, `/Yl<symbol>` takes a literal symbol suffix (the `/Yl-` disable switch was only added in VC9/VS2008). Passing `/Yl-` with `/Z7` causes VC8 to emit a 4-byte `.bss` symbol `___@@_PchSym_...@-`!
   - Omitting `/Yl-` produces **0 `PchSym` symbols** across both Bucket A and Bucket B (`/Z7` and `/Zi`) objects.
2. **Bucket A (`no-/Z7`) vs Bucket B (`/Z7` vs `/Zi`) linking:**
   - **Bucket A (`/Yc` + `/Yu`, no debug flag):** `CorePCH.obj` has `.debug$S=1`, `.debug$T=0`; consumers have `.debug$S=1`, `.debug$F=N`, zero `PchSym`, zero `LF_PRECOMP`.
   - **Bucket B (`/Z7`, default for Bucket B in `dev/debug-info-buckets.tsv`):** `CorePCH.obj` has `.debug$S=1`, `.debug$P=1` (precompiled type table); consumers keep all associative `.debug$S` sections (`106`–`133` in tests) plus `.debug$T=1` (`LF_PRECOMP` pointing at `CorePCH.obj`). Fully parallel-safe under `--jobs 16` with zero PDB locking.
   - **Bucket B (`/Zi`, if explicitly requested):** Both `/Yc` and `/Yu` must pass the identical `/Fd<pch_dir>/<Name>PCH.pdb` (otherwise VC8 fails with `C2858`/`C2859`). Supported by `pch_build.py`, though `/Z7` is strongly preferred for parallel builds because VC8 lacks `/FS`.
   - **Combined `link.exe /DEBUG /OPT:REF /OPT:ICF` (Bucket A + Bucket B `/Z7` + `CorePCH.obj`s):**
     - Exit code `0`
     - **0 `LNK2011`**, **0 `LNK2001` (`PchSym`)**, **0 `LNK4206`**, **0 `LNK4099`** (on project objects), **0 `C4653`**
     - **Bucket A/B EH folding 100% preserved:** identical EH-bearing functions (`std::vector<TagA>::_Xlen` in Bucket A vs `std::vector<TagB>::_Xlen` in Bucket B) stay at distinct VAs while `.text$x` `__ehhandler$` stubs fold across buckets, matching BioWare's `DAOrigins.exe`.
   - **Omitting or mismatching Bucket B `CorePCH.obj`:** Verified to trigger `warning LNK4206: precompiled type information not found; ... linking object as if no debug info`, confirming why `pure_link.py` must link `CorePCH.obj` and why `build_objs.py` includes `obj_path + obj_sha1` in the Bucket B `objcache` key.
3. **Zero `.text` / `.rdata` bloat under `/OPT:REF`:**
   - Compared `with_pch` vs `no_pch` `.map` files byte-for-byte under `/OPT:REF /OPT:ICF`:
     - `.text`: `0x8984` vs `0x8984` (**+0 bytes**)
     - `.rdata`: `0x1950` vs `0x1950` (**+0 bytes**)
     - `.rdata$r`: `0x0214` vs `0x0214` (**+0 bytes**)
     - `.xdata$x`: `0x076c` vs `0x076c` (**+0 bytes**)
   - Every COMDAT constant from `<string>`/`<vector>`/`<map>`/`<list>` in `CorePCH.obj` (`std::_Locbase`, `std::_Iosb`, etc.) is discarded by `/OPT:REF` (verified via `/VERBOSE:REF`). The only 4-byte non-COMDAT `.data` in `CorePCH.obj` is VC8 `<exception>`'s `static const char *_bad_alloc_Message`, which replaces one 4-byte copy per consumer TU (reducing total `.data` as more TUs share `CorePCH`).

---

## 6. `CorePCH` Pilot Results (5 Core TUs)

`include/PCH/CorePCH.h` contains a tight, macro-clean core set:
`<new>`, `<cstddef>`, `<cstring>`, `<algorithm>`, `<functional>`, `<utility>`, `<string>`, `<vector>`, `<map>`, `<list>`, `"ECBase/ECString.h"`, `"ECBase/ECDynArray.h"`.

Tested in scratch (without modifying the 5 source files on disk) by prepending `#include "PCH/CorePCH.h"`, removing `#pragma hdrstop`, compiling with `/Yu"PCH/CorePCH.h" /Fp<CorePCH.pch>`, and verifying every annotated function against `DAOrigins.exe` with `daocheck`'s COFF/PE matcher:

| Translation Unit | Bucket | Functions Matched | Baseline (`#pragma hdrstop`) | With `CorePCH.pch` | Speedup | `.debug$S` | `PchSym` |
|---|---:|---:|---:|---:|---:|---:|---:|
| `src/Core/DAThreadManager.cpp` | B (`/Z7`) | 7 / 7 (`MATCH`) | 1735 ms | 595 ms | 2.91x | 27 | 0 |
| `src/Core/CpuFeatures.cpp` | A | 6 / 6 (`MATCH`) | 492 ms | 128 ms | 3.86x | 1 | 0 |
| `src/Core/VectorMath.cpp` | A | 31 / 31 (`MATCH`) | 1154 ms | 325 ms | 3.55x | 1 | 0 |
| `src/Core/WorldTimer.cpp` | A | 22 / 22 (`MATCH`) | 1268 ms | 205 ms | 6.19x | 1 | 0 |
| `src/Core/CoreVectorClear.cpp` | B (`/Z7`) | 1 / 1 (`MATCH`) | 630 ms | 194 ms | 3.25x | 133 | 0 |
| **Total (5 Core TUs)** | **A + B** | **67 / 67 (100%)** | **5279 ms** | **1447 ms** | **3.65x** | intact | **0** |

---

## 7. CLI Reference & Adding New Project PCHs

### CLI Commands

```powershell
# List all registered project PCHs (include/PCH/*PCH.h <-> src/**/*PCH.cpp)
python tools/pch_build.py --list

# Scan src/ and print all active (pch_name, bucket, flags) consumer groups
python tools/pch_build.py --scan

# Manually build a PCH for Bucket A, Bucket B (/Z7), or both
python tools/pch_build.py --build CorePCH --bucket both

# Run the end-to-end VC8 cl.exe + link.exe self-test (Bucket A, Bucket B /Z7, Bucket B /Zi)
python tools/pch_build.py --self-test
```

### Adding Another Project PCH (e.g. `GraphicsPCH`)

1. Create `include/PCH/GraphicsPCH.h` (`#pragma once`, universally safe headers for that project).
2. Create `src/Rendering/GraphicsPCH.cpp` containing `#include "PCH/GraphicsPCH.h"`.
3. Verify discovery and build: `python tools/pch_build.py --list` and `python tools/pch_build.py --build GraphicsPCH`.
4. Migrate consumer TUs in that subsystem by placing `#include "PCH/GraphicsPCH.h"` as the first non-comment `#include` and removing `#pragma hdrstop`, verifying each TU with `python tools/daocheck.py <file.cpp>` (0 bytes differ) and `python tools/link/gate_all.py`.
