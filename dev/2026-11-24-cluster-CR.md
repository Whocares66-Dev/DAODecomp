# Cluster CR: Resources.h and VC8StringFwd.h, unit-first (2026-11-24)

Baseline: a fresh check of the 350 units reaching either header on master 5aa97428b (580 functions, 477 MATCH);
scripts in scratch/cr/ (survey.py, check.py, compare.py, causes.py, byvia.py, errsrc.py, batch*.py).

At every failing use in this reach the exe's string is `ECBase::ECString`: 85 of the reach's 103 failing functions
failed only because they named `std::wstring` members where the exe calls ECString's.

## Done, mergeable: VC8StringFwd.h deleted (commit c28c9295b)

`VC8StringFwd.h` was our own forward declaration of `std::basic_string` plus the made-up alias `VC8WideString`.
- CNetLayer.h: the four strings are `ECBase::ECString` members unconditionally (the `DAOH_HAS_std_wstring` dual
  mode, `char slot_xxx[0x1C]` in other units, is gone). `SetPlayerPassword`/`SetGameMasterPassword` take
  `const ECString&`: the exe passes the argument straight to `ECString::operator=(const ECString&)` 0x004C2AB0.
- GameModeExplore.h, MaterialBuilderTemp.h, MaterialLogicTestTemp.h, RimLoadedMessage.h, RimUnloadedMessage.h:
  ECString forward-declared; FBIAssignEclipseParameter.h didn't need it.
- RimLoaded/UnloadedMessage (GetName statics are ECString), the CNetLayer setters/getters,
  MaterialBuilderTemp/LogicTestTemp, MaterialState::Clone, RIMTreeManager and the material builders' name helpers.
- Over the header's 202-unit reach: MATCH 283 -> 290, none worse, everything compiles.
- `#define wstring VC8WideString` lines remain in five units (FillGff, PartyPickerEntry, GameModeFlyCam_Enter,
  OnlineFeatures, PRCContent): only the token is reused; they rename std's typedef around STL includes and belong to
  those units' own clean-up (FlyCam_Enter is cluster CA's).

## Work in progress, NOT mergeable: Resources.h on ECBase::ECString (commit after c28c9295b)

Resources.h now includes `ECBase/ECString.h`; its fake `std::wstring` and its private `ECString` copy are gone, and
its declarations use `ECBase::ECString`. Its guarded block of other private declarations (ResourceSource, ResMan,
Resource, CClientExoApp, AddInsManager, EclipseGame, Aliases...) stays: none of those classes has a real header yet.

Units and headers converted with it:
- headers: CVirtualMachineScript.h (rewritten: real ECString name, Resources handle, no renames), ScriptCache.h
  (rewritten: `ECDynArray<Resources> preloaded`, whose push_back 0x005ABD70 is `std::vector<Resources>`'s, declared
  as an explicit specialization; `ECString extension`), ArrivalPoint.h (areaTag/waypointTag are ECString:
  assigned through 0x004C2AB0), CResIFO.h, StringHandlePair.h, ClipEventsEntry.h, CResLST.h, NameRegistry/Node.h;
- about 60 units: Resources.cpp (all 26 functions MATCH, 7 better), ScriptCache.cpp, the CVirtualMachine
  constructors, SetPlotFlag (score 44 -> MATCH), TintFile, the PlotManager/CCPlaceable/GUI/CutscenePlayer files.

Measured over 359 units (the union of both reaches and the touched headers' includers), against the baseline:
MATCH 477 -> 470 with 34 functions better, but 27 units don't compile and 2 functions are worse. So this commit
must not be merged until the units below are converted.

Recurring fixes (apply them to the rest):
- the fake's public `size` field tested against zero is `empty()` (the exe compares the length field with
  `cmp [mem],0`; `size() != 0` compiles to mov/test);
- `std::wstring` that came from Resources.h's fake is `ECBase::ECString`, including in units that also include STL
  headers and in units whose own std block doesn't define wstring;
- `#define wstring/ECString/ECBase/std X` renames around Resources.h go (Resources.h now includes the real string);
- placement constructor calls spelled `->wstring(...)`/`->~wstring()` become `->ECString(...)`/`->~ECString()`;
- `.chars()`/`.buffer`/`.capacity` reads become `c_str()`.

## Second pass (after merging master 3e7f72e5a)

- Console::ExecuteFile 0x00844640: on the real ECDynArray<ECString> (count constructor 0x0040D670, size(),
  operator[]) and the WideStringStream class instead of its private vector/stringstream specializations: MATCH
  (baseline score 12).
- CCCreature::SoundSetData 0x006B9B30: on the real <hash_map>; the base `_Hash` constructor 0x006B0FB0 is declared
  out of line as an explicit specialization. It compiles but is worse than master (score 119): the exe builds the
  two empty comparator/allocator temporaries at one address in the argument area (`lea eax,[esp+0x1c]` twice),
  ours in two local bytes. Open; the old private std types reproduced that.
- Over the Resources.h reach (159 units against the 5aa97428b baseline): MATCH 195 -> 174 over the units that compile
  on both sides, 27 better, 3 worse (SoundSetData, IAreaLayout.cpp x2), 25 units not compiling.

## What's left (27 units), by blocker

- Dirty co-included headers that define their own std::wstring, ECString or containers (convert the header with
  its units): FrameBufferEffects.h (FrameBufferEffects.cpp, MaterialObjectManager.cpp, CCArea::CCArea),
  CSAreaList.h (CSAreaList.cpp, SwitchToArrivalArea), IAreaLayout.h (IAreaLayout.cpp: 2 functions worse,
  CutscenePlayer::Update), CSpeedTreeWind.h + ISceneInstance.h (the three ChunkManager units),
  FacialAnimationBlueprint.h, AmbientDialogEntry.h (EndEntry), ClipEventsEntry users (CacheClipEvents: its own
  std::pair), RIMTreeManager.h (ReadRimTreesFromCifs), CVirtualMachineCmdImplementer.h (RunScriptSituation,
  RunLoadedScript), TextureLoadTaskPool.h (QueueLoad: its private ECDynArray).
- Units with their own std::pair/list/vector or string classes: Console::ExecuteFile, SoundSetData,
  GraphicsStructures::LoadMorph, AnimTbi, CCModule::CCModule, LoadMesh, ClientScriptCommand_ASSERT,
  CCArea::LoadPathfindExport (an unsigned-short char_traits instantiation), GUICredits::OnShow.
- Per-function rewrites on the VM: CVirtualMachine::LoadScript (`#define ECString` rename, `.buffer` reads),
  CVirtualMachine::RunScript (declares `namespace ECBase { namespace ECString { Format } }`, which collides with the
  class; reads `pad[5]` for the size).
- CCModule::LoadModuleIFO (not in the original reach; it uses ScriptCache.h): it injected two members into the old
  fake string; they are unnamed upstream:
  - 0x004C1240: `cmp [ecx+0x18],8`; pushes this's (ptr, length), then other.compare(0, other.size, ptr, len) < 0;
    ret 4. So it returns true when `other < *this`: a member `bool operator>(const ECString&) const` (or an inverted
    `<`), name INFERRED. LoadModuleIFO calls it as `minVersion > "1.30"`.
  - 0x004C3BC0: builds a result string from the characters for which `iswalnum` is true or that equal `_`
    (EH frame, /GS); returns by value: a sanitising copy, name INFERRED (e.g. `ToIdentifier()`).
  Both belong in ECString.h; send to addr-lib after a second look.

## CR2 (second fork, 2026-11-24)

Started from the first fork's branch (c58019ef1, with master 3e7f72e5a). Measured over the whole reach of every header
CR and CR2 changed (Resources.h, ECBase/ECString.h, the VM headers, FacialAnimationBlueprint.h, ClipEventsEntry.h)
plus every changed src file: 2,892 units, 4,826 functions, against master 3e7f72e5a checked fresh in a detached
worktree: **MATCH 4,592 -> 4,596**, 43 functions better, 14 worse (below). No stand-ins added.

Done in CR2:
- `include/CVirtualMachineStack.h` (new, from structs.csv and the exe: 0x18 bytes, sp/bp/capacity/tags/values/owner,
  out-of-line members by address); CVirtualMachineScript.h uses it. CVirtualMachineCmdImplementer.h and
  CClientVirtualMachineCommands.h: the GetGameDefinedStructure(Display)Name virtuals return ECBase::ECString
  (0x0064DDD0 builds one with ECString(const char*)); CClientVirtualMachineCommands.h's private std::wstring is gone.
  ASSERT, LoadScript, StackPopCommand (were name-only) MATCH; RunLoadedScript, RunScript, RunScriptSituation,
  ~CVirtualMachine MATCH again without macro injections or stack copies. RunScript keeps the folded getter
  0x004621C0 defined in its file (`__declspec(noinline) GetDword_0x0`), as master did: its body there shapes the
  caller's registers.
- FacialAnimationBlueprint.h's StringMap is keyed by ECString; ClipEventsEntry.h declares its constructor 0x00A385B0;
  CacheClipEvents on <map>.
- On ECString (were name-only or worse, now MATCH): EndEntry (the VO bank as a temporary through a const ECString&
  helper; a named local adds /GS), DOAREATRANSITION, WorldMapPreTransition, AcceptData (master 12),
  ReadWeapontrailBlueprint (8), ReadRimTreesFromCifs (CheckedSubstring 0x004C3250), LoadMorph (12),
  GUICredits::OnShow (20), LoadPathfindExport (no #define wchar_t), LoadModuleIFO (16), ForScript_DoAreaTransition.
- AnimTbi: the real std::pair; its private map's default key is raw storage because the exe leaves it uninitialised
  (std::pair's default constructor would zero it).
- CCModule::CCModule: ECDynArray / WStringMap / LocString / <set> instead of its private std copies (24 -> 4).
- ECString.h: `operator>(const ECString&) const` 0x004C1240 and `ToIdentifier() const` 0x004C3BC0 (INFERRED names),
  in one block after operator!=.

Still worse than master (14), by cause:
- Scene-cluster overlap, left for the combined CR+CS pass as instructed: IAreaLayout.cpp (2 functions),
  CutscenePlayer::Update, the three ChunkManager units, CCArea::CCArea, FrameBufferEffects.cpp,
  MaterialObjectManager.cpp.
- CSAreaList.h (CSAreaList.cpp, SwitchToArrivalArea): its fake std::wstring/vector and private ECDynArray need a
  whole-header rewrite with its 11 includers. Tried on the real ECDynArray<Entry>/ECDynArray<ECString> (the exe's
  types: 0x0040D670 builds prcScripts) plus the GFF readers declared on CResGFF: UpdateAreaListSwap (master MATCH)
  went to 1266, SwitchToArrivalArea 358, IsAnyObjectLoading 17; reverted. Needs its own fork.
- QueueLoad: TextureLoadTaskPool.h's private vector; moving it to ECDynArray breaks the pool's three units, which
  rename `std` around it (#define std PoolStd). Needs that cluster done together.
- LoadMesh: PHYToBlueprintBuilder.h carries its own ECString copy (W2's whole-file rewrite).
- SoundSetData 0x006B9B30 (MATCH -> 119, from CR1): the exe passes the two empty hash_map comparator/allocator
  temporaries at one argument-area address; no real-header form found (not re-attempted in CR2).

Names for addr-lib (read in the exe):
- 0x004C1240 (ID 4516, unnamed): this's (pointer, length) pushed, then other.compare(0, other.size(), ptr, len)
  (0x00414170), setl, ret 4: true when other < *this. `ECBase::ECString::operator>(const ECBase::ECString&) const`.
- 0x004C3BC0 (ID 4575, unnamed): __thiscall, returns by value (EH frame, /GS): default ECString, then each character
  for which iswalnum (0x008E1B6A) is non-zero or that equals '_' (0x5F) is appended. Name INFERRED, e.g.
  `ECBase::ECString::ToIdentifier() const`.
- 0x00601BA0 (ID 11094), named std::vector<Gff4::StructReader>::vector: three zero stores, then resize(count)
  0x006014D0 with a zeroed 16-byte element: `ECBase::ECDynArray<Gff4::StructReader>::ECDynArray(unsigned int)`,
  a count constructor the 107 batch missed (CCModule::CCModule's last name).
