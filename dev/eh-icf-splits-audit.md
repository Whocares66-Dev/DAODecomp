# Wave 16 P3 Forensic Audit: 36 Annotated EH-Handler ICF Fold Splits, Late `LIBCMT:` Members, and `nxustream2` `+494 B`

**Baseline audited:** Wave 13 pure-MSVC link (`C:\project\DAODecomp-addr-parity\build\pure-exe\DAOrigins.{exe,map}`) vs GOG `DAOrigins.exe` (`1.05.13263.0`, `.rdata$sxdata` SafeSEH table at `0x00B8EC30`, `4,366` handlers).

---

## 1. Executive Summary

1. **Annotated EH-Handler ICF Fold Splits (`36` groups, `+38` gross / `+26` net across annotated functions):**
   - Both executables match **100%** on EH presence across all `24,691` mapped annotated functions (`6,857` with EH in both; `0` ours-only, `0` GOG-only).
   - Every single one of the **36 split groups (`+38` gross extra SafeSEH handlers, `~+4,060 B` gross / `~+2,780 B` net across `.text$x`, `.rdata$sxdata`, `.xdata$x`)** reduces to **5 root-cause clusters** — and **32 of the 36 groups** share a single VC8 mechanism: **a 5-byte tail-jump wrapper thunk (`jmp real_dtor`) preventing `/OPT:ICF` from folding two identical unwind actions**:
     - **Cluster 1 — `~MusicTrack` thunk bucket (`0x00413DE0: jmp ~ECString`) vs `~ECString` (`0x004BCEC0`):** **`12` groups (`+12` handlers)**. Crucially, **`SoundEventInstance::MusicTrack::~MusicTrack` is NOT broken** — it is merely the first `.map` symbol of `80+` folded 5-byte `jmp ~ECString` destructors. The split occurs because **12 decompiled functions wrapped local `ECString` temporaries in artificial `int storage[7]` helper structs** (`ResourceStringTemporary`, `ECStringStorage`, `WordString`, `InventoryName`, `SemanticName`, `PHYStringTemporary`, `TagStringStorage`, `ReportString`, `LstTagHolder`, `EmptyString`) to avoid a `/GS` stack cookie. VC8 never inlines a wrapper destructor inside an EH unwind funclet, emitting a 5-byte `jmp ~ECString` thunk instead of jumping directly to `~ECString`.
     - **Proven VC8 `/GS` rule (verified on `EclipseGame_Main.cpp`):** VC8 `/GS` emits a stack-buffer cookie for a **named local** `ECBase::ECString name(s)` whose address `&name` is taken, but does **not** emit one for an **unnamed temporary** `ECBase::ECString(s)` bound to a `const ECBase::ECString &` parameter (matching BioWare's original `const ECString &` signatures). Replacing `ResourceStringTemporary` with `__forceinline` `const ECBase::ECString &` helpers in `src/App/EclipseGame_Main.cpp` matches `0x00402100` (`EclipseGame::LoadCoreRimFiles`, Split #25) and `0x004021C0` (`Resources::AreCoreRimFilesLoaded`, Split #28) with **0 byte diffs, 0 ref errors**, and unwinds directly to `ECBase::ECString::~ECString`.
     - **Cluster 2 — `operator delete[]` (`LIBCMT:delete2.obj` `0x00A71250: jmp operator delete`) & `CSpeedTreeRT::operator delete` vs `operator delete` (`0x00413660: jmp ECMemory::Free`):** **`11` groups (`+12` handlers: `+11` `delete2.obj`, `+1` `SpeedTreeRT`)**. Defining engine `operator delete[]` to call `ECMemory::Free` directly (matching GOG `0x004136C0`) immediately collapses all 11 `delete2.obj` splits and removes `LIBCMT:delete2.obj`.
     - **Cluster 3 — `vector<T>::~vector` thunk bucket (`0x006238F0: jmp ~vector`) & `~SelBox` vs `~vector` body (`0x00468A90`):** **`7` groups (`+8` handlers)**.
     - **Cluster 4 — `TlkString::~TlkString` (`0x00401C90: add ecx, 8; jmp ~ECString`) vs `~ECString` (`0x004BCEC0`):** **`2` groups (`+2` handlers)** caused by `struct Locals { key; ECString name; }` wrappers in `ScriptCommand.cpp`.
     - **Cluster 5 — 4 singletons (`+4` handlers):** `AnimationTreeResult` (`0x00565A30: jmp ~SynchSafePointer`), `DetachScope` (`CrustHookMap::Tidy`), `InternalStorage<ECDynArray<Attribute<...>>>::~InternalStorage` (`0x00763F60: jmp ~vector`), and `SphereQuery` (`0x00A37450: jmp ~vector<CollisionOutputParameter>`).
   - **12 reverse merges (`-12` handlers, giving `+38 - 12 = +26` net across annotated functions):** Exact mirror image — in GOG, one function unwound through a 1-member wrapper thunk (`0x00413E40: jmp 0x004C0DB0` in 11 groups, e.g., `ResRef`; `0x006285E0: jmp 0x0046C760` in 1 group), whereas our decomp unwound the inner type directly.
2. **6 Late Unextracted `LIBCMT:` `.text` Members (`1,051 B` + `5 B` `delete2.obj` = `1,056 B` at `0x00A71250..0x00A7166B`) — FIXED in `tools/link/libmembers.py`:**
   - **All 6 are 0-byte-diff exact matches inside GOG's `libcmt` ranges** (`RANGES["libcmt"]` + `EXTRA_RANGES["libcmt"]`).
   - 4 (`gs_report.obj` @ `0x008EE6CC`, `ceil.obj` @ `0x008F7C3C`, `floor.obj` @ `0x008F841C`, `ftime64.obj` @ `0x00A6E526`) were missed solely because those 4 internal CRT starts are absent from `ex["fns"]` (`DAOAddressLibrary`).
   - 2 (`ldiv.obj` `_ldiv` @ `0x008E6EA1` == `_div`; `initcoll.obj` `___init_collate` @ `0x0090685B` == `_matherr`) are pure single-COMDAT, zero-relocation ICF aliases whose GOG VAs were already claimed by `div.obj` / `matherr.obj`. Because `ldiv.obj` and `initcoll.obj` were not extracted and ordered, `link.exe` pulled them from `libcmt.lib`, ICF-folded `_div`+`_ldiv` and `_matherr`+`___init_collate`, and moved both folded pairs to the end of `.text` (`0x00A71255` / `0x00A71516`).
   - Fixed cleanly in `tools/link/libmembers.py` (`422 → 428` placed members: adds **exactly** those 6 members with `0` removals and `0` false positives across all 7 prebuilt libraries, plus adds 3 missing COMDAT `/ORDER` entries on already-placed `libcmt` members: `__mtdeletelocks`, `__ms_p5_test_fdiv`, `___CxxFrameHandler{,2,3}`).
3. **`nxustream2` `+494 B` (`1,071` vs `1,034` VAs) — Verified Zero Over-Splits:**
   - `nxustream2-2.8.1-O2Ob1.lib` produces **0 extra functions, 0 missing functions, and 0 `StringToEnum`/`EnumToString` over-splits** (`64 == 64` functions, byte-for-byte identical sizes).
   - The only genuine size delta is **`-2 B`** of alignment padding on `NXU::overhullv` (`206 B` at `0x00A503E0` vs `208 B` at GOG `0x008DD990`) because `40` internal-linkage (`static`) COMDATs in `nxustream2` cannot be named in `/ORDER` and tail-collect at `0x00A4E7D0..0x00A504AE`.
   - The apparent `+494 B` in the track table is purely **cross-track `/OPT:ICF` map-attribution credit** for identical COMDATs shared between `nxustream2`, `tinyxml`, and `cpp` (`NXU::TiXmlBase::IsWhiteSpace/IsAlpha/IsAlphaNum`, `NXU::TiXmlText::Blank`, `NXU::cross`, `NXU::NxJointLimitSoftDesc`, `NXU::NxGroupsMask`, and `16 B` `getBaseType`/`ToUnknown` stubs).

---

## 2. Annotated EH-Handler ICF Fold Splits: Root-Cause Summary

| Cluster | Split Groups | Gross Extra Handlers | Diverging Unwind Callees (Ours vs GOG) | Root Cause |
|---|---:|---:|---|---|
| **1. `~ECString` wrapper thunk (`0x00413DE0`)** | `12` | `+12` | `0x00413DE0` (`jmp 0x004BCEC0`, labeled `MusicTrack::~MusicTrack`) vs `0x004BCEC0` (`~ECString`) | Artificial `int storage[7]` / 1-member `ECString` wrappers (`ResourceStringTemporary`, `WordString`, `ECStringStorage`, `InventoryName`, `SemanticName`, `PHYStringTemporary`, `TagStringStorage`, `ReportString`, `LstTagHolder`, `EmptyString`); plus 1 reverse case in `#04` |
| **2. `operator delete[]` (`delete2.obj`) + `SpeedTreeRT`** | `11` | `+12` | `0x00A71250` (`LIBCMT:delete2.obj`: `jmp 0x00413660`) & `CSpeedTreeRT::operator delete` vs `0x00413660` (`jmp ECMemory::Free`) | Missing engine `operator delete[]` definition (`+11`), plus `CSpeedTreeRT::operator delete` import (`+1`) |
| **3. `~vector` / `~ECDynArray` thunk (`0x006238F0`)** | `7` | `+8` | `0x006238F0` (`jmp 0x00468A90`, labeled `~EffectMatchers` / `~vector<CCVisualEffect*>`) & `~SelBox` vs `0x00468A90` (`~vector` body) | Artificial wrapper structs (`EventBuffer`, `SelBox`) and non-inlined `vector::~vector -> jmp _Tidy` COMDAT thunks |
| **4. `~TlkString` offset-+8 thunk (`0x00401C90`)** | `2` | `+2` | `0x00401C90` (`add ecx, 8; jmp 0x004BCEC0`, labeled `TlkString::~TlkString`) vs `0x004BCEC0` (`~ECString`) | `struct Locals { key[8]; ECString name; }` wrappers in `ScriptCommand.cpp` |
| **5. Singletons (`#02`, `#08`, `#19`, `#35`)** | `4` | `+4` | `~AnimationTreeResult` (`jmp ~SynchSafePointer`), `~DetachScope`, `~InternalStorage` (`jmp ~vector`), `~SphereQuery` (`jmp ~vector<CollisionOutputParameter>`) | Artificial local wrapper structs (`AnimationTreeResult`, `DetachScope`, `SphereQuery`) and `InternalStorage` COMDAT thunk |
| **Total Splits** | **`36`** | **`+38`** | | |
| **Reverse Merges (Ours merged, GOG split)** | `12` | `-12` | GOG split via `0x00413E40` (`11` groups) or `0x006285E0` (`1` group) | Ours unwound inner `ECString` / `vector` directly where GOG unwound a 1-member struct (e.g., `ResRef`) |
| **Net Annotated EH Handler Delta** | | **`+26`** | `3,628` ours vs `3,602` GOG | Remaining `+9` of `+35` total SafeSEH delta comes from extra/over-split COMDATs (`+20` extra minus `-11` missing) |

---

## 3. Complete 36-Group Annotated EH-Handler ICF Split Table

Every group below has 1 `__ehhandler$` in GOG and `N > 1` `__ehhandler$` thunks in our Wave 13 build (`+N-1` gross extra handlers).

| # | GOG EH VA | Extra | Cluster | GOG Unwind Callee | Split Branch (Diverging Our EH VA, Callee, & Culprit Annotated Functions) | Matching Branch (Our EH VA, Callee, Count) | Fix |
|---:|---|---:|---|---|---|---|---|
| 01 | `0x00A79B3B` | `+2` | 2 | `call 0x004136C0` (`operator delete`) | (a) `0x00A7F0FB` (`LIBCMT:delete2.obj` `operator delete[]`): `ECDynArrayInstantiations.cpp` (`0x004F4C20`), `ECStaticArray.cpp` (`0x0074BF00`), `Cutscene.cpp` (`0x007CD750`), `IRoomLayout.cpp` (`0x00A287A0`), `CSpeedTreeWind.cpp` (`0x00A56710`)<br>(b) `0x00A8543B` (`CSpeedTreeRT::operator delete`): `SpeedTreeLibrary.cpp` (`0x00536D30 AddTree`) | `0x00ABFD6B` (`operator delete`, 11 fns) | Define engine `operator delete[]` (collapses (a)); check `CSpeedTreeRT` allocation in `AddTree` (outside P3 scope) |
| 02 | `0x00A7CD38` | `+1` | 5 | `jmp 0x00538F30` (`SynchSafePointer::Release`) | `0x00A86CC8` (`0x00565A30 jmp ~SynchSafePointer`): `src/Rendering/Object.cpp` (`0x00549D80 GetAnimationNodeClipName` — `AnimationTreeResult` wrapper) | `0x00A7F7A8` (`0x00534AF0 ~SynchSafePointer`, 10 fns) | Remove `AnimationTreeResult` wrapper in `Object.cpp` |
| 03 | `0x00A80938` | `+1` | 4 | `jmp 0x004C0DB0` (`~wstring`) | `0x00A9FAF8` (`0x00401C90 add ecx,8; jmp ~ECString`): `src/Scripting/ScriptCommand.cpp` (`0x00656420 SETLOCALFLOAT`, `0x00656A50 SETLOCALOBJECT` — `struct Locals`) | `0x00A9FB88` (`0x004BCEC0 ~ECString`, 6 fns) | Replace `struct Locals` with separate `ScriptVariableKey` & `ECString` locals |
| 04 | `0x00A819D9` | `+1` | 1 | `jmp 0x00413E40` (`jmp ~wstring`) | `0x00AAB509` (`0x004BCEC0 ~ECString`): `src/Scripting/ScriptVariableTable.cpp` (`0x00703370 ForScript_GetLocalResource` — unwound `ECString` directly instead of `ResRef`/1-member struct) | `0x00A845E9` (`0x00413DE0 jmp ~ECString`: `ScaleformAtlas::Find` returning `AtlasInfo`, 1 fn) | Return/unwind `ResRef` wrapper in `ForScript_GetLocalResource` (matches GOG `0x00413E40`) |
| 05 | `0x00A81E90` | `+1` | 1 | `jmp 0x004C0DB0` (×2) | `0x00AA7630` (`0x00413DE0 jmp ~ECString` ×2): `src/Save/SaveLoadProxy.cpp` (`0x006D0720 ResetForPregame` — `ECStringStorage` wrapper) | `0x00A84AC0` (`0x004BCEC0 ~ECString` ×2, 4 fns) | Pass unnamed `ECString(L"")` temporaries by `const ECString &` |
| 06 | `0x00A83C58` | `+2` | 3 | `jmp 0x0046C760` (`vector::_Tidy`) | (a) `0x00AAE6D8` (`~SelBox`): `src/GameModes/GameModeExplore.cpp` (`0x00712700 UpdateSelectedTargetMarker` — `struct SelBox`)<br>(b) `0x00AB9F38` (`0x006238F0 jmp ~vector`): `src/Rendering/VfxManager.cpp` (`0x0079E580 MoveAttachedEffects`) | `0x00AAAA78` (`0x00468A90 ~vector`, 10 fns) | Remove `SelBox` wrapper in `GameModeExplore.cpp`; align `ECDynArray<CCVisualEffect*>` dtor inlining |
| 07 | `0x00A8415B` | `+1` | 2 | `call 0x004136C0` (`operator delete`) | `0x00A8519B` (`LIBCMT:delete2.obj`): `src/Rendering/SpeedTreeModel.cpp` (`0x0052C0A0 BuildLeafVertexElements`) | `0x00A9F8EB` (`operator delete`, 2 fns) | Define engine `operator delete[]` |
| 08 | `0x00A858D8` | `+1` | 5 | `jmp 0x004F37F0` (`map::_Tidy`) | `0x00A88838` (`0x00816AA0 ~DetachScope`): `src/Rendering/CrustHookMap.cpp` (`0x005633C0 Tidy` — `DetachScope` RAII helper) | `0x00ACF2B8` (`0x004EF5D0 Map::~Map`, 1 fn: `AreaGridMap::~AreaGridMap`) | Make `CrustHookMap::Tidy` match real dtor unwind of `hooks.entries` |
| 09 | `0x00A85A88` | `+1` | 3 | `jmp 0x0046C760` (`vector::_Tidy`) | `0x00AC5708` (`0x006238F0 jmp ~vector`): `src/Rendering/D3DGraphicsDriverManager.cpp` (`0x008678E0 BuildExternalDeviceCaps`) | `0x00A88048` (`0x00468A90 ~vector`, 4 fns) | Align `ECDynArray`/`vector` dtor inlining |
| 10 | `0x00A8692B` | `+1` | 2 | `call 0x004136C0` (`operator delete`) | `0x00ABD2CB` (`LIBCMT:delete2.obj`): `src/World/ChunkTile.cpp` (`0x005CEF40 ModelPlacementArray::SetCapacity`), `src/Conversation/Cutscene.cpp` (`0x007CED20 WStringArray::Resize`) | `0x00A7BCCB` (`operator delete`, 28 fns) | Define engine `operator delete[]` |
| 11 | `0x00A88A00` | `+1` | 1 | `jmp 0x004C0DB0` (×2) | `0x00AD0F20` (`0x00413DE0 jmp ~ECString` ×2): `src/Animation/MovementAnimController.cpp` (`0x00A6A830 OnEnterMotionMode` — `WordString` wrapper) | `0x00A96CE0` (`0x004BCEC0 ~ECString` ×2, 6 fns) | Pass unnamed `ECString(L"")` temporaries by `const ECString &` |
| 12 | `0x00A8BD90` | `+1` | 1 | `jmp 0x004C0DB0` (×2) | `0x00ABA880` (`0x00413DE0 jmp ~ECString` ×2): `src/Scripting/CScriptLocation.cpp` (`0x007ABEC0 PartyTacticEntry::Reset` — `EmptyString` wrapper) | `0x00A8EEF0` (`0x004BCEC0 ~ECString` ×2, 2 fns) | Pass unnamed `ECString(L"")` temporaries directly |
| 13 | `0x00A8D7B0` | `+1` | 1 | `jmp 0x004C0DB0` (×2) | `0x00AD0F50` (`0x00413DE0 jmp ~ECString` ×2): `src/Animation/MovementAnimController.cpp` (`0x00A6ABF0 EnterIdle` — `WordString` wrapper) | `0x00A90760` (`0x004BCEC0 ~ECString` ×2, 4 fns) | Pass unnamed `ECString(L"")` temporaries by `const ECString &` |
| 14 | `0x00A94850` | `+1` | 1 | `jmp 0x004C0DB0` + `jmp 0x00717F40` | `0x00A97C90` (`0x00413DE0 jmp ~ECString` + `~ToggleFullScreenGUIMessage`): `src/GUI/DragonAgeGUISystem.cpp` (`0x00606A70 HandleMessage(GoToItemMessage)` — `struct InventoryName`) | `0x00A97C60` (`0x004BCEC0 ~ECString` + msg dtor, 3 fns) | Pass unnamed `ECString(L"Inventory")` temporary directly |
| 15 | `0x00A98C1E` | `+1` | 3 | `jmp 0x0046C760` (×2) + `~Mutex` | `0x00AB9EBE` (`0x00468A90` + `0x006238F0` + `~Mutex`): `src/Rendering/VfxManager.cpp` (`0x0079DAE0 ChunkPool<CCVisualEffect>::~ChunkPool`) | `0x00AC3A3E` (`0x00468A90` ×2 + `~Mutex`, 21 `ChunkPool<T>::~ChunkPool`) | Align `ChunkPool<CCVisualEffect>` `records` vector dtor inlining |
| 16 | `0x00A98D4E` | `+1` | 3 | `jmp 0x0046C760` (×2) + `~Mutex` | `0x00AB9F7E` (`0x00468A90` + `0x006238F0` + `~Mutex`): `src/Rendering/VfxManager.cpp` (`0x0079E6A0 ChunkPool<CCVisualEffect>::ChunkPool`) | `0x00AC3AAE` (`0x00468A90` ×2 + `~Mutex`, 21 `ChunkPool<T>::ChunkPool`) | Align `ChunkPool<CCVisualEffect>` `records` vector dtor inlining |
| 17 | `0x00A9923B` | `+1` | 2 | `call 0x004136C0` (`operator delete`) | `0x00A8B31B` (`LIBCMT:delete2.obj`): `src/Rendering/MorphNodeXMLBuilder.cpp` (`0x005885B0 EndElement`) | `0x00A9C69B` (`operator delete`, 2 fns) | Define engine `operator delete[]` |
| 18 | `0x00A993C8` | `+1` | 3 | `jmp 0x0046C760` (`vector::_Tidy`) | `0x00AA5548` (`0x006238F0 jmp ~vector`): `src/Rendering/VfxManager.cpp` (`0x0079EB00 DispatchAnimationEvents` — `struct EventBuffer`) | `0x00A9C058` (`0x00468A90 ~vector`, 6 fns) | Remove `struct EventBuffer` wrapper in `VfxManager.cpp` |
| 19 | `0x00A9986F` | `+1` | 5 | `~IAttribute` + local `0x00A99867` | `0x00A91C1F` (`0x00763F60 jmp 0x006A9CA0`, `InternalStorage::~InternalStorage`): `Attribute<ECDynArray<Attribute<int/AbilityInstance*/bool/short>>>::~Attribute` (4 fns) | `0x00AAB5BF` (`0x006A9CA0 jmp 0x007635C0`, `~vector`: `Attribute<ECDynArray<Attribute<uint/float>>>::~Attribute`, 2 fns) | Ensure `InternalStorage` dtor inlining is uniform across `Attribute.cpp` and `TemplateInstantiations.cpp` |
| 20 | `0x00A9C38B` | `+1` | 2 | `call 0x004136C0` (`operator delete`) | `0x00A7D8CB` (`LIBCMT:delete2.obj`): `RIMSource.cpp` (`0x004CC0A0 LoadDirectory`), `TextureParameterMap.cpp` (`0x004F4F70`), `CSpeedTreeWind.cpp` (`0x00A567F0`) | `0x00AB1E5B` (`operator delete`, 27 fns) | Define engine `operator delete[]` |
| 21 | `0x00A9C8A8` | `+1` | 4 | `jmp 0x004C0DB0` (`~wstring`) | `0x00A9FB58` (`0x00401C90 add ecx,8; jmp ~ECString`): `src/Scripting/ScriptCommand.cpp` (`0x00657500 GETLOCALCOMMAND` — `struct { keyStorage; ECString name; } locals`) | `0x00A9FB28` (`0x004BCEC0 ~ECString`, 7 fns) | Replace `locals` struct with separate `ScriptVariableKey` & `ECString` locals |
| 22 | `0x00A9EA28` | `+1` | 3 | `jmp 0x0046C760` (`vector::_Tidy`) | `0x00AB2E18` (`0x006238F0 jmp ~vector`): `ThreatTable.cpp` (`0x00741EC0`), `FacialAnimationPlayer.cpp` (`0x008507C0`), `D3DGraphicsDriverManager.cpp` (`0x00867670`) | `0x00AC3018` (`0x00468A90 ~vector`, 28 fns) | Align `vector`/`ECDynArray` dtor inlining |
| 23 | `0x00AA8F00` | `+1` | 1 | `jmp 0x004C0DB0` + `~CResGFF` (×2) | `0x00AAC3C0` (`0x00413DE0 jmp ~ECString` + `~CResGFF` ×2): `src/Core/ObjectTimer.cpp` (`0x006FA260 CResLST::CResLST` — `LstTagHolder` wrapper) | `0x00A96D10` (`0x004BCEC0 ~ECString` + `~CResGFF` ×2, 2 fns: `CResIFO`, `CResARE`) | Replace `LstTagHolder().s` with unnamed `ECString` temporary |
| 24 | `0x00AABE28` | `+1` | 1 | `jmp 0x004C0DB0` (`~wstring`) | `0x00A9F9B8` (`0x00413DE0 jmp ~ECString`): `src/Scripting/ScriptCommand.cpp` (`0x00670940 CVirtualMachineCommands::ReportMessage` — `ReportString` wrapper) | `0x00A7D068` (`0x004BCEC0 ~ECString`, 18 fns) | Pass unnamed `ECString("")` temporary by `const ECString &` |
| 25 | `0x00AAC408` | `+1` | 1 | `jmp 0x004C0DB0` (`~wstring`) | `0x00A73E18` (`0x00413DE0 jmp ~ECString`): **`src/App/EclipseGame_Main.cpp` (`0x00402100 LoadCoreRimFiles` — FIXED!)**, `src/Rendering/FrameBufferFilter.cpp` (`0x0045D230 FindSemantic` — `SemanticName`), `src/Physics/PHYToBlueprintBuilder.cpp` (`0x005AF580 SetShapeName`, `0x005AF8C0 SetShapePhysicsMaterialName` — `PHYStringTemporary`) | `0x00AA6888` (`0x004BCEC0 ~ECString`, 40 fns incl. `OfferManager::Update`, `ECFileAccess::FindAllFiles`) | **Fixed `EclipseGame_Main.cpp` on this branch**; apply same `const ECString &` temporary pattern to `FrameBufferFilter.cpp` & `PHYToBlueprintBuilder.cpp` |
| 26 | `0x00AAF968` | `+1` | 3 | `jmp 0x0046C760` (`vector::_Tidy`) | `0x00A869D8` (`0x006238F0 jmp ~vector`): `AgeMapKey.cpp` (`0x00541A10`), `ScriptCommand.cpp` (`0x006741E0 EffectFilter::EffectFilter`) | `0x00AA0878` (`0x00468A90 ~vector`, 2 fns) | Align `ECDynArray` / `EffectMatcherVector` dtor inlining |
| 27 | `0x00AAFCEB` | `+1` | 2 | `call 0x004136C0` (`operator delete`) | `0x00A85CFB` (`LIBCMT:delete2.obj`): `src/Rendering/SpeedTreeForest.cpp` (`0x005339E0 SpeedTreeModel::BuildGeometry`) | `0x00A8DD4B` (`operator delete`, 4 fns) | Define engine `operator delete[]` |
| 28 | `0x00AB3898` | `+1` | 1 | `jmp 0x004C0DB0` (`~wstring`) | `0x00A71868` (`0x00413DE0 jmp ~ECString`): **`src/App/EclipseGame_Main.cpp` (`0x004021C0 Resources::AreCoreRimFilesLoaded` — FIXED!)**, `src/World/WorldDatabase.cpp` (`0x004D5630 Resources::SourceIsRim` — `ResourceStringTemporary`) | `0x00ABC878` (`0x004BCEC0 ~ECString`, 33 fns) | **Fixed `EclipseGame_Main.cpp` on this branch**; replace `ResourceStringTemporary(L".rim")` in `WorldDatabase.cpp` with `EndsWithNoCase(ECString(L".rim"), 4)` |
| 29 | `0x00AB6ECB` | `+1` | 2 | `call 0x004136C0` (`operator delete`) | `0x00A736AB` (`LIBCMT:delete2.obj`): `src/Rendering/ShadowMaps.cpp` (`0x00455420 SetPartitions`) | `0x00AAF56B` (`operator delete`, 5 fns) | Define engine `operator delete[]` |
| 30 | `0x00ABB8CB` | `+1` | 2 | `call 0x004136C0` (`operator delete`) | `0x00ABEBDB` (`LIBCMT:delete2.obj`): `src/Game/CCAreaOfEffectObject.cpp` (`0x007E4920 SetShape`) | `0x00A8EC5B` (`operator delete`, 15 fns) | Define engine `operator delete[]` |
| 31 | `0x00ABCA98` | `+1` | 1 | `jmp 0x004C0DB0` (`~wstring`) | `0x00A96DE8` (`0x00413DE0 jmp ~ECString`): `src/World/CCModule.cpp` (`0x005FF580 GetObjectIdByTag` — `TagStringStorage` wrapper) | `0x00AA1488` (`0x004BCEC0 ~ECString`, 5 fns) | Replace `TagStringStorage` with real `ECString` |
| 32 | `0x00ABDC20` | `+1` | 1 | `jmp 0x004C0DB0` (×6) | `0x00AD0EE0` (`0x00413DE0 jmp ~ECString` ×6): `src/Animation/MovementAnimController.cpp` (`0x00A6A300 PlayTransition` — `WordString` wrapper) | `0x00AC0CB0` (`0x004BCEC0 ~ECString` ×6, 1 fn: `GUIPaperdoll::SetTattoo`) | Pass unnamed `ECString` temporaries by `const ECString &` |
| 33 | `0x00AC261B` | `+1` | 2 | `call 0x004136C0` (`operator delete`) | `0x00ACE10B` (`LIBCMT:delete2.obj`): `src/Network/CNetLayer.cpp` (`0x00A35100 StartSessionListing`) | `0x00AC57FB` (`operator delete`, 2 fns) | Define engine `operator delete[]` |
| 34 | `0x00ACC08B` | `+1` | 2 | `call 0x004136C0` (`operator delete`) | `0x00A8886B` (`LIBCMT:delete2.obj`): `src/Rendering/ObjectNodeCloth.cpp` (`0x00563E20 BuildVertexDeclaration`) | `0x00ACF31B` (`operator delete`, 4 fns) | Define engine `operator delete[]` |
| 35 | `0x00ACC0B8` | `+1` | 5 | `jmp 0x005B8190` (`vector<CollisionOutputParameter>::~`) | `0x00A9E618` (`0x00A37450 ~SphereQuery -> jmp 0x005B3BF0`): `src/World/World.cpp` (`0x006493E0 OverlapSphereNearest` — `struct SphereQuery`) | `0x00A9E5B8` (`0x005B3BF0 ~vector<CollisionOutputParameter>`, 2 fns: `World::SweepCapsuleNearest`, `Grid::TraceGround`) | Remove `struct SphereQuery` wrapper in `World.cpp` |
| 36 | `0x00ACCBFB` | `+1` | 2 | `call 0x004136C0` (`operator delete`) | `0x00ACD48B` (`LIBCMT:delete2.obj`): `src/World/IRoomLayout.cpp` (`0x00A289C0 TreeInstanceArray::Resize`) | `0x00A9F1CB` (`operator delete`, 2 fns) | Define engine `operator delete[]` |

---

## 4. Complete 12-Group Reverse-Merge Table (`-12` Handlers)

These 12 groups are the exact mirror image: GOG had 2 distinct handlers because one function unwound a 1-member wrapper thunk (`0x00413E40: jmp 0x004C0DB0` in 11 groups, e.g., `ResRef`; `0x006285E0: jmp 0x0046C760` in `#10`), whereas our decomp unwound the inner `ECString` (or `EventBuffer`) uniformly and folded them:

| # | Our EH VA | GOG EH VAs (Split in GOG) | GOG Divergence | Example Annotated Functions |
|---:|---|---|---|---|
| 01 | `0x00A7E510` | `0x00A7B580`, `0x00AA4D00` | `s0`: `0x00413E40` vs `0x004C0DB0` | `LocString::Resolve` vs `GdaStore::FindTable`, `CMusicThemeContent_FMOD::HasProjectFileChanged` |
| 02 | `0x00A7FC30` | `0x00A73B70`, `0x00A7BA50` | `s0`: `0x00413E40` vs `0x004C0DB0` | `Core/TemplateInstantiations.cpp` (`0x00482350`) vs `ECResMan::NameList::NameList` |
| 03 | `0x00A9F05B` | `0x00A9BECB`, `0x00A9BF2B` | `s1`: `0x004C0DB0` vs `0x00413E40` | `CVirtualMachineCommands::GETM2DASTRING` vs `CVirtualMachineCommands::GETM2DARESOURCE` |
| 04 | `0x00A9F0F0` | `0x00A91AD0`, `0x00A9BFC0` | `s0`: `0x004C0DB0` vs `0x00413E40` | `AddInItem::CheckGameVersion` / `AddInRecord::CheckGameVersion` vs `CVirtualMachineCommands::GETTLKTABLESTRING` |
| 05 | `0x00A9F168` | `0x00A9B878`, `0x00A9C248` | `s0`: `0x004C0DB0` vs `0x00413E40` | `ScriptCommandCore.cpp` (`PRINTTOSCREEN`, etc.) vs `0x00A9C248` (`ResRef`) |
| 06 | `0x00A9F318` | `0x00A9B918`, `0x00A9BD38` | `s0`: `0x004C0DB0` vs `0x00413E40` | `ScriptCommandCore.cpp` (`PRINTSTRING`, etc.) vs `0x00A9BD38` (`ResRef`) |
| 07 | `0x00A9F680` | `0x00A8BC10`, `0x00A9C5B0` | `s0`: `0x004C0DB0` vs `0x00413E40` | `SoundEventInstance::PinProject` / `AddInRecord::GetLocalizedText` vs `0x00A9C5B0` |
| 08 | `0x00A9FAC0` | `0x00A9C0E0`, `0x00A9C160` | `s1`: `0x004C0DB0` vs `0x00413E40` | `CVirtualMachineCommands::SETLOCALSTRING` vs `CVirtualMachineCommands::SETLOCALRESOURCE` |
| 09 | `0x00A9FBC8` | `0x00A9C0A8`, `0x00A9C128` | `s1,s2`: `0x004C0DB0` vs `0x00413E40` | `CVirtualMachineCommands::GETLOCALSTRING` vs `CVirtualMachineCommands::GETLOCALRESOURCE` |
| 10 | `0x00AA5548` | `0x00A993C8`, `0x00AA0678` | `s0`: `0x0046C760` vs `0x006285E0` | `VfxManager::DispatchAnimationEvents` (wrapped in `EventBuffer`!) merged with `CCObject::RemoveInteractiveEffect` / `CCCreature::RemoveItemGhostEffect` |
| 11 | `0x00AA7B80` | `0x00AA4DA0`, `0x00AA4DF0` | `s1`: `0x00413E40` vs `0x004C0DB0` | `ClientScriptCommand::GET2DARESOURCE` vs `ClientScriptCommand::GET2DASTRING` |
| 12 | `0x00AAB509` | `0x00A749B9`, `0x00A819D9` | `s0`: `0x004C0DB0` vs `0x00413E40` | `Attribute<int/bool/short/uint>::GetText` merged with `ScriptVariableTable::ForScript_GetLocalResource` (see Split #04) |

---

## 5. Late Unextracted `LIBCMT:` Members (`1,056 B` at `0x00A71250..0x00A7166B`)

### 5.1 Forensic Breakdown of All 7 Code-Bearing Late `LIBCMT:` Members

| Member (`libcmt.lib` index) | Symbol | Size (B) | Exact GOG VA | Non-Reloc Byte Diffs vs GOG | Why Missed by Old `tools/link/libmembers.py` | Resolution |
|---|---|---:|---|---:|---|---|
| `gs_report.obj` (`#363 /12159`) | `___report_gsfailure` | `260` | `0x008EE6CC` | **`0`** | Absent from `ex["fns"]` (`DAOAddressLibrary`) | **FIXED** in `libmembers.py` (raw-range COMDAT scan) |
| `ceil.obj` (`#865 /29026`) | `__ceil_default` | `209` | `0x008F7C3C` | **`0`** | Absent from `ex["fns"]` | **FIXED** in `libmembers.py` (raw-range COMDAT scan) |
| `floor.obj` (`#870 /29192`) | `__floor_default` | `209` | `0x008F841C` | **`0`** | Absent from `ex["fns"]` | **FIXED** in `libmembers.py` (raw-range COMDAT scan) |
| `ftime64.obj` (`#824 /27665`) | `__ftime64_s` | `338` | `0x00A6E526` | **`0`** | Absent from `ex["fns"]` (in `EXTRA_RANGES["libcmt"]`) | **FIXED** in `libmembers.py` (raw-range COMDAT scan) |
| `ldiv.obj` (`#376 /12575`) | `_ldiv` | `26` | `0x008E6EA1` (`div`) | **`0`** | Matched `0x008E6EA1`, then dropped because `div.obj` (`by_name=True`) already claimed `0x008E6EA1`; `link.exe` folded `_div`+`_ldiv` and moved both to `0x00A71255` | **FIXED** in `libmembers.py` (pure single-COMDAT zero-reloc ICF alias rule) |
| `initcoll.obj` (`#365 /12226`) | `___init_collate` | `3` (`33 C0 C3`) | `0x0090685B` (`_matherr`) | **`0`** | Skipped by `len(sec["data"]) < 4` AND `0x0090685B` already claimed by `matherr.obj`; `link.exe` folded `_matherr`+`___init_collate` and moved both to `0x00A71516` | **FIXED** in `libmembers.py` (pure single-COMDAT zero-reloc ICF alias rule) |
| `delete2.obj` (`#167 /5413`) | `??_V@YAXPAX@Z` | `5` (`jmp operator delete`) | *(folded with `0x004136C0`)* | N/A | Engine did not define `operator delete[]`; pulled CRT stub | Handled by P0 (`operator delete[]` in engine C++) |

### 5.2 Data-Only Late `LIBCMT:` Members (No `.text` Impact)

The remaining `LIBCMT:` entries in `DAOrigins.map` (`constpow.obj` `700 B .data`, `nlsdata2.obj` `240 B .data`, `days.obj` `104 B .data`, `strftime.obj` `184 B .data` + `.rdata` strings, `crt0init.obj`, `tlssup.obj`, `loadcfg.obj`, `gs_cookie.obj`, `atan_table.obj`, `glstatus.obj`, `huge.obj`, `nlsdata1.obj`, `ncommode.obj`, `outputformat.obj`, `txtmode.obj`, `_newmode.obj`) contribute **0 bytes of `.text`**:
- `constpow.obj`, `nlsdata2.obj`, `days.obj` have `code_secs=0` (pure data tables, legitimately linked from `libcmt.lib`).
- `strftime.obj` has `21` COMDAT code sections (all dead-stripped by `/OPT:REF` in our build, and intentionally excluded from forced placement by `pure_link.py` line 388 because `freea.obj` defines `__freea` strong while `strftime.obj` defines it `SELECT_ANY`); it is pulled solely for `___lc_time_c` and its date/month string table.

### 5.3 Verification of `tools/link/libmembers.py` Fix

Running `libmembers.place()` against all 7 prebuilt libraries (`libcpmt`, `libcmt`, `nxustream2`, `zlib`, `expat`, `libjpeg`, `tinyxml`) and diffing against Wave 13 `placement.json`:
- **Placed members:** `422 → 428` (**`+6` added, `0` removed, `0` false positives**).
- **Exact 6 added members:**
  - `libcmt /12159` (`363-m.obj`, `gs_report.obj`) → `0x008EE6CC` (`___report_gsfailure`)
  - `libcmt /12226` (`365-m.obj`, `initcoll.obj`) → `0x0090685B` (`___init_collate`)
  - `libcmt /12575` (`376-m.obj`, `ldiv.obj`) → `0x008E6EA1` (`_ldiv`)
  - `libcmt /27665` (`824-m.obj`, `ftime64.obj`) → `0x00A6E526` (`__ftime64_s`)
  - `libcmt /29026` (`865-m.obj`, `ceil.obj`) → `0x008F7C3C` (`__ceil_default`)
  - `libcmt /29192` (`870-m.obj`, `floor.obj`) → `0x008F841C` (`__floor_default`)
- **Bonus improvement on 3 already-placed `libcmt` members** (same `key`, newly captured COMDAT `/ORDER` targets absent from `ex["fns"]`):
  - `libcmt /15089`: `+{'__mtdeletelocks': 0x008F08EB}`
  - `libcmt /29611`: `+{'__ms_p5_test_fdiv': 0x008EF3C3}`
  - `libcmt /3406`: `+{'___CxxFrameHandler': 0x008E12D5, '___CxxFrameHandler2': 0x008E12D5, '___CxxFrameHandler3': 0x008E12D5}`
- Note: non-COMDAT `llshr.obj` (`__allshr`, `33 B` at GOG `0x008E5A60`, currently unreferenced in our build) is intentionally NOT force-linked because the raw-range fallback requires `SCN_COMDAT`, ensuring zero unreferenced dead bytes can ever be added.

---

## 6. `nxustream2` `+494 B` (`1,071` vs `1,034` VAs) Forensic Audit

1. **Exact library parity (`0` missing, `0` extra, `0` `StringToEnum`/`EnumToString` over-splits):**
   - `nxustream2-2.8.1-O2Ob1.lib` has `21` members: `18` placed in `libobjs/nxustream2/` and `3` legitimately unreferenced (`#1 /22` `NXU_tinyxmlerror`, `#12 /101` `NXU_GraphicsMesh`, `#15 /170` `NXU_Animation`; `0` unextracted `nxustream2` symbols appear in `DAOrigins.map`).
   - All `64` `NXU::StringToEnum` and `NXU::EnumToString` functions match GOG **64 == 64** with **0 over-splits** and identical byte sizes (`1,024 B`, `3,520 B`, `48 B`, `128 B`, etc.).
   - Comparing all `1,047` VAs owned by the 18 `nxustream2` objects (`279,674 B`) against GOG's `[0x0089B990..0x008DFD0C)` (`1,042` functions, `279,420 B`):
     - **`985` functions** match 1-to-1 by exact instruction signature (including `52` large jump-table functions — `EnumToString`, `NxSceneDesc::load/store`, `instanceModel` `22,352 B`, `ColladaImport::ProcessElement` `8,048 B`, `Asc2Bin`, etc. — all 1-to-1 byte-length-identical).
     - **Only `1` extent diff exists across all of `nxustream2`:** `NXU::overhullv` (`0x00A503E0`, `206 B` vs GOG `0x008DD990`, `208 B` = **`-2 B`**). Why: `40` internal-linkage (`static`) COMDAT functions (`NXU::isSame`, `isEmptyString`, `isSep`, `filterOutputString`, `overhull`, `overhullv`, etc.) have COFF storage class `3` (static), cannot be named in `/ORDER`, and therefore collect at `0x00A4E7D0..0x00A504AE` right before a 1-byte-aligned CRT section instead of a 16-byte-aligned NXU function.
2. **Where the `+494 B` (`1,071` vs `1,034` VAs) in `dev/final-12kb-text-audit.md` §2.1 came from:**
   - **100% cross-track `/OPT:ICF` map-attribution credit**, NOT extra code!
   - When `link.exe` folds identical COMDATs shared between `nxustream2`, `tinyxml`, and `cpp`, whichever object appears first at that VA in `DAOrigins.map` is credited with the VA's bytes:
     - **Credited to `nxustream2` in ours (originally in `tinyxml` or `cpp` in GOG):** `TiXmlBase::IsWhiteSpace` (`48 B`, `0x004B3210`), `NXU::TiXmlBase::IsAlpha` (`32 B`, `0x004B3240`), `TiXmlBase::IsAlphaNum` (`32 B`, `0x004B3260`), `NXU::TiXmlText::Blank` (`80 B`, `0x004B3780`), `NXU::cross` (`64 B`, `0x0044DE40`), `NXU::NxJointLimitSoftDesc` (`32 B`, `0x009E0DC0`), `NXU::NxGroupsMask` (`32 B`, `0x009F0200`), plus `16 B` folded stubs (`readWord`, `ToUnknown`, `setCurrentCloth`, `getBaseType`, etc.).
     - **Conversely, credited to `cpp` in ours (originally in `nxustream2` in GOG):** `Vector3::Scale3` (`48 B`, `0x008D8B00` → `Vector3.cpp.obj`), `Stub::ZeroDwords_0_4_8_C` (`16 B`), `NxConvexForceFieldShapeDesc::isValid` (`16 B`), `Stub::SetDword_0x0` (`16 B`), `NXU::C_Scene::GetKind` (`16 B`).
   - **Conclusion:** `nxustream2` requires **no source or build fix**; its compiled code is already byte-parity (`-2 B` alignment tail only).

---

## 7. Fixes Landed on `agy/w16-p3-eh-splits-and-libcmt`

1. **`src/App/EclipseGame_Main.cpp`:** Removed artificial `ResourceStringTemporary` (and dead `ReportString`) wrapper structs; replaced calls in `EclipseGame::LoadCoreRimFiles` (`0x00402100`, Split #25) and `Resources::AreCoreRimFilesLoaded` (`0x004021C0`, Split #28) with `__forceinline` `const ECBase::ECString &` helpers so VC8 passes unnamed `ECBase::ECString` temporaries without a `/GS` buffer cookie and unwinds directly via `ECBase::ECString::~ECString` (`0x004BCEC0`). Verified `daocheck.py`: all 73 annotated functions **0 bytes differ, 0 ref errors**.
2. **`tools/link/libmembers.py`:** Added `_match_raw_in_ranges()` fallback for `SCN_COMDAT` functions (`>= 32 B`, no `.CRT$X*`) whose starts are absent from `ex["fns"]`, plus pure single-COMDAT zero-relocation ICF alias placement. Verified against all 7 prebuilt libraries: extracts **all 6** late unextracted `LIBCMT:` code members (`gs_report.obj`, `ceil.obj`, `floor.obj`, `ftime64.obj`, `ldiv.obj`, `initcoll.obj`) at their exact GOG VAs (`422 → 428`, `0` removals, `0` false positives).
3. **`dev/eh-icf-splits-audit.md`:** Complete 36-group split + 12-group reverse-merge + late `LIBCMT:` + `nxustream2` audit ledger.
