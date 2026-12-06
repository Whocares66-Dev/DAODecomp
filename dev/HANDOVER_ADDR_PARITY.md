# Handover: `DAODecomp` GOG 1.05 Address-Parity Roadmap (`agy/addr-parity`)

> **Date:** 2026-12-05
> **Goal:** Achieve full byte- and address-level parity with GOG 1.05 (`1.05.13263.0`) `DAOrigins.exe` with clean, readable, whole-program-linkable VC8 SP1 C++, zero `/ORDER`, real per-project Visual Studio `*PCH.h` headers, and zero stand-ins/hacks.

---

## 1. Repository & Branch State

| Worktree Path | Branch | Current Role / HEAD |
|---|---|---|
| `C:\project\DAODecomp` | `master` (in sync with `origin/master`) | `5bdaa01c07` — Verified Wave 17 6/6-gate checkpoint, pushed to `origin/master`, staged to `C:\project\DAODecomp\build\test_run\bin_ship\DAOrigins.{exe,map,pdb}`. **Contains untracked user files (`dev/PARAGON_REVIEW_BUGS.md`, `tools_fb/`, `tools_of/`) — NEVER delete or stage them!** |
| `C:\project\DAODecomp-addr-parity` | `agy/addr-parity` | Active integration branch (ahead of `master` with Wave 18–19 merges below). Do all merges, gates, and worktree creation here; fast-forward `master` and push `origin/master` only after `python -u tools/link/gate_all.py --jobs 16` passes **6/6**. |

### Already Merged on `agy/addr-parity` Since `master` (`5bdaa01c07`)
1. **`w17-fesl-pch-and-fnptr`** (`e159572e89`): `fnptr cast` `-1` (0 left in Fesl), `-20` `reinterpret_cast`, 10 multi-TU splits, 0 VA inversions (`33/33` `daocheck` PASS); proved GOG Fesl was built **non-PCH**.
2. **`w18-core-pch-rollout`** (`b8d45db634`): Rolled out `include/PCH/CorePCH.h` across **`104 / 108`** eligible `src/Core/*.cpp` TUs (`104/104` `daocheck` PASS, `0` `PchSym`, 29 `#pragma hdrstop` removed).
3. **`w16b-no-order-harness`** (`d0aee313e7`): Added `tools/link/no_order_audit.py` + `dev/no-order-roadmap.md` (5-strategy real VC8 No-`/ORDER` audit harness & ranked 10-step roadmap from `35` -> `25,000+` exact GOG VAs).
4. **`w17-pch-project-map`** (`d161669eda`): Added `dev/pch-project-map.md` (complete 15-PCH blueprint across all 35 `src/` dirs / 1,619 TUs + global exclusion/flaky rules).
5. **`w19-pch-facefx-app-online-script`** (`91c3133338`): Created & rolled out `FaceFXPCH.h`, `AppPCH.h`, `OnlinePCH.h`, `ScriptingPCH.h` across **`91 / 95`** eligible TUs (`91/91` `daocheck` PASS, `0` `PchSym`, 52 `#pragma hdrstop` removed).
6. **`w18-yc-inits-part2`** (`0ebba19c58`): Restored the remaining **31** missing 16-byte `.text$yc` scalar/zero initializers and deduplicated 2 extra Physics `s_infinity` floats (`22/22` `daocheck` PASS — all **64/64** missing scalar `.text$yc` inits are now restored!).
7. **`w18-field-label-and-named-lookup`** (`8e4eb1eb70`): Fixed `Gff4::Field::LabelLess` signature (`fnptr cast` `-1` -> **12 left repo-wide**, `401/401` `reach_compare` `0 lost_clean`) and `NamedMemberLookup` ctor over-split (`-112 B` + `-1` EH).
8. **`w18-scaleform-multitu-and-pch-audit`** (`e8cc00f31d`): Split 16 multi-TU Scaleform files into 30 VA-clustered TUs (130 outlier fns moved, `46/46` `daocheck` PASS, `4,422 == 4,422` annotations), cleaned `-9` `reinterpret_cast`, wrote `dev/scaleform-tu-and-pch-audit.md` (confirmed Scaleform permanently non-PCH).
9. **`w18-msg-registry-and-path`**: Fixed `include/Messages/MessageFactoryRegistry.h` (`52/52` `reach_compare` `0 lost_clean`, restores 5 missing GOG fns `-528 B` + eliminates 2 extra COMDATs) and `include/Math/Vector3Decl.h` (`438/438` `reach_compare` `0 lost_clean`, restores 3 Path x87 copy fns `-192 B`). **Reverted on `w21-pch-regress-audit`:** the `Vector3::operator=` broke 4 matched functions (`0x00547E10` Object::GetSnapToPointPosition, `0x004CB6D0` Quaternion::RotateVector, `0x0053DFA0` Vector3::RotateAboutAxis, `0x0059A400` XMLToGff4Converter::ReadXMLJointD6): the original's `Vector3` assignment is trivial (dword moves). `reach_compare` had classified `Object.cpp` as a stand-in unit (accepted `namespace std` explicit-instantiation blocks), hiding one loss; fixed to reuse `workgraph._strip_decl_only_std`. The 3 x87 Path copies now come from `Path::waypoints`' own element type `Pathfinding::Waypoint` (annotated in `src/AI/Path.cpp`).
10. **`w19-pch-graphics-video`** (`0cabed96ad`): Created & rolled out `GraphicsPCH.h` across **`202 / 205`** Rendering & Video TUs (`202/202` `daocheck` PASS, `0` `PchSym`, 118 `#pragma hdrstop` removed, all 3 flaky Rendering TUs passed!).
11. **`w18-engine-multitu-stage2`** (`dcc3a6087d`): Stage 2 multi-TU splits & TU boundary cleanup across `src/Audio/`, `src/Input/`, and `src/Network/` (`13/13` `daocheck` PASS, `212/212` MATCH, `1,345 == 1,345` annotations, `0 LNK2005/LNK2019`).

> **Note:** **6 of 15** per-project PCHs are already live (`CorePCH`, `FaceFXPCH`, `AppPCH`, `OnlinePCH`, `ScriptingPCH`, `GraphicsPCH` = **397 migrated TUs**, **199 legacy `#pragma hdrstop` lines eliminated**). None of the 11 branches above have been gated/pushed to `master` yet — finish harvesting the active worktrees below, then run `gate_all.py --jobs 16`, lower baselines, and push!

---

## 2. Verified Parity Scorecard (Latest Gated Wave 17 `5bdaa01c07` vs GOG 1.05)

| Metric | Wave 17 (`5bdaa01c07`) | GOG 1.05 Target | Notes |
|---|---:|---:|---|
| **`.text` virtual size** | `7,180,026 B` (`+2,128 B`, `+0.03%`) | `7,177,898 B` | **0 B raw page delta!** Down from `+25,120 B` -> `+12,208 B` -> `+2,128 B`. |
| **`.rdata` virtual size** | `1,128,656 B` (`-6,224 B`) | `1,134,880 B` | Will close partially from W18 `.text$yc`/`.CRT$XCU` restores + `w18-rdata-data-closures`. |
| **`.data` virtual size** | `380,288 B` (`-3,432 B`) | `383,720 B` | **0 B raw page delta!** RTTI `??_R0` exact (`2,384 == 2,384`, `0 B` delta). |
| **`.tls` / `.rsrc` / imports (23 DLLs) / exports (153) / opt hdr** | **Exact** | **Exact** | **0 B delta across all.** |
| **`measure_link` annotated functions** | `25,195` identical, `16` NONMATCHING, **`0` differs** | `0` differs | All 16 NONMATCHING rows have `size_exact = yes`; `0` function extent diffs. |
| **`name_splits` / `unproven_refs` / `type_mismatches`** | **`2` / `0` / `0`** | `0` / `0` / `0` | Lowered baseline `4 -> 2` in `5bdaa01c07` (`operator new[]`/`delete[]` folded in `IPlatform.cpp`). |
| **`comdat_gate`** | `0 / 0 / 4 / 0` | `0 / 0 / 0 / 0` | All 4 gates green. |
| **`lint --strict` `fnptr cast` / `reinterpret_cast`** | `14` / `2,445` *(now **`12`** / `~2,416` on `agy/addr-parity`)* | `0` | Baseline in `tools/lint.py` can be lowered once gated! |
| **`pure_diff` vfslot diffs / our COMDAT diffs** | `2` / `6` | `0` / `0` | `w18-vfslot-and-comdat-diffs` is fixing both remaining vfslot diffs (`0x00401CE0`, `PNGFileAccessDtor`). |
| **`layout.py` (`/ORDER`)** | `25,008` in order, `24,395` in runs >= 16 (`367` runs), longest lockstep run **`1,813`** fns | `25,204` exact | First divergence `0x00401D80` (`-96 B` from `0x00401CE0 GAcquireInterface::vdeldtor`). |
| **True No-`/ORDER` (`no_order_audit.py`)** | `35` exact VAs, `9`-fn (`336 B`) contiguous prefix `0x00401000..0x00401130`, `16,711` in-order | `25,000+` exact | See `dev/no-order-roadmap.md` for ranked 10-step plan. |

---

## 3. Immediate First Task: Harvest the 7 Remaining In-Progress Worktrees on Disk

Before starting new work, inspect `git status` and `git log -n 2` in each of the 7 remaining worktrees below. **Most already have 80–100% of their edits written on disk!** For each one:
1. Inspect `git status` / `git diff`.
2. Format modified `.cpp`/`.h` with `"C:\Program Files\LLVM\bin\clang-format.exe" -i --style=file`.
3. Verify every modified `.cpp` with `python tools/daocheck.py <file>` (and `python tools/reach_compare.py --split-standins . HEAD 12 --headers <hdr>` for any header edit — **`0 lost_clean` required!**) and `python tools/lint.py --strict`.
4. Commit on its branch, `git -C C:\project\DAODecomp-addr-parity merge --no-edit agy/<branch>`, then `git worktree remove` + `git branch -d`.

| # | Worktree (`C:\project\DAODecomp-...`) | Branch (`agy/...`) | State at Handover | Exclusive Scope & Goal |
|---|---|---|---|---|
| 1 | `w17b-eh-wrapper-cleanup` | `w17b-eh-wrapper-cleanup` | **15 files edited on disk** (nearly done!) | Eliminate artificial 1-member `ECString` EH wrapper structs across 16 files (`-20` EH ICF splits; see `dev/eh-icf-splits-audit.md`). Check `CrustHookMap.cpp`/`Object.cpp`, format, `daocheck`, `lint`, commit, merge. |
| 2 | `w17-p1-game-world-gui-ai-oversplits` | `w17-p1-game-world-gui-ai-oversplits` | **6 files edited on disk** (`include/Rec4C.h`, `ClientAIMaster`, `CCObject`, `CCPlaceable`, `CDataArrays`, `CProjectileManager`) | Eliminate Game/World/GUI/AI COMDAT over-splits (`-2.2 KB` `.text`). **MUST run `reach_compare.py` on `include/Rec4C.h` (`0 lost_clean`)**, check remaining targets (`AbilityChains`, `World/TemplateInstantiations`, `ChunkTile`, `CCArea`, `GUIPaperdollScene`). |
| 3 | `w18-layout-icf-order-fix` | `w18-layout-icf-order-fix` | **`tools/link/layout.py` edited (+114/-40 lines!)** | Fixes VC8 `/ORDER:@order.txt` ICF-partition bug (where identical COMDATs like `std::vector::_Xlen` `0x00763ED0` vs `0x00A35660` & `std::list::_Incsize` failed to fold because one was in `order.txt` and one wasn't). Test with real `link.exe` in scratch, write `dev/order-icf-audit.md`, commit, merge. |
| 4 | `w18-vfslot-and-comdat-diffs` | `w18-vfslot-and-comdat-diffs` | **3 files edited on disk** (`TaskRunInline.cpp`, `MaterialShaderManager.cpp`, `PNGFileAccessDtor.cpp`) | Fixes final 2 `pure_diff` vfslot diffs (`0x00401CE0` `GAcquireInterface` 83B — the `-96 B` blocker at `0x00401CA0`! — and `PNGFileAccess` 36B) + checks 4 unannotated COMDAT diffs (`EclipseGame_Main`, `AttributeIntText`, `MaterialShaderManager`, `ECDynArray`). Verify exact `.obj` symbol sizes, `daocheck`, commit, merge. |
| 5 | `w19-pch-resources-physics` | `w19-pch-resources-physics` | **107 files edited on disk** (hit 429 near the very end!) | Created & migrated `ResourcesPCH.h` + `PhysicsPCH.h`. Inspect `git status`, verify every migrated `.cpp` with parallel `daocheck.py`, revert any failure, verify `0 PchSym` & `clang-format` & `lint --strict`, commit, merge. *(Note: `w18-yc-inits-part2` already merged, so `GdaTables`/`Physics*` can also adopt PCH in a quick follow-up.)* |
| 6 | `w19-pch-gui-messaging` | `w19-pch-gui-messaging` | **In progress** (`GUIPCH.h` + `GUIPCH.cpp` created) | Roll out `GUIPCH.h` across ~365 `src/GUI/` + `src/Messaging/` TUs (highest ROI: 222 `#pragma hdrstop` removed, 0 flaky TUs; see `dev/pch-project-map.md` §4.1 row 2). |
| 7 | `w18-rdata-data-closures` | `w18-rdata-data-closures` | **In progress** (clean worktree or finishing) | Write `dev/rdata-data-final-closure.md`: 0-byte-unexplained ledger for remaining `.rdata` (`-6,224 B`), `.data` (`-3,432 B`), `.CRT$X*`, `.bss` vs GOG 1.05. |
| — | *(Cleanup note)* | — | Check `git worktree list` | Never touch worktrees outside `C:\project\DAODecomp-w*` (other worktrees like `.claude/worktrees/*`, `DAODecomp-classes`, `DAODecomp-std`, etc. belong to other sessions/branches). |

### Checkpoint Gate & Push (Immediately After Harvesting Worktrees #1–#7)
```powershell
Set-Location C:\project\DAODecomp-addr-parity
python -u tools/link/gate_all.py --jobs 16
python tools/link/pe_compare.py --out build/pure-exe/pe-w19.json
python tools/link/pure_diff.py --exe build/pure-exe/DAOrigins.exe --map build/pure-exe/DAOrigins.map --out build/pure-exe/diff-w19.json
python tools/link/layout.py --map build/pure-exe/DAOrigins.map --out build/pure-exe/layout-w19.json
python tools/link/no_order_audit.py --objs build/link/plain --out build/pure-exe/no-order-w19.json
```
Once **6/6 gates PASS**:
1. Lower baselines if improved (`python tools/link/name_splits.py --update`, `tools/link/comdat_gate.py --update`, `tools/lint.py` stand-in baselines).
2. Fast-forward `C:\project\DAODecomp` (`master`), `git push origin master`, and stage `DAOrigins.{exe,map,pdb}` to `C:\project\DAODecomp\build\test_run\bin_ship\`.

---

## 4. Remaining Roadmap to Full GOG 1.05 Parity

All forensic blueprints are already committed in `dev/` — read them before launching waves:
- **`dev/pch-design.md`** + **`dev/pch-project-map.md`** — Real Visual Studio `/Yc`+`/Yu` per-project PCH system.
- **`dev/no-order-roadmap.md`** + **`tools/link/no_order_audit.py`** — Exact Stage 2 No-`/ORDER` roadmap (`35 -> 1,000 -> 10,000 -> 25,000+` exact VAs).
- **`dev/final-12kb-text-audit.md`**, **`dev/missing-49-gog-funcs.md`**, **`dev/missing-62-yc-inits.md`**, **`dev/eh-icf-splits-audit.md`**, **`dev/scaleform-tu-and-pch-audit.md`**, **`dev/rdata-data-final-closure.md`** (from worktree #8).

### Track A — Complete Remaining 6 of 15 Real Per-Project `*PCH.h` Rollouts
Already done: `CorePCH` (104), `FaceFXPCH` (43), `AppPCH` (19), `OnlinePCH` (13), `ScriptingPCH` (16), `GraphicsPCH` (202).
In progress: `ResourcesPCH`, `PhysicsPCH`, `GUIPCH`.
Remaining (launch in parallel disjoint worktrees per `dev/pch-project-map.md` §4.1):
1. **`GamePCH.h`** (`Game`, `GameModes`, `Camera`, `Conversation`, `Save`, `Tools` — 110 TUs, 70 `#pragma hdrstop`, 0 Bucket B).
2. **`WorldPCH.h`** (`World` — 43 TUs, 18 `#pragma hdrstop`; watch 2 flaky TUs: `EclipseUmbraScene.cpp`, `IAreaLayout.cpp`).
3. **`AnimationPCH.h`** (`Animation` — 34 TUs, 22 `#pragma hdrstop`, 0 flaky).
4. **`AIPCH.h`** (`AI` — 28 TUs, 15 `#pragma hdrstop`, 0 flaky).
5. **`DataPCH.h`** (`Data` — 24 TUs, 5 `#pragma hdrstop`, 0 flaky; **also fixes `AttributeIntText.cpp`'s 18.2 KB leading-COMDAT cliff!**).
6. **`AudioPCH.h`** (`Audio` — 15 TUs, 11 `#pragma hdrstop`, 0 flaky) + finish `CorePCH.h` adoption on `Input` (13) & `Network` (7) + any previously excluded files (e.g., `OnlineFeatures.cpp`, `GdaTables.cpp`, `EclipseGame_Main.cpp`, `CScriptLocation.cpp`, the 12 Rendering files, the 8 GUI/Messaging files).
- **Keep permanently non-PCH:** `ThirdParty_Scaleform`, `ThirdParty_Fesl`, `ThirdParty_DirtySDK`, `ThirdParty_LogitechLCD`, and the 1–2 TU vendor shims (`ATL`, `STL`, `AMDMultiGPU`, `NVAPI`, `SpeedTree`, `zlib`).
- Update `BUILD.md` to document the completed per-project `*PCH.h` architecture.

### Track B — Close Remaining PE Section Size Deltas to `±0 B`
1. **`.text` (`+2,128 B` -> `0 B`):**
   - Expected to drop sharply once `w18-layout-icf-order-fix`, `w17-p1-game-world-gui-ai-oversplits`, `w17b-eh-wrapper-cleanup`, `w18-vfslot-and-comdat-diffs`, and `w18-msg-registry-and-path` are linked together!
   - `dev/missing-49-gog-funcs.md` Category `(a)`: **tested, not the cause** — `/OPT:ICF=1/2/3/10` give a byte-identical `.text`. The non-folds come from which copy of an EH-bearing COMDAT link.exe keeps (first definer in link order) and its debug bucket: `dev/order-icf-audit.md` "ICF iterations", leads in `dev/icf-kept-copy-buckets.tsv`.
   - Close remaining 2 `name_splits` (`2 -> 0`) and remaining `fnptr cast` (`12 -> 0`).
2. **`.rdata` (`-6,224 B` -> `0 B`) & `.data` (`-3,432 B` -> `0 B`):**
   - Execute the prioritized file-by-file fix list in `dev/rdata-data-final-closure.md` (`.CRT$X*`, const tables, strings, `.rdata$r` RTTI `+20 B`, missing initialized `.data` globals, `.bss` parity).

### Track C — Stage 2 No-`/ORDER`: March Exact GOG VAs `35 -> 1,000+ -> 10,000+ -> 25,000+`
Follow the exact 10-step ranked plan in **`dev/no-order-roadmap.md`** (measuring after every wave with `python tools/link/no_order_audit.py --objs build/link/plain`):
1. **Extend exact `0x00401000` prefix (`9 fns` -> `~190+` -> `1,000+` exact VAs):**
   - Fix `0x00401150` (`-1,520 B` shift) in `src/Core/DAThreadManager.cpp` (missing first-use `std::copy<Elem12*>` / `std::string` COMDATs).
   - Migrate `src/Data/AttributeIntText.cpp` (`#2` global cliff `+35,168 B` / `18,240 B` leading COMDATs) to `DataPCH.h` + eliminate remaining leading-COMDAT TUs (`32,128 B`).
   - Lock `Main/Core/App` (`0x00401000..0x00416D60`) to `0 B` exit shift (`TaskRunInline`, `IGUISystem`, `UpdateSplashScreenTask`, `EclipseGame_Main`, `0x00401CE0` `GAcquireInterface`), unlocking `~190` Core/App + `471` lockstep `Early Scaleform/Fesl/DirtySDK` fns -> clean `AchievementListTemplates`/`ServiceHubImpl`/`DefaultConnectionManager`/`GThreads`/`GBufferedFile` -> **crosses `1,000+` exact VAs**!
2. **Dissolve the 63 Centralized Template Holding Files (`1,827` fns; 10 of Top 30 shift jumps = `188.6 KB` `|delta|`):**
   - Move explicit template instantiations from `Data/Attribute.cpp` (454 fns, 237 spans), `Messaging/OpenConsoleMessage.cpp` (284 fns), `Core/ECDynArray.cpp` (123 fns), `Messaging/MessageFactoryRegistry.cpp` (111 fns), `Data/PointerArrayMemberIteratorImpl.cpp`, `Data/SmartDataConversions.cpp`, `Data/TemplateInstantiations.cpp`, `ThirdParty_Scaleform/GHashTemplateInstantiations.cpp`, `ThirdParty_STL/STL_unit_01/02.cpp`, `ThirdParty_FaceFX/FxArray.cpp` back to natural first-user header-inline instantiation (or per-TU placement matching GOG).
3. **Purge Stray Annotations (`183` files), Split Remaining Multi-TU Files (`265`), Re-Merge Split-TU Fragments (`169`):**
   - Use `tu_map.py` / `no_order_audit.py` rank-displacement lists (`CCCreature`, `Object`, `CCPlaceable`, `CCArea`, `OnlineFeatures`, `Cutscene`, `GUILogin`, `GUICharGen`, `ConstructMorphMergeObjectTask`, `DragonAgeGUISystem`, `SpeedTreeForest`, remaining Scaleform files) -> **crosses `10,000+` exact VAs**!
4. **Fix `140` `src_oob` Source-Order Inversions & Top 200 VC8 `c2.dll` Call-Graph Wave-OOB TUs (`5,494` fns, Top 50 = `45.2%`):**
   - Start with `ScriptCommand.cpp` (154 OOB, `#1` global jump), `CCCreature` (147), `OnlineFeatures` (97), `CCPlaceable` (83), `Object` (81), `DragonAgeGUISystem` (78), `CCArea` (75), `Cutscene` (72), `GFxEditTextCharacter` (72), `ModelHierarchyReader`, `XMLToGff4Converter`, `Input` -> **`16,000 -> 25,000+` exact VAs with zero `/ORDER`**!
5. **Drop `/ORDER` in `pure_link.py`** once exact link manifest (`.obj` + `.lib` order) produces 100% GOG address parity across `.text`, `.text$x`, `.text$yc`, `.text$yd`, `.rdata`, and `.data`.

---

## 5. Non-Negotiable Standards & Hard-Won VC8 SP1 Traps

1. **Zero stand-ins / zero linker cheats:** Real C++, real headers in `include/`, zero `/FORCE`, zero `/ALTERNATENAME`, zero COFF rewrites in `pure_link.py`, zero inline asm (except `include/dao_x87.h`), zero dummy declaration padding (even for `dev/decl-count-flaky.txt`!), zero double-`static_cast<T *>(static_cast<void *>(p))` hacks.
2. **Golden Bug Rule:** Preserve any bug that exists in original GOG `DAOrigins.exe` (verify against disassembly); ONLY fix bugs/UB introduced during decompilation.
3. **Read-only external dirs:** NEVER edit `C:\project\DAOAddressLibrary`, `C:\project\DAOLib`, or `C:\toolchains\physx281`. NEVER launch `DAOrigins.exe` from commands.
4. **Git hygiene:** NEVER use `git stash` (shared across all worktrees!). Always work in isolated git worktrees with strictly disjoint file scopes when parallelizing (user prefers up to 12 parallel agents, backfilling each slot immediately as it finishes). Format modified C++ with `"C:\Program Files\LLVM\bin\clang-format.exe" -i --style=file`.
5. **VC8 SP1 PCH Traps (already solved in `tools/pch_build.py` & `tools/daocheck.py`):**
   - **NEVER pass `/Yl-` on VC8 SP1** — `/Yl-` was added in VC9; VC8 parses it as `/Yl<sym>` with `<sym>="-"`, injecting `___@@_PchSym_...@-`!
   - **Keep `*PCH.h` clean** — `#pragma once` + ONLY `#include` lines (NO concatenated code, NO `<windows.h>`, `<d3d9.h>`, `<xmmintrin.h>`, `<math.h>`, `<NxPhysics.h>`, `<fmod*.hpp>`, `MemberFunctionMessageHandler.h`, `InputModes.h`, `LocString.h`, `SmartData/Attribute.h`, `Gff4/BlockRef.h`, or Scaleform `gfx/*.h`).
   - **VC8 `/Yu` silently discards everything above `#include "PCH/<Name>PCH.h"`** — always place `#include "PCH/<Name>PCH.h"` as the very first non-comment line and move TU-local `#define`s (`WIN32`, `NOMINMAX`, `MIN`/`MAX`, `FADE_*`, `LOCSTRING_*`, etc.) below it.
   - **Bucket A vs Bucket B (`/Z7`):** `tools/pch_build.py` automatically caches separate `<Name>PCH.pch` + `<Name>PCH.obj` per `(pch_name, flags, bucket)` and `pure_link.py` links all active `<Name>PCH.obj`s (`0 LNK2011`, `0 LNK4206`, `0 PchSym`, `+0 B` under `/OPT:REF`).
6. **VC8 `/GS` Unnamed-Temporary Idiom:** Instead of artificial 1-member `ECString` wrapper structs (which create 5-byte `jmp ~ECString` thunks and break EH ICF folding), pass an unnamed temporary `ECBase::ECString(...)` bound to `const ECBase::ECString &` — suppresses `/GS` cookies AND unwinds directly to `~ECString` (`0x004C0DB0`).
