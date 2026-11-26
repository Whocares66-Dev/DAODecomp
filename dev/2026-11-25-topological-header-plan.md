# Bottom-Up Topological Header Recovery Plan (2026-11-25)

## 1. The Catch-22 We Are Breaking

Decompiling individual functions in isolation produced fast early match throughput (~21k+ functions), but left a layer of local stand-ins (`namespace std`, `#define std/wstring`, private `ECString` / `ECDynArray` / `std::vector` copies, pointer-instead-of-reference signatures). Fixing shared headers has felt like an endless slog because **two separate invariants were coupled into one blocking gate**:

1. **Legacy stand-ins had veto power over exe-proven headers.** Requiring 0 regressions across every transitive includer meant a proven header fix (`ECString.h`, `CTlkTable.h`, `StdWString.h`, `RIMTreeManager.h`) was held back whenever it broke a previously matched `.cpp` that only compiled against a fake local type or a VC8 declaration-count tie-break (`0x00557590 BuildPrimitiveBlueprint`).
2. **Rewriting `.cpp` consumers against moving headers multiplied work.** Migrating a `.cpp` file while headers beneath it still carry `namespace std` or duplicate foundation classes forces repeated rewrites.

## 2. Core Principle: Separate Exe-Proven Layout Truth from Usage Details

In VC8 x86 binaries, **~85–90% of a class header is statically extractable from `DAOrigins.exe` upfront**, before inspecting callers or rewriting `.cpp` consumers:

| Knowable upfront from `DAOrigins.exe` (monotonic facts) | Genuinely usage-dependent (~10–15%) |
|---|---|
| `sizeof(T)` and array strides (`tools/alloc_index.py`) | `const T&` vs `T*` vs `T&` (default to `const T&` unless `NULL` is passed) |
| Direct/indirect inheritance & base offsets (MSVC RTTI) | `const` method qualification (e.g. `operator<` non-const in `ECString`) |
| Exact vftable slot count, slot offsets, overrides, `_purecall` (`tools/header_gate.py`) | Inline vs out-of-line tiny helpers |
| Scalar/pointer field offsets & widths (`tools/member_witness.py`) | Pointer target refinement (`void*` -> `CCCreature*`) & signedness |
| **Composite subobject member types & offsets** from ctors/dtors (`tools/subobject_witness.py`) | Minor register/scheduling quirks |
| Out-of-line method list, `static` vs `__thiscall`, `ret N`, hidden `sret` (`tools/exe_functions.py`, `tools/method_check.py`) | |

### Proof of upfront composite extraction (`tools/subobject_witness.py`)

Running `python tools/subobject_witness.py Online::EntitlementInfo AddInItem CTlkTable LocString RIMTreeManager` extracts the exact embedded subobjects directly from constructor/destructor disassembly in ~2 seconds with zero consumer files read:

- **`Online::EntitlementInfo`**: `+0x0 ECBase::ECString`, `+0x24 ECBase::ECString` (ctor, copy_ctor, dtor)
- **`AddInItem`**: all 14 `ECBase::ECString` fields (`+0x0, +0x1c, ..., +0x184`), `+0x1b0 ECBase::ECDynArray<PrereqItem>`, `+0x1c0 ECBase::ECDynArray<PRCItem>`
- **`CTlkTable`**: `+0x0 [BASE] Messages::MessageObserver`, `+0x24 ECBase::ECDynArray<CTlkTable::TlkEntry>`
- **`LocString`**: `+0x8 ECBase::ECString`
- **`RIMTreeManager`**: `+0x0 [BASE] Messages::Observable`, five `ECBase::ECDynArray<?>` fields at `+0xc, +0x1c, +0x2c, +0x3c, +0x50`

## 3. Two-Tier Gate (Revoking the Stand-In Veto)

Header changes are gated on **exe truth + clean units**, not legacy stand-in debt:

1. **Header Truth Gate (hard fail):**
   - `python tools/header_gate.py . <base> HEAD` (compiles alone, `sizeof`, RTTI vftable slots & names, no duplicate owners)
   - `python tools/method_check.py --all <changed-headers>` (every `// 0xADDR`-annotated declaration matches library name, `ret N` including hidden `sret` on value-returning operators, `static` vs `ecx`, and signature row parameter count)
   - `python tools/strict_lines.py <compare-dir> <base> HEAD` (added/edited data members confirmed by exe witnesses)
2. **Clean Reach Gate (hard fail on clean units only):**
   - `python tools/reach_compare.py <after> <before> --split-standins --out-standins <requeue.tsv>`
   - **`LOST_CLEAN`** (regression in a stand-in-free unit): **fails the gate** — fix the header or clean caller before landing.
   - **`LOST_STANDIN`** (regression in a legacy `.cpp` that still has `namespace std`, `#define std/wstring`, `Legacy/`, or local class stand-ins): **does NOT veto the header** — logged to `<requeue.tsv>` for parallel adoption agents (`tools/drive.py`).
   - **`LOST_FLAKY`** (registered VC8 declaration-count tie-breaks in `dev/decl-count-flaky.txt`, e.g. `0x00557590 GraphicsStructures::BuildPrimitiveBlueprint`): **advisory only**, never blocks a proven header change.

## 4. Measured `include/` Topology & Bottom-Up Migration Order

Measured by `python tools/header_topo.py` (2026-11-25):

- **2,052 headers** across **32 topological tiers** (`Tier 0..31`), with only **8 tiny cyclic SCCs** (all 2- or 4-file parent/nested-entry pairs).
- **Only 36 std/legacy poison-pill headers** remain across the entire tree (`namespace_std=35`, `define_std=1`, `legacy_standin=2`), ALL concentrated in **Tiers 0–8** (Tiers 9–31 have **0** std/legacy poison pills).
- **140 headers** still hold non-canonical duplicate class definitions across 234 class names (led by `std::vector` 13, `ECBase::ECDynArray` 12, `std::wstring` 11, `ECBase::ECString` 6, `SynchSafePointer` 6, `SafePointer` 5, `SmartData::Attribute` 4).

### Execution Waves (Strict Bottom-Up Order)

1. **Wave 0 — Freeze Foundation Headers (Tiers 0–1, highest reach):**
   - `ECMemory/StringAllocator.h`, **`ECBase/ECString.h`** (Tier 1, 546 transitive headers, 6,706 `src/` reach), `ECBase/ECDynArray.h`, `Math/*`, `SmartData/Attribute.h`, `LocString.h`, `General/SafePointer.h`, `Multithreading/Mutex.h`, `Multithreading/SynchSafePointer.h`.
   - Every out-of-line method annotated with `// 0xADDR` and passing `tools/method_check.py --all`.
   - Eliminate all `FUN_*` stand-in methods on foundation headers (use explicit STL specializations where VC8 calls out-of-line COMDATs).
2. **Wave 1 — Clear Tier 0 Poison Pills (7 headers, all `READY`):**
   - `GuiMovieSet.h` (7), `ListWithDefault.h` (5), `LodBand.h` (5), `GUI/ScaleformAtlas.h` (4), `AnimBase/TreeClipCache.h` (2), `ECResMan/ReadRequestTask.h` (2), `ScaleformAtlasReader.h` (2).
   - Remove every `namespace std` block and duplicate foundation class; verify with `header_gate.py` + `reach_compare.py --split-standins`.
3. **Wave 2 — Clear Tier 1 Poison Pills (11 headers, all `READY`):**
   - `D3DDriver/D3DStateCache.h` (127), `Renderer/SubmissionGroup.h` (8), `Renderer/LightStatePool.h` (6), `D3DDriver/D3DVertexShader.h` (3), `MapItemIteratorImpl.h` (3), `Graphics/MaterialObjectBuilderXML2.h` (2), `Renderer/EclipseUmbraCommander.h` (2), `Renderer/SubmissionQueueNULL.h` (2), `EC/ModelPlacementOverrides.h` (1), `ECResMan/TaskPool.h` (1), `GraphicsStructures/PHYToXMLBuilder.h` (1).
4. **Wave 3 — Clear Tier 2 Poison Pills (10 headers):**
   - `Gff4/File.h` (206), `Multithreading/SynchSafePointerListBase.h` (114), `Pathfinding/Path.h` (62), `DADM.h` (32), `Renderer/LightState.h` (24), `SmartData/NullAttribute.h` (9), `Renderer/SubmissionQueueProgram.h` (7), `PlotDestinationMap.h` (4), plus retiring `Legacy/AddInItemStandIns.h` (12) and `Legacy/AddInRecordStandIns.h` (11).
5. **Wave 4 — Clear Tiers 3–8 Poison Pills (8 headers) & Remaining Non-Canonical Duplicates:**
   - `D3DDriver/D3DPixelShader.h`, `Graphics/MaterialStateBuilderXML2.h` (the last `#define std` header!), `Renderer/SQProgramBuilderXML2.h`, `D3DDriver/D3DUmbraRenderer.h`, `FacialAnimation/FacialAnimationBlueprint.h`, `CSAreaList.h`, `TexManager/TextureLoadTaskPool.h`, `Renderer/FrameBufferEffects.h`.
   - Then sweep the remaining non-canonical `dup_class` headers reported by `tools/header_topo.py`.
6. **Wave 5 — Parallel Adoption & Original-TU Consolidation:**
   - Only *after* a tier's headers are frozen, run parallel adoption agents (`work: adopt`) on queued `LOST_STANDIN` files — rewriting each `.cpp` **once** against stable headers.
   - For remaining open functions and messy multi-method classes, group by **original translation unit / contiguous address range** (solving both `const T&`/`const`/inline soft details and `SAMEUNIT:` register conventions from `dev/2026-11-24-gl-subset.md` in one pass).

## 5. Proof on `include/ECBase/ECString.h` (Wave 0 Pilot)

`ECBase/ECString.h` is the highest-reach engine header in the project (**Tier 1**, 1 local dep `ECMemory/StringAllocator.h`, **546 transitive headers**, **1,713 direct `src/` includers**, **6,706 transitive `src/` includers**).

### Changes derived strictly from `DAOrigins.exe`

1. **Updated 7 rows in `DAOAddressLibrary/data/addresses.csv`** (`addrlib.py check` + `kept`: 0 faults, 0 IDs/addresses changed):
   - ID `4502` (`0x004C0E80`): `ECBase::ECString::operator!=(const wchar_t*) const`
   - IDs `4510`–`4513` (`0x004C1090`, `0x004C10C0`, `0x004C10F0`, `0x004C1120`): `PoolString`'s out-of-line 2-arg `find_first_of`, `find_first_not_of`, `find_last_of`, `find_last_not_of`
   - ID `4545` (`0x004C29E0`): `FromDouble` -> `ECBase::ECString::ECString(double,const wchar_t*)`
   - ID `10310` (`0x005CC6F0`): `String::LowerCaseCrc32` -> `ECBase::ECString::LowerCaseCrc32`
2. **Annotated all 72 out-of-line method declarations with `// 0xADDR`** so `tools/method_check.py --all include/ECBase/ECString.h` audits the entire API (previously only 5 lines were checked, with 2 FAIL).
3. **Added all 3 missing exe-proven converting constructors** previously blocked by `BuildPrimitiveBlueprint`'s declaration-count flip / upstream naming:
   - `ECString(unsigned long value, const wchar_t* format); // 0x004C2840`
   - `ECString(float value, const wchar_t* format); // 0x004C2910`
   - `ECString(double value, const wchar_t* format); // 0x004C29E0`
4. **Eliminated ALL 8 `FUN_004C*` stand-in declarations from `ECString.h` (0 `FUN_*` methods remain):**
   - `FUN_004C0E80` -> `operator!=(const wchar_t*) const` (`0x004C0E80`); updated its 2 callers (`GUI_ScaleformManager_GetMovieDef.cpp`, 0 bytes differ; `EC_CExteriorChunk_LoadDetailRim.cpp`, MATCH).
   - `FUN_004C3F90` -> real `PoolString::resize(size_type)` (`0x004C3F90`); updated its 2 callers (`AnimModelLods_ModelFileForLevel.cpp`, `EC_Cutscene_Actor_AddAnimation.cpp`) -> both MATCH.
   - `FUN_004C0BF0` (`PoolString::compare`) and `FUN_004C03F0` (`PoolString::find`) -> replaced in `src/Core/ECString.cpp` (`EndsWith`, `Find`) with real `BaseString::compare` / `BaseString::find` -> all **28/28** functions in `ECString.cpp` MATCH.
   - `FUN_004C1090`, `FUN_004C10C0`, `FUN_004C10F0`, `FUN_004C1120` -> declared as explicit `std::basic_string<...>` out-of-line specializations (`find_first_of`, `find_first_not_of`, `find_last_of`, `find_last_not_of`); migrated all 11 callers (`ECString.cpp` + 10 engine units) -> all match / 0 bytes differ.
5. **Fixed 5 bugs in `tools/method_check.py`** surfaced by auditing `ECString.h`:
   - Value-returning operators (`operator+` returning `ECString`) now count VC8's hidden return pointer (`sret`).
   - Free functions in namespaces (`ECBase::operator+`) are no longer misclassified as `__thiscall` members.
   - Member typedefs (`size_type`) resolve in class scope via `struct _DaoProbe : public ::<cls>`.
   - Variadic `...` is stripped from both sides before comparing parameter counts (`Format`).
   - Raw `__thiscall` signature rows whose first parameter isn't literally named `this` (e.g. `void *lhs`) strip `this` properly, and `size_type` is recognized as a builtin scalar return type.

### Verification Results

- `sizeof(ECBase::ECString) == 0x1C` (28 bytes): **PASS**
- `tools/method_check.py --all include/ECBase/ECString.h`: **72/72 PASS, 0 fail** (was 3 PASS, 2 FAIL; **0 `FUN_*` declarations remain**)
- `tools/daocheck.py src/Core/ECString.cpp`: **28/28 MATCH**
- `tools/daocheck.py src/Core/0x005CC6F0_String_LowerCaseCrc32.cpp`: **MATCH**
- All migrated `FUN_004C*` callers (14 units checked): **all MATCH / 0 bytes differ** (`ResourceSource.cpp` 12/12 MATCH, `ProcessCommandIni`, `GetEventPath`, `PinProject`, `EventExists`, `CreateEventInstance`, `BuildSendMessage`, `InstantiateAsCrust`, `ErfSource::ReadHeader`, `ModelFileForLevel`, `AddAnimation`, `LoadDetailRim` all MATCH)
- `GraphicsStructures::BuildPrimitiveBlueprint` (`0x00557590`): **MATCH**
- **Full transitive header compile sweep (`547` headers reaching `ECBase/ECString.h`, `cl /Zs`):** **543/547 compile cleanly; 0 new failures** (the 4 failures all already failed identically on `HEAD`).
- **All `1,713` direct `src/` includers of `ECBase/ECString.h`:** **0 regressions** (`lost_clean = 0`, `lost_standin = 0`, `lost_flaky = 0`).


## Waves 0–4 Execution Results (2026-11-25, branch `agy/headers-fix`)

### Summary Metrics

| Metric | Before (`fb64571240`) | After (`agy/headers-fix`) |
|---|---:|---:|
| Standalone `include/` compile (`header_census.py --jobs 16`) | 2,039 / 2,052 (13 FAIL) | **2,057 / 2,057 (0 FAIL, 100%)** |
| Missing non-PhysX RTTI headers | 5 | **0** (all 62 remaining are SDK `Nx*`/`NXU::*` in PhysX 2.8.1) |
| Poison-pill headers (`namespace_std` / `define_std` / `legacy_standin`) | 36 (26 after specialization filter) | **2** (only transitional `Legacy/AddIn*StandIns.h`) |
| `define_std` headers (`#define std` / `#define wstring`) | 4 | **0** |
| Non-legacy `namespace_std` headers | 20+ | **0** |
| `header_gate.py . fb64571240 HEAD` | — | **0 failures** |
| `method_check.py fb64571240 HEAD` | — | **0 failures** |
| Newly matched functions gained across cleaned clusters | — | **+14 gained, 0 regressions** |

### Completed Commits on `agy/headers-fix`

1. `e6756b529b` — Plan, tooling (`header_topo.py`, `subobject_witness.py`, `header_census.py`, `method_check.py`, `reach_compare.py`), `ECBase/ECString.h` proof (72/72 `method_check` PASS), 13 standalone header compile fixes, 5 missing exe headers (`OC3Ent/Face/FxFaceGraph.h`, `OnlineFeatures/Achievement.h`, `InputNames/WordByName.h`, `ServiceHubImpl.h`, `TransactorImpl.h`).
2. `e78d170ad0` — Wave 1 (Tier 0): `ScaleformAtlasReader.h`, `GUI/ScaleformAtlas.h` + 8 `src/` files (15/15 MATCH, +4 gained).
3. `d987e2ec78` — Wave 1 (Tier 0): `GuiMovieSet.h` + 6 `src/` files (15/15 MATCH, +2 gained).
4. `357d390195` — Wave 1 (Tier 0): `ListWithDefault.h`, `LodBand.h` + 6 `src/` files (15/15 MATCH, +1 gained).
5. `56db440e03` — Wave 1 (Tier 0 COMPLETE): `AnimBase/TreeClipCache.h`, `AnimBase/ClipEventsEntry.h`, `ECResMan/ReadRequestTask.h` + 5 `src/` files (17/17 MATCH, +4 gained).
6. `323da048ed` — Wave 2 (Tier 1): `D3DDriver/D3DVertexShader.h`, `Renderer/LightStatePool.h` + 5 `src/` files (26/26 MATCH, +3 gained).
7. `ef5fec48ec` — Waves 2–4: 8 poison-pill headers cleaned (`FacialAnimation/FacialAnimationBlueprint.h`, `MapItemIteratorImpl.h`, `GraphicsStructures/PHYToXMLBuilder.h`, `Graphics/MaterialObjectBuilderXML2.h`, `GraphicsStructures/MorphPartXMLBuilder.h`, `Renderer/SQProgramBuilderXML2.h`, `ECResMan/TaskPool.h`, `Renderer/EclipseUmbraCommander.h`) — 124/124 MATCH.
8. `da86f1cbb2` — `EC/ModelPlacementOverrides.h`, `PlotDestinationMap.h`, `Graphics/MaterialStateBuilderXML2.h` + `tools/header_topo.py` (`has_std_standin()` refinement) — 15/15 MATCH, 14/14 `method_check` PASS.
9. `cd13d1cb26` — Last 4 non-legacy poison-pill headers cleaned: `Multithreading/SynchSafePointerListBase.h` & `SynchSafePointerList.h` (retired `DAO_SSPL_LEGACY`, rewrote `0x0056EC40_GraphicsStructures_Morph_Morph.cpp` onto real STL/engine types), `Renderer/FrameBufferEffects.h` (removed `namespace std { void _Sort; }`), `D3DDriver/D3DUmbraRenderer.h` (replaced fake `std::vector<DebugLine>` with `ECBase::ECDynArray<DebugLine>`), `EC/ModelPlacement.h` (removed fake `namespace stdext` and duplicate class copies) — 49/49 MATCH across all direct clusters.

### `DAOAddressLibrary` Updates (14 exe-proven rows in `C:\project\DAOAddressLibrary\data\addresses.csv`, `addrlib.py check` 0 faults)

- 7 `ECBase::ECString` / `PoolString` rows (`4502`, `4510`–`4513`, `4545`, `10310`)
- 2 `Map<unsigned int,LodEntry>` rows (`11681` `0x00617A70`, `11693` `0x00618740`)
- 4 misnamed VC8 STL constructor rows (`6451` `0x0050ECB0` `std::vector<ECBase::ECString>::vector(unsigned int)`, `7965` `0x0054B420` `stdext::_Hash::_Hash`, `10332` `0x005CDC80` `stdext::_Hash::_Hash(const _Hash&)`, `15783` `0x006F6FE0` `std::_Tree::_Tree(const _Tree&)`)
- 1 misnamed `ECDynArray::Clear(bool)` row (`24012` `0x008783C0` `ECBase::ECDynArray<D3DDriver::DebugLine>::Clear(bool)`)

### Remaining Follow-Up Work

1. **2 transitional `Legacy/` headers** (`include/Legacy/AddInItemStandIns.h`, `include/Legacy/AddInRecordStandIns.h`, 23 includers): their canonical replacements (`include/AddInItem.h`, `include/AddInRecord.h`) already exist and are clean; retiring the 23 legacy includers requires making `ECString`'s ctors/dtor inline wrappers over `PoolString` (`dev/2026-11-24-cluster-AD.md`).
2. **Non-canonical duplicate class copies (`dup_class`)**: 115 headers still carry private copies of another header's class (top duplicates: `Ref` in Scaleform headers, `GFxTask`, `ECBase::ECDynArray` in 4 `GraphicsStructures/` headers, `GUI::GUIPaperdoll` in 4 `Command*.h` headers, `SmartData::Attribute` in 3 headers, `EC::ModelPlacement` in `EC/ChunkTile.h` and `EC/ModelPlacementArray.h`). These can now be deduplicated cleanly bottom-up with zero remaining `namespace std` / `#define std` blockers.
3. **Commit `C:\project\DAOAddressLibrary`**: the 14 verified rows in `data/addresses.csv` are currently uncommitted in the sibling `DAOAddressLibrary` repo.

## Wave 5: Core Engine Class Deduplication & Gate Fixes (2026-11-25, branch `agy/headers-fix`)

Focused on high-correctness / low-churn deduplication of core engine headers (1–8 `src/` includers each):

1. `ef8b66c765` (**Batch 5A**, 18/18 MATCH): deduplicated 11 engine classes across 4 headers — `SmartData/MapMemberIteratorImpl.h` (+ `ECBase/ECList.h::Advance` `0x0084CBF0`), `GraphicsStructures/ConstructMorphMergeObjectTask.h` (`Event`, `ECDynArray`, `SynchSafePointer`, `Task`, `ConstructTask`, `GraphicsStructuresManager`, `ECString`), `GraphicsStructures/MaterialObjectInstancePropertiesBuilder.h` (real 0xF0 `Graphics/MaterialObjectBuilderXML2.h`), `GraphicsStructures/MorphNodeXMLBuilder.h` (`ECDynArray`, `GraphicsDriver`, `TransformBuilder`, `Morph::NodeInfo`).
2. `bd71c7a65b` (**Batch 5B**, 92/92 clean MATCH): deduplicated `Renderer/RenderCommandProcessorTask.h` (6 classes: `GraphicsDriver`, `ThreadedGraphicsDriver`, `SwapChain`, `RenderTarget`, `Multithreading::Task`, fake `D3DDriver::ShaderParameter` — 5/5 MATCH incl. 3,028-byte `PlayCommand`), `Renderer/SubmissionQueueProgram.h` (real `SQProgramBuilderXML2.h` — 81/81 MATCH across all 7 includers), `EC/ModelPlacementArray.h` (added `__declspec(align(16))` to `EC::ModelPlacement`, forward-declared in `ModelPlacementArray.h` — 6/6 MATCH, 0 regressions across all 8 includers).
3. `cba7a2bef6` (**Batch 5C**, 45/45 files / 114 MATCH): deduplicated `Physics/PhysicsActor.h`, `Physics/PhysicsControllerBox.h`, `Physics/PhysicsControllerCapsule.h` onto canonical `Physics/IPhysicsActor.h` and `Physics/IPhysicsController.h` (retiring `#define IPhysicsController` in `CreateController`); completed `ECBase/ECStaticArray.h` and deduplicated `GraphicsStructures/CSpeedTreeWind.h` & `WindInstance.h` onto `ECBase/ECDynArray.h`, `ECBase/ECStaticArray.h`, and `FixedArray.h` (retiring `#define ECDynArray/PointerArray/FixedArray` in `ChunkManager_Unload` and `ChunkManager_LoadWind`).
4. **Batch 5D** (29/29 MATCH): unified `CSpeedTreeWind` and `CSpeedTreeWind::WindInstance` across `CSpeedTreeWind.h` and `WindInstance.h` (fixing both `header_gate.py` vslot/size FAILs), and fixed `OC3Ent/Face/FxFaceGraph.h` size (`0x4` -> exe-proven `0x20`).
