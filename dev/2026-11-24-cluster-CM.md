# Cluster CM: CSAreaList.h and Graphics/MaterialObjectManager.h (2026-11-24)

Baseline: the 30 units reaching either header on master 3c374e431 (70 functions, 53 MATCH; every failure name-only).

## CSAreaList.h: done (commit 6b8e1c9eb)

The header is on the real ECString and ECDynArray. Gone: its fake `std::wstring`, the private `vector<T>`,
`vector<wstring>`, `vector<HeaderWideString>` and `vector<unsigned>` classes, the private `ECDynArray`, the
`wstring`/`vector` renaming #defines, the `replace(...)` macro and the four DAO_AREA_* switches.

From the exe:
- `entries` (+0xB4) is `ECDynArray<CSAreaList::Entry>`: the constructor 0x006FBE50 calls the count constructor
  0x006FBD80 (default Entry through ResRef::ResRef, then resize), the ECDynArray shape. `prcScripts` (+0xCC) is
  `ECDynArray<ECString>` (0x0040D670).
- `ECDynArray<Entry>::At` is out of line (0x005FE590, called by UpdateStep, LoadAreas, GetAreaByIndex): declared as an
  explicit specialization.
- `~CSAreaList` 0x006FBEE0 calls `vector<Entry>::resize(0)` out of line (0x006FBE10), `~vector<wstring>` 0x004072E0
  for prcScripts, then `_Tidy` (0x0046C760, folded) for entries with no exception state of its own, then
  `CResGFF::~CResGFF` 0x00A36130. So: resize and `_Tidy() throw()` declared out of line for `vector<Entry>`, and the
  entry array's destructor an inline explicit specialization.
- `CResLST` has no destructor of its own (the call goes to `CResGFF::~CResGFF`): its declaration is removed from
  CResLST.h. CResGFF's GFF readers (GetRootStruct, GetList, GetListCount, GetListElement, ReadFieldDWORD,
  ReadFieldCResRef, 0x00A361B0..0x00A37130) are declared as members there instead of being injected by a macro.

Units (master -> now):
- CSAreaList.cpp 7 -> 13 of 14. FindArea, LoadAreas, PrepareSaveStructs, CollectPRCScripts, ~CSAreaList, ReadAreas
  now MATCH. Two device notes:
  - FindArea and LoadAreas read the array's first word as a plain load (`((Entry**)&entries)[1]`): reading it
    through a member, `RawFirst()` or a member pointer gives the same instructions with other registers.
  - LoadAreas lost its `#pragma inline_depth(0)`: with the real vector its size must inline.
- CCModule::WriteToSave 8 -> MATCH (std::wstring -> ECString). Its `#define std LoadingStateStd` stays: it guards
  GameModeLoadingState.h's own fake wstring (16 includers, outside this cluster).
- GameModeLoading::IsAnyObjectLoading: MATCH as before (the party ids as ECDynArray<unsigned>, the area count as
  `entries.size()`).
- GameModeLoading::UpdateAreaListSwap: MATCH -> name-only (0 bytes differ). Its `vector`/`ECDynArray` renames around
  ECString.h and RIMTreeManager.h are gone; the object-id loop calls `vector<unsigned>::size` 0x0067D390 and the
  array's At 0x005C1770 out of line (both declared). The library names 0x005C1770 `Core::VectorAt<?>`; master matched
  only through the old private `VectorAt` member. It returns with the rename below.
- CSAreaList::CSAreaList: name-only as on master, now only on 0x006FBD80's name.
- CResLST.cpp (outside the list, reaches CResLST.h): 1/1 MATCH.

CSAreaList.h reach plus CResLST.cpp: 18 of 24 -> 23 of 25 MATCH; one name-only regression waiting on a rename.

Kept: the `CResRef` class stays in CSAreaList.h. It has no header of its own and is copied in CExoGFF.h and
QuickslotEntry.h too (JumpToObject still renames `CResRef`/`ResRef` around CSAreaList.h because of it); a real
CResRef.h is its own small cluster. CResGFF is also copied in CExoGFF.h and CResIFO.h.

## MaterialObjectManager.h: kept

Settled from the exe, not applied:
- `Graphics::MaterialObjectManager : IMemoryFootprint`, 0x54 bytes (Get's singleton, GetMemoryFootprint adds 0x54).
- +0x04: `WStringMap<Multithreading::SynchSafePointer<MaterialObject>>` (0x30 bytes). The constructor 0x004F76B0
  builds `SynchSafePointer(0)` as a by-value argument (0x00534A70) and calls 0x008100C0 (library:
  `std::_Tree<std::wstring,RefHandle>::_Tree`) on this+4: WStringMap's constructor taking the default by value. The
  destructor 0x004F7730 calls 0x00458A20 (library: `Stub::Destroy_Map_WString_0xC_Handle_0x28`), WStringMap's
  destructor. The header's `IMemoryFootprint_data` / `unk10` / `unk2C` / `unk30` are that map's tree, key string,
  and default value (target, weak).
- +0x34: `Multithreading::Mutex` (0x20 bytes), Mutex(1, 0).
- "RefHandle" in the library's names is the map's value type, SynchSafePointer<MaterialObject>.

Why kept: the header's fake `std::wstring` keeps every includer off ECString.h, so it can only move with its users,
and 7 of its 19 units belong to other forks by this cluster's rules (MaterialObjectManager.cpp, SetGraphicsDetail-
Level and StopRenderer with ResourceHandle's fork; SetNodeTreeMaterial and the three ObjectNodeEmitter files with
cluster CO). MaterialObjectManager.cpp is the one that reads the internals, so the switch has to be done with it.
Its 12 other includers' name failures (std::wstring for ECString, Graphics::vector for ECDynArray) wait on it.

## For addr-lib (not sent; for the coordinator to check and forward)
- 0x006FBD80, `std::vector<CSAreaList::Entry>::vector` -> `ECBase::ECDynArray<CSAreaList::Entry>::ECDynArray(unsigned
  int)`: default Entry (ResRef::ResRef 0x00A29E50), then resize 0x006FB160.
- 0x005C1770, `Core::VectorAt<?>` -> `ECBase::ECDynArray<?>::At` (4-byte elements): the same body as
  ECDynArray<CSAreaList::Entry>::At 0x005FE590 (null and range test, element pointer or the default) with stride 4.
- 0x008100C0 -> `WStringMap<Multithreading::SynchSafePointer<?>>::WStringMap`; 0x00458A20 -> its destructor.
