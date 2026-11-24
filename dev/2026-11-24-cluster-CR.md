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
