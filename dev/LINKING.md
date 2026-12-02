# Whole-Program Linking & Symbol Hygiene Notes

Succinct reference for how `DAODecomp`'s whole-program measuring link works and how to resolve the recurring link and header issues encountered in VC++ 2005 SP1.

---

## 1. How the Measuring Link Works

`tools/link/build_objs.py` + `tools/link/measure_link.py` verify that every decompiled translation unit builds and links together cleanly as one coherent program:

1. **Per-TU COFF compilation (`build_objs.py --set plain`):** Compiles every `.cpp` in `src/` with VC8 SP1 using its real flags (or `// FLAGS:` override) into `build/link/plain/objs/`, caching per-object `daocheck.py` symbol→address bindings.
2. **Canonical address renaming (`linklib.py`):** Rewrites each object's proven references and definitions to canonical per-address symbols (`__dao_<address>`) so symbols agree across TUs.
3. **Link inputs:** All `src/` objects + KB971090 CRT (`libcmt.lib`, `libcpmt.lib`) + the **6 built OSS static libraries** in `third_party/built/` (`nxustream2`, `expat`, `libjpeg`, `ezlcd`, `zlib`, `tinyxml`) + Windows/DirectX/PhysX SDK `.lib`s + exe-derived DLL import `.lib`s + a gap object supplying still-unimplemented addresses.
4. **Byte verification:** Links with `/OPT:NOREF,NOICF` and compares every annotated `// FUNCTION: 0x...` in the final linked image byte-for-byte against `DAOrigins.exe`.

*(Git worktrees automatically share the main checkout's `third_party/built/` via `git rev-parse --git-common-dir`.)*

---

## 2. Recurring Link Errors & Exact Clean Fixes

| Link Diagnostic | Root Cause | Clean Fix |
|---|---|---|
| **`LNK4006` duplicate symbol** | A non-inline strong function or explicit template specialization is defined in two TUs (often copied into a second TU so VC8 could see its body for mod/ref). | Use `inline __declspec(noinline)` for shared COMDAT bodies/specializations, or consolidate the single strong definition into its true owning TU. |
| **`LNK2019` / `LNK2001` unresolved external** | A helper was declared `static` in one TU while called from another, a method was placed in the wrong class/TU, or an OSS `.lib` wasn't built/linked. | Give cross-TU helpers external linkage, move misplaced methods after verifying `DAOrigins.exe` disassembly, and ensure all 6 OSS `.lib`s exist in `third_party/built/`. |
| **Per-TU `daocheck` collision (`fills two places`)** | Two different functions in one TU emit the same mangled symbol (e.g., `ECDynArray::Add()` casting to `std::vector<unsigned int>::push_back` alongside a real `std::vector<unsigned int>::push_back`). | Call the properly typed member (`modules->push_back(...)` via a typed `__forceinline` helper if needed for temp lifetime) instead of a `reinterpret_cast` wrapper. |
| **`LNK1179` invalid/corrupt COMDAT** | Two unnamed structs in one TU generating colliding compiler-synthesized copy constructors. | Give the local structs distinct names. |

---

## 3. Header & Specialization Perturbation Hazards

- **Declaration-count sensitivity:** VC8 SP1 breaks register-allocator ties using internal symbol declaration order. Adding a new method or specialization to high-reach headers (`include/Map.h`, `include/ECBase/ECList.h`, `include/MessageFactoryRegistry.h`) can flip a register in unrelated functions such as `Store::Store` (`0x007ED830`) or `BuildPrimitiveBlueprint` (`0x00557590`).
  - A needed new declaration can be paid for by removing a duplicate one: `~Aliases()` (0x004CA610) in `include/ECFileAccess/Aliases.h` flipped `Store::Store` and `TextureManager::Load` (0x00845D80, which then also emitted SynchSafePointer calls out of line); dropping the second declarations of `Find` (0x004CA8D0) and `HasExtensionOfThree` (0x004CA910) restored both.
  - **Fix:** Place rare explicit specializations in a narrow opt-in header included only where needed (e.g., `include/ECBase/ECListDirectoryEntry.h`), and always verify wide header edits with `build_objs.py` + `measure_link.py`.
- **`full_generality` member pointers:** Headers like `Messages/Private/MemberFunctionMessageHandler.h` enable `/vmg`-style general member pointers (16 bytes). Any single-inheritance 4-byte member-function pointer `typedef` must be declared *above* that `#include`.
- **`__declspec(noalias)` on widely used readers:** Valid only when verified across all transitive includers via a full `build_objs.py` + `measure_link.py` rebuild (`0` failed, `0` new diffs).
