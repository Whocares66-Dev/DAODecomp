# Lessons from decompiling *Dragon Age: Origins* (`DAOrigins.exe`)

This document records engineering lessons from decompiling `DAOrigins.exe`, a ~10 MB Visual C++ 2005 SP1 (`cl 14.00.50727.762`) x86 game binary, to byte-identical functions and a clean whole-program link.

Unlike `dev/DECOMP_AGENT.md` (operational instructions for decompiling one function) or `dev/compiler_tips.md` (VC8 SP1 codegen idioms), this file captures the strategic and architectural lessons that apply to any large byte-accurate C++ decompilation.

---

## 1. Parallel decompilation: strengths and limits

Decompiling individual functions in parallel from disassembly and Ghidra output is a large throughput multiplier for the bulk of a binary:

- **The first 80–95% falls fast.** Independent functions with clear callees and self-contained control flow can be matched in large parallel batches, compressing years of manual work into days.
- **Per-function isolation creates hidden technical debt.** When every function is matched in its own file against hand-trimmed declarations, authors naturally invent local stand-in structs, `namespace std` shims, raw offset casts, or incompatible parameter types (`T*` vs `const T&`, `std::vector<unsigned int>*` vs `ECBase::ECDynArray<int>*`). Each individual `.cpp` passes a single-file byte check while the codebase as a whole becomes unlinkable.
- **Large functions crack iteratively, not in one shot.** Multi-kilobyte functions (3–11 KB) rarely go from scratch to 0 bytes differ in a single pass. Preserving each attempt's best candidate, its score and the list of ruled-out mechanisms turns hard functions into multi-round progressions (e.g., `PHYLoader::ReadPHYJoint` dropping `3,069B → 227B → 14B`, or `XMLToGff4Converter::ReadXMLNodeCloth` dropping `5,102B → 3,236B → 0B`).
- **Stop on plateau or exhaustion of ideas, not on a clock.** Keep going while distinct hypotheses remain and the score is still improving; enforce time limits outside the work itself.

---

## 2. Getting Headers Right Early to Avoid Transitive Churn

The single biggest source of rework in a large C++ decompilation is mutating widely included headers after thousands of `.cpp` files already depend on them.

- **Blast radius grows exponentially near the bottom of the include graph.** In `DAODecomp`, `include/ECBase/ECString.h` sits at topological Tier 1 and reaches **546 transitive headers** and **6,700+ `.cpp` units**. Every late signature or layout change to a foundation header triggers ripples across hundreds of translation units.
- **85–90% of a class header is statically extractable from the binary upfront.** Before writing consumers, monotonic facts can be recovered directly from the executable:
  - `sizeof(T)` and array strides (from `operator new` / vector stride sites)
  - Inheritance hierarchy and base subobject offsets (from MSVC RTTI descriptors)
  - Exact vftable slot counts, overrides, and `_purecall` entries
  - Scalar/pointer field offsets and widths (from memory access witnesses)
  - Embedded composite subobjects (from constructors and destructors)
  - Out-of-line method ABIs (`__thiscall` vs `static`, `ret N`, hidden `sret` return pointers)
- **Recover and freeze headers bottom-up by topological tier.** Cleaning Tier 0–1 foundation headers (`StringAllocator`, `ECString`, `ECDynArray`, `Math/*`, `SmartData::Attribute`, `SafePointer`, `SynchSafePointer`) *before* migrating higher-tier classes means each consumer `.cpp` is rewritten once against a stable foundation instead of repeatedly against shifting types.
- **Revoke the "stand-in veto" with a two-tier verification gate.** Requiring zero regressions across *all* includers when fixing a proven header lets broken legacy stand-in files veto real exe truth. Splitting reach regressions into:
  - **`LOST_CLEAN`** (regression in a clean, stand-in-free unit → hard fail),
  - **`LOST_STANDIN`** (regression in a legacy stand-in unit → requeue for migration, never blocks a proven header), and
  - **`LOST_FLAKY`** (known VC8 declaration-count tie-breaks like `BuildPrimitiveBlueprint` or `Store::Store`)
  unblocks header recovery without sacrificing correctness.
- **Limit the reach of explicit specializations.** VC8's register allocator breaks equal-weight ties using internal symbol and declaration numbers. Adding a member or specialization to a widely included header can change register choices in unrelated functions. Do not answer that with a second copy of the class: `include/ECFileAccess/DirectoryEntry.h` declares the directory-entry list's specialized constructor and destructor beside the element type, and every user shares the one class definition in `include/ECBase/ECList.h`.
- **Identify types by compiled bytes, not names.** `DAOrigins.exe` uses both `std::wstring` (`std::allocator`, `_Copy` = 128B) and `ECBase::ECString` (`ECMemory::StringAllocator`, `_Copy` = 136B). Which type a call site uses is settled by the callee address and compiled bytes, never by heuristic naming.

---

## 3. Iterative `Decompile → Consolidate → Rename → Link` Cycles

A purely linear "decompile everything first, fix linking later" approach stalls on the last 1–5% of functions. Alternating tight cycles of **Decompile → Consolidate → Rename → Link** breaks through plateaus at every stage:

1. **Consolidation unlocks intra-TU compiler effects.**
   - Hundreds of functions in `DAOrigins.exe` exhibited custom register conventions or callers relying on `ecx`/`edx` preservation across calls, and were at first set aside for a whole-program build.
   - Every unit was compiled one file at a time (the Rich header has only plain C/C++ objects). Every custom convention and register reliance was **object-local**: VC8 assigns custom conventions to internal-linkage helpers and uses mod/ref and register-preservation info from any callee already defined earlier in the *same* translation unit.
   - Moving functions into their owning class `.cpp` files (and removing bodiless `template <>` declarations that hide template bodies from VC8's mod/ref analysis) immediately closed stubborn 2–50 byte diffs across dozens of functions.
2. **Renaming and address-library reconciliation unblock 0-byte diffs.**
   - Many "failed" matches are actually **0 bytes differ** with a single symbol-name mismatch caused by an inaccurate upstream guess (e.g., `Animation::ControllerEntryVector::Back` was really `ECBase::ECDynArray<Animation::ClipContribution>::Back`, and `ModuleInfo::LoadFromCif` was really `CClientExoApp::LoadModuleInfoFromCif`).
   - Always verify every rename directly against `DAOrigins.exe` disassembly before updating `DAOAddressLibrary`, and enforce ID stability (`addrlib.py kept`).
3. **Whole-program linking catches what single-file matching cannot.**
   - Single-file `daocheck.py` verifies bytes in isolation, but only a full COFF link (`build_objs.py` + `measure_link.py`) catches duplicate strong definitions (`LNK4006`), missing external definitions (`LNK2019`), and cross-TU ABI mismatches.
   - For COMDAT template instantiations or helper bodies needed in multiple TUs so VC8 can see their side effects, `inline __declspec(noinline)` gives visibility without creating `LNK4006` duplicate symbols.
4. **Re-audit triaged/set-aside functions after major header and consolidation changes.**
   - Functions parked early under compile or header errors (`C1083`, `C2039`, `C4335`, `NOT FOUND`) often become trivial once shared headers and consolidated TUs stabilize — pulling stale triage entries back into the queue yielded immediate matches within minutes.

---

## 4. Open-Source Libraries vs. Closed-Source Middleware

- **Never hand-decompile stock open-source libraries.** `zlib 1.2.3`, `libjpeg 6b`, `TinyXML 2.5.3`, `expat 1.95.7`, PhysX `NxuStream2 2.8.1`, and Logitech `EZ LCD` compile byte-identically under VC8 SP1 (`/O2 /Ob1`) from unmodified upstream sources. Keep those external sources and built `.lib`s in a gitignored `third_party/` directory and link them directly.
- **Check the evidence quality before deleting a decompiled library file.** Only remove a decompiled `.cpp` when `libmatch.csv` proves `how=bytes` (exact byte match) against a linked `.lib`. `how=called` only proves call-graph attribution and can hide game-specific modifications (such as BioWare's customized `CLCDOutput.cpp` or PhysX `<NxPhysics.h>` inline header methods).
- **Keep closed-source middleware decomp checked into git.** Libraries without redistributable source (Scaleform GFx, DirtySDK, FESL, FaceFX, NVAPI/AMDMultiGPU wrappers) represent genuine reverse-engineering work and must remain tracked.

---

## 5. Toolchain fidelity and compiler forensics

- **Pin the exact compiler, flags, and CRT.** `DAOrigins.exe` was built with Visual C++ 2005 SP1 (`cl 14.00.50727.762`) using `/O2 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR` (with `/O1` for CRT) and linked against the KB971090 CRT update. Even `/O2` without `/Ob1` over-inlines static helpers across both engine and OSS libraries.
- **Stock Dinkumware STL matches byte-for-byte — only call-site inlining differs.** VC8 SP1's shipped `<vector>`, `<list>`, `<map>`, `<string>` headers emit the exact COMDAT bodies in the executable, but certain members (`~vector`, `list::push_back`, `Attribute::Get`) are consistently called out of line (`__declspec(noinline)` on specializations reproduces the exact call pattern without altering the body).
- **Compiler forensics beats blind permutation.** When a function stalls at a small diff or frame-size mismatch, reading the compiled `unit.asm` local-offset table (`daocheck.py --keep`) alongside a normalized instruction diff reveals the exact cause — `/GS` buffer ordering, lexical `{}` stack-slot sharing, temporary lifetime boundaries, or declaration-order register tie-breaks.

---

## 6. Sustainable Code Quality and Boundaries

- **Enforce automated gates on every commit.** Requiring 100% VC8 byte match inside the owning `src/` TU, zero failed plain builds, zero `lint.py --strict` violations (zero stand-ins/hacks/naked/inline-asm/hardcoded addresses), consistent `clang-format` formatting, and non-regressing whole-program link metrics keeps quality monotonic.
- **Replace magic constants with canonical enums as subsystems stabilize.** Maintaining central enum headers (`include/Gff4/FieldIds.h`, `include/Scripting/VMOpcodes.h`, `include/Game/ScriptConstants.h`) makes the decompiled C++ genuinely readable without changing a single emitted byte.
- **Respect legal and security boundaries unconditionally.** Never commit game binaries, personal data, secrets or encryption keys; the build reads such bytes from the user's own exe.
