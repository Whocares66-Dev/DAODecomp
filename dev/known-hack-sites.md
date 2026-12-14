# Known hack sites and why they stay

Each entry is a site where a hack (forced inlining, noinline, barrier, pragma) is still needed for the object to
match. The comparison is per function: status, size, first differing instruction. Do not retry these blindly.

## Per-unit inlining behaviour (inline_depth, noinline instantiations)

Where the exe calls a small std::vector / std::list / ECDynArray member that our compile expands, the source carries
`__pragma(inline_depth(0))` or an explicit `__declspec(noinline)` instantiation. These are not a per-unit or
per-region setting of the original (measured 2026-12-14; dev/compiler_tips.md, "Calls to template members:
candidacy, size class and site weight"). Each one stands for one of two things, and goes when that is written:
- an engine member defined below its class without `inline`, which /Ob1 never expands and whose body the linker
  folded with the standard member it forwards to: `ECDynArray::Resize(n)`, `IsEmpty`, `GetSize`/`GetCount`,
  `~ECDynArray`, `ECList::Clear`, the list's size, append and prepend, and the list cursor's constructor
  (0x005389F0). The list's append, prepend and cursor have no member in `ECBase/ECList.h` yet: with a cursor class
  whose constructor is defined below it and forwarding `push_back`/`push_front` members defined below the class,
  CCObjectCommandQueue.cpp, ClientAIMaster.cpp, Object.cpp, CCCreature.cpp and GUIPaperdollScene.cpp match without
  their list instantiations (14 lines), and `ECList<T>::Insert` 0x00649DB0 is byte-identical. It needs the address
  library to record the engine names beside the folded `std::list<?>::push_back` / `push_front` names first, and
  the new declarations move the declaration count (FloatyLayer::Update 0x0063E5B0 flips, the tie described under
  the `Resize` note below);
- a call site whose weight differs from the original's because the loop or the branches around it are written
  differently: a `for` loop weighs its body, and everything after it, four times; a `while`/`do` body eight times;
  each `if` (each `&&` operand), `else if` step or early return halves it. `vector::push_back` of a 4-byte element needs weight 4,
  one level of `_Tree::_Erase` weight 2, `list::push_back` 1/4, `operator[]` 1/8, `size()` 1/16.

An out-of-line one-argument `resize` on an `ECDynArray` is not one of these: it is `ECDynArray<T>::Resize`, which the
header defines out of the class without `inline`, so /Ob1 never expands it. Its body is the vector's `resize(n)`
forwarding to `resize(n, T())`. 0x0063D330 is the folded copy for pointer and `unsigned int` arrays. 0x005AE960 is a
second folded copy, called for the `int` and `Graphics::IBaseObject *` arrays in CRoom. Each
`ChunkPool<T>::Grow` calls `records.Resize(used + n)`. AlertPool, ScriptCommand, ScriptVariableNames, PhysicsScene and
the other pool users no longer need `noinline` instantiations. FloatyLayer.cpp keeps its six for now:
`items.Resize(first + count)` in `FloatyPool<T>::Grow` matches all six Grows (0x0063D340..). Removing the six
instantiations, however, flips `FloatyLayer::Update` 0x0063E5B0 through a declaration-count tie. Two stack loads swap
at +0x190. `tools/declcount_probe.py` shows that Update matches at k = 1 3 5 7-12 15-16 18-61 extra declarations
there, but not at 0. The same
applies to MeleeRings::At, CRoom's room lists and scene objects, and the selected party members. It also covers
GroupHostility, PartyTactics::ResizeEntries, the projectile and wield node lists, PhysicsActor's trigger shapes,
ExpatParser's builder stack, and PHYToBlueprintBuilder::EndNode.
The remaining `noinline ... resize(size_type)` instantiations whose element type has its own forwarder are
annotated in their units under the name `std::vector<T>::resize(unsigned int)` (D3DStateCache 0x0086E8E0,
LightState 0x0046C420, ShaderConstantTable 0x0087B420, D3DPixelShader 0x008727A0, CScriptEvent 0x0069CC70,
Equipment 0x00798C30, AnimWeightRequests 0x007F4CC0, GuiMovie 0x00519A20, ObjectNodeCloth 0x00564E90, OnlineFeatures
0x00484280 / 0x00485770, CClientOptions 0x005E7D80, PartyTactics' preset list 0x007B10F0). The same
`ECDynArray::Resize` most likely explains them too, since CClientOptions 0x005E35C0 is already named
`ECDynArray<...>::Resize`. Switching their callers needs the address-library name changed first.
The `unsigned int` and `int` arrays now call `Resize` in every unit that held an `extern template` or a
`noinline` for their one-argument `resize`. Two exceptions remain. The `float` arrays (CDataArrays, the shared map
creature positions in DragonAgeGUISystem, SpeedTreeForest) keep theirs because their forwarder 0x00534B10 is named
`std::vector<float>::resize`. GraphicsStructures.cpp keeps its extern because `BuildPrimitiveBlueprint` 0x00557590
(dev/decl-count-flaky.txt) flips when it is removed.

Functions that stay out of line (exe evidence: a `call` to the member where default inlining would expand it):
- CVirtualMachine.cpp uses `GrowArrayForElement` for the six typed writes in
  `CVirtualMachineStack::WriteArrayElement` (0x00A2EC20). All six call `size()` at 0x0067D390
  and use the single-argument `resize` when growing. Without the inline-depth limit VC8 calls the
  two-argument overload. The switch itself matches directly in `WriteArrayElement`.
- CProjectileManager.cpp uses `extern template` for `std::list<unsigned int>::size` from CCObject.cpp.
  The call at 0x00679D61 goes to 0x007B51E0.
- InputMapper.cpp emits the `noinline` instantiations of `std::list<unsigned int>::push_back` and
  `std::pair<std::list<unsigned int>::iterator, bool>::pair`. InputBinding.cpp declares them with
  `extern template`. The calls at 0x00892265 and 0x008922FC go to 0x00698C30. The cursor constructor
  call at 0x0089237E goes to 0x005389F0.
- InputBinding.cpp InputBinding::FirstKey / SecondKey (0x008910E0 / 0x008910F0): the exe calls them from every
  caller, also at weight 1 (IntValue, FloatValue), so they are not inline candidates. Defined as plain members (no
  `inline`) every caller matches except `Input::AxisPair` 0x00892670 (276 bytes against 278): with the body seen it
  keeps `&axisKey` in edx across the FirstKey call, the exe reloads it (`lea eax,[esp+0x20]`), so AxisPair's
  translation unit did not see the bodies.
- Console.cpp `std::vector<ECString>::empty()` noinline instantiation (Update calls it out of line).
- src/GUI: GuiMovie.cpp (`vector<GFxValue>::resize` for `ProcessAddTokenObserverBatch` 0x0051A8B0),
  GUIPaperdoll.cpp (`vector<TattooEntry>::resize`,
  `BuildTattooList` 0x00804390), GUIPaperdollScene.cpp (`pair<list<DirectoryEntry>::iterator,bool>` for
  `HandleMessage` 0x007BB090; the three `HeadPreset` vector destructors for `~HeadPreset` 0x007BC080),
  GUIScreenshots.cpp (the same pair, `RefreshData` 0x00721C30), ScaleformManager.cpp (the set-insert pair for seven
  functions from `SetRunning` 0x005118C0, the string-list pair for
  `LoadAtlasDescriptors` 0x00515A70) and ScaleformRenderer.cpp (`PoolCharString::assign` for `LoadShaders` 0x00A21860).
- `Map::DeleteValues` (0x007F93A0, 0x00519230, 0x00A5E250, 0x00A5E2F0, 0x00686FE0) is a `while` loop over the
  tree followed by `entries.clear()`. Written as a `for` loop, the `clear()` after it has weight 4 and VC8 expands
  one level of `_Tree::_Erase` into the function (174 bytes against 143), which the twelve `noinline`
  `_Erase` instantiations of AnimBase.cpp, Console.cpp, SlotItemLocation.cpp, FilteredGroupedItemView.cpp,
  GuiMovie.cpp, MaterialObjectInstance.cpp and CCArea.cpp undid; they are gone, and so is AreaGridMap.cpp's
  (`AreaGridMap::Clear` 0x00A48600 is the same `while` loop). So are CreatureAbilities.cpp's and GUISystem.cpp's
  (`DeletingMap::DeleteAll` 0x0062B530, include/DeletingMap.h), CrustHookMap.cpp's (`Map::ClearMapOfOwnedVectors`
  0x005BDF30) and ScaleformManager.cpp's `MovieTree::_Erase` (`DefaultSet::DeleteAll` 0x00512000,
  include/DefaultSetOps.h): each is the same `while` loop. CreatureAbilities::DeleteAndClearMap 0x0062B020 is one
  too. GdaStore::DeleteIndexedTables 0x004DF940
  needed no `__forceinline` `clear`/`_Erase`: its `clear()` after the `for` loop weighs 4 and expands the level.
- CCCreature::UpdateAbilityEffectStatus 0x006BCF50 is a plain `for (i = 0; i < size; ++i)` loop: its `push_back`
  under one `if` then has weight 2 and is called, as in the exe. The `for (;;)` with a `break` it was written as
  weighs 8, expanded the call, and needed the unit's `noinline` `vector<unsigned int>::push_back`, now gone.

## Helpers that must stay `__forceinline` (a by-value argument temporary is visible in the exe)

- Pool.cpp CanGrowPool / GrowInPlacePool, `ECPrivate::Pool::Reallocate` 0x004BA9D0 (715 bytes). As members marked
  plain `inline` they stay out of line (501 bytes). With both bodies written into Reallocate the function is
  686-690 bytes: the exe stores the by-value parameter copy (`mov eax,[esp+0x18]; test eax,eax; mov [esp+0x18],eax`
  at +0xE2), which only an inlined call with arguments produces.
- Console.cpp TrimCommand, `Console::ExpandNestedCommands` 0x00841660 (1207 bytes). The two uses written out in place
  give 1191 bytes.
- `GroupedInputs::GroupedInputs` (0x00894140, 835 bytes) in GroupedInputMappings.cpp passes temporary
  strings to `RegisterNamedMember` in SmartData/Attribute.h by `const ECBase::ECString &`. Writing the
  five blocks in place gives 865 bytes and adds a /GS cookie.
- Pool.cpp / StringPool.cpp GetBlockFlags / SetBlockFlags: hand-inlined `block->flags |= 2` changes
  `Pool::DebugReport` 0x004BA270 (cases 6/7: the exe loads the flags into a register and stores it back after
  `or`, 3 bytes longer than `or byte ptr`) and `StringPool::DebugReport` 0x004BB100. They are plain `inline` now.
- GUIPaperdollScene.cpp: GetPropTotal, WriteAbilityList, WriteHeroicStats and WriteHeroStats stay out of line as plain
  `inline` (`WriteHeroStatsXml` 0x007B8ED0 shrinks from 6425 bytes to 120-6377). WriteHeroStats written into its only
  caller (also inside an extra block) swaps the stack slots of `filePath` and a string temporary (13 bytes differ).
  The CameraWorkspace accessors (`UpdateCamera` 0x007B38A0) and ReadUniqueValues (`ReadCharFile` 0x007BA7F0) also
  change their callers as plain `inline`.

## Volatile and barrier sites

- PlayerSteering.cpp PlayerSteering::Update 0x00764150: `_ReadWriteBarrier()` after the ApplySteering path.
  Without it the three identical tails (`mov byte ptr [esi+0x25],0; pop esi; ret 4`) are merged and every jump target
  moves by 0x11. The exe keeps three separate tails (+0x62, +0x73 and the shared fall-through target).
- Cutscene.cpp ActionPlayAnimation::ApplyGadStep 0x007D92E0: the rotation-key address is built from two volatile
  loads (`gadRotation.data`, `gadRotation.offset`); `ListPointer::EntriesAt` there changes the register scheduling.
- GUIPaperdoll.cpp GUIPaperdoll::LoadHeadPresetFile 0x00809F50: one `_ReadWriteBarrier()` before each of the two
  string-list loops. The exe loop reloads `data`/`offset` at its top (0x00809FE0, `cmp ebx,[edx+eax]`). Without the
  barriers 687 / 2735 bytes differ; a loop condition of `ReadCount(data, offset)`, `ListPointer::Count()` or
  `*HeaderAt(data, offset)` gives 3049 bytes against 3033.
- PortraitRenderer.cpp PortraitRenderer::Setup 0x007F3E20: `_ReadWriteBarrier()` before `s_counter++`. The exe loads
  `s_namePrefix` (0x007F3F14) after the `scene` store at 0x007F3F0C; without the barrier the load of the local static
  moves above the store (13 bytes differ). Folding the counter into the expression (`+ s_counter++` with an
  `unsigned long` counter) keeps the counter load in place but not the prefix load.
- EclipseGame_Main.cpp EclipseGame::FrameStep 0x004025C0: `static volatile float s_smoothedFps`. The exe copies the
  static to a stack slot (`fld [0xC1D098]; fstp [esp+0xc]`) before computing `1 / frameDeltaSeconds` and reads the
  copy back; plain source uses the static directly (186 bytes against 194). An inline smoothing helper taking the
  static by value (any parameter order) or by `const float &` spills the `1 / delta` argument instead (20 bytes).
- CameraRig.cpp CameraRig::ReleasePullIn 0x006C35A0: `static volatile float s_releaseRateMode2Scale`. Without it
  the rate stays on the x87 stack (`fst; fmul [scale]` instead of `fstp; fld [scale]; fmul [esp+8]`) and the
  ClearPullIn tail is merged differently (384 bytes against 365); `*=`, a conditional expression and reusing the
  `nextPullIn` slot do not help.
- PooledList.h `volatile int count`: without it PushFront/PushBack (0x00A38430 / 0x00A38470) hoist `count++` above the
  `tail`/`head` test; the exe increments on both paths after it.
- Quaternion.cpp Quaternion::Conjugate 0x004CBCB0 `Quaternion *__restrict out`: without it the first `fld [ecx]` is
  scheduled before `mov eax,[esp+4]` (6 bytes); a temporary `Quaternion(-x, -y, -z, w)` (71 bytes), a named local and
  a `const` member do not help.

## Forced inlining measured in Core, App, Input, Camera, Video (each removal changes the function named)

- ECString.h `GetLength`: OnlineFeatures.cpp compiles UnlockAchievementByIndex 0x0047DAC0 under
  `#pragma inline_depth(0)`, where only `__forceinline` still inlines it (407 bytes against 402 as plain inline).
- CameraControllerBase.cpp ReadCreatureHeight: plain inline or written into UpdateTargetHeight 0x007EEA70, 14 bytes.
- CClientOptions.cpp RegisterOption / FindOptionPair / FindOptionPairAt: plain inline changes the constructor and
  ApplyChangedOptions 0x005E1370; RegisterOption written as a macro changes the constructor too.
- Quaternion.cpp RotateXYZ: plain inline leaves it out of line in all three RotateVector instances and RotateVector4.
- GeometryQueries.cpp: `LengthSquared` is a plain inline helper for ProjectOnLine; NearestPointOnSegment 0x004EED50
  needs the sum written in place (the plain inline call there gives 346 bytes against 376).

## Removed this way (for reference)

RawInputWin32's current and previous cursor positions each use a default-constructed
`std::pair<int, int>` at +0x04 and +0x0C. The constructor (0x0087F890) now stores the vftable
and both coordinate pairs before preparing the pending event. ReadMouse (0x0087FF40) and
PlatformWin32::HoldCursor (0x00414630) read the coordinates directly. This removed five
volatile qualifiers and ten casts.

SendChildren (two loops written in place in ScriptDebugger::SendVariable), StoreMessage (AddMessage uses the real
ECDynArray members), DispatchMapped (written into InputMapper::Dispatch), the two folded RawInputWin32 getters
(out-of-line members), and about 85 `__forceinline` helpers replaced by plain `inline`.

## ClientScriptCommand::GETLOCALSTRING (0x006D6210)

The exe keeps the float result and the script variable key at the same stack address:

- `FLDZ; FSTP [ESP+0x14]` at 0x006D624B initialises the float result.
- Every branch passes `LEA ECX,[ESP+0x14]` as `&key` (0x006D634F, 0x006D63C4, 0x006D643D) and the float branch stores
  the result back with `FSTP [ESP+0x14]` (0x006D63D0): the key (8 bytes, +0x14..+0x1B) and the float share one slot.
- The object id is at +0x1C (`LEA EAX,[ESP+0x1C]` at 0x006D6270), the frame is 0x64.

Separate block-local `ScriptVariableKey key(...)` objects give a 0x68 frame (the keys do not share the float's slot), and a
placement new adds a null-check temporary (also 0x68). The source therefore keeps one `locals` struct
`{ union { float fval; int keyStorage[2]; }; int objectId; }` and builds the key in `keyStorage` with the explicit constructor
call `key.ScriptVariableKey::ScriptVariableKey(table, &name, 1)` (3 sites; the same in-place construction the exe does).

## ISceneInstance::UpdateSky (0x00538FA0)

`sky[5..8] = atmosphere->v120..v150` is a 64-byte struct copy. Assigning `Math::Matrix4x4f` instead compiles 8 bytes longer;
no ordinary 64-byte engine type copies the same way, so the local `SkyMatrix { int data[16]; }` stays.

Each entry: where, why it is needed, what removes it.

## SelectionBox::CreateGraphics 0x00555000: LiteralWString storage
- Site: src/Rendering/SelectionBox.cpp, `LiteralWString` (an `unsigned storage[7]` holding a placement-built ECString) and the `(ECBase::ECString *)name.storage` cast in CreateGraphics.
- Why: with a real `ECBase::ECString` local the function gets a /GS security cookie (428 bytes against the original 424; the cookie load/xor/store lines are the whole difference, plus the shifted frame). A placement-new variant with a pointer local is 430 bytes. The original builds an ECString on the stack with no cookie, and the reason is not found.
- Removed by: finding why the original frame has no cookie around an ECString local (check how other original functions with ECString locals are protected), then using a plain `ECBase::ECString name(L"ScreenSpace")`.

## Vector3::CopyXYZ(const void *)
- Callers (about 50) pass Vector3, Vector3f, Vector4f, float arrays and record fields; one float-triple type needs those types unified first.
## Kept in src/Conversation and src/Save

Each site below was tried on its own: the barrier/volatile/noinline token was removed in a copy of the file and the
per-function daocheck result (match, score, size, original size, byte diffs) compared with the unmodified file.
A site is listed when removing it changes at least one function. Sites whose removal changed nothing were removed
(tools: a per-site try script; removal verified per function again after applying).

| file | kind | site (text) |
|---|---|---|
| src/Save/SaveLoadProxy.cpp | noinline | `template __declspec(noinline) std::pair<std::list<ECFileAccess::DirectoryEntry>::iterator, bool>::pair();` |
| src/Conversation/Cutscene.cpp | barrier | `_ReadWriteBarrier();` |
| src/Conversation/Cutscene.cpp | barrier | `_ReadWriteBarrier();` |
| src/Conversation/Cutscene.cpp | barrier | `_ReadWriteBarrier();` |
| src/Conversation/Cutscene.cpp | barrier | `_ReadWriteBarrier();` |
| src/Conversation/Cutscene.cpp | barrier | `_ReadWriteBarrier();` |
| src/Conversation/Cutscene.cpp | barrier | `_ReadWriteBarrier();` |
| src/Conversation/Cutscene.cpp | barrier | `_ReadWriteBarrier();` |
| src/Conversation/Cutscene.cpp | barrier | `_ReadWriteBarrier();` |
| src/Conversation/Cutscene.cpp | barrier | `_ReadBarrier();` |
| src/Conversation/Cutscene.cpp | barrier | `_ReadBarrier();` |
| src/Conversation/Cutscene.cpp | barrier | `_ReadBarrier();` |
| src/Conversation/Cutscene.cpp | barrier | `_ReadWriteBarrier();` |
| src/Conversation/Cutscene.cpp | barrier | `_WriteBarrier();` |
| src/Conversation/Cutscene.cpp | barrier | `_ReadBarrier();` |
| src/Conversation/Cutscene.cpp | barrier | `_ReadWriteBarrier();` |
| src/Conversation/Cutscene.cpp | barrier | `_ReadWriteBarrier();` |
| src/Conversation/Cutscene.cpp | volatile | `static __forceinline float RoundFloat(volatile float x)` |
| src/Conversation/Cutscene.cpp | volatile | `return &((EC::Cutscene::Actor::ClipRecord *volatile &)arr.RawFirstRef())[i];` |
| src/Conversation/Cutscene.cpp | volatile | `__forceinline double TimeValue(const volatile float &x)` |
| src/Conversation/Cutscene.cpp | volatile | `((Graphics::IBaseObject *volatile &)model)->SetOrientation(&quaternion);` |
| src/Conversation/Cutscene.cpp | volatile | `volatile float &fraction = scalar.value;` |
| src/Conversation/Cutscene.cpp | volatile | `void EC::Cutscene::Actor::RemoveAnimationsNotCovering(volatile float time)` |
| src/Conversation/Cutscene.cpp | volatile | `*(volatile float *)&zero.x = 0.0f;` |
| src/Conversation/Cutscene.cpp | volatile | `*(volatile float *)&clipTravelOrientation.w = pf[3];` |
| src/Conversation/Cutscene.cpp | volatile | `int tgt = *(volatile int *)&crustTarget;` |
| src/Conversation/Cutscene.cpp | volatile | `*(volatile unsigned int *)&gadRotationListOffset + 4,` |
| src/Conversation/Cutscene.cpp | volatile | `float z = Gff4::ReadFloat((void *volatile &)gadPositionData, gadPositionListOffset + 4 + (positionStart + 2) *` |
| src/Conversation/Cutscene.cpp | volatile | `rotation.x = Gff4::ReadFloat((void *volatile &)gadRotationData, gadRotationListOffset + 4 + rotationStart * 4)` |
| src/Conversation/Cutscene.cpp | volatile | `unsigned offset = *(volatile unsigned *)(entry + 4);` |
| src/Conversation/Cutscene.cpp | noinline | `template __declspec(noinline) void std::list<EC::Cutscene::Actor *>::push_back(EC::Cutscene::Actor *const &);` |
| src/Conversation/Cutscene.cpp | noinline | `template __declspec(noinline) void std::list<void *>::push_back(void *const &);` |
| src/Conversation/CConversation.cpp | forceinline | `static __forceinline bool SkipLine(const Gff4::ImageView &image, unsigned line)` |
| src/Conversation/Cutscene.cpp | noinline | `template __declspec(noinline) void std::list<EC::Cutscene::Actor *>::push_back(EC::Cutscene::Actor *const &);` |
| src/Conversation/Cutscene.cpp | volatile | `static inline float RoundFloat(volatile float x)` |
| src/Conversation/Cutscene.cpp | volatile | `inline double TimeValue(const volatile float &x)` |
| src/Conversation/Cutscene.cpp | barrier | `_ReadBarrier();` (ActionJumpToPlace::Update) |
| src/Conversation/Cutscene.cpp | barrier | `_ReadBarrier();` (ActionJumpToCamera::ApplyLookAtPitch) |
| src/Conversation/Cutscene.cpp | barrier | `_WriteBarrier();` (CutscenePlayer::ApplyHenchmanActions) |
| src/Conversation/Cutscene.cpp | barrier, forceinline | `_ReadBarrier();` in `static __forceinline void InitStageCamera` (ActionJumpToCamera::Update) |
| src/Save/SaveGame.cpp | volatile | `static __forceinline unsigned int GetFieldOffset(const volatile Gff4::Field *field)` |
| src/Save/SaveGame.cpp | volatile | `AddOffset(*(volatile int *)&blockOffset, GetFieldOffset(static_cast<volatile Gff4::Field *>(f))),` |
| src/Save/SaveGame.cpp | noinline | `template __declspec(noinline) std::pair<std::list<ECFileAccess::DirectoryEntry>::iterator, bool>::pair();` |
| src/Save/SaveGame.cpp | noinline | `template __declspec(noinline) void std::list<ECFileAccess::DirectoryEntry>::clear();` |
| src/Save/SaveLoadProxy.cpp | barrier | `_ReadWriteBarrier();` |
| src/Save/SaveLoadProxy.cpp | barrier | `_ReadWriteBarrier();` |
| src/Save/SaveLoadProxy.cpp | barrier | `_ReadWriteBarrier();` |
| src/Save/SaveLoadProxy.cpp | volatile | `void SaveLoadProxy::ReadMetaClass(Gff4::StructReader reader, void *destLocString, unsigned int *volatile outCl` |
| src/Save/SaveLoadProxy.cpp | volatile | `int kind = saves.At(0, static_cast<SaveFileInfo **const volatile &>(saves.storage.first))->saveType.Get();` |
| src/Save/SaveLoadProxy.cpp | volatile | `volatile bool done = false;` |
| src/Save/SaveLoadProxy.cpp | noinline | `template __declspec(noinline) void std::list<ECFileAccess::DirectoryEntry>::clear();` |
| src/Save/SaveLoadProxy.cpp | noinline | `inline __declspec(noinline) std::pair<std::list<ECFileAccess::DirectoryEntry>::iterator, bool>::pair()` |
| src/Save/SaveLoadProxy.cpp | noinline | `inline __declspec(noinline) ECFileAccess::DirectoryEntry *ECBase::ECList<ECFileAccess::DirectoryEntry>::front(` |
| src/Save/SaveLoadProxy.cpp | noinline | `template __declspec(noinline) std::vector<SaveLoadProxy::SaveEntry>::~vector();` |
| src/Save/SaveLoadProxy.cpp | noinline | `template <> inline __declspec(noinline) bool DefaultSet<int>::Contains(const int *key)` |
| src/Save/SaveLoadProxy.cpp | noinline | `template <> inline __declspec(noinline) void DefaultSet<int>::Insert(const int *value)` |

Measured for the Conversation rows (each site removed alone, the rest of the file unchanged):
- Participant ECDynArray(count) 0x007F17F0: the generic ECDynArray(count) uses the two-argument resize; without the
  specialization 0x007F17F0 and vector::resize 0x007F16B0 change. A plain explicit specialization (not inline, so
  never expanded) matches; the `inline __declspec(noinline)` it had is gone.
- SkipLine: as plain `inline` it stays out of line and OfferReplies 0x007F1A40 is 933 bytes against 1100;
  ConversationFile::IsLineSkip is a call in the exe, so it is not that member.
- Cutscene list instantiation: without it CollectDependencies 0x007D7180 / 0x007D7210 expand the `push_back` the exe
  calls (the list's append, see the top of this file). ActionShake::ActionShake 0x007DA990, LoadCurves 0x007D90A0 and
  CutscenePlayer::Load 0x007E1910 call `ECDynArray::Resize` (0x0063D330) and need no instantiation.
- RoundFloat, RealignOrientation 0x007D0850: the exe rounds |dot| to float twice through one slot
  (`fstp [s]; fld [s]; fstp [s]; fld [s]`) before keeping it as a double. `fabs(d)`, `fabsf(d)`, casts, a float
  local, `cos(half)` with a float `absd`, and inline Abs helpers returning `(float)fabs((double)x)` or `fabs(x)` all
  give one rounding (349 or 351 bytes against 357).
- Cutscene noinline instantiations: without them CollectDependencies 0x007D7180 / 0x007D7210 (push_back),
  ActionShake::ActionShake 0x007DA990 (NoiseVector::resize), LoadCurves 0x007D90A0 and CutscenePlayer::Load
  0x007E1910 (CurveVector::resize) inline the members the exe calls.
- TimeValue, ActionMoveSpline::Update 0x007D32F0: the exe loads `tLocal` before `start` (`fld [ebp+0xc]; fadd
  [esi+4]`); `tLocal + start`, a `const float &` alias and a non-volatile TimeValue give the other x87 operand order
  (12 bytes).
- ApplyLookAtPitch 0x007DE220: without the barrier `actor` is reloaded before `stagePosition` is loaded (10 bytes).
- ApplyHenchmanActions 0x007DF120: without the barrier the entry offset is loaded before the image pair (15 bytes);
  GenericRef filled member by member in four orders, an aggregate initializer and an entry reference: 23 to 244.
- InitStageCamera / ActionJumpToCamera::Update 0x007DF2F0: the exe keeps `actor` in edx and reloads `player` from
  it in the default-camera branch. Without the barrier, or written in place with `stage.IsValid()`, the player
  load is shared (421 bytes against 427); as plain `inline` the helper is not inlined (63 bytes).

## Stand-ins in src/Game/CCPlaceable.cpp (attempted replacements, all negative)

All measured with daocheck on CCPlaceable.cpp; every variant was reverted.

| Stand-in | Real code wanted | Variants tried and result |
| --- | --- | --- |
| `SaveTemplate : Gff4::Template` (adapter around AddField) in BuildSaveTemplate 0x00751c30 | plain `Gff4::Template` with `local.AddField(id, Gff4::FieldType(n))` | The exe calls Template::AddField out of line (0x004860F0, `ret 8`), building the by-value FieldType in place (`push ecx; mov eax,esp; mov [eax],n`) with NO `mov [esp+0x3c],esp`. Variants: AddField moved out of line (defined in OnlineFeatures.cpp under the 0x004860F0 annotation) with the head's FieldType (user copy ctor): 670 bytes vs 614, extra esp store before every call. Same with a `throw()` copy ctor, and with a ctor body assignment: 670. FieldType without a copy ctor (trivial copy): esp store gone, but the temp is no longer built in place (`mov eax,5; push eax`), score 286 / 282 bytes differ. Missing piece: a by-value 4-byte class built in place, with no destructor and no EH bookkeeping. |
| `TemplateText` (ECString wrapper built from `const char *`, converts to `const ECString &`) in LoadTemplate | the original's temporary class | A plain ECString temporary: LoadTemplate 343 vs 347 bytes. The exe emits `lea edx,[esp+0x1c]; push edx` before operator=, so the temporary is a class that converts to `const ECString &`. No such real class exists; the only `operator const ECBase::ECString &` in include/ is the `__forceinline` wrapper in MovementAnimController.h:226 (itself a stand-in). |
| `PositionReference` (holds `const Vector4f &`) for CheckReach/InMeleeReach 0x0074d0a0 | by-value position parameter | `Math::Vector4f` by value: C2719 (aligned type as formal parameter). `const Vector4f &` parameters: InMeleeReach load order changes. `Math::VectorUA4f` by value (copy-constructed from the Vector4f): compiles but InMeleeReach is 298 bytes vs 268 and needs reinterpret_casts back to Vector4f. |

## Scaleform: out-of-line instantiations and ProcessLoadVars

Each was tried by removing the construct and comparing per function with daocheck.

- GASMouse.cpp `noinline` `GASEnvironment::Push<Double>` / `Push<int>`: `GASMouseCtorFunction::NotifyListeners`
  0x009C0300 calls every Push out of line (0x00936F50, 0x00936EC0, 0x00936F80, 0x00936EF0). A plain explicit
  instantiation inlines the double and int pushes (1051 bytes against 919); the GASString and NULLTYPE pushes stay
  out of line on their own. `GAS_InvokeParsed` 0x009376C0 in GFxAction.cpp inlines the
  first three pushes and call the rest, so Push itself is inline and the difference is the caller's inline budget.
- Removed: the seven `noinline` `garray_base<T>::insert` instantiations (DisplayList, StyledText x2, TextDocView,
  TextField x2, TextHighlighter, TextLineBuffer). `insert` is a plain member of `garray_base` and `GFxButtonRecord`
  has the implicit copy constructor (the forced one made `insert<GFxButtonRecord>` too large to expand at any
  weight). That `insert` expands from weight 2 and is called at 1. `GFxButtonCharacterDef::Read` 0x0096FAC0 finds the
  insertion point with `for (i = 0; i < size(); i++) if (layer > r.layer) break;`: the `for` keeps its weight for
  the `insert` after it, so both inserts expand as in the exe; the `while (i < size() && ...)` form left the second
  one called.
- GFxFontCompactor.cpp `noinline` `GPodBVector<UByte, 12>::push_back`: without it
  `GFxPathDataEncoder::WriteLine` 0x009D8F50 inlines the pushes (827 bytes against 649).
- Removed: GFxFontCompactor.cpp `noinline` `GPodBVector<UByte, 12>::push_back`. The encoder calls `add` everywhere
  (0x009D8820 is `add`); it expands from weight 1/4 and is called at 1/8. `WriteLine` 0x009D8F50 tests each range
  as four comparisons (`x >= -32 && x <= 31 && y >= -32 && y <= 31`), which VC8 folds into the exe's `lea; cmp; ja`
  pairs and which weigh 1/16, so the three guarded branches call `add` and the tail expands it; `WriteUInt30`
  0x009D8AD0 expands the first two branches and calls in the last two with one comparison per guard.
- include/gfx/GFile.h `__forceinline GFile::GFile()`: `GZLibFile::GZLibFile` 0x00916D70 constructs the GFile base in
  place (`push 1; mov [esi],GFile::vftable; call SetRefCountMode`). As plain `inline` the constructor stays out of
  line there (87 bytes against 102). GFile.cpp emits it at 0x0041B8F0 and ScaleformResourceFile.cpp calls it.
- GFxMovieRoot.cpp `ProcessLoadVars` 0x00956640: `#pragma inline_depth(1)` and the LocationInfo built by placement
  new into a `UInt` array, destroyed by an explicit destructor call. The exe calls the LocationInfo destructor out of
  line (0x00913500) where ProcessLoadXML/ProcessLoadCSS inline it. A plain block-local LocationInfo, with or without
  the pragma, a nested block for the file name, and `GPtr<GFile> pfile = *OpenFile(...)` all inline the destructor
  (356 bytes against 309).

## Kept in src/Scripting

Each site was removed on its own and the unit's functions compared with the unmodified file.

| file | site | what changes without it |
| --- | --- | --- |
| CScriptEvent.cpp | `template __declspec(noinline) ... ECDynArray<ResourceName>::GetOrDefault` | GetResource 0x0069C0F0 and ForScript_SetEventResource 0x0069CF90 inline it (the exe calls 0x0069BD60) |
| CScriptEvent.cpp | `noinline` vector<ResourceName>::resize | ForScript_SetEventResource and ReadFromSave inline the resize the exe calls; the call is `ECDynArray<ResourceName>::Resize` (0 bytes differ with it), but the address library names 0x0069CC70 `std::vector<CScriptEvent::ResourceName>::resize` with no fold for the engine member |
| ScriptCommand.cpp, ScriptVariableNames.cpp | `noinline` vector<Command *> / vector<Entry *>::resize | ChunkPool<T>::Grow inlines the resize (175 against 173 bytes; the exe calls 0x0063D330 from every ChunkPool instantiation) |
| ScriptCommand.cpp | `__forceinline` DescribeName, EffectObjectId, DescribeNumericFields, DescribeStringFields | each as plain `inline` changes DescribeGameDefinedStructure 0x00666F10 (object section 6132 / 6392 / 4952 / 5864 bytes against the matching 6412) |
| ScriptCommand.cpp | `ReadObjectId(const volatile int &)` and `canAdd \|\| false` in OPENINVENTORY 0x0065FA40 | without them the container id is loaded before the `setne` and the bool goes to dl instead of al (`mov ecx,[esp+0xc]; setne al; push eax; push ecx` in the exe); a named message local is 336 bytes |
| ScriptCommand.cpp | `(volatile float &)v` in SETCAMERAZOOM 0x00666790 | 123 against 124 bytes: the exe pops v after the range tests (`fstp st(0)`) and reloads it (`fld [esp]`) in the in-range path; the clamp-then-compute forms tried (`if (v <= 0) ... else if (v >= 1)`, `!(v > 0)`, nested `!(v < 1)`, a conditional expression, a by-value clamp helper) lay the paths out differently (104 to 150 bytes) |
| ScriptVariableTable.cpp | `const Gff4::BlockRef *__restrict source` in WriteToSave 0x00705A70 | without it the three words are stored as they are loaded (39 bytes differ); the exe loads all three first, as for a by-value BlockRef return; GenericBlockRef::ResolveStruct is declared returning `BlockRef *` and is called from seven other units |
## Kept in src/Physics and src/Animation

Each site was tried by removing the token (noinline instantiation deleted, `__forceinline` made plain `inline` or the
helper written in place); the listed function changed each time.

| file | kind | site | function that changes without it |
|---|---|---|---|
| src/Physics/PHYLoader.cpp | forceinline | `ReadPhyCookedData` | ReadPHYShape 0x00589DB0 (helper stays out of line) |
| src/Physics/PHYToBlueprintBuilder.cpp | noinline | `std::vector<ObjectNodeBlueprint *>::resize` | EndNode 0x005B0370 (45 vs 42 bytes) |
| src/Physics/PHYToBlueprintBuilder.cpp | forceinline | `SetNodeRigidBodyName` | EndCollisionObject 0x005B00D0 (in place: 255 vs 254 bytes, `data.Get()` evaluated after the pushes) |
| src/Physics/PhysicsActor.cpp | noinline | `std::vector<ShapeRef>::resize` | CreateTriggerShapes 0x00820120 |
| src/Physics/PhysicsActor.cpp | forceinline | `AddDescShape` | Create 0x00820470 (also with `desc.shapes.pushBack` in place) |
| src/Physics/PhysicsActor.cpp | forceinline | `Normal` / `NegatedNormal` | GetRandomPointAndNormalInShape 0x0081D190 (in place: 2336 vs 2292 bytes) |
| src/Physics/PhysicsScene.cpp | noinline | five `std::vector<...VariableSet *>::resize` | ChunkPool<...>::Grow 0x00827C50..0x00828200 |
| src/Physics/PhysicsScene.cpp | noinline | `pair<multiset<PhysicsActor *>::const_iterator, bool>::pair` (the set cursor's constructor, defined below its class in the original) | FetchResults 0x00822E20, DefaultSet::Find/Erase |
| src/Physics/PhysicsScene.cpp | cast | `*(const __m128 *)end` in RaycastAllSegment 0x0082E420 | `_mm_load_ps(end)`: 4 bytes |
| src/Physics/PHYLoader.cpp | member pointer | `(jointData.*readVec3)(...)` in ReadPHYJoint 0x0058A550 | a direct call takes the declaration's `noalias` (4592 vs 4640 bytes) |
| src/Animation/AnimBase.cpp | noinline | two `Map<int, ...>::Tree::_Erase` | Map<int,...>::DeleteValues 0x00A5E250 / 0x00A5E2F0 (181 vs 151 bytes) |
| src/Animation/AnimBase.cpp | restrict | `AnimModelLods *__restrict lods` in StopAnimation 0x00A606B0 | 2 bytes (eax/ecx), also with the local plain or dropped |
| src/Animation/AnimModelLods.cpp | forceinline | `ClearLodMap` | Reset 0x00A67FC0 |
| src/Animation/AnimWeightRequests.cpp | noinline | `std::vector<Request>::resize` | SetRequest 0x007F4D10 |
| src/Animation/AnimationManager.cpp | noinline | list push_back / pair / size | AddEvent 0x0080EFF0, TakeEventsFor, GetMemoryFootprint |
| src/Animation/FacialAnimationPlayer.cpp | forceinline | `MakeClosest`, `Slerp`, `BlendBonePoses`, `EvaluateBone` | NONMATCHING ApplyPose 0x0084F550 (each one alone: 1920-3054 bytes differ against the registered 416) |
| src/Animation/ModelAnimation.cpp | forceinline | `SampledEvent::Read` / `Emit` (and the `EventLookup` placement new) | SweepEvents 0x00815990 (plain locals for the reader: 1427-1430 vs 1360 bytes) |
| src/Animation/ModelAnimationTree.cpp | forceinline | `AppendContribution` (two call sites, both expanded in the exe) | CollectActiveClips 0x008149D0 (plain `inline` helper: 1296 vs 1473 bytes, called out of line) |
| src/Animation/MovementAnimController.cpp | noinline | `ECDynArray<MovementAnimId>(const T *, unsigned)` | the s_runAnimIds/s_walkAnimIds initializers expand the constructor the exe calls (0x00A6CA90); ECDynArray.h defines it in the class |
| src/Animation/PartConfig.cpp | forceinline | `ApplyDegreeTuningToPart`, `ComputePartLimitsInDegrees` | ApplyDegreeTuning 0x007F5FB0, ComputeLimitsInDegrees 0x007F6170 |
| include/MovementAnimController.h | forceinline | `Data::Data(AnimBase *)` | MovementAnimController constructor 0x00A69EC0 (132 vs 453 bytes) |
| src/Physics, src/Animation | extern template | `PoolString::resize`, `vector<...>::resize` and `SynchSafePointer::Get` declarations in ten units | each unit's callers expand the member without them (e.g. AnimBase::AddTree, PHYLoader::ReadPHYRoot) |
## Kept in src/Game/CCCreature.cpp, CCCreatureStats.cpp, CAppearance.cpp

Each site was removed on its own and every annotated function of the unit compared (bytes differing / size).

| site | function | without it | variants also tried |
| --- | --- | --- | --- |
| noinline `vector<ChunkRecord8 *>::resize` | ChunkPool::Grow 0x006B3FC0 | 84 / 175 vs 173 | - |
| `__forceinline` ChunkPool ctor instantiation | LockedQueue ctor 0x006B9CB0 | 19 bytes (calls the ctor) | plain instantiation, no instantiation; CameraRig and PooledList call the same ctor out of line, so it cannot become inline in ChunkPool.h |
| noinline `pair()` (Command / SubAction / multiset), `_Tree::clear`, `vector<unsigned>::push_back` | GetMoveToLocationTarget, TurnToAngle, SteerDrive, MoveToLocation, OnGroupChanged, UpdatePerception, FindPerceptionNewcomers, UpdateAbilityEffectStatus | 100-400 bytes each | per-unit inlining pattern (top of this file) |
| `__forceinline` ReadPortraitFloat / CreatureProperties_GetFloat / ApplyModelGoreToNodes / CanTrack | ApplySavedPortraitSettings, ResetPooledCreature, SetModelGoreThreshold, FindPerceptionNewcomers | stay out of line | plain `inline` |
| barriers in StoreCornerAndGetPlace | RefreshMeleeRing 0x006AC510 | 8 bytes (the bounds `cmp` moves after the corner copy) | store before indexing, `places[i]` reference first, conditional reference: 13-27 bytes |
| barrier in MergeAttackResults | 0x0069F530 | 35 / 92 vs 95 (the a==1 miss jumps into the a==4 test instead of its own `ret`) | early returns, switch with returns, switch on r, flat else-if chain; `else r = 0;`, `else return 0;` and `else return r;` there give the own `ret` behind an `xor eax,eax` (97 bytes) |
| barrier in GetSwingResults | 0x006A40D0 | 148 / 190 vs 194 (jump threading into the `cmp esi,4` branch) | early `return false`, nested return, one combined condition, a `bool any`: 17-148 bytes |
| `_ReadBarrier` before the facing subtraction | IsWithinCombatApproachRange 0x006A8380 | 4 bytes (xmm0/xmm1 swapped) | direct `_mm_sub_ps(tp.v, position.v)`, loads in the other order |
| volatile `s_combatApproachRangeExtra` | IsWithinCombatApproachRange | 11 bytes | - |
| barrier before `return &position.x` | UpdateMapIconPosition 0x006A9480 | 8 bytes (`lea` before `fstp st(0)`) | early return for `dt < 0`: 288 bytes |
| barrier after `isHostile.Set` loop head | OnGroupChanged 0x006B8250 | 47 bytes | - |
| volatile read of `other->position.x`, volatile `normalRangeSquared`, `query`/`tracking`/`sight` structs | FindPerceptionNewcomers 0x006B8540 | 4 / 876 bytes | room id read after x, room id inline, SetXYZ for `to`: 13-344 bytes; `to`/`from` as plain locals in either order: 650 bytes |
| barriers, `__restrict`, `flags`/`RuleValues` structs | OnAnimEventProjectileLoad 0x006B6F60 | 11-31 bytes each (store order of the projectile fields) | - |
| `__restrict` table, `LevelUpScratch` | CanLevelUp 0x006ACBC0 | 264 bytes | - |
| `RootMotionModelPose` / `RootMotionVectors` structs | ApplyRootMotion 0x006A3150 | - | separate pose locals: 20 bytes; all five as locals: 28 bytes (frame slot order) |
| dead-parameter slot writes (`self = (CCItem *)propertyId`, placement bool in `targetId`) | ForScript_RemoveItemProperty 0x006B3540, TriggerPerception 0x006B32A0 | 159 / 37 bytes: the exe keeps the temporary in the dead parameter's slot | `ItemProperty property(propertyId)`, `static_cast<int>`, `AddPerceived(other, status != 0)` |
| `(char *)this + field` in BuildFootDownSoundKey | 0x006AAAA0 | 8 bytes (the material loads into ecx, not eax) | `key[2] = footstepSoundMaterial` |
| `goto failed` chain | IsStillPerceived 0x006A8D60 | 221 bytes with plain returns | - |
| barriers around `bar.entries.size() - 1` | CCCreatureStats::UpdateQuickbarUsable 0x0071D4A0 | 61 bytes (the quickbar address folds into the index) | comparison in either order, no local, `count - 1`, inverted test, a `static inline` size helper taking the map by reference (see the 2026-12-14 section) |
| noinline `pair()` / `std::list::push_back` instantiations | CCCreatureStats RemoveQueuedAbilityCommands, RefreshQueuedAbilities, CooldownManager::Find/Tick/~, FindOrCreate | 41-328 bytes | - |
| noinline `vector<ECString>::resize` | CAppearance::HeadModels 0x0074B010 | 1807 bytes | dropping the instantiation |
| `do`/`while` pointer loop over `unk480`/`unk44C` | CCAreaOfEffectObject ctor 0x007E5F10 | 255 bytes with an indexed `for` | signed and unsigned index |
## Kept in src/World

Each site was tried on its own (token removed, or `__forceinline` made plain `inline`) and every function of the unit
compared with daocheck and with the compiler's listing; each change below moves at least one annotated function.

| file | site | result without it |
| --- | --- | --- |
| CCArea.cpp | `template __declspec(noinline) std::vector<CCArea::StageEntry>::~vector()` | ~CCArea 0x0068A7E0 1911 bytes vs 1869 (the exe calls 0x00680070, in this unit). The call is the engine's `~ECDynArray<StageEntry>`: without the instantiation and the inline `~ECDynArray` specialization the bytes match, but the address library names 0x00680070 `std::vector<CCArea::StageEntry>::~vector` |
| CCArea.cpp | `template __declspec(noinline) ... Map<int, TeamMap *>::Tree::_Mybase::_Erase` | 0x00686FE0 222 vs 190 bytes (the `_Erase` it calls is in this unit) |
| CCArea.cpp | `inline __declspec(noinline) Vector3::Dot3` definition | without the definition GetNearestObjects 0x006849C0 is 1041 vs 1039; non-inline definition 1040 |
| CCArea.cpp | `static_cast<volatile float &>(height)` in WalkSegment 0x00685790 | 392-394 bytes vs 396 for five rewrites of the height additions; `continue`/`while` for the `goto retry` give 377 |
| CCArea.cpp | `__forceinline` LoadPathfindGrid, MakeSideVector, CopyHitPoint, CopyHitNormal, WriteObjectList, LoadTrigger, Query::Visit | plain `inline` is not expanded (the callers shrink by 25-930 bytes); calling SpatialQueryNode directly instead of Query::Visit gives 507 vs 461 |
| CCModule.cpp | `inline __declspec(noinline) Gff4::CopyVector3` (annotated 0x005FE6A0) | non-inline: ReadVector3Checked 49 vs 51 (register convention); plain inline: 58 |
| CCModule.cpp | `__forceinline` SavePlacementString constructors, ReadAreaList | WriteToSave 458 vs 1029, ReadCifAreaLists 1292 vs 1397 |
| CRoom.cpp | `inline __declspec(noinline) EC::ModelPlacementArray::Data` (annotated 0x005D2120) | plain inline or non-inline moves TakeInObjects, QueueObjectTasks, CountModelUses |
| CRoom.cpp | `__forceinline` TakeObject, CopyRoomList | TakeInObjects 237 vs 430, LoadRml 1603 vs 1887 |
| CSAreaList.cpp | `template __declspec(noinline) std::vector<CSAreaList::Entry>::resize` | ~CSAreaList and ReadAreas change (the exe calls 0x006FBE10, in this unit). Both calls are `entries.Resize(0)` (0 bytes differ), blocked by the address library's name `std::vector<CSAreaList::Entry>::resize` |
| ChunkTile.cpp | `__forceinline` ReadScatterList | LoadRml 0x005CEA80 641 vs 737 |
| D3DUmbraRenderer.cpp | `template __declspec(noinline) ... DebugLine>::empty() const` | FlushLines 0x008784E0 623 vs 595. The call is `debugLines.IsEmpty()` (0 bytes differ), blocked by the address library's name `std::vector<?>::empty` at 0x008777D0 |
| IAreaLayout.cpp | `__forceinline` ReadByteField | IAreaLayout::Load 0x005D1290 2743 vs 2734 |
| IndoorStreamPolicy.cpp | `inline __declspec(noinline) LocString::LocString(const LocString &)` and its emitter | the copy constructor is only emitted through the emitter; its own caller in this unit is not identified |
| World.cpp | `template __declspec(noinline) ... CollisionOutputParameter>::empty() const` | RaycastObjectIds 0x00648FC0 240 vs 234. The call is `hits.IsEmpty()` (0 bytes differ), blocked by the address library's name `std::vector<Math::CollisionOutputParameter>::empty` at 0x00648C30 |
## Fesl member-pointer model (`#pragma pointers_to_members(full_generality, multiple_inheritance)`)

Sites: src/ThirdParty_Fesl/ConnectionManagerImpl.cpp (two, before the ConnectionState7..13 request builders),
UserManagerImpl.cpp (before FUN_00443B80), FeslCore.cpp (before ServiceHubImpl::FUN_00428900; ConnectFesl 0x00428940
and StartTheaterLookup 0x00430210 need it).

- Exe: member pointers of these receivers are 8 bytes (function, this-adjust). TransactorImpl::SendRequest 0x00433700
  ends `ret 0x18` (six argument words, the member pointer is two of them). It stores the function word and the
  adjust word into the callback storage. FUN_00443B80 writes exactly two storage words (`mov [..],ebx` = 0x004438B0,
  `mov [..],ebp` = 0). The thunk FUN_00431FA0 loads `ecx = [cb+0xC] + [cb+4]` and calls `[cb+8]`: that is a
  multiple-inheritance member-pointer call.
- Not caused by an incomplete class: VC8 gives a member pointer formed on an incomplete class the general 16-byte
  form, which keeps that form after the class is completed. That is four storage words and `ret 0x20`.
- `class __multiple_inheritance UserManagerImpl` is rejected (C2292: the class is single inheritance).
- `/vmg /vmm` for the whole unit fixes FUN_00443B80 but changes FUN_004432C0 and FUN_00443630, which use
  UserManagerListener member pointers (single inheritance in the exe).
- A pragma moved to the top of UserManagerImpl.cpp also changes those two functions.
- An empty second base (`class D : public A, public Empty`) gives exactly the exe's picture in VC8: the same layout
  (members still at +4) and 8-byte member pointers. AchievementManagerImpl and TelemetryManagerImpl get 8-byte member
  pointers from their real listener bases and need no pragma.
- Removed by: the real second (empty, vptr-less) base of UserManagerImpl, of ConnectionStateHandler or its handlers,
  and of ServiceHubImpl. Fesl has no RTTI, so the exe does not name it. FUN_00431FA0's `volatile` parameter models the
  same call. Writing it as a member-pointer call through an existing multiple-inheritance class gives 30 bytes
  against 26.
## Kept in src/Online, src/Network, src/Messaging, src/Save

Each was removed in a copy and the unit byte-checked; the result is given.

- OnlineFeatures.cpp `WriteStringField`/`WriteEmptyFields` in SaveProfileAddinList 0x0047BF60: the exe builds two
  empty-string temporaries in one stack slot with no /GS cookie. Named block locals add a cookie (567 vs 543 bytes);
  `&ECBase::ECString(L"")` temporaries get two slots (535); an inline helper is not inlined, a `__forceinline` one
  with a named local adds the cookie.
- OnlineFeatures.cpp `CopyNarrow` + `#pragma inline_depth(0)` in UnlockAchievementByIndex 0x0047DAC0: with `strcpy`
  written in place `c_str()` is called out of line under the pragma (21 bytes); without the pragma the string
  constructor/destructor calls the exe keeps are inlined (413 vs 402). UnlockAchievementByName matches either way.
- OnlineFeatures.cpp `std::vector<OnlineFeatures::Achievement>::resize` noinline instantiation: without it
  InitializeOfflineAchievements 0x00486B80 is 2561 vs 2541 bytes.
- OfferManager.cpp `PoolString::resize` noinline instantiation: the only unit that emits 0x004C3F90 (the others
  declare it `extern template`); a plain instantiation inlines it into DecodeObfuscatedString (423 vs 399).
- HttpManager.cpp `ECDynArray<Online::HttpRecord>::operator[]` noinline specialization 0x0048F780: without it Update
  0x00491180 inlines it (121 vs 95).
- PRCGUIShared.cpp `inline __declspec(noinline) StaticClassInfo` 0x004B2890, MessageRegistry.h
  `inline __declspec(noinline) GetRow` 0x004D7F40: as plain out-of-line members the callers defined after them in the
  unit get custom register conventions (RegisterClass 0x004B4E30 28 vs 30, HasHandler 0x004D8230 118 vs 111).
- MessageRegistry.cpp `std::vector<RegistryHandler *>::resize` specialization: without `inline __declspec(noinline)`
  Register 0x004D9190 is 292 vs 290.
- CNetLayerWindow.cpp: the two noinline instantiations (cursor `pair()`, `list<unsigned short>::push_back`) are the
  per-unit inlining pattern above; `__assume(index > count)` in DeliverNextMessage 0x00A42570 (without it ebx/ebp
  swap); `int &out = result` in IsInWrappedRange 0x00A418C0 (a plain body matches itself but its callers get its
  register usage: ReceiveFrame 858 vs 855); `const unsigned short &idRef` and `GetBufferPool` in ReceiveFrame.
- SaveGame.cpp `StoryPropertyValue`, `IsStoredItem`, `WriteAbilityList` `__forceinline`: as plain `inline` they stay
  out of line (RecordStorySoFarLevelUp 0x00646740, ExportStorySoFar 0x00643F30); IsStoredItem written in place with a
  flag gives 2819 vs 2821.
- SaveLoadProxy.cpp `ElementOrDefault` `__forceinline`: `folders[i]` / `GetOrDefault(i)` swap the `lea` operands in
  RefreshHeroes 0x006CFB60 (4 bytes).
- SaveGame.cpp gotos in IsSupportedVersion 0x00645510 (nested ifs with a false default: 295 bytes against 286; `result =
  false` in each failing branch: 286 bytes, edi/ebx swapped) and GetAreaStruct 0x006439A0 (nested ifs: 602 against 586);
  ContentManager.cpp in RefreshPurchaseState 0x004AB470 (`&&` and nested ifs: 839 against 838).
## Forcing sites the call-site weights do not remove (src/Resources, src/Online, src/Data, src/Save)

Weights as in compiler_tips.md "Calls to template members: candidacy, size class and site weight".
- Engine members that need a header or a name first. ErfSource::LoadDirectory 0x004D16B0 compiles byte-identically
  with `resources.IsEmpty()`, but the target 0x00648C30 is named `std::vector<Math::CollisionOutputParameter>::empty`.
  TokenManager::ReplaceTokens 0x005C7050 calls 0x004C1ED0 (unnamed, the string's `reserve`) from a `while` body of
  weight 4 while ECString::operator+ 0x004C3360 expands the stock `reserve` at weight 1: an engine string member
  defined below its class (ECString.h). OfferManager.cpp `PoolString::resize` 0x004C3F90: ten other units call it
  out of line too, the same kind of member. OnlineFeatures 0x00485770 and HttpManager 0x0048F780 are named
  `std::vector<...>::resize` and `ECDynArray<HttpRecord>::operator[]` (the latter has `At`'s body; the header's
  `operator[]` is `__forceinline`, which an explicit specialization without `noinline` inherits). File.cpp's
  `Map<unsigned, Block *>::Begin` 0x004D9840 is out of line in the exe while Map.h defines it in the class.
- TokenManager::FindKeyOfObject 0x005C6550: without the `inline __declspec(noinline)` GetValueAddress the loop's
  second call is not removed; with one call (`roots->Next(pos)`) it is 130 bytes against 135 (the exe re-derives
  the list address from the map pointer after Next). The specialization's effect is same-unit knowledge of the
  body, not a weight.
- File.cpp ShiftRange (ShiftData 0x004DC930): the plain inline helper is called even at weight 1/2. Written into
  ShiftData the first `delete children` weighs 1/8 (two return guards and `if (children)`) and is called; the exe
  expands it, as the helper's own weight 1/4 does. `pos >= size || !OffsetInRange(...)` as one guard (1/4) is still
  called and loses the exe's separate return block. AdoptChild (ConvertValue 0x004DCF00) written in place is the
  same size, 186 bytes differ (the zero register is ebx instead of esi), with or without a block.
- SaveLoadProxy::RefreshHeroes 0x006CFB60: with a plain inline `ElementOrDefault` the AddHero uses (weight 2) are
  expanded but the trim loop's two uses at line `allowed[j] = allowed[j].Trim()` (computed weight 4: for i, a
  three-operand `&&`, `if (table)`, the row `for` and the `for j`) are called. Not explained by the weights.
- OnlineFeatures::UnlockAchievementByIndex 0x0047DAC0: without the pragma and with `strcpy` in place the narrow
  string's destructor is expanded at weight 1/8 (three guards); the exe calls it (0x004013F0).

## Kept in src/GameModes

Each removed alone, the rest of the file unchanged:
- GameModeExplore.cpp `vector<unsigned>::size` noinline: RefreshObjectGlow 0x0070D2B0 and ClearAllGlow 0x0070D410 change;
  `pair<list<Command *>::iterator, bool>::pair` noinline: GetHostileTargetOfCreature 0x0070F2F0 (292 against 261);
  `ECDynArray<CCCreature *>::operator[]` noinline: PerformActionOnTarget 0x00712830 (1540 against 1452).
- GameModeExplore.cpp DisplayGuiStatus (`__forceinline`, ECString by value): plain `inline`, a named local and a
  temporary at the call all change BeginTargeting 0x0070BA30 (228, 321, 312 bytes against 313).
- GameModeExplore.cpp IsInsideAimedArea: as plain `inline` it is not inlined (MarkAimedArea 0x00710B90 636 against 995).
- GameModeExplore.cpp GetObjectCursorName 0x0070CDA0 `_ReadWriteBarrier()` before `Assign(L"invalid")`: the exe keeps
  the in-party `standard` block with `push; mov ecx,edi` and jumps back into it for `action != -1`. Without the
  barrier the else-standard is merged into the flags&4 block (645 bytes); `isInParty || action != -1`,
  `!isInParty && action == -1` and `else if (action != -1)` give 24 to 341 differing bytes.
- GameModeDialog.cpp IsSpeakerVoiceFinished: as plain `inline` Update 0x0068DDD0 is 1014 bytes against 1147.
- GameModePartyPicker.cpp `vector<unsigned>::resize` noinline: the constructor 0x0076BAB0 changes;
  `StageEntryArray::operator[]` noinline: ApplyPartyChanges 0x00766C10 (1165 against 1095).
## Volatile, barrier and frame-layout sites: what the exe does there (2026-12-14)

Each entry: the site, what the exe's code shows, and the source forms that were measured and did not give it
(bytes differing in the function). They replace the older notes on the same sites.

- TagField.cpp `TagFieldReserve` 0x00443FC0 (`volatile nameArg`, the `field` struct): the exe loads `name` into ebp in
  the entry block, before the two record tests, keeps it there to the end, and gives the name length and the
  has-name flag two fresh frame slots (`sub esp,8`; the name's parameter slot is never reused). Plain locals and a
  plain parameter: the load of `name` moves behind both record tests (`push ebp` after them), which renumbers the
  registers (310). `int nameLength = 0` at the declaration gives the exe's registers but stores the zero at entry and
  still defers ebp (164). A copy `name = nameArg` without volatile: the null test reads the parameter's own register
  and the copy is a second register (152 with the struct). Volatile without the struct: the length's spill takes the
  parameter slot and the frame is 4 bytes (168).
- CryptMD5.cpp `CryptMD5ProcessBlock` 0x00450760 (`volatile unsigned int *x`): the exe loads every `x[k]` into ebp
  and then adds it, 64 times; it never adds from memory and never keeps a word for a later round. Without the
  volatile VC8 keeps the sixteen words in spill slots across the four rounds (frame 0x80, 1717 bytes against 1745).
- DirtyLibWin.cpp `g_netIdleThreadBusy`, DirtyNetWin.cpp `recvThreadRun` / `thread`: flags written by the idle and
  receive threads and polled by the thread that shuts them down. The exe loads each into a register and tests it
  there (`mov eax,[0xbf1ea4]; test eax,eax` in NetLibDestroy 0x00444C60, `mov ecx,[ebp+0x1058]; test ecx,ecx` in
  SocketRecvThread 0x00448850, whose `*life = 1` store also stays ahead of the `memset` call); a plain variable is
  compared in memory (49 bytes in NetLibDestroy, 376 in SocketRecvThread, SocketCreate 0x00448A10 and
  SocketDestroy 0x00449FB0 change too). These read as the program's own volatile flags.
- AMDMultiGPU.cpp `FUN_00A1E3D0` / `FUN_00A1E480` (`volatile gpuCount`): the exe loads the count from the output
  buffer before it loads `pGpuCount` (`mov eax,[out+4]; mov ecx,[pGpuCount]; mov [ecx],eax`). A plain member read
  loads the pointer first (10 and 5), also through a named local, a pointer to the output, an array element, a cast
  read, `memcpy`, a 32-bit bit-field, a truncated 64-bit member, a reference to `*pGpuCount` and `result = 1`
  written first.
- AMDMultiGPU.cpp `FUN_00A1E480` (the `query` struct): the frame is hAdapter +0, the user32 handle's spill +4,
  vidPnSourceId +8, an unused word +0xC, the EnumDisplayDevices pointer's spill +0x10, the escape +0x14, the private
  data +0x30. Plain locals swap vidPnSourceId and the pointer's spill (8); the assignment written inside the `if`
  changes nothing; vidPnSourceId without its initializer changes the whole body (515).
- PortraitRenderer.cpp `PortraitRenderer::Setup` 0x007F3E20 (barrier before the counter): the exe loads the name
  prefix 0x00C11C48 after the store of `scene`, i.e. it treats the prefix as a variable the store through `this`
  could change: a variable with external linkage. With `const wchar_t *s_namePrefix = L"portrait_";` at namespace
  scope and `textureName = (s_namePrefix + GetTag(sourceCreature)) + s_counter++;` no byte differs and the barrier is
  gone; daocheck then only reports the name, which the address library has as the function's local static
  (`PortraitRenderer::Setup::s_namePrefix`). Removed by renaming 0x00C11C48 there to a namespace-scope variable or a
  static data member (a data rename).
- GUIPaperdoll.cpp `LoadHeadPresetFile` 0x00809F50 (two barriers): without them the function is the same instruction
  for instruction with `file` and the loop index exchanged between esi and ebx (687). One index declared at function
  scope for all six loops: 743; for the two string loops only: 687; `names.Count()`, `ReadCount(data, offset)` or
  `*HeaderAt(data, offset)` as the loop condition: the loop is rotated (3049 bytes against 3033).
- Cutscene.cpp `RealignOrientation` 0x007D0850 (`RoundFloat`): the exe rounds |dot| to float twice through one slot
  and keeps the result as a double (`fabs; fstp [s]; fld [s]; fstp [s]; fld [s]; fstp qword [t]`), then compares the
  float cosine with that double. One rounding only (349 or 351 bytes against 357) for: `(float)(double)fabsf(d)`, a
  double local cast back to float, two float locals, a struct member assigned and read, a helper taking
  `const float &` (the value then stays a float slot and the compare is `fcompp`), a by-value helper that passes its
  parameter on by reference, a one-float class built from the value, `(float)(fabs(d) * 1.0)`, a template Abs,
  and the forms measured before (`fabs(d)`, `fabsf(d)`, a float local, inline Abs helpers returning
  `(float)fabs((double)x)` or `fabs(x)`).
- CProjectile.cpp `StickInTarget` 0x007E79D0 (`StickAttachment`): frame: inverse 0x1C, offset 0x34, 12 unused bytes,
  rotation 0x50, the hook's spill 0x60, impactPos 0x64, spawnPos 0x74. As plain locals the rotation and the offset
  have the same number of references per byte and the rotation goes lowest, the two position vectors swap (409);
  `Quaternion rotation = *Quaternion::UnitW()` 622.
- ObjectNodeEmitterBlueprint.cpp `EvaluateAgeMap` 0x005607C0 (`volatile upperBlue`): the exe copies w, z and y of
  the lower and upper key to float slots before the first store to `outRgba` (which may alias a key) and computes
  each blend at its store; only the z blend loads the upper term first, and its two slots are exchanged the same
  way. Without the volatile only that z order differs (4). Blend expressions passed to an inline four-float setter,
  also through a nested inline blend, are computed before the stores (500 bytes against 534); eight by-value floats
  to one inline helper give the copies and the late blends, in x..w order and without the z exchange (12).
- FeslCore.cpp `FUN_00420170` (barrier in the value loop): the exe tests `*val` in memory in the loop guard and
  latch (`cmp byte ptr [edi],0`) and loads the byte again for the class tests, as DirtySDK's TagFieldSetString
  0x00444830 does from plain source where the byte indexes a table. Without the barrier VC8 loads cl in the guard
  and latch and reuses it (190), with or without a named byte, with the tests written on `*val` and with a read
  through `const unsigned char *`.
- FeslCore.cpp `TxnPacket::FUN_0041FB30` (barrier in the chunk walk): the exe compares with `last` in memory before
  and inside the loop; without the barrier `last` is loaded once into eax (75); the guard written as `HasChunks()`:
  108 bytes against 85.
- FeslCore.cpp `ErrorQueue::AddNewErrorCase` 0x00420F30 (`volatile size`): the exe copies the six callback words
  as load/store pairs through ecx/edx and loads `size` into ecx ahead of the sixth store, while eax still holds
  the destination. A plain struct assignment followed by `if (size > 16)`: the sixth store comes first and the size
  goes to eax (91); `Printf` before `length = 16`: 86. The sibling overload 0x00420FF0 copies the same six words
  through edx alone.
- ConnectionManagerImpl.cpp `ConnectionStateHandler::FUN_00433F20` (`volatile settings` reference): the exe forms the
  settings address before it reads the mode (`mov eax,[ecx+0x7c]; add eax,0x10; mov eax,[eax]`). A plain inline
  `ConnectionStateMachine::GetSessionSettings()` returning `&session->settings` is folded to
  `mov eax,[eax+0x10]` (91), and its declaration flips the tie in FUN_004365F0.
- CSSubActionHandler.cpp `StayNearObjectBand` 0x007A49E0 (`volatile subAction`, `BandState`): the exe loads `owner`
  into ebx and `subAction` into esi at entry and keeps the creature in the frame; the four frame words (outer range,
  inner range, creature, this) fill one 16-aligned block at esp+0x10 of a 0x14-byte aligned frame. Its sibling
  StayNearObject 0x007A48B0, plain source, reloads `owner` from its parameter slot and keeps its creature in esi.
  The plain body with a block-local `Math::Vector4f` (as the sibling has): the frame is aligned, but the creature
  is in ebx and both parameters are reloaded from their slots (240). The same body as a `static __forceinline`
  helper taking the handler and both parameters by value: the same 240; as a plain `static inline` helper it is
  called.
- CCCreature.cpp `MergeAttackResults` 0x0069F530 (barrier in the a == 1 arm): the exe gives that arm's miss its own
  `ret 8` with eax still zero. `else r = 0;`, `else return 0;` and `else return r;` give the `ret` with an
  `xor eax,eax` in front (97 bytes against 95); `return r;` after the inner test: 92.
- GameModeExplore.cpp `GetObjectCursorName` 0x0070CDA0 (barrier before `invalid`): all three `standard` arms call
  ECString::Assign 0x004C2AD0. The flags&4 arm has `mov ecx,edi` hoisted above its branch (shared with `attack`),
  the in-party arm has its own `push; mov ecx,edi; call`, and the `action != -1` arm jumps back into the in-party
  arm.
- XMLToGff4Converter.cpp `ReadXMLJoint` 0x005A5620 (the `joint` and `vectors` structs): six 16-byte vectors with
  equal reference counts in a frame over 128 bytes; the exe's order is normal1, axis1, normal2, axis2, anchor2,
  anchor1, an order of ties (dev/compiler_tips.md, "Stack-slot order of locals"). `ReadXMLModelNodes` 0x005A62B0's
  four barriers keep calls of linker-folded functions apart (dev/compiler_tips.md, round tc19).
- CCCreatureStats.cpp `UpdateQuickbarUsable` 0x0071D4A0 (two barriers): the exe forms the active quickbar's address
  with its own `lea eax,[eax+ecx*4+0x14c]`, reads the size through it (`mov ecx,[eax+8]`), loads the cursor and
  subtracts with `add ecx,-1`. Without the barriers the address folds into the size load, the cursor is loaded
  first and the subtraction is `sub ecx,1` (61), also with the size behind a `static inline` helper taking the map
  by reference and with the whole comparison written as one expression.
- CCCreature.cpp `LeaveCombat` 0x006ABBF0 (barrier after the flag read): the exe loads the template flag into al and
  tests it there (`mov al,[ecx+0xa]; test al,al`) with the combat data still in ecx for `WeaponsDrawn()`. A member
  test, a named byte and a `static inline` accessor taking the combat data all give `cmp byte ptr [ecx+0xa],0`
  (365).
- CCCreature.cpp `IsWithinCombatApproachRange` 0x006A8380 (`volatile s_combatApproachRangeExtra`): the exe stores the
  slack to `extra`, and on the move-target path loads the static first (`fld [rangeExtra]; fadd [extra]; fstp
  [extra]`). With a plain static VC8 keeps the slack on the x87 stack across the branch (`fst [extra]; je; fadd
  [rangeExtra]`, 11): the local-first operand order of dev/compiler_tips.md, "x87 operand order". The target
  position built by `Math::Vector4f tp(x, y, z)` gives the same bytes as the three member stores and does not move
  it; `tp = Math::Vector4f(...)` for the ring centre calls `operator=` (325).
## Forcing sites in src/App, Input, Core, Camera, Video, ThirdParty_FaceFX and include/OC3Ent: weights (2026-12-14)

Thresholds measured with the member made plain `inline`, called from straight-line code under 0-5 `if`s, in a
`for` body, a `while` body and two nested `while`s (weight 1/32 to 64). "never" = called at every weight up to 64.

- Removed: ClearPreloaded 0x00468F20 walks the map with a `for` loop, so the `clear()` after it weighs 4 and expands
  the list clear and the bucket assignment (the four `__forceinline` instantiations are gone). `~DeviceStates`
  0x0087DB00 calls `std::list::~list` (0x005744E0) as the exe does without the `~ECList` instantiation. The float
  `Attribute` constructor needs no specialization in CClientOptions.cpp (no function changes). The FaceFX array-base
  copy constructor is defined below its class without `inline` (FxArrayBaseCopy.h), so it is never expanded.
- Engine members blocked by names: `groupOptionNames.Resize(6)` in CClientOptions::CClientOptions 0x005E7DD0 and
  `streams.Resize(1)` in BinkVideo::CreateDrawResources 0x004D7540 give 0 differing bytes, but the targets are named
  `std::vector<std::vector<std::wstring>>::resize` (0x005E7D80) and `std::vector<D3DDriver::D3DStateChange>::resize`
  (0x004D7340). TaskPriorityMap::Front 0x004BC0F0 calls the deque's `front` (0x004A6380, named
  `std::deque<DADM::PacketBuffer *>::front`) from a `for` body under one `if` (weight 2) and TaskDeque::PopFront
  0x004BC1E0 at weight 1/2, while a stock `deque::front` expands at weight 1: an engine member. The list cursor
  `pair()` (CClientExoApp.cpp, EclipseGame_Main.cpp) and the list append (EclipseGame_Main.cpp, InputMapper.cpp)
  wait for the engine list members (top of this file).
- Helpers with several call sites, never expanded as plain `inline`: TrimCommand (ExpandNestedCommands 0x00841660,
  sites at 1/4 and 2), RotateXYZ (three RotateVector instances and RotateVector4, weight 1), RegisterOption and
  FindOptionPair / FindOptionPairAt (CClientOptions constructor and ApplyChangedOptions, weight 1 and below),
  GrowInPlacePool (by-value argument copy, see above), applyLinkFn (FxCompiledFaceGraph::Update 0x00A19B60, a `switch`
  case and a `do` body), ReleaseName (four FxName members), FxActor::FindAnimGroupIndex / GetAnimGroup /
  FindAnimIndex / FindAnim (FindAnim is expanded in SeekAnimation 0x00850BB0 at 1/8 and PlayAnim 0x00A0C0A0 at 1),
  BindVariants (the 16 blocks of the two GroupedInputMappings binders), ReadCreatureHeight (UpdateTargetHeight
  0x007EEA70, weight 1; declared in CameraControllerBase.h), AllocateFromPool (FxAlloc 0x00A08AC0, weight 1; written
  in place FxAlloc is 192 bytes against 210), `~FxArrayStorage<FxBone>` (its loop is the body of `~FxArray<FxBone>`
  0x00A14C00). The exe expands each at every site, so they stay helpers (or were macros).
- Helpers with a threshold the sites do not reach: PrintUnmarkedBlocks 4 (two `switch` cases of Pool::DebugReport
  0x004BA270), NameBucket 4-8 (Find, Insert, Remove, weight 1), BeginBonePoses 4 and EndBonePoses 2
  (LinkToFaceGraph 0x00A18F60: weight 1, the second Begin after the `for` loop 4), SwapBytes 1-2 (SerializeValue
  instances, three `if`s deep), FxString::c_str 1/2 (FxArchive::Open, VisitNode, FUN_00A11620, operator==,
  operator<<), FxList::Begin / End 1/2 (FUN_00A0A7A0 and RemoveActor 0x00A0AAF0 at 1/4; a `for` initializer and
  `||` guards give 133 and 145 bytes against 195 and 178), FxRealEquality 1/4 (with nearZero replaced by it
  Update is 96 bytes shorter although its rate test weighs 2: not explained by the weight). The pointer copy constructors (NameEntry, ClassVersion,
  FxMasterBonePose, FxUnknown_00A09060::Entry) and the FxString copy constructor expand down to 1/32 when called
  directly; they are called only through the forced ConstructInline / PushBackHashEntry chain of the bucket and
  array appends, and go with it.
