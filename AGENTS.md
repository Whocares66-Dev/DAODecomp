# DAODecomp — Project Instructions

A byte-accurate decompilation of **Dragon Age: Origins** (`DAOrigins.exe`, GOG 1.05.13263.0, Visual C++ 2005 SP1) into clean, readable, whole-program-linkable C++. Licensed under GPL 3.0 (`LICENSE`).

Run every command from the repository root `C:\project\DAODecomp`.

## Role Routing

Not every agent launched in this repository is decompiling a single function. Read the guide for your task:

- **Decompiling a function:** read **`dev/DECOMP_AGENT.md`** (full loop, compiler forensics, Bag of Tricks, when to stop) and **`dev/compiler_tips.md`** (VC8 SP1 codegen reference).
- **Consolidating TUs, fixing headers, or fixing whole-program link issues:** follow the verification & link rules below (work in isolated git worktrees when parallelized).
- **Naming / `DAOAddressLibrary` reconciliation:** verify every claim against `DAOrigins.exe` disassembly before proposing changes; never edit `C:\project\DAOAddressLibrary` without explicit authorization.

## Non-Negotiable Repository Standards

1. **Real C++, Real Headers, ZERO Stand-Ins:**
   - Every shared class has **one** authoritative definition in `include/`. Never copy a class into a `.cpp`, never write `namespace std { ... }`, never `#define std` / `#define wstring`, never use raw offset casts (`*(int*)((char*)p + 8)`), never use `operator_new` / `operator_delete` stand-ins.
   - Use real VC8 STL (`<vector>`, `<map>`, `<list>`, `<hash_map>`, `<string>`), real engine types (`ECBase::ECString`, `ECBase::ECDynArray<T>`, `Map<K,V>`, `WStringMap<V>`), and real SDK headers (Direct3D 9 `<d3d9.h>`, PhysX 2.8.1 `#define WIN32` + `<NxPhysics.h>`, FMOD `<fmod.hpp>`).
   - **No inline assembly** (except `include/dao_x87.h`), **no `__declspec(naked)`**, **no hard-coded addresses** (`*(int*)0xC2B58C` — declare `extern` globals by name).
   - **No layout-assert typedefs** (`typedef char X[cond ? 1 : -1];`) in headers or sources: they add declarations the original didn't have, which shifts VC8 codegen (declaration-count ties); layouts are proven by the byte gate and recorded as `// +0xNN` offset comments on members.
2. **Scope & Legal Boundaries:**
   - **NEVER** commit or embed PII, secrets, game binaries, or copyrighted DLC encryption keys. UnlockErfSource (0x00487840) is decompiled with the real types, but the DLC key bytes never enter the repo: the source references them by name only and the build extracts their bytes from the user's own exe into the ignored `build/` folder.
   - **NEVER** decompile excluded open-source libraries (`zlib`, `libjpeg`, `expat`, `TinyXML`, `LogitechLCD`, PhysX `NxuStream2`).
   - Treat sibling repos (`C:\project\DAOAddressLibrary`, `C:\project\daolib`) and reference SDKs as **read-only** unless explicitly instructed otherwise.
3. **Byte Accuracy, Code Quality & Formatting:**
   - Every annotated function (`// FUNCTION: 0x...`) must compile with VC8 SP1 to **0 bytes differ, 0 reference errors**, or be a registered NONMATCHING function (below) (`python tools/daocheck.py <file>` or `python tools/job_daocheck.py <file>`).
   - **When a function cannot be matched**, in order of preference: a genuine match > a marked hack match (`// HACK(0x<ADDR>)` on each hack line + a row in `dev/hack-matches.tsv`) > **NONMATCHING**: keep the `// FUNCTION:` annotation, put `// NONMATCHING: <n> bytes differ; <what differs, one line>` on the line directly above it, and add its row to `dev/nonmatching.tsv` (`address function file diff_bytes size_exact why equivalence_check`). NONMATCHING requires equivalence checked against the disassembly and recorded in `equivalence_check`: same calls, arguments, branches and memory effects; only registers, stack slots and instruction/operand order may differ. `daocheck.py` then prints `EQUIVALENT` (exit 0); `lint.py --strict` fails on any marker without its row or row without its marker (HACK and NONMATCHING alike).
   - **Never use `git stash`** in a worktree: the stash stack is shared by every worktree and other agents push and pop it. Set work aside with a temporary commit on your own branch.
   - **Declaration-count ties** (`dev/linking.md`, `dev/decl-count-flaky.txt`, `tools/declcount_probe.py`): some functions' bytes depend on how many declarations their file sees (VC8 symbol order). When a real declaration change flips one, first look for a duplicate or non-original declaration in its include closure; otherwise register it NONMATCHING. **Never pad**: no dummy or unused declarations added to move the count, not even as a HACK.
   - Never drop or duplicate an existing `// FUNCTION: 0x...` annotation (use `inline __declspec(noinline)` for COMDAT bodies/specializations shared across TUs so `LNK4006` duplicates stay at zero).
   - Format modified C++ files with Microsoft `clang-format` (`--style=file`).
   - Run `python tools/lint.py --strict` — must report **0 hard violations, 0 consolidated stand-ins, 0 header stand-ins**, and measuring link `name_splits`, `unproven_refs` and `type_mismatches` counts no higher than `dev/name-splits-baseline.json` (one exe address = one name across all objects; every reference proven and of the target's kind and argument size; `dev/linking.md` §1).
   - Run `python tools/link/gate_all.py` before merging: verifies object compilation (`build_objs`), pure MSVC link (`pure_link`), whole-program byte comparison (`measure_link`), `lint --strict`, `name_splits`, and `comdat_gate` against `dev/name-splits-baseline.json` and `dev/comdat-gate-baseline.json` (`--update` lowers a baseline after an improvement).
   - **One name per exe address:** never declare one function or global under a second name or type (a placeholder, a stand-in struct, a mistyped template argument): daocheck and the measuring link bind both to the same address and pass, but a real link makes two symbols. Nor bind a reference by name alone or declare it with other arguments than the exe's function takes. `tools/link/measure_link.py` reports them (`name_splits N, unproven_refs N, type_mismatches N`, `build/link/plain/name_splits.json`); the counts may only go down (`python tools/link/name_splits.py --check`, `--update` after a decrease).
4. **Parallel Safety & Git Hygiene:**
   - Worker agents operating in the shared workspace only edit `scratch/<ADDR>/` (test header changes via `scratch/<ADDR>/include/` + `tools/job_daocheck.py` and emit `scratch/<ADDR>/header_needed.patch`).
   - Multi-file consolidation/link-fix agents run in isolated git worktrees and export patches; the coordinator merges, verifies, commits, and pushes. Never `git add .` blindly — always stage explicit paths (`include/`, `src/`, `dev/`, etc.).

## Toolchain & Flags

- **Compiler:** Visual C++ 2005 SP1 (`cl` 14.00.50727.762) at `C:\toolchains\msvc8` (CRT KB971090 at `C:\toolchains\msvc8-kb971090`, PhysX 2.8.1 at `C:\toolchains\physx281`, DirectX SDK Nov 2007 at `C:\toolchains\dxsdk-nov2007`). See `BUILD.md`.
- **Standard flags:** `/O2 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR` (custom register conventions are per file: VC8 makes them when the callee's body comes earlier in the same file).
- **CRT-only flag override:** `ThirdParty:CRT` uses `// FLAGS: /O1 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR`.
- Pass compiler flags from Python or PowerShell, never Git Bash (Git Bash rewrites `/O2` into a path).

## Key Tools & Paths

| Path | Purpose |
|---|---|
| `include/` | Canonical shared class headers (one definition per class) |
| `src/<Subsystem>/<Class>.cpp` | Consolidated byte-matched translation units organized by subsystem |
| `dev/DECOMP_AGENT.md` | Authoritative function-decompilation guide, compiler forensics, and Bag of Tricks |
| `dev/compiler_tips.md` | Proven VC8 SP1 codegen patterns and idioms |
| `tools/packet.py <0xADDR>` | Generate `scratch/<0xADDR>/packet.md` (disassembly, Ghidra decompile, callees, data, class skeleton) |
| `tools/daocheck.py` / `tools/job_daocheck.py` | Compile and byte-compare every `// FUNCTION:` against `DAOrigins.exe` (for `job_daocheck.py`, put `--full` *after* the path!) |
| `tools/next.py` | Query open engine functions |
| `tools/lint.py --strict` | Enforce zero hard violations, zero consolidated/header stand-ins, and track legacy `0x*.cpp` |
| `tools/header_gate.py` / `tools/method_check.py --all <hdr>` | Verify header layouts, sizes, vftables, and `// 0xADDR` method signatures against `DAOrigins.exe` |
| `tools/reach_compare.py --split-standins` | Measure header-change impact across transitive includers (`LOST_CLEAN` = hard fail) |
| `tools/link/build_objs.py --set plain --jobs 18` | Build all plain translation units into COFF objects |
| `tools/link/measure_link.py plain --jobs 8` | Whole-program plain link + byte comparison of all annotated functions against `DAOrigins.exe`; name-consistency check (`name_splits`) |
| `tools/link/name_splits.py --check` / `--update` / `--tsv FILE` | Gate the measuring link's name splits, unproven references and type mismatches against `dev/name-splits-baseline.json`; lower the baseline; list the splits |
| `C:\project\DAOAddressLibrary\data\addresses.csv` | Single source of truth for names, IDs, and addresses (read-only; `tools/addrlib.py kept` checks ID stability) |
| `dev/linking.md`, `dev/layout.md`, `dev/data.md`, `dev/image.md`, `dev/translation-units.md`, `dev/lessons.md` | Linking, declaration-count ties, exe layout, data sections, PE image, restoring original translation units, retrospective |
| `dev/` | Tool registers (NONMATCHING, HACK, flaky, proposed names, proofs), engineering docs, agent/cloud runbooks, and `DAOAddressLibrary` proposals |
