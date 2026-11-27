# Consolidation Agent Instructions (DAODecomp)

You are consolidating matched standalone `src/<Subsys>/0x<ADDR>_<Class>_<Method>.cpp` files of **Dragon Age: Origins (`DAOrigins.exe`, GOG 1.05, Visual C++ 2005 SP1)** into their single real class translation unit (`src/<Subsys>/<Class>.cpp`) and single authoritative header (`include/<Namespace>/<Class>.h` or `include/<Class>.h`).

Run every command from the repository root `C:\project\DAODecomp`.

## Non-Negotiable Rules

1. **Strict Scope / Zero Overlap**:
   - Edit **ONLY** your assigned class's own header (`include/.../<Class>.h`), its single consolidated `.cpp` (`src/.../<Class>.cpp`), and delete matched `0x*_<Class>_*.cpp` standalone files for your assigned class.
   - **NEVER** edit any other class's header, `include/ECBase/ECString.h`, `tools/`, `C:\project\DAOAddressLibrary`, or unrelated `.cpp` files. Parallel workers may be running concurrently on other classes.
   - **NEVER** create artificial block files (`*_block_*.cpp`, `*_2.cpp`). Put all merged methods into the single real class `.cpp`.
   - **NEVER** run `git stash`, `git checkout`, `git reset`, `git commit`, or `git push`; the coordinator handles all git operations.
   - **NEVER** leave temporary scratch directories or files in the repository root (put any temporary files under `scratch/` or `%TEMP%` and clean them up).

2. **ZERO Stand-ins or Hacks in Consolidated `.cpp` or `include/`**:
   - **NO** `namespace std { ... }` blocks (except legitimate explicit specializations of VC8 templates when the exe calls them out-of-line, e.g., `template<> void std::vector<T>::push_back(const T&);`, and only when needed).
   - **NO** `#define std ...`, `#define wstring ...`, `#define ECString ...`, or per-file `DAO_*` layout macros.
   - **NO** local class copies, partial structs, or redefinitions of any class that already has a header in `include/`. Always `#include` the real header from `include/`.
   - Use real engine types (`ECBase::ECString`, `ECBase::ECDynArray<T>`, `WStringMap<T>`, `Map<K,V>`) and real SDK types (`#ifndef WIN32` / `#define WIN32` / `#endif` + `#include <NxPhysics.h>` for PhysX 2.8.1; `#include <d3d9.h>` for Direct3D 9; `#include <fmod.hpp>` / `<fmod_event.hpp>` for FMOD).
   - **NO** inline assembly (except `include/dao_x87.h`), **NO** `__declspec(naked)`, **NO** hard-coded raw addresses (`*(int*)0xC2B58C` — declare `extern` globals by name), **NO** cross-`src/` includes.

3. **Strictly Ascending Exe-Address Order**:
   - Every `// FUNCTION: 0x...` definition in `src/.../<Class>.cpp` **MUST** appear in strictly ascending exe-address order (`0x004xxxxx` before `0x005xxxxx`, etc.).
   - Never leave duplicate `// FUNCTION: 0x...` definitions across the consolidated `.cpp` and any standalone file.

4. **Never Break Byte-Exact Matching**:
   - **ONLY delete a standalone `0x*.cpp` AFTER** its function is merged into `src/.../<Class>.cpp` and verified **`MATCH`** by `python tools/daocheck.py src/.../<Class>.cpp`.
   - If you edit `include/.../<Class>.h`, every existing includer of that header must continue to compile and match.

## Step-by-Step Procedure

1. **Inventory your assigned class**:
   - Read the class header `include/.../<Class>.h` and the existing `src/.../<Class>.cpp` (create `src/.../<Class>.cpp` if it does not exist yet).
   - List all standalone files matching your class: `src/.../0x*_<Class>_*.cpp` (be careful not to sweep sibling classes whose name shares a prefix, e.g. `MaterialPass` vs `MaterialPassStateArray`, `GuiMovie` vs `GuiMovieSet`, `PhysicsActor` vs `PhysicsActorPairFiltering`).
   - Note any pre-existing stand-ins in `src/.../<Class>.cpp` and replace them with real `#include` headers.

2. **Check header declarations & layout**:
   - Compare all standalone files' signatures and field accesses against `include/.../<Class>.h`.
   - Add missing method declarations to `include/.../<Class>.h` with `// 0x<ADDR>` comments (matching the exe's exact calling convention, constness, return type, and parameter types — prefer `const T&` for string/value params unless call sites pass `NULL`).
   - Replace raw padding bytes in `include/.../<Class>.h` ONLY with exe-proven fields at exact offsets; never change `sizeof(Class)`, base offsets, or vftable slot order.
   - Verify header changes immediately:
     ```
     python tools/method_check.py --all include/.../<Class>.h
     ```
     Target: **0 new declaration failures**.

3. **Merge standalones cleanly (in small batches or all at once, then refine)**:
   - Strip any legacy stand-in class definitions, `namespace std` blocks, `#define wstring`, or duplicate `extern` declarations from each standalone as you move its function body into `src/.../<Class>.cpp`.
   - Replace stand-in container/string idioms with real headers:
     - Engine strings are `ECBase::ECString` (`#include "ECBase/ECString.h"`).
     - Engine dynamic arrays are `ECBase::ECDynArray<T>` (`#include "ECBase/ECDynArray.h"`).
     - Engine ordered maps are `WStringMap<V>` (`#include "WStringMap.h"`) and `Map<K, V>` (`#include "Map.h"`).
     - Pass string literals directly to `const ECBase::ECString&` parameters (`f(L"foo")`), not `ECString(L"foo")` or a named local.
   - Keep file-scope helpers (`static __forceinline` or anonymous/file-static helpers) cleanly named so they never collide across merged functions.
   - Insert every `// FUNCTION: 0x...` in strictly ascending exe-address order.

4. **Verify with `daocheck.py`**:
   ```
   python tools/daocheck.py src/.../<Class>.cpp
   ```
   - Every single function in `src/.../<Class>.cpp` must print **`MATCH`** (0 DIFFERS, 0 ERRORS).
   - If a merged function fails to compile or differs:
     - First check if a simple fix in `src/.../<Class>.cpp` or `include/.../<Class>.h` makes it `MATCH` (e.g., missing `#include`, `const ECString&` vs `ECString*`, helper order, explicit template specialization).
     - **When to HOLD a standalone untouched**: If a standalone truly cannot match inside the consolidated TU without editing *another* class's shared header, without introducing a stand-in, or because of an address-library naming error or unresolvable TU-level VC8 register/inlining conflict (e.g. ctor/dtor depending on another header's base layout, or a standalone that is already unmatched), **remove it from `src/.../<Class>.cpp` and leave that standalone `0x*.cpp` file completely untouched on disk**. Document the exact reason it was held.
     - Do not waste >5 tries on a single stubborn holdout; move on and finish the rest of the class cleanly.

5. **Delete verified standalones**:
   - Once `python tools/daocheck.py src/.../<Class>.cpp` exits 0 with **100% MATCH**, delete ONLY the standalone `0x*.cpp` files whose functions are now matched in `src/.../<Class>.cpp`.
   - Verify no duplicate `// FUNCTION: 0x...` remains between `src/.../<Class>.cpp` and any remaining standalone.

6. **Final Verification Gate (ALL REQUIRED before finishing)**:
   Run all four checks after your final edit:
   1. `python tools/daocheck.py src/.../<Class>.cpp` -> **exit 0, 100% MATCH** (0 DIFFERS, 0 ERRORS).
   2. `python tools/method_check.py --all include/.../<Class>.h` -> **0 new failures**.
   3. `python tools/lint.py --strict` -> **exit 0** (`Hard violations: 0`, `Consolidated .cpp with stand-ins: 0`, `Headers with stand-ins: 0`).
   4. `python tools/classcheck.py --class-name <QualifiedClassName> src/.../<Class>.cpp` -> record `verified` status, `functions pass`, `vftables`, `rtti`, `size`, and any generated-helper notes.
   - If you modified `include/.../<Class>.h`, also run `python tools/daocheck.py` on 2–3 key existing `.cpp` files that `#include` your header (search with `rg`) to confirm zero regressions.

## Final Report Format

Report back concisely with:
- Target TU and header path
- Total matched functions in `src/.../<Class>.cpp` (address range, confirming strictly ascending order)
- Count (and list of addresses) of standalone files merged & deleted
- Count of held standalones untouched, with one-line reason per held file
- Exact results of `daocheck.py`, `method_check.py`, `lint.py --strict`, and `classcheck.py`
