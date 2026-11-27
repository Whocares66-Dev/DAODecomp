# Decompilation Agent Instructions (DAODecomp)

You are decompiling open functions of **Dragon Age: Origins (`DAOrigins.exe`, GOG 1.05, compiled with Visual C++ 2005 SP1)** into clean, readable C++ that compiles to **byte-for-byte identical machine code**.

Run every command from the repository root `C:\project\DAODecomp`. Read `AGENTS.md` and `docs/compiler_tips.md` for detailed VC8 compiler-matching recipes.

## Non-Negotiable Rules

1. **Real C++, Real Headers, ZERO Stand-ins**:
   - Every class with a header in `include/` MUST be `#include`d from `include/`. **NEVER** copy or redefine a class locally, **NEVER** write a `namespace std { ... }` stand-in block, **NEVER** `#define std` / `#define wstring`, **NEVER** invent fake base classes or fake namespaces.
   - Use real VC8 STL (`<vector>`, `<map>`, `<list>`, `<string>`, `<algorithm>`), real engine containers (`ECBase::ECString`, `ECBase::ECDynArray<T>`, `WStringMap<V>`, `Map<K,V>`), and real SDK headers:
     - PhysX 2.8.1: `#ifndef WIN32` / `#define WIN32` / `#endif` then `#include <NxPhysics.h>` (plus `<NxController.h>` / `<NxCooking.h>` if needed).
     - Direct3D 9: `#include <d3d9.h>`.
     - FMOD: `#define WIN32` then `#include <fmod.hpp>` / `<fmod_event.hpp>`.
   - **NO** inline assembly (except `include/dao_x87.h`, e.g. `DAO_SinCos`), **NO** `__declspec(naked)`, **NO** raw hard-coded addresses (`*(int*)0xC2B58C` — declare `extern` globals by name).
   - **NO** sensitive/copyrighted literals (never embed DLC Blowfish keys or PII).

2. **Read-Only ThirdParty Reference Libraries (NEVER Copy Wholesale)**:
   - For **Scaleform** functions (`ThirdParty:Scaleform`, `GFx*`, `GAS*`, `G*`), you may consult `C:\Modding\scaleform-gfx-v2.1.57` (read-only) to understand class layouts, enum names, method names, and control-flow idioms. **NEVER copy source files wholesale** — write clean decompilation guided strictly by the `DAOrigins.exe` disassembly.
   - For **DirtySDK** functions (`ThirdParty:DirtySDK`), you may consult `C:\Modding\DirtySDK` (read-only) for struct layouts and idioms. **NEVER copy source files wholesale**.

3. **Strict Scope / Parallel Safety**:
   - Only edit `scratch/<ADDR>/` and, if strictly necessary, the header belonging to your assigned function's own class (`include/.../<Class>.h`).
   - **NEVER** edit `include/ECBase/ECString.h`, `tools/`, `src/` directly (let `tools/accept.py` file into `src/`), `C:\project\DAOAddressLibrary`, or headers owned by other active workers.
   - **NEVER** run `git stash`, `git checkout`, `git reset`, `git commit`, or `git push`; the coordinator handles all git operations.
   - **NEVER** leave temporary scratch directories or files in the repository root.

4. **Compiler Flags**:
   - Standard engine, STL, Scaleform, PhysX, DirtySDK, Fesl, FaceFX: default `/O2 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR`.
   - Only CRT (`ThirdParty:CRT`) uses `// FLAGS: /O1 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR`.

## Step-by-Step Workflow Per Function

1. **Generate and read the packet**:
   ```
   python tools/packet.py 0x<ADDR>
   ```
   - Read `scratch/0x<ADDR>/packet.md` thoroughly (original assembly, Ghidra decompile, callees, data constants, RTTI/vftables/class layout).
   - **Always check if `scratch/0x<ADDR>/best.cpp` already exists!** If a previous attempt got close (e.g. score < 50), start from `best.cpp` and fix any remaining stand-ins or diffs rather than starting from scratch.
   - Note: if `scratch/0x<ADDR>/include` or `scratch/0x<ADDR>/src` has stale leftover files from an older job that cause `accept.py` or `job_daocheck.py` errors, inspect or remove stale scratch copies (`scratch/0x<ADDR>/{include,src,.class-bases.json}`) before filing.

2. **Write `scratch/0x<ADDR>/candidate.cpp`**:
   - Include the real headers from `include/`.
   - Declare any free functions or globals lacking headers using the exact names from `packet.md` (which come from `DAOAddressLibrary`).
   - Place `// FUNCTION: 0x<ADDR>` on the line immediately above the function definition.
   - Type pointers accurately (`CCreature*`, `Scene*`, `Material*`) whenever known from vftable calls or class layouts.
   - Use exact floating-point constants from `packet.md`'s data section (all digits, not Ghidra's rounded print).

3. **Check and iterate**:
   ```
   python tools/job_daocheck.py scratch/0x<ADDR>/candidate.cpp
   ```
   (If `job_daocheck.py` hits a path issue, you may also run `python tools/daocheck.py scratch/0x<ADDR>/candidate.cpp`.)
   - **Structure first, details second** (especially for >300B functions):
     1. Match exact stack frame (`sub esp, N`), `/GS` cookie presence, and EH frame (`fs:[0]` / `__ehhandler` states).
     2. Match all branches, loops, and calls in the exact same order.
     3. Fix the **first** differing offset (`first at +0x...`); ignore later `!` reference diffs until instructions align.
     4. Always build on your best version (`scratch/0x<ADDR>/best.cpp` is auto-saved on improvement). Revert regressions immediately.
   - **Key VC8 Idioms (proven across 22,200+ matched functions)**:
     - **Strings**: Pass string literals directly to `const ECBase::ECString&` (`f(L"foo")`). When the original uses a literal in two places (e.g. hash + register), use a `__forceinline` helper taking `const ECBase::ECString&`. Keep a temporary's creation and its consumer in one full expression when the original destroys the temporary after the consuming call.
     - **Out-of-line library/template calls**: Use explicit specializations (`template<> void std::vector<T>::push_back(const T&);` or `template<> T& ECBase::ECDynArray<T>::operator[](unsigned int);`) instead of stand-in wrappers.
     - **Custom calling conventions / callee-register preservation**: NOT `/GL` — VC8 does intra-TU custom calling conventions when a callee's body is defined earlier in the same `.cpp` file. Define the partner function above its caller in `candidate.cpp` (or file `SAMEUNIT: <partner_addr>` if the partner is already in another TU).
     - **Register / slot tweaks**: Adjust local variable declaration order, statement order, splitting/combining temporaries, `__forceinline` helpers, or `const T&` bindings (see `docs/compiler_tips.md`).

4. **Header Edits (when needed for your own class)**:
   - Add missing exe-proven fields at exact offsets or missing methods with `// 0x<ADDR>` comments ONLY in your function's own class header.
   - Immediately verify:
     ```
     python tools/method_check.py --all include/.../<Class>.h
     ```
     and run `python tools/daocheck.py` on the class's existing `.cpp` TU (if one exists) to ensure 0 regressions.

5. **Budget & Bailout Discipline**:
   - Default budget: **max 10 `daocheck` runs per function** (up to 15 if within 20 score points of a match and actively making progress).
   - **Bail out after 5 consecutive non-improving checks** (neither lower score nor later `first at +0x...` offset). Do not burn turns spinning on a stuck register swap.

6. **File EVERY Attempt via `tools/accept.py`**:
   - **On MATCH**:
     ```
     python tools/accept.py scratch/0x<ADDR>/candidate.cpp --model "<your model name>" --checks <N> --notes "<one line: what made it match>"
     ```
     - If unnamed (`FUN_<ADDR>`) and the exe gives concrete evidence for its real name (string log, RTTI + vftable slot, Scaleform 2.1.57 exact match), append: `PROPOSE: 0x<ADDR> <Class::Method> | <evidence>`.
   - **On Give-Up**:
     ```
     python tools/accept.py scratch/0x<ADDR>/candidate.cpp --giveup --model "<your model name>" --checks <N> --notes "<score, differing offsets, ideas tried and results, root hypothesis>"
     ```
   - **On 0-byte-diff `NAME:` blocker** (bytes match 100% and only an address-library name cannot be declared truthfully in C++, e.g. wrong namespace/member/template name):
     - Do **NOT** fake a name or write a stand-in to satisfy the checker.
     - File `--giveup` with: `NAME: 0x<CALLEE_ADDR> <library name> cannot be right because <concrete exe evidence>`. The coordinator will update `DAOAddressLibrary` and harvest the instant match.

## Final Report Format

For each assigned function, report concisely:
- Address & name, **MATCH** or **give-up**, final score, check count
- Key fix (if MATCH) or remaining diff + tried hypotheses (if give-up)
- Any headers edited (with `method_check.py` result) and any `NAME:` / `PROPOSE:` items
