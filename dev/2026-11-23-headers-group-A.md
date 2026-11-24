# Shared stand-in headers, group A (2026-11-23)

Group A: 18 shared headers with a stand-in `std::wstring` and the 332 src files that include them directly; 797 units
reach them transitively. Baseline on master fe0e15d4e: 797 units, 1,079 functions, 858 MATCH (`build/grpA/base.jsonl`).

## Landed

- `include/LockerDownloadRequest.h` (481e611b2): its 12-byte stand-in string was padded with `int[4]` after each member
  to reach the real offsets; on `ECBase::ECString` (0x1C) the pads go and the layout is the exe's. Reach: 2 units, none
  worse (LockerDownloadRequest.cpp 3/3 MATCH as before; StartDownload score 20 as before).

## Why the rest did not land

Every other header was switched alone (`tools/bighdr/hdr_probe.py`, data `build/grpA/probe.jsonl`) and with its
includers' renames and stand-ins handled by script (`group_pass.py`, `fix_worse.py`, `unwrap_include.py`,
`reach_rename.py`). Each makes some unit of its reach worse, and the causes come down to three roots:

1. **StdWString.h is blocked by CTlkTable.h** (reserved for the coordinator's central fix). LocString.h, PopupData.h and
   InputModeGroup.h build on StdWString.h, and CTlkTable.h defines its own `ECBase::ECString` (and vector, ECDynArray,
   Resources, TlkFile, MessageObserver copies) on top of it. The exe settles the type: LocString's string is copied
   through 0x004C2510 and assigned through `ECString::operator=` 0x004C2AB0, so the stand-in stands for
   `ECBase::ECString`. Measured with CTlkTable.h's ECString line removed and `std::wstring -> ECBase::ECString` across the
   454 files reaching StdWString.h (`tools/bighdr/stdwstring_switch.py`): 452 units, **69 worse, 29 better, +13 MATCH
   net**. That is the first thing to do after the CTlkTable.h fix; the remaining 69 by cause: 16 compile but are worse,
   9 C3867 (stand-in `size` field vs `size()`), 8 C2039 (files injecting `TlkECString` etc.), the rest single cases.
   Every group-A header whose reach includes LocString/PopupData users (LockerUploadRequest.h via UploadCharacterInfo,
   GameModeLoadingState.h via FailLoad, ...) waits for it.
2. **Resources.h (151 units) is a tangle.** Its stand-in block defines ResourceIndex, ResourceWrapper, ECResMan::
   ResourceSource/ResMan, Resource, Stub, ECBase::ECString, Multithreading, CClientExoApp, AddInsManager, EclipseGame,
   ECFileAccess::Aliases behind a `DAO_ADOPT_AREA_LOAD_TYPES` switch. Its strings are ECStrings (Resources::GetName
   0x004D57D0 builds through 0x004C0D90 and assigns through 0x004C2AB0). On ECString, with `std::wstring -> ECString`
   across its reach and the per-file scripts: 151 units, 43 worse, 22 better. The 43 need other stand-in headers to move
   with it (ScriptCache.h, CVirtualMachineScript.h, CResIFO.h, RIMTreeManager.h, MaterialObjectManager.h,
   SceneContainers.h, FrameBufferEffects.h, SynchSafePointerListBase.h) and hand rewrites of files with their own
   `pair`/`allocator`/`vector` blocks. ScriptCache.h and CVirtualMachineScript.h cannot move before it.
3. **Isolation hacks in the includers** that only a rewrite removes: headers included inside a namespace
   (`namespace MaterialDeclarations { #include "Graphics/MaterialStateOverride.h" }`), `#define std XStd` around an
   include, and member injection through macros (`#define replace(...)` adding members to `basic_string` in
   CSAreaList.h, `#define unkB0 ...` adding members to CResLST, `#define pad0 ...` in UploadCharacterInfo). Each such
   file is a hand rewrite of its function on the real headers.

All 17 headers switched at once (no StdWString): 797 units, 134 worse after the per-file scripts (10 of them reaching
LocString/StdWString), MATCH 858 -> 714 before hand work.

Per-header probe (switched alone, before fixes): MaterialObjectBuilderXML2 2 units/2 worse; ScriptCache 4/3;
CClientVirtualMachineCommands 5/5; LockerUploadRequest 7/4; CSAreaList 11/10; RIMTreeManager 12/8;
MaterialStateOverride 12/5; CVirtualMachineScript 12/12; GameModeLoadingState 16/5; MaterialObjectManager 19/13;
XML_Document_Node 35/35; ECFileAccess/FileAccess 38/18; Command 72/17; Resources 151/80. CResIFO.h and
CVirtualMachineCmdImplementer.h only forward-declare the stand-in.

Hand results worth keeping once the blockers move (not committed, measured):
- LockerUploadRequest.h on ECString (no pads, as above): LockerUploadRequest.cpp 4/4 MATCH (was 3/4) after removing its
  `struct ECMemory {}` stand-in; UPLOADSCREENSHOT 0x0066C580 MATCH (was score 8) with `ECBase::ECString` locals and no
  `#pragma strict_gs_check`. Blocked by UploadCharacterInfo/UploadSelectedScreenshots (PopupData -> StdWString).
- GameModeLoadingState.h on ECString with the `#define std LoadingStateStd` wraps removed: GameModeLoading 0x006C57C0
  MATCH, AcceptData 0x006C6D90 MATCH (was 0/1), SwitchToArrivalArea and CCModule::WriteToSave 0/1 -> 1/1. Blocked by
  FailLoad (PopupData -> StdWString) and 0x006C6330 (Resources.h's ECString copy).

## Tools (tools/bighdr/)

group_units (a header group's transitive reach), group_inventory, group_pass, group_switch, hdr_probe, probe_show,
hdr_check (measure a reach against the baseline), group_causes, fix_worse, blocked_by, reach_rename,
stdwstring_switch, drop_renames, unwrap_include, calls (an exe function's calls with library names), base_show.
