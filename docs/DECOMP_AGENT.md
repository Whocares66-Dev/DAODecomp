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
   - For **Scaleform** functions (`ThirdParty:Scaleform`, `GFx*`, `GAS*`, `G*`), you may consult a read-only Scaleform reference source if your brief gives its location, to understand class layouts, enum names, method names, and control-flow idioms. **NEVER copy source files wholesale** — write clean decompilation guided strictly by the `DAOrigins.exe` disassembly.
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
   - **Key VC8 Idioms (proven across 22,300+ matched functions)**:
     - **Strings**: Pass string literals directly to `const ECBase::ECString&` (`f(L"foo")`). When the original uses a literal in two places (e.g. hash + register), use a `__forceinline` helper taking `const ECBase::ECString&`. Keep a temporary's creation and its consumer in one full expression when the original destroys the temporary after the consuming call.
     - **Out-of-line library/template calls**: Use explicit specializations (`template<> void std::vector<T>::push_back(const T&);` or `template<> T& ECBase::ECDynArray<T>::operator[](unsigned int);`) instead of stand-in wrappers. If the caller ALSO relies on the optimizer seeing the body (not treating an out-param/iterator as escaped), use `template<> inline __declspec(noinline) ... { /* real body */ }`.
     - **Custom calling conventions / callee-register preservation**: NOT `/GL` — VC8 does intra-TU custom calling conventions when a callee's body is defined earlier in the same `.cpp` file. Define the partner function above its caller in `candidate.cpp` (or test inside the class's consolidated `.cpp` TU, or file `SAMEUNIT: <partner_addr>` if the partner is already in another TU).

   - **Bag of Tricks for Closing Score 1–20 Gaps** (when size & references match and only 1–20 bytes of registers, stack slots, SIB, SSE, or instruction order differ — work through these systematically, 1 change per check, reverting regressions; see also `docs/compiler_tips.md` Waves LF1 & LT22–LT28):
     0. **Proven High-Leverage Levers (Waves LF1 & LT22–LT28)**:
        - **Own-TU mod/ref & dropping bodiless `template <>` declarations:** Drop bodiless `template <> void std::vector<T>::push_back(...)` / `_Tidy()` declarations hiding template bodies (`CCParty::Add`, `ItemLocation::Add`, `BuildBillboards`), and test inside a copy of the owning consolidated TU (`EffectsManager::ApplyAreaOfEffect`, `CSSubActionHandler::Drive`).
        - **Visible `inline __declspec(noinline)` COMDAT template getters** (`SmartData::Attribute<bool/unsigned int>::Get()`, `vector<unsigned int>::size()`): enables VC8 register preservation (`StatsFloaty::Update`, `PerformActionOnTarget`, `SoundOcclusionCache::Query`). Note: for non-template class methods, VC8 may defer `inline __declspec(noinline)` until after callers — real non-inline SAMEUNIT above caller gives full call-effect analysis (`LoadTileLevel`).
        - **`/EHsc` TU-wide nothrow inference:** If consolidating a nothrow callee (e.g. calling only `extern "C"` CRT `fmod`) drops a constructor's EH frame, the callee belonged to a separate original TU (`SpeedTreeInstance_2.cpp`).
        - **Bit-field typing for `fimul`:** `unsigned int field : 16` emits `fimul` on `movzx`; `unsigned short` always emits `fild + fmulp` (`ModelAnimationTree::Entry::FireEvents`).
        - **`const float &` x87/FMUL ordering:** Passing a float by `const float &` to a `__forceinline` helper stops commutative `FMUL` canonicalization (`ApplyFillTexture`); reading a struct float via `const float &` earlier stops x87 CSE compare reversal (`GrowBoundsByInstance`).
        - **Scalar-replaced copy via scoped `tmp`:** `Make(&tmp); list = tmp;` keeps `list` non-escaped and fixes load + SIB `[offset+data]` order (`ReadMesh`).
        - **True declaration order + POD-vs-EH scope ranges:** VC8 sorts equal-weight locals by an unstable permutation of declaration order (use true ctor order & lexical `{}` scopes, not artificial structs) and starts POD packing at the enclosing scope's first EH object (`ParseEntitlementListResponse`, `CCArea::WriteToSave`, `BuildBillboards`).
        - **Named pointer/bool phase tie-breaks & return-by-value temporaries:** A named pointer before a store (`OnLoginSuccess`), named attribute pointers before chained calls (`CCParty::CCParty`), return-by-value vector/struct temporaries (`UpdateTerrainTilt`), and down/up `static_cast<Derived&>(*p).virt()` for MI vcalls (`AnimModelLods::ReloadModel`).
     1. **Commutative operand & SIB swaps (`[ecx+eax]` vs `[eax+ecx]`, `xmm0`/`xmm1`, `fld` order, `cmp a, b` vs `cmp b, a`)**:
        - Swap operands in `a + b`, `a * b`, `a == b`, `a != b`.
        - For SSE/x87 accumulators (`F32vec4` / `Vector4f` / `float`), switch between `acc = acc + term` and compound `acc += term` (compound `+=` keeps `acc` in `xmm0`, e.g. `0x0073E7F0`).
        - For `lea [base + offset]` vs `[offset + base]` in loops, VC8 strength reduction of `start[i]` always emits `[temp + start]`; carry a source-level byte offset (`for (unsigned i = 0, offset = 0; ...; ++i, offset += sizeof(T))`) to get `[start + offset]` (`0x006CFB60`). For commutative local sums (`start + padding`), VC8 orders operands by reverse order of each local's first assignment, including a dead initial `= 0` (`0x00A2B800`).
        - For `js` vs `jl` / `jge` vs `jns` loop guards: test `i < count` vs `count > 0`, signed vs unsigned index, and `int n = count - 1; for (int i = n; i >= 0; --i)` vs `for (int i = count - 1; i >= 0; --i)`.
     2. **Single-register swaps (`eax`/`edx`, `esi`/`edi`, `ebx`/`ebp`, `ecx`/`edx`)**:
        - Reorder local variable declarations OR first uses (VC8 assigns GPRs in first-def/use order).
        - Bind a member/iterator read or computed delta through a `const T&` local (`const T& v = it->second; use(v);` flips `esi`/`edi`, `0x008052C0`; `const unsigned long &ticks = elapsedTicks;` stops expression forwarding, `0x00467380`), or expand min/max clamps using the named delta on both sides (`0x005CA1B0`).
        - Add `__restrict` to a single pointer parameter or local pointer (pulls pointer loads ahead of `fld`/calls and breaks aliasing, e.g. `0x008052C0`, `0x00543910`).
        - Wrap a sub-expression, lookup, or branch body in a tiny `__forceinline` helper (creates a fresh value-numbering boundary in VC8's register allocator — cracked `0x0074D8C0`, `0x008435F0`, `0x0051B8D0`, `0x006A7F30`). Conversely, if a helper inside an `if (...)` condition is blocking stack-slot sharing, try flattening it (`0x005BA530`).
        - Split vs combine a chain (`T* p = Get(); p->Foo(x);` vs `Get()->Foo(x);`) or split/merge early returns (`if (!a) return; if (!b) return;` vs `if (!a || !b) return;`, e.g. `0x00958CE0`, `0x0068D8F0`).
        - Watch for constant-`1` pooling into `ebx`: `entry.state == 1` alongside `return true;` can pool `1` into `ebx` and flip `ebx`/`ebp` (`0x00767100`).
        - Widen/narrow a local or key (`int` vs `unsigned` vs `short`/`unsigned char`, e.g. `0x006A7F30`).
        - Check whether a callee is `static __stdcall` in the header when the exe reloads `ecx` (`this`) before calling it — making it non-static `__thiscall` fixes both `ecx` and register pressure (e.g. `0x00760DC0`, `0x00571F90`).
     3. **Stack-slot swaps (`esp+N` vs `esp+M`, e.g. `sc=2..10`)**:
        - Enclose short-lived locals (including small `char` buffers under `/GS`, `0x00A3EDB0`) inside sibling `{ ... }` blocks so VC8 shares/reuses the exact slot for a later local — never use fake `union`-of-locals structs (`0x00A390F0`).
        - Check `/GS` named-local vs temporary rules: a **named** local with a `char` array (e.g. `CResRef`) is hoisted up to the security cookie, whereas an implicit-conversion **temporary** stays below with no cookie (`0x00687570` vs `0x005C8F90`).
        - Check `goto` / break label placement relative to destructors: placing a label inside an `if` right after a loop vs outside changes destructor cleanup edges and VC8's stack-slot coloring (`0x005BA530`).
        - Separate declaration from assignment (`FindResult r; r = map.Find(k);` vs `FindResult r = map.Find(k);` — eliminates a stack spill and reads straight from `eax`, e.g. `0x005C3A80`).
        - Reorder two independent local declarations (especially `ECString`, `BlockRef`, or `__declspec(align(16))` vectors) — VC8 lays out stack slots strictly by lexical declaration/first-touch order.
        - Pass a 16-byte vector/struct by value vs `const T&` to a `__forceinline` helper, or test explicit `T tmp = ...;` copy vs in-place construction.
        - Remove unnecessary `volatile` parameters or `_ReadWriteBarrier()` crutches — a `volatile` param blocks VC8 from packing locals into a `new`-expression's slot (`0x007A83F0`), and plain `arr[i]` without a barrier can fix `ecx`/`edx` swaps (`0x006497A0`).
     4. **Instruction ordering around calls, loops, and x87/SSE**:
        - Hoist or sink a single expression across a call/branch (e.g. compute `abs(offset)` once before the branch, `0x00684DD0`; read a flag/count before a call or `_ReadWriteBarrier()`, `0x0071E300`).
        - Check `ECDynArray::InlineSize()` vs `size()`, and whether `Data()` / `operator[]` vs pointer arithmetic (`begin + i`) matches the loop's induction variable.
        - Use `_ReadWriteBarrier()` ONLY as a last-resort surgical lever when one load/store or spill order resists all natural C++ shapes (and test removing it if a cleaner shape works).
     5. **Same-TU (`SAMEUNIT`) escape analysis, declaration-count, & local-symbol-count check**:
        - If an SSE load won't fold (`movaps`/`subps xmm0, [mem]`) or a cursor/list loop swaps registers/slots, remember VC8 runs per-TU escape analysis transitively through callees defined in the TU (even after the caller!). Expose the callee/template bodies as **`inline __declspec(noinline)`** COMDATs (never non-inline `template<>`, which causes `LNK4006` duplicate symbols at link time!) — e.g. `Math::Vector4f::DistanceSquared` (`0x006CAD80`), or all 5 `ECList<T>` helpers (`pair()`, `push_back`, `Insert`, `GetFirst`, `GetNext_0xC` in `0x00649E40` / `0x00649FA0`).
        - If a `sc=1..8` diff is ONLY a lone register swap or `_this$GSCopy$` shift after a call to a method in the same class, check whether that callee should be a real non-static `__thiscall` member (not `static __stdcall`) AND test defining its body above your function (`SAMEUNIT`, e.g. `0x007AAC10`, `0x006CEFF0`). Also check if dropping an unnecessary `template<> const_iterator::_Inc();` specialization exposes the STL body (`0x0045F8A0`).
        - If a `sc=1..10` diff is ONLY x87/SSE load order (`fld`/`movaps` operand order), remember two proven levers: (a) split any vector-grouping struct into separate named `Math::Vector4f` locals (`0x007E5950`), and (b) VC8's tie-breaker depends on the count of local scalar/pointer symbols in the function body (`0x0073D780` — use named intermediate locals, never unused dummy vars!). For stubborn SIB `[a+b]` or map-iterator reload swaps, test negated boolean predicates (`if (!VecEmpty(v))` / `Done(it)`, `0x0063E5B0`).
        - If a `sc=1..4` diff is ONLY a local 2-instruction reorder of two independent loads, remember VC8's declaration-count sensitivity (`docs/compiler_tips.md`): try testing your candidate inside the class's real consolidated `.cpp` TU before giving up!

4. **Header Edits (when needed for your own class)**:
   - Add missing exe-proven fields at exact offsets or missing methods with `// 0x<ADDR>` comments ONLY in your function's own class header.
   - Immediately verify:
     ```
     python tools/method_check.py --all include/.../<Class>.h
     ```
     and run `python tools/daocheck.py` on the class's existing `.cpp` TU (if one exists) to ensure 0 regressions.

5. **Budget & Compiler Forensics Discipline**:
   - **When to keep going:** keep working as long as BOTH hold: (1) you still have distinct tricks/hypotheses to try (structural, header, TU-visibility, compiler-forensics — not cosmetic reshuffles of something already ruled out), and (2) the score is still making reasonable progress (your best score or diff bytes improved within your recent distinct hypotheses; a long flat stretch across several different mechanism families means you have plateaued). There is no check cap: hard VC8 SP1 register/slot locks routinely take 40–250+ checks, especially with scripted sweeps. **The time limit is set externally by the wave harness** — never estimate elapsed time or stop because you think time is short (agents told "~30 minutes" stopped after 6–8 real minutes believing their time was up).
   - **Switch to compiler forensics when surface edits plateau** (do not burn turns on shallow line shuffles or `volatile` crutches):
     1. Test inside a copy of the owning consolidated TU (`src/<Subsys>/<Class>.cpp`) — check both missing SAMEUNIT bodies (or bodiless `template <>` declarations hiding template bodies) AND extra bodies that belonged to a separate original TU (`/EHsc` nothrow inference).
     2. Write a minimal 10–20 line VC8 micro-reproducer in `scratch/<ADDR>/` and inspect `/FAs` assembly/symbol layouts to isolate *why* VC8 chose a specific instruction, stack slot, or register (`fimul` vs `fild+fmulp`, `/GS` hoisting, POD-vs-EH ranges, unstable declaration-order slot sort, x87 CSE order).
     3. Script small Python sweeps (20–100 clean C++ structural hypotheses) against `daocheck.py` to break register/slot locks quickly.
   - Stop when the function matches, or when you have run out of distinct tricks to try, or when the score has plateaued (no improvement across several different mechanism families). Record exact negative findings, the score trajectory, and any untried next angles in `scratch/<ADDR>/notes.md` as you go, so progress survives if the harness stops you.

6. **File EVERY Attempt via `tools/accept.py`**:
   - **On MATCH**:
     ```
     python tools/accept.py scratch/0x<ADDR>/candidate.cpp --model "<your model name>" --checks <N> --notes "<one line: what made it match>"
     ```
     - If unnamed (`FUN_<ADDR>`) and the exe gives concrete evidence for its real name (string log, RTTI + vftable slot, exact Scaleform reference match), append: `PROPOSE: 0x<ADDR> <Class::Method> | <evidence>`.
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

## Reading the Original Disassembly

- `ret N`: takes `N` bytes of stack arguments (`ret 4` = one int/pointer). Plain `ret` with arguments at `[esp+4]`: `__cdecl`.
- `ecx` read before written: `__thiscall` member function (`ecx` = `this`). `ecx` never used + plain `ret`: free or `static` member function.
- `mov eax, [ecx]` then `call [eax+0x10]`: virtual call to slot `0x10/4 = 4` (declare virtuals in slot order; never declare a vftable pointer member).
- Compiler/linker-generated code (thunks, deleting destructors, implicit ctors/dtors/`operator=`, out-of-line inline copies): give up with `COMPILER: <what it is, with evidence>`.
- Custom calling conventions (`esi`/`edi`/`edx`/`eax` read before written, or caller relying on callee-preserved registers) are **NOT `/GL` LTCG** — VC8 does this within one TU when the callee's body is visible above the caller. Put the partner's body in the same TU or test inside a copy of the owning consolidated `src/<Subsys>/<Class>.cpp`; file `SAMEUNIT: <partner addr>` if the partner lives elsewhere (never `LTCG:`).
- One-argument member with `ret 4` comparing/copying an object: usually `const T&`.
- Float/double constants: copy all digits from `packet.md`'s data section, not Ghidra's rounded print.
- `__cdecl` `add esp, N` may be merged with a later call; the callee's own `ret N` in `packet.md` is the truth.
- Dotted global (`g_lodManager.bandPassTimer`): declare the enclosing object `g_lodManager` with the field at its offset.
- Tail call `jmp <fn>` at end: just call it as the last statement.
- Implicit compiler calls shown by Ghidra (member/base ctors, dtors, vftable stores): declare the member with its real type and let VC8 emit them.
- `mov eax, [___security_cookie]` / `xor eax, esp`: local buffer triggering `/GS`. `mov eax, fs:[0]` / `push -1` / `push <handler>`: C++ EH for a local with a destructor.
- `lea esp, [esp]`, `mov edi, edi`, `nop`: loop alignment filler (emitted automatically).

## Unnamed Library Functions (`FUN_<address>`)

- For unnamed ThirdParty functions (Scaleform, Fesl, FaceFX, PhysX, DirtySDK, CRT), write a one-line comment explaining what it does and only propose a real name when backed by concrete exe evidence (RTTI `.?AV<Class>@@`, vftable slot, logged string, exact SDK match): `PROPOSE: 0x<ADDR> <Class::Method> | <evidence>`.
- Never guess names or invent classes. Non-virtual unknown library classes use provisional names `<LibPrefix>Unknown_<lowest_method_addr>` in `include/<Lib>/<Name>.h` (`PROVISIONAL: <name> <addrs> | <layout evidence>`).

## Standard-Library Functions (`std::vector`, `std::_Tree`, `std::_Uninit_copy`)

- Never hand-write VC8 STL internals. Include the real VC8 header (`<vector>`, `<map>`, `<list>`, `<hash_map>`, `<algorithm>`, `<string>`), use the real element type, and explicitly instantiate with `// FUNCTION: 0x<ADDR> <name>`.
