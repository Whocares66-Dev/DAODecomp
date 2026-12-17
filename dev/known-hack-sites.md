# Known hack sites and why they stay

Each entry is a place where the source still carries a forcing construct (an explicit `template __declspec(noinline)`
instantiation, `__forceinline`, `#pragma inline_depth`, `volatile`, a compiler barrier, `__restrict`, a frame-layout
struct, a `goto` that could not be structured) and says why: the function, what differs without it, what was tried.
Sizes are `ours / exe` or "N bytes differ". The comparison is per function (status, size, first differing
instruction). Do not retry an entry blindly; each is located by function name and address, not by line.

Sections are one per source directory, then the headers. Inside a directory the sites are grouped by blocker, in this
order:

1. Blocked by an address-library name: the engine member compiles to identical bytes, but the exe address carries a
   `std::` name, so the call cannot be switched to the member.
2. Needs a shared-header or class change.
3. A helper with several call sites that the exe expands (kept as a helper).
4. Not explained, with the measured byte differences and the weights.

The general sections (the inlining rules, the Fesl member-pointer model, the ways constructs were removed) follow the
directories.

## How the inlining constructs relate to the compiler's rules

Where the exe calls a small `std::vector` / `std::list` / `ECDynArray` member that our compile expands, the source
carries `__pragma(inline_depth(0))` or an explicit `__declspec(noinline)` instantiation. These do not stand for a
per-unit or per-region setting of the original. VC8 expands a call or not by the callee's candidacy, its size class
and the weight of the call site (dev/compiler_tips.md, "Calls to template members: candidacy, size class and site
weight"). Each remaining construct stands for one of two things and goes when that one is written:

- An engine member defined below its class without `inline`, which /Ob1 never expands and whose body the linker folded
  with the standard member it forwards to: `ECDynArray::Resize(n)`, `IsEmpty`, `GetSize` / `GetCount`,
  `~ECDynArray`, `ECList::Clear`, the list's size, append and prepend, and the list cursor's constructor
  (0x005389F0).
- A call site whose weight differs from the original's because the loop or the branches around it are written
  differently. Weights quoted below use the scale of that tips section.

Engine list members. The list's append, prepend and cursor have no member in `ECBase/ECList.h` yet. With a cursor
class whose constructor is defined below it and forwarding `push_back` / `push_front` members defined below the
class, CCObjectCommandQueue.cpp, ClientAIMaster.cpp, Object.cpp, CCCreature.cpp and GUIPaperdollScene.cpp match
without their list instantiations (14 lines), and `ECList<T>::Insert` 0x00649DB0 is byte-identical. It needs the
address library to record the engine names beside the folded `std::list<?>::push_back` / `push_front` names first.
The new declarations also move the declaration count: FloatyLayer::Update 0x0063E5B0 flips (the tie described under
src/GUI). Until then the `std::list<T>::push_back` / `push_front`, `std::list<T>::size` and
`std::pair<std::list<T>::iterator, bool>::pair` instantiations the directories below name as "engine list members"
are this one blocker.

`ECDynArray<T>::Resize`. An out-of-line one-argument `resize` on an `ECDynArray` is `ECDynArray<T>::Resize`, which the
header defines out of the class without `inline`; its body is the vector's `resize(n)` forwarding to `resize(n, T())`.
0x0063D330 is the folded copy for pointer and `unsigned int` arrays. 0x005AE960 is a second folded copy, called for
the `int` and `Graphics::IBaseObject *` arrays in CRoom. Each `ChunkPool<T>::Grow` calls
`records.Resize(used + n)`. The `unsigned int` and `int` arrays call `Resize` in every unit that held an
`extern template` or a `noinline` for their one-argument `resize`. Two exceptions remain: the `float` arrays, whose
forwarder 0x00534B10 is named `std::vector<float>::resize` (src/Game, src/GUI, src/Rendering), and
GraphicsStructures.cpp's `extern template` (src/Rendering).

## src/AI

Names:
- PartyTacticEntry.cpp `noinline std::vector<TacticArray>::resize`, the preset list's resize 0x007B10F0 (named
  `std::vector<std::vector<?>>::resize`). The body is expected to be `ECDynArray::Resize`, as for CClientOptions
  0x005E35C0, which is already named that way; unconfirmed.

Engine list members: ClientAIMaster.cpp (`list<unsigned int>::push_back` 0x00698C30, `list<CAIEvent *>` pair,
`push_back`, `push_front`).

Not explained:
- Grid.cpp Grid::Grid 0x00A48F00, `*(volatile float *)&tmp.w = 0.0f` (a 16-aligned `Vector4f` local): the exe stores 0 to
  the local's w slot (`fldz; fstp [esp+0xc]; fld [esp+0xc]`) and writes that value to origin and normal. A
  `Vector4f(0, 0, 0, 0)` local read through `w`, through `x, y, z`, or copied whole gives 78 to 99 bytes against 98.
- GroupHostility.cpp GroupHostility::FindHostilityRow 0x0064B830, `volatile unsigned int group`: without it the compare
  loads the group and the element in the other registers (edx / eax swapped), and the tail's element access (`GetRow`,
  or `(*hostility)[hi]` directly) adds a `mov edx, ecx` (209 bytes against 207). `groupId >= group` swaps the compare
  direction instead.
- MovementController.cpp DistanceToEnd 0x00A63E80, `MoveUpdateFrame *volatile` copy of `frame`: the exe loads `frame`
  into edi before the first test (`mov edi, [ebp+8]`) and keeps it across GetWaypoint; a plain `frame->position`, a
  reference or pointer to the position declared first, and a copy of `frame` at the top or inside the `if` all reload it
  after the call into ecx (177 bytes against 192). `waypoints.size()` in place of the first/last test is 13 bytes off.
- MovementController.cpp AdvanceAlongPath 0x00A63F40, `_ReadBarrier()`: the exe loads `*position` into xmm1 and the
  waypoint into xmm0 (`subps xmm0, xmm1`); without the barrier VC8 loads the waypoint first (`subps xmm1, xmm0`) for
  `heading = position->v; waypoint = waypoint - heading`, `waypoint - position->v`, `position->v` first, a `Vec` copy
  (1075 bytes) and `_mm_load_ps` (1032 bytes).
- Pathfinder.cpp Pathfinder::Step 0x00A4E1B0, `volatile int &flag`: the exe stores the flag over the dead `holder`
  argument slot (`mov [esp+0x24], eax`) and `push ebp` only after the first return; a plain local keeps it in ebp
  (480 bytes against 495).
- Pathfinder.cpp `ShouldCollapseTail` 0x00A4BA70, `IsObtuseTurn(Vector3 *...)` 0x00A4BB00, `CanCornerPass` 0x00A4C580:
  declared `bool` they set `al` only (`xor al, al`; 3 bytes shorter); the exe returns in eax, so they stay `int` and
  the callers test the low byte.
- AIMaster.cpp `inline __declspec(noinline)` on `Container12::GetBackNode` 0x0064A600 and `IsEmpty` 0x0064A610: as
  plain out-of-line definitions PopEvent 0x0064A8A0 uses what VC8 knows of IsEmpty's registers (`mov ecx, edx` and no
  `push esi` / `pop esi`, 2 bytes shorter). The handle's members all return `void *` and are shared by the event
  queue, CCArea and PlaceableStateTableCache, as an engine list template's members would be.
- ThreatTable.cpp `ThreatEntry *__restrict entry` in ForScript_UpdateThreatTable 0x00741D80: without it the
  `fcom qword [0x00ADE210]` moves below the `entry->id` store (10 bytes); computing the clamped threat into a local
  before the store: 16 bytes. The constant (0.0 as a double) written as the literal `0.0` lets VC8 keep it in a
  register (`fldz` once, `fcom st(1)`), and UpdateAndSort 0x00741AC0 changes (363 bytes).
- MapAbstraction.cpp Load 0x00A4A9F0, `new (&storage)` for the memory list, the sector list and the sector count: the
  exe keeps the list at [esp+0x18] (memory list: data / offset, then the sector list's `base`, then the sector count
  written over it) and its template-view temporary at [esp+0x28] for both reads. Plain locals give 8 bytes more frame;
  the memory list and the sector list in sibling `{}` scopes put the sector list at 0x28 and the template-view
  temporary at 0x18 (38 bytes); the sector list at function scope with only the memory list scoped keeps all four
  separate (48 bytes).

## src/Animation

Names:
- AnimWeightRequests.cpp `noinline vector<Request>::resize` 0x007F4CC0: SetRequest 0x007F4D10 changes without it.
- AnimationManager.cpp `noinline` list `push_back` / pair / `size` (engine list members): AddEvent 0x0080EFF0,
  TakeEventsFor and GetMemoryFootprint change without them.

Shared header or class:
- MovementAnimController.cpp `noinline ECDynArray<MovementAnimId>(const T *, unsigned)`: without it the
  s_runAnimIds / s_walkAnimIds initializers expand the constructor the exe calls (0x00A6CA90); ECDynArray.h defines it
  in the class.
- include/MovementAnimController.h `__forceinline Data::Data(AnimBase *)`: the MovementAnimController constructor
  0x00A69EC0 is 132 bytes against 453 without it.
- `extern template` declarations of `PoolString::resize`, `vector<...>::resize` and `SynchSafePointer::Get` in the
  units of src/Animation and src/Physics: each unit's callers expand the member without them (for example
  AnimBase::AddTree, PHYLoader::ReadPHYRoot).

Helpers the exe expands:
- AnimModelLods.cpp `__forceinline ClearLodMap`: Reset 0x00A67FC0 changes as plain `inline`.
- FacialAnimationPlayer.cpp `__forceinline MakeClosest`, `Slerp`, `BlendBonePoses`, `EvaluateBone`: ApplyPose
  0x0084F550 (registered NONMATCHING, 416 bytes); each one alone as plain `inline` leaves 1920 to 3054 bytes differing.
- ModelAnimation.cpp `__forceinline SampledEvent::Read` / `Emit` (and the `EventLookup` placement new): SweepEvents
  0x00815990 is 1427 to 1430 bytes with plain locals for the reader, against 1360.
- ModelAnimationTree.cpp `__forceinline AppendContribution` (two call sites, both expanded in the exe):
  CollectActiveClips 0x008149D0 is 1296 bytes against 1473 as a plain `inline` helper, which is called out of line.
- PartConfig.cpp `__forceinline ApplyDegreeTuningToPart`, `ComputePartLimitsInDegrees`: ApplyDegreeTuning 0x007F5FB0
  and ComputeLimitsInDegrees 0x007F6170 change.

Not explained:
- AnimBase.cpp `AnimModelLods *__restrict lods` in StopAnimation 0x00A606B0: 2 bytes (eax / ecx), also with the local
  plain or dropped.
- PartLookAtController.cpp Update 0x007F53E0, `new (&identityNormal)`, `new (&cross)`, `new (&stepAxis)` and the two
  `Quaternion::Quaternion(FromYawPitchRoll(...))` calls: the frame holds cross 0x20, limitAxis 0x30, the first
  quaternion temporary 0x40, stepAxis 0x50, then the identity / input axis vectors at 0x60, 0x70, 0x80; the else
  branch reuses 0x40 / 0x60 for the target axis and 0x80 / 0x70 for the current one. With the four axis vectors in a
  `{}` block, a plain `Quaternion tmp` in the `if`, assignments from `Quaternion::FromYawPitchRoll` and block locals in
  the else branch the code is the same size but the slots differ (51 bytes: the axis vectors land at 0x50 / 0x60 /
  0x70 / 0x80 in an order that does not follow declaration order). A plain `Quaternion` temporary without the block
  grows the function by 6 bytes. With `Quaternion::Multiply`, `Conjugate` and `Slerp` returning by value the
  Multiply temporary gets its own slot (frame 0xa8 against 0x98, 1594 bytes against 1591) because `stepAxis` stays
  alive; the tricks only dissolve if the Vector4f helpers (Normalized, Cross, GetYAxis, FromAxisAngle) change too.
- LookAt.cpp Update 0x006CAD80, `new (&directions[1])` for the product and the forward vector: a `{}` block holding the
  product and a later `const Vector4f forward(direction->v)` takes its own slot (frame 0x10 larger), so the product and
  the forward vector do not share. The mixed-type `VectorUA4f(const Quaternion *)` at +0x300 was left (no new operator). With by-value `Multiply` and
  `RotateVector(&tmp, &Quaternion::Multiply(rotation, offset), &axis)` the array can be dropped but the frame is still
  0x10 larger (a plain `tmp` and `forward` in any order or block); the exe keeps the product slot shared with
  `forward`.

## src/App

Names:
- CClientOptions.cpp `noinline vector<ECDynArray<ECString>>::resize` 0x005E7D80. `groupOptionNames.Resize(6)` in
  CClientOptions::CClientOptions 0x005E7DD0 gives 0 differing bytes; the target is named
  `std::vector<std::vector<std::wstring>>::resize`.
- Console.cpp `extern template vector<ECString>::empty()` (instantiated in GuiFSCommand.cpp): Update calls it out of
  line.

Engine list members: CClientExoApp.cpp (cursor `pair()`), EclipseGame_Main.cpp (cursor `pair()`, `list<ISceneInstance *>::push_back`).

Helpers the exe expands:
- Console.cpp `__forceinline TrimCommand`: ExpandNestedCommands 0x00841660 is 1207 bytes; the two uses written in
  place give 1191. Sites at weight 1/4 and 2; never expanded as plain `inline`.
- CClientOptions.cpp `__forceinline RegisterOption`, `FindOptionPair`, `FindOptionPairAt` (weight 1 and below): plain
  `inline` changes the constructor and ApplyChangedOptions 0x005E1370; RegisterOption written as a macro changes the
  constructor too.

Not explained:
- EclipseGame_Main.cpp EclipseGame::FrameStep 0x004025C0, `static volatile float s_smoothedFps`: the exe copies the
  static to a stack slot (`fld [0xC1D098]; fstp [esp+0xc]`) before computing `1 / frameDeltaSeconds` and reads the copy
  back; plain source uses the static directly (186 bytes against 194). An inline smoothing helper taking the static
  by value (any parameter order) or by `const float &` spills the `1 / delta` argument instead (20 bytes).
  Locals `previous` / `instant` / `fps` in any order, or a helper taking the smoothed value by reference, load the static
  after the division (194 bytes, the static's load and its stack copy differ) or give 192 bytes.

## src/Audio

Not explained:
- CContent_FMOD.cpp `FMOD::EventSystem *__restrict system` in CMusicThemeContent_FMOD::LoadTheme 0x005C27A0: the exe
  reads the vtable slot (`mov eax,[ebp]; mov eax,[eax+0x2c]`) before it stores `project = 0` and pushes its address;
  without the qualifier the store and push come first, at both `getProject` calls (34 bytes).
- CContent_FMOD.cpp ReverbChannelGroup_SetPreset 0x005C23E0, `if (0)` block with a `PoolCharString` and a
  `getReverbPreset` call: the exe's unwind map has the `tmp` entry (-1, ~string) and a second entry (-1, no action).
  Without the block the function is 986 bytes against 953 (the `_Tidy` stores on `tmp` stay); with `tmp` declared at
  function scope and assigned in the else branch 1060 bytes and two literals move.

## src/Camera

Helpers the exe expands:
- CameraControllerBase.cpp `__forceinline ReadCreatureHeight` (declared in CameraControllerBase.h; weight 1):
  plain `inline`, or written into UpdateTargetHeight 0x007EEA70, differs by 14 bytes.

Not explained:
- CameraRig.cpp CameraRig::ReleasePullIn 0x006C35A0, `static volatile float s_releaseRateMode2Scale`: without it the
  rate stays on the x87 stack (`fst; fmul [scale]` instead of `fstp; fld [scale]; fmul [esp+8]`) and the ClearPullIn
  tail is merged differently (384 bytes against 365). `*=`, a conditional expression and reusing the `nextPullIn`
  slot do not help.
  The exe's `acceleration` slot is also the slot of `speed` and `nextPullIn` (`[esp+8]`).

## src/Conversation

Shared header or class:
- CConversation.cpp `ECDynArray<Participant>(unsigned)` 0x007F17F0: the generic constructor uses the two-argument
  resize, so 0x007F17F0 and `vector::resize` 0x007F16B0 change without the specialization. A plain explicit
  specialization (not `inline`, so never expanded) matches.
- Cutscene.cpp `noinline list<Actor *>::push_back` (engine list append): without it CollectDependencies 0x007D7180 /
  0x007D7210 expand the `push_back` the exe calls. ActionShake::ActionShake 0x007DA990, LoadCurves 0x007D90A0 and
  CutscenePlayer::Load 0x007E1910 call `ECDynArray::Resize` (0x0063D330) and need no instantiation.

Helpers the exe expands:
- CConversation.cpp `static __forceinline SkipLine`: as plain `inline` it stays out of line and OfferReplies 0x007F1A40
  is 933 bytes against 1100. `ConversationFile::IsLineSkip` is a call in the exe, so it is not that member.
- Cutscene.cpp `static __forceinline InitStageCamera` with a `_ReadBarrier` in ActionJumpToCamera::Update 0x007DF2F0
 : the exe keeps `actor` in edx and reloads `player` from it in the
  default-camera branch. Without the barrier, or written in place with `stage.IsValid()`, the player load is shared
  (421 bytes against 427); as plain `inline` the helper is not inlined (63 bytes).

Not explained:
- Cutscene.cpp `RoundFloat(volatile float)` (`static inline`) in RealignOrientation 0x007D0850: the exe rounds |dot| to
  float twice through one slot and keeps the result as a double (`fabs; fstp [s]; fld [s]; fstp [s]; fld [s]; fstp
  qword [t]`), then compares the float cosine with that double. One rounding only (349 or 351 bytes against 357) for:
  `fabs(d)`, `fabsf(d)`, `(float)(double)fabsf(d)`, casts, a float local, a double local cast back to float, two
  float locals, a struct member assigned and read, `cos(half)` with a float `absd`, a helper taking `const float &`
  (the value then stays a float slot and the compare is `fcompp`), a by-value helper that passes its parameter on by
  reference, a one-float class built from the value, `(float)(fabs(d) * 1.0)`, a template Abs, and inline Abs helpers
  returning `(float)fabs((double)x)` or `fabs(x)`.
- Cutscene.cpp `inline double TimeValue(const volatile float &)` in ActionMoveSpline::Update 0x007D32F0: the exe loads
  `tLocal` before `start` (`fld [ebp+0xc]; fadd [esi+4]`); `tLocal + start`, a `const float &` alias and a
  non-volatile TimeValue give the other x87 operand order (12 bytes).
- Cutscene.cpp `_ReadBarrier()` in ActionJumpToPlace::Update 0x007DC720: removal changes at least one function; the
  difference was not recorded.
- Cutscene.cpp `_ReadBarrier()` in ActionJumpToCamera::ApplyLookAtPitch 0x007DE220: without it `actor` is reloaded
  before `stagePosition` is loaded (10 bytes).
- Cutscene.cpp `_WriteBarrier()` in CutscenePlayer::ApplyHenchmanActions 0x007DF120: without it the entry offset is
  loaded before the image pair (15 bytes). GenericRef filled member by member in four orders, an aggregate
  initializer and an entry reference: 23 to 244 bytes.

## src/Core

Names:
- ThreadManager.cpp `noinline deque<Task *>::front`: TaskPriorityMap::Front 0x004BC0F0 calls the deque's `front`
  (0x004A6380, named `std::deque<DADM::PacketBuffer *>::front`) from a `for` body under one `if` (weight 2), and
  TaskDeque::PopFront 0x004BC1E0 at weight 1/2, while a stock `deque::front` expands at weight 1: an engine member.

Helpers the exe expands:
- Pool.cpp `__forceinline GrowInPlacePool` in `ECPrivate::Pool::Reallocate` 0x004BA9D0 (715 bytes): as a member marked
  plain `inline` it stays out of line (501 bytes); with the body written into Reallocate the function is 686 to 690
  bytes. The exe stores the by-value parameter copy (`mov eax,[esp+0x18]; test eax,eax; mov [esp+0x18],eax` at
  +0xE2), which only an inlined call with arguments produces.
- Pool.cpp `static __forceinline PrintUnmarkedBlocks`: the two `switch` cases of Pool::DebugReport 0x004BA270 sit
  under the helper's threshold (4).
- Quaternion.cpp `static __forceinline RotateXYZ` (weight 1): plain `inline` leaves it out of line in all three
  RotateVector instances and RotateVector4.

Not explained:
- Quaternion.cpp Quaternion::Conjugate 0x004CBCB0, `Quaternion *__restrict out`: without it the first `fld [ecx]` is
  scheduled before `mov eax,[esp+4]` (6 bytes). A temporary `Quaternion(-x, -y, -z, w)` (71 bytes), a named local and a
  `const` member do not help.
- PooledList.h `volatile int count`: without it PushFront / PushBack (0x00A38430 / 0x00A38470) hoist `count++` above the
  `tail` / `head` test; the exe increments on both paths after it.

## src/Data

Shared header or class:
- TokenManager.cpp `noinline PoolString::reserve`: ReplaceTokens 0x005C7050 calls 0x004C1ED0 (unnamed, the string's
  `reserve`) from a `while` body of weight 4 while `ECString::operator+` 0x004C3360 expands the stock `reserve` at
  weight 1. It is an engine string member defined below its class (ECString.h).
- TokenManager.cpp `inline __declspec(noinline) RootAttribute::GetValueAddress`: without it the loop's second call in
  FindKeyOfObject 0x005C6550 is not removed; with one call (`roots->Next(pos)`) it is 130 bytes against 135 (the exe
  re-derives the list address from the map pointer after Next). The specialization's effect is same-unit knowledge of
  the body, not a weight.

## src/Game

Names:
- Equipment.cpp `noinline vector<EquipmentSet>::resize` 0x00798C30.
- CAppearance.cpp `noinline vector<ECString>::resize`: CAppearance::HeadModels 0x0074B010 is 1807 bytes against the
  registered size without the instantiation.
- CDataArrays.cpp keeps `extern template vector<float>::resize` (forwarder 0x00534B10, named
  `std::vector<float>::resize`).

Engine list members:
- CProjectileManager.cpp `list<unsigned int>::push_back` 0x00698C30, the cursor `pair()` 0x005389F0, and
  `extern template list<unsigned int>::size` (instantiated in CCObject.cpp; the call at 0x00679D61 goes to 0x007B51E0).
- CCCreature.cpp `noinline pair()` (Command / SubAction / multiset): GetMoveToLocationTarget, TurnToAngle, SteerDrive,
  MoveToLocation, OnGroupChanged, UpdatePerception, FindPerceptionNewcomers, UpdateAbilityEffectStatus change by 100
  to 400 bytes each; `noinline _Tree::clear` likewise.
  Without the three `pair()` instantiations (sizes against the exe): GetMoveToLocationTarget 173/167, SteerDrive 351/335,
  TurnToAngle 304/301, MoveToLocation 314/295, DefaultSet<unsigned long>::Erase 120/110, OnGroupChanged 519/503,
  QueuePerceivedOfGroup 220/204, UpdatePerception 880/875; the call sits at weight 1/2 in GetMoveToLocationTarget.
- CCCreatureStats.cpp `noinline pair()` and `list::push_back` (CooldownEntry): RemoveQueuedAbilityCommands,
  RefreshQueuedAbilities, CooldownManager::Find / Tick / `~` / FindOrCreate change by 41 to 328 bytes.

Shared header or class:
- CCCreature.cpp `template __forceinline ChunkPool<ChunkRecord8>::ChunkPool(unsigned)`: the LockedQueue constructor
  0x006B9CB0 calls the constructor (19 bytes) without it; a plain instantiation or none gives the same. CameraRig
  and PooledList call the same constructor out of line, so it cannot become inline in ChunkPool.h.
- CCPlaceable.cpp `PositionReference` (holds `const Vector4f &`) for CheckReach / InMeleeReach 0x0074D0A0: the original
  takes a by-value position parameter. `Math::Vector4f` by value: C2719 (aligned type as formal parameter);
  `const Vector4f &` parameters: InMeleeReach's load order changes; `Math::VectorUA4f` by value (copy-constructed from
  the Vector4f): compiles, but InMeleeReach is 298 bytes against 268 and needs `reinterpret_cast`s back to Vector4f.
- Vector3::CopyXYZ(const void *): the roughly 50 callers pass Vector3, Vector3f, Vector4f, float arrays and record
  fields (the member lives in `Math/Vector4f.h`, 0x004D4580); one float-triple type needs those types unified first.

Helpers the exe expands:
- CCCreature.cpp `__forceinline ReadPortraitFloat`, `CreatureProperties_GetFloat`, `ApplyModelGoreToNodes`,
  `CanTrack`: plain `inline` stays out of line in ApplySavedPortraitSettings, ResetPooledCreature,
  SetModelGoreThreshold and FindPerceptionNewcomers. ReadPortraitFloat carries two `_ReadWriteBarrier()`s.

Not explained:
- CCCreature.cpp MergeAttackResults 0x0069F530, barrier in the `a == 1` arm: the exe gives that arm's miss its own
  `ret 8` with eax still zero. Without the barrier the a == 1 miss jumps into the a == 4 test (35 / 92 bytes against
  95). Early returns, a switch with returns, a switch on r, a flat else-if chain: no. `else r = 0;`,
  `else return 0;` and `else return r;` give the `ret` with an `xor eax,eax` in front (97 bytes); `return r;` after the
  inner test: 92. A `r`-less form with plain `return a` / `return b` / `return 1` / `return 0` (the form of the
  decompiler listing) and the same nested as a `switch (a)`: 104 to 108 bytes.
- CCCreature.cpp GetSwingResults 0x006A40D0 barrier: 148 / 190 bytes against 194 (jump threading into the
  `cmp esi,4` branch). Early `return false`, nested return, one combined condition, a `bool any`: 17 to 148.
- CCCreature.cpp IsWithinCombatApproachRange 0x006A8380, `_ReadBarrier` before the facing subtraction (4 bytes, xmm0 /
  xmm1 swapped; a direct `_mm_sub_ps(tp.v, position.v)` and the other load order do not help) and
  `volatile s_combatApproachRangeExtra` (11 bytes): the exe stores the slack to `extra` and on the move-target path
  loads the static first (`fld [rangeExtra]; fadd [extra]; fstp [extra]`). With a plain static VC8 keeps the slack on
  the x87 stack across the branch (`fst [extra]; je; fadd [rangeExtra]`): the local-first operand order of
  dev/compiler_tips.md, "x87 operand order". The target position built by `Math::Vector4f tp(x, y, z)` gives the same
  bytes as the three member stores; `tp = Math::Vector4f(...)` for the ring centre calls `operator=` (325).
- CCCreature.cpp UpdateMapIconPosition 0x006A9480, barrier before `return &position.x`: 8 bytes (`lea` before
  `fstp st(0)`); an early return for `dt < 0`: 288 bytes.
- CCCreature.cpp LeaveCombat 0x006ABBF0, barrier after the flag read: the exe loads the template flag into al and
  tests it there (`mov al,[ecx+0xa]; test al,al`) with the combat data still in ecx for `WeaponsDrawn()`. A member
  test, a named byte and a `static inline` accessor taking the combat data all give `cmp byte ptr [ecx+0xa],0` (365).
- CCCreature.cpp RefreshMeleeRing 0x006AC510, `static_cast<MeleeRing *volatile &>(ring)`, `FixedArray<Place *>
  *__restrict placesPtr` and `StoreCornerAndGetPlace` (`static inline`): 8 bytes (the bounds `cmp` moves after the
  corner copy). Store before indexing, `places[i]` reference first, conditional reference: 13 to 27 bytes.
- CCCreature.cpp OnGroupChanged 0x006B8250, barrier after the `isHostile.Set` loop head: 47 bytes (without it
  `this` takes edi and the cached `groupHostility` ebx, the exe has ebx and edi).
- CCCreature.cpp FindPerceptionNewcomers 0x006B8540, volatile read of `other->position.x`, `volatile
  normalRangeSquared` and the `query` / `tracking` / `sight` structs: 4 / 876 bytes. Room id read after x, room id
  inline, SetXYZ for `to`: 13 to 344 bytes; `to` / `from` as plain locals in either order: 650 bytes.
- CCCreature.cpp OnAnimEventProjectileLoad 0x006B6F60, three barriers, `__restrict ammunition` / `proj` and the
  `RuleValues` struct: 11 to 31 bytes each (store order of the projectile fields).
- CCCreature.cpp CanLevelUp 0x006ACBC0, `__restrict` table and the `LevelUpScratch` struct: 264 bytes.
- CCCreature.cpp ApplyRootMotion 0x006A3150, `RootMotionModelPose` / `RootMotionVectors` structs (frame slot order):
  separate pose locals 20 bytes; all five as locals 28 bytes.
- CCCreature.cpp ForScript_RemoveItemProperty 0x006B3540 (`self = (CCItem *)propertyId`) and TriggerPerception
  0x006B32A0 (placement `bool` in `targetId`): the exe keeps the temporary in the dead parameter's slot (159 / 37
  bytes without). `ItemProperty property(propertyId)`, `static_cast<int>`, `AddPerceived(other, status != 0)`: no.
- CCCreature.cpp BuildFootDownSoundKey 0x006AAAA0, `(char *)this + footstepSoundMaterial`: 8 bytes (the material loads
  into ecx, not eax); `key[2] = footstepSoundMaterial` does not help.
- CCCreatureStats.cpp UpdateQuickbarUsable 0x0071D4A0, two barriers around `bar.entries.size() - 1`: the exe forms the
  active quickbar's address with its own `lea eax,[eax+ecx*4+0x14c]`, reads the size through it (`mov ecx,[eax+8]`),
  loads the cursor and subtracts with `add ecx,-1`. Without the barriers the address folds into the size load, the
  cursor is loaded first and the subtraction is `sub ecx,1` (61 bytes). The comparison in either order, no local,
  `count - 1`, an inverted test, a `static inline` size helper taking the map by reference and the whole comparison as
  one expression give the same.
- CCCreatureStats.cpp CooldownManager::FindOrCreate 0x0071D6D0, `noinline list<CooldownEntry *>::push_back`: without it the
  call is expanded (236 bytes against 209). Tried: the exe's else-if shape with the tail `push_back`, `missing ||
  !Contains` as one guard with the push inside, the creation block first and then the guarded push: all expanded.
- Equipment.cpp Equipment::FindLocationFor 0x00797EC0, `volatile item`: without it the parameter is cached in ebp and
  the exe reloads it from its slot at the call (168 bytes against 169); `for` loop, dropping `!found` from the loop test
  and a `found` flag declared outside the `if (owner)` scope (kept, it removed the `goto done`) do not change it.
  Dropping the `noinline operator[]` (0x007974D0) changes OnItemAdded by 24 bytes.
- ItemLocation.cpp ItemLocation::Remove 0x007619E0, `volatile limitStorage`: the exe keeps the limit in its frame slot
  and the count in ebx. Plain `limit` local, `count` declared first, a conditional expression and `min(count, limit)`
  all put the limit in ebx (3 to 9 bytes).
- SlotItemLocation.cpp GetItemAtLocation 0x007F5170, `_ReadBarrier`: the exe loads the size first and compares the slot
  from memory (`cmp [eax],edx`). `count > location.slot` loads the size first but compares the other way round; a
  size local with `<`, with an early return, through `GetItemCount()` and a one-expression form give 34 to 43 bytes.
- AtmosphereSky.cpp Recompute 0x0055BFA0, `volatile layout`: the exe loads the parameter into edi before the `dirty`
  branch. A single assignment before the branch and a guard `if (!dirty && ...) return;` both sink the load.
- CProjectile.cpp UpdateFlying 0x007E9170, `RemainingDistance`: written out in the `&&` expression with a local or with
  `Length(_mm_sub_ps(...))` the frame layout moves (207 bytes, 49 bytes smaller); one call site, kept as the helper.
- MeleeRing.cpp Claim 0x007CC2B0, `volatile iteration`: written as a plain `++step` with the loop test on `step`, 559 bytes
  against 562. PlacesCoveredBy 0x007CC730, `volatile circleCenter` alias: the plain `point` is 325 bytes against 313.
  MarkPerceivedBody 0x007CC870, the `scaled` struct: two plain float locals change the frame (617 bytes).
- CSSubActionHandler.cpp HandleCreaturesInTheWay 0x007A3810, `__forceinline ResolveBlockers` (one call site): its body
  written in place gives 514 bytes against the registered size.
- GameModeExplore.cpp GetObjectCursorName 0x0070CDA0, barrier: the in-party and `action == -1` tests merged as
  `inParty || action != -1` / `!inParty && action == -1` give 643 bytes without the barrier.
- TwoDimArrayCache.h `__forceinline` limit constructor: as a plain inline constructor the dynamic initializers of
  g_projectileCache 0x00AD3370 and g_appearanceCache 0x00AD2180 are 34 bytes against 132.
- CCAreaOfEffectObject.cpp constructor 0x007E5F10, `do` / `while` pointer loop over `unk480` / `unk44C`: 255 bytes with
  an indexed `for`, signed or unsigned index.
- CProjectile.cpp StickInTarget 0x007E79D0, `StickAttachment` struct: the frame is inverse 0x1C, offset 0x34, 12 unused
  bytes, rotation 0x50, the hook's spill 0x60, impactPos 0x64, spawnPos 0x74. As plain locals the rotation and the
  offset have the same number of references per byte and the rotation goes lowest, the two position vectors swap
  (409); `Quaternion rotation = *Quaternion::UnitW()`: 622.
- CSSubActionHandler.cpp StayNearObjectBand 0x007A49E0, `volatile subAction`, `volatile self`, the `BandState` struct:
  the exe loads `owner` into ebx and `subAction` into esi at entry and keeps the creature in the frame; the four frame
  words (outer range, inner range, creature, this) fill one 16-aligned block at esp+0x10 of a 0x14-byte aligned
  frame. Its sibling StayNearObject 0x007A48B0, plain source, reloads `owner` from its parameter slot and keeps its
  creature in esi. The plain body with a block-local `Math::Vector4f` (as the sibling has): the frame is aligned, but
  the creature is in ebx and both parameters are reloaded from their slots (240). The same body as a
  `static __forceinline` helper taking the handler and both parameters by value: 240; as a plain `static inline`
  helper it is called.
- CCObject.cpp GetOffscreenIndicatorPosition 0x006960C0, `ICamera *__restrict camera`: 15 bytes differ without it.
- CCObject.cpp OnAnimEventAnimationDone 0x00696C50, `goto fade` from the two animation-state tests: the exe places the
  fade return right after the second test (the first test jumps to it, the second falls into it). One `||` condition
  with the return in its block, and the inverted condition with the main path in the block and the return after it,
  both put the fade return at the end (119 bytes differ).
- CCParty.cpp UpdateSurvival 0x00631F30, `#pragma inline_depth(0)` around `survivalSet.set.clear()` (the exe calls
  0x006318E0, named `std::set<unsigned int>::clear`): with the party loop written as a `while` instead of the `for`
  (so the `for` weight is not carried past the loop) the clear is still expanded and the prologue moves `push ebp`
  (850 bytes against 787).
- CCParty.cpp MoveGroupTo 0x006389F0, `CCCreature *__restrict orient`: 11 bytes differ without it.
- EffectsManager.cpp EffectsManager::AddEffect 0x007A1920, `goto add`: `if (invalid == 0) { if (ApplyEffect(..) == 1)
  SetInvalidWord(1); } else if (invalid == 1) SetInvalidWord(1);` swaps ebx / esi / edi and loads the list before
  the effect (23 bytes); the condition as one `?:` expression: 270 bytes against 256.
- Journal.cpp WriteToSave 0x006ED770 and ReadFromSave 0x006F7290, `const Gff4::BlockRef *__restrict source` (three
  sites): the exe loads all three words of the returned BlockRef before storing the first. Without `__restrict`, and
  with `elem = *list.GetStructListElement(&tmp, i)` written directly, the loads and stores interleave (17 bytes in
  WriteToSave; each site alone changes its function).
- CCCreature.cpp ApplyRootMotion 0x006A3150, `model.position.Vector4f::Vector4f(currentModel->GetPlace())` /
  `model.rotation.Quaternion::Quaternion(currentModel->GetOrientation())`: written as assignments they build a
  temporary and copy (1297 bytes against 1208); as declarations `Vector4f modelPosition = currentModel->GetPlace();`
  / `Quaternion modelRotation = currentModel->GetOrientation();` the code is 1208 bytes with 20 bytes of slot
  differences. The three vectors as separate locals in all six declaration orders give the same 28-byte score, so the
  order does not decide their slots.

## src/GameModes

Names:
- GameModePartyPicker.cpp `noinline StageEntryArray::operator[]` 0x00765BF0: ApplyPartyChanges 0x00766C10 is 1165
  bytes against 1095 without it.

Engine list members:
- GameModeExplore.cpp `noinline vector<unsigned>::size`: RefreshObjectGlow 0x0070D2B0 and ClearAllGlow 0x0070D410
  change; `pair<list<Command *>::iterator, bool>::pair`: GetHostileTargetOfCreature 0x0070F2F0 (292 against 261);
  `noinline ECDynArray<CCCreature *>::operator[]`: PerformActionOnTarget 0x00712830 (1540 against 1452).

Helpers the exe expands:
- GameModeExplore.cpp `__forceinline DisplayGuiStatus` (ECString by value): plain `inline`, a named local and a
  temporary at the call all change BeginTargeting 0x0070BA30 (228, 321, 312 bytes against 313).
- GameModeExplore.cpp `__forceinline IsInsideAimedArea`: as plain `inline` it is not inlined (MarkAimedArea
  0x00710B90 is 636 bytes against 995).
- GameModeDialog.cpp `__forceinline IsSpeakerVoiceFinished`: as plain `inline` Update 0x0068DDD0 is 1014 bytes
  against 1147.

Not explained:
- GameModeExplore.cpp GetObjectCursorName 0x0070CDA0, `_ReadWriteBarrier()` before `Assign(L"invalid")`: all three
  `standard` arms call ECString::Assign 0x004C2AD0. The flags&4 arm has `mov ecx,edi` hoisted above its branch (shared
  with `attack`), the in-party arm has its own `push; mov ecx,edi; call`, and the `action != -1` arm jumps back into the
  in-party arm. Without the barrier the else-standard is merged into the flags&4 block (645 bytes);
  `isInParty || action != -1`, `!isInParty && action == -1` and `else if (action != -1)` give 24 to 341 differing
  bytes.
- GameModeLoading.cpp UpdateGameLoad 0x006C76F0 and UpdateAreaListSwap 0x006C8800, `goto resetStep` (two per
  function) into a reset block placed between two cases: the reset call written in each `else` branch changes both
  functions.

## src/GUI

Names:
- FloatyLayer.cpp six `noinline vector<...Floaty *>::resize` instantiations: `items.Resize(first + count)` in
  `FloatyPool<T>::Grow` matches all six Grows (0x0063D340..) without them, but removing them flips
  FloatyLayer::Update 0x0063E5B0 through a declaration-count tie: two stack loads swap at +0x190.
  `tools/declcount_probe.py` shows that Update matches at k = 1 3 5 7-12 15-16 18-61 extra declarations there, but not
  at 0.
- GuiMovie.cpp `noinline vector<GFxValue>::resize` 0x00519A20 (`ProcessAddTokenObserverBatch` 0x0051A8B0).
- GUIPaperdoll.cpp `noinline vector<TattooEntry>::resize` (`BuildTattooList` 0x00804390).
- DragonAgeGUISystem.cpp keeps `extern template vector<float>::resize` for the shared map creature positions (forwarder
  0x00534B10, named `std::vector<float>::resize`).
- PortraitRenderer.cpp PortraitRenderer::Setup 0x007F3E20, `_ReadWriteBarrier()` before `s_counter++`: the exe loads the
  name prefix 0x00C11C48 after the store of `scene`, i.e. it treats the prefix as a variable the store through `this`
  could change: a variable with external linkage. With `const wchar_t *s_namePrefix = L"portrait_";` at namespace
  scope and `textureName = (s_namePrefix + GetTag(sourceCreature)) + s_counter++;` no byte differs and the barrier is
  gone. daocheck then only reports the name, which the address library has as the function's local static
  (`PortraitRenderer::Setup::s_namePrefix`). It goes by renaming 0x00C11C48 to a namespace-scope variable or a static
  data member (a data rename). With the barrier removed and the local static kept, the load of the static moves above
  the store (13 bytes differ); folding the counter into the expression keeps the counter load in place but not the
  prefix load.

Engine list members:
- GUIPaperdollScene.cpp `pair<list<DirectoryEntry>::iterator, bool>` (`HandleMessage` 0x007BB090) and the three
  `HeadPreset` vector destructors (`~HeadPreset` 0x007BC080); GUIScreenshots.cpp the same pair (`RefreshData`
  0x00721C30); ScaleformManager.cpp the set-insert pair for
  seven functions from `SetRunning` 0x005118C0 and the string-list pair for `LoadAtlasDescriptors` 0x00515A70;
  ScaleformRenderer.cpp `PoolCharString::assign` for `LoadShaders` 0x00A21860.

Helpers the exe expands:
- GUIPaperdollScene.cpp `static __forceinline GetPropTotal`, `WriteAbilityList`, `WriteHeroicStats`, `WriteHeroStats`:
  as plain `inline` they come out of line differently (`WriteHeroStatsXml` 0x007B8ED0 shrinks from 6425 bytes to 120
  to 6377). WriteHeroStats written into its only caller (also inside an extra block) swaps the stack slots of
  `filePath` and a string temporary (13 bytes differ). The CameraWorkspace accessors (`UpdateCamera` 0x007B38A0) and
  `ReadUniqueValues` (`ReadCharFile` 0x007BA7F0) also change their callers as plain `inline`.
- GuiFSCommand.cpp `static __forceinline TrySetModuleName` (one caller, GetCurrentModuleName 0x0051EE10): written in
  place (if / else, or an early return) the two `SetVariable` result slots share one stack slot; the exe keeps them 4
  bytes apart (frame 0x44 against 0x40, 31 bytes differ).
- DragonAgeGUISystem.cpp `static __forceinline ShowRequestedScene(gui, sceneId)`, the whole body of its only caller
  `ShowScene` 0x0060AEB0: written into ShowScene (calls through `this`), `sceneId` moves from ebp to ebx (47 bytes
  differ from +0x3B on); the exe keeps the inlined parameter copy in ebp.

Not explained:
- GUIPaperdoll.cpp GUIPaperdoll::LoadHeadPresetFile 0x00809F50, a `_ReadWriteBarrier()` before each of the two
  string-list loops: the exe loop reloads `data` / `offset` at its top (0x00809FE0, `cmp ebx,[edx+eax]`). Without the
  barriers the function is the same instruction for instruction with `file` and the loop index exchanged between esi
  and ebx (687 / 2735 bytes differ). One index declared at function scope for all six loops: 743; for the two string
  loops only: 687; `names.Count()`, `ReadCount(data, offset)`, `ListPointer::Count()` or `*HeaderAt(data, offset)` as
  the loop condition: the loop is rotated (3049 bytes against 3033).
- ScaleformManager.cpp the `if (0)` fallback of the image-info creation (`GPtr<GTexture>`, `GImageInfo`) and
  D3DPixelShader.cpp the `if (0)` block with two `std::string` locals in the compiling constructor: daocheck sees no
  difference without them (the three dead unwind entries 0x00BA398C, the two at 0x00BDE5A4 are data), so only the
  unwind tables can tell; no source form with live code was found that makes those entries.

## src/Input

Shared header or class:
- InputBinding.cpp `inline __declspec(noinline) InputBinding::FirstKey` / `SecondKey` (0x008910E0 / 0x008910F0): the exe
  calls them from every caller, also at weight 1 (IntValue, FloatValue), so they are not inline candidates. Defined as
  plain members (no `inline`) every caller matches except `Input::AxisPair` 0x00892670 (276 bytes against 278): with
  the body seen it keeps `&axisKey` in edx across the FirstKey call, the exe reloads it (`lea eax,[esp+0x20]`), so
  AxisPair's translation unit did not see the bodies.
- InputMapper.cpp `noinline list<unsigned int>::push_back` (engine list append); InputBinding.cpp declares it
  `extern template`. The calls at 0x00892265 and 0x008922FC go to 0x00698C30; the cursor constructor call at
  0x0089237E goes to 0x005389F0.

Helpers the exe expands:
- GroupedInputMappings.cpp `GroupedInputs::GroupedInputs` 0x00894140 (835 bytes) passes temporary strings to
  `RegisterNamedMember` (SmartData/Attribute.h, `__forceinline`) by `const ECBase::ECString &`. Writing the five blocks
  in place gives 865 bytes and adds a /GS cookie.
- GroupedInputMappings.cpp `static __forceinline BindVariants` (the 16 blocks of the two binders; the exe expands each
  at every site).

## src/Network

Engine list members: CNetLayerWindow.cpp `noinline` cursor `pair()` and `list<unsigned short>::push_back`.

Not explained:
- CNetLayerWindow.cpp `__assume(index > count)` in DeliverNextMessage 0x00A42570: without it ebx / ebp swap (886 bytes
  against 889; `channel` lives in ebp instead of ebx). The fragment index declared in the `for` statement: the same.
- CNetLayerWindow.cpp `int &out = result` in IsInWrappedRange 0x00A418C0: a plain body matches itself, but its callers
  get its register usage (ReceiveFrame is 858 bytes against 855). `GetBufferPool` (`static inline`) in
  ReceiveFrame.

## src/Online

Shared header or class:
- OfferManager.cpp `noinline PoolString::resize` 0x004C3F90: the only unit that emits it (the others declare it
  `extern template`); a plain instantiation inlines it into DecodeObfuscatedString (423 bytes against 399). Ten other
  units call it out of line too: an engine string member.
  The decoding loop written as `while` (increment at the end of the body) instead of `for`: still 423 bytes.

Helpers the exe expands:
- OnlineFeatures.cpp `static __forceinline CopyNarrow` with `#pragma inline_depth(0)` in UnlockAchievementByIndex
  0x0047DAC0 (402 bytes): with `strcpy` written in place `c_str()` is called out of line under the pragma (21 bytes);
  without the pragma the string constructor / destructor calls the exe keeps are inlined (413). The narrow string's
  destructor is expanded at weight 1/8 (three guards) without the pragma and with `strcpy` in place; the exe calls it
  (0x004013F0). `ECString::GetLength` stays `__forceinline` in include/ECBase/ECString.h because under the pragma only
  `__forceinline` still inlines it (407 bytes against 402 as plain `inline`). UnlockAchievementByName matches either
  way.

Not explained:
- OnlineFeatures.cpp `WriteStringField` / `WriteEmptyFields` (`__forceinline` structs) in SaveProfileAddinList
  0x0047BF60: the exe builds two empty-string temporaries in one stack slot with no /GS cookie. Named block locals add
  a cookie (567 bytes against 543); `&ECBase::ECString(L"")` temporaries get two slots (535); an inline helper is not
  inlined, a `__forceinline` one with a named local adds the cookie.
- ContentManager.cpp gotos in RefreshPurchaseState 0x004AB470: `&&` and nested ifs give 839 bytes against 838 (the exe
  pushes ebp after the two guards and pops it before the downloads loop; ours pushes it before the guards). The add-in
  loop as `for` with the purchase id fetched before it: 830 (the exe fetches it after the count test).

## src/Physics

Names:
- PhysicsScene.cpp `noinline pair<multiset<PhysicsActor *>::const_iterator, bool>::pair` (the set cursor's constructor,
  defined below its class in the original): FetchResults 0x00822E20 and DefaultSet::Find / Erase change without it.

Shared header or class: see the `extern template` entry in src/Animation.

Helpers the exe expands:
- PHYLoader.cpp `static __forceinline ReadPhyCookedData`: ReadPHYShape 0x00589DB0 (the helper stays out of line).
  The mesh case falling through into one convex case that reads the cooked data: 1924 bytes against 1382.
- PHYToBlueprintBuilder.cpp `static __forceinline SetNodeRigidBodyName`: EndCollisionObject 0x005B00D0 is 255 bytes
  against 254 written in place (`data.Get()` is evaluated after the pushes).
  A block with a named `separator` local and a `rootName` reference taken before the call: 281 bytes.
- PhysicsActor.cpp `__forceinline AddDescShape`: Create 0x00820470 changes, also with `desc.shapes.pushBack` in place.
  As plain `inline` the helper is called (2314 bytes against 2468). `desc.shapes.pushBack(shape)` or the SDK's
  `push_back` in place: 2468 bytes, the expanded `reserve` stores `memEnd` through `lea edx, [esi + edi]` where the
  exe has `add edi, esi` (one register choice); `pushBack(shapeDescs.Back())`: 2484.
- PhysicsActor.cpp `static __forceinline Normal` / `NegatedNormal`: GetRandomPointAndNormalInShape 0x0081D190 is 2336
  bytes against 2292 in place.

Not explained:
- PhysicsScene.cpp `*(const __m128 *)end` in RaycastAllSegment 0x0082E420: `_mm_load_ps(end)` gives 4 bytes of
  difference.
- PHYLoader.cpp `(jointData.*readVec3)(...)` in ReadPHYJoint 0x0058A550: a direct call takes the declaration's
  `noalias` (4592 bytes against 4640).

## src/Rendering

Names (the exe calls the resize; the body is the vector's `resize(n)`, expected to be `ECDynArray::Resize`):
- LightState.cpp `noinline vector<Float4>::resize` 0x0046C420.
- ShaderConstantTable.cpp `noinline vector<ShaderParameter>::resize` 0x0087B420.
- D3DPixelShader.cpp `noinline vector<ShaderMember>::resize` 0x008727A0.
- ObjectNodeCloth.cpp `noinline vector<RangePair>::resize` 0x00564E90.
- VertexElement.cpp `noinline vector<StreamIndices>::resize` 0x0053B720: `groups.Resize(n)` in
  GroupVertexElementsByStream 0x0053B750 gives 0 differing bytes; the target is named
  `std::vector<std::vector<?>>::resize(unsigned int)`.
- SpeedTreeForest.cpp `noinline vector<float>::resize` 0x00534B10 (named `std::vector<float>::resize`).
- GraphicsStructures.cpp `extern template vector<unsigned int>::resize` (0x0063D330): BuildPrimitiveBlueprint
  0x00557590 flips (dev/decl-count-flaky.txt) when it is removed.
- ModelHierarchyReader.cpp `noinline vector<AgeMapKey>::resize`, `<TriangleIndices16>`, `<ModelExport>` (0x0058E340,
  0x0058E290, 0x0058E370): `Resize` at the four sites gives 0 bytes differing in ReadNodeAgeMaps 0x0058EB90, ReadExport
  0x0058F690 and ReadSpawnVolumeMeshData 0x0058F8E0; the targets are named `std::vector<...>::resize`.
- MaterialObjectInstance.cpp `noinline vector<VectorUA4f>::resize` and `vector<MaterialTextureDeclaration>::empty()`:
  `Resize` and `IsEmpty` give 0 bytes differing in SetVector4ArrayParameter 0x004F4780 and HasTextureParameters
  0x004F2990; the targets 0x0046C420 and 0x00648C30 are named `std::vector<Math::Float4>::resize(unsigned int)` and
  `std::vector<Math::CollisionOutputParameter>::empty`.
- ISceneInstance.cpp `#pragma inline_depth(0)` around ClearObjectList: `objects.Clear()` (`ECList::Clear`) gives 0 bytes
  differing in DetachAllObjects 0x00538C00; the target 0x005484B0 is named `std::list<?>::clear`. A plain
  `objects.clear()` after the detach loop is expanded (128 bytes against 89).
- MaterialStateBuilderXML2.cpp `#pragma inline_depth(0)` in EndElement 0x0050E4F0: the exe calls Stub::ReturnMinusOne
  0x004E13D0 for the sampler stage reset and `std::vector<ECBase::ECString>::empty` 0x0051D2C0 (the folded
  `IsEmpty`) for the stack test.
- IGraphicsInternal.cpp `__pragma(inline_depth(0))` before the DefaultSet iterator pairs in Find 0x00528A30, Erase
  0x005293D0 and MarkMixGuiMoviesDirty 0x0052BBA0: the pair's default constructor is called out of line (the cursor
  blocker under "Engine list members").

Helpers the exe expands:
- GraphicsStructures.cpp `__forceinline SetPrimitiveVertexElements` (five call sites): plain `inline` changes
  BuildTriangleMeshBlueprint 0x00556D50, BuildPrimitiveBlueprint 0x00557590 and CreateCapsuleMesh 0x00557B50.
- Morph.cpp `__forceinline AllocStringList` (two call sites): as plain `inline` the first site, weight 1/2 after the
  `name.empty()` return, is called (Write 0x0056FA20, 1456 bytes against 1483); the second, after the part-name `for`
  loop, is expanded.
- MorphBuilderXML.cpp `__forceinline AppendMorphName`: plain `inline`, with or without the tint branch, is called in
  Load 0x005895D0 (918 bytes against 974). A plain `inline` entry helper taking the list and the string by value is
  expanded but computes the list address before the string's (20 bytes); `push_back` of a named local string: 32 bytes
  (the string's slot +0x50 against +0x40).
- ModelHierarchyReader.cpp `inline __declspec(noinline) ReadUInt16At` 0x0058C600 (three calls, all in
  ReadSpawnVolumeMeshData): as a plain function its caller uses the callee's register usage (465 bytes against 477).

Not explained:
- Morph.cpp CheckedMorphVector's byte-offset view in NodeInfo::WriteXML 0x0056B500: `value[i]` (or
  `RawFirstRef()[i]`) in a `for` or in the `if` + `do`/`while` loop gives `add ecx, eax` for the exe's
  `lea edx, [eax + ecx]` (3945 bytes against 3948, 1833 differ).
- MorphBuilderXML.cpp MaterialObjectInstancePropertiesBuilder::StartChildElement 0x005882D0, the first attribute
  iterator built from `end()._Mynode()->_Next`: `Cursor(attributeMap->begin(), true)` (also through a named iterator or
  a member assignment) loads the list head into ecx for eax (6 bytes); `First()` and `Begin()` are out by 250+.
- MorphBuilderXML.cpp `float *__restrict dst` in CopyFloatVector3 0x00587F00: without it the first source load is
  scheduled before the destination load (7 bytes). ReadFloatVector3 0x00587F20 passes its own return pointer through
  and returns it, as a by-value return of both would; not tried (signature change in Gff4/StructReader.h and
  Gff4/ReadFloatVector3.h).
- Graphics_ProvideMatrixParameter.cpp ProvideRemoteMaterialParams 0x004F8F50, `alpha` placed with `new` in the
  `renderContext` argument's slot: a plain local, declared first, last or between the other two floats, gets its own
  slot (frame 0x28 against 0x24; 41 to 106 bytes).
- Graphics_ProvideMatrixParameter.cpp ProvideTextureParameter 0x004F8CE0 and IGenericMeshFrustumCuller.cpp
  CShadowCasterCuller::TestNode 0x00A24E80, `goto`: a `return` in place of each `goto` changes both (227 bytes against
  162; 732 against 715).
- Object.cpp `noinline` `vector<TrackCursor>::resize` 0x0054C880 and `vector<ExportValue>::resize` 0x0054C920 (named
  `std::vector<?>::resize`), `vector<ClipContribution>::resize` 0x0054B2A0 (named
  `std::vector<Animation::ClipContribution>::resize`) and `vector<MeshLightmapRecord>::empty` 0x00543F80 (named
  `std::vector<?>::empty`); `vector<BlendNode>::resize` and `list<ObjectNode *>::push_back` were not measured.
- Object.cpp `ClearObjectNodeQueue` (`#pragma inline_depth(0)` around `q.clear()`): `queue.Clear()` (`ECList::Clear`)
  is byte-identical in SetFacialAnimationPlayer 0x0054BCC0 and AddMorphTargets 0x0054EE40, but its target 0x005484B0 is
  named `std::list<?>::clear`.
- Object.cpp `OutOfLineVectorSize` (`#pragma inline_depth(0)` around `v.size()`): `animationTrees.GetSize()` is
  byte-identical in TakeOverFrom 0x0054E180; its target 0x0067D390 is named `std::vector<unsigned int>::size`.

Helpers the exe expands (as plain `inline` each is called out of line):
- RenderCommandProcessorTask.cpp `template <class T> __forceinline Read` (PlayCommand 0x00A1EDA0, 3008 bytes against
  2864): one call per decoded word in a 40-case switch.
- include/Renderer/SubmissionQueue.h `__forceinline AddAllItems`: as a plain in-class member the derived `AddAll`
  bodies (folded with 0x004696D0) become a 5-byte jump.
- ObjectBlueprint.cpp `SetDefaultObjectName` (Instantiate 0x00568590, InstantiateAsCrust 0x00567F80),
  ObjectNodeEmitterSpriteLinked.cpp `ScaleAxis` (Fill 0x005850E0), ObjectNodeVFXMesh.cpp `BuildIndexedBatch`
  (ReplaceMesh 0x0055BC10, 876 bytes against 908), ObjectNodeWeapontrail.cpp `TransformPoint` and `BuildTrailGeometry`
  (UpdateTrail 0x005B0F60, Instantiate 0x005B1A60), PerspectiveCamera.cpp `transform` (GetFrustumCorners 0x00A25C00,
  866 against 996).
- Single call sites written in place: ObjectNodeEmitterSprite.cpp `PackParticleColor` (FillQuadsStandardVertex
  0x00550860: 1303 bytes against 1299 with four locals or one expression; the colour packing matches, the following
  axis scaling is scheduled differently); ObjectNodeWeapontrail.cpp `ShiftTrailHistory` (UpdateTrail: 2232 against
  2229, the retained count is kept in a stack slot).

Not explained:
- ObjectNodeBlueprint.cpp UpdateNodeTree 0x00571670, `__assume(first <= last)` before the child count: without it, and
  with `children.size()` or `InlineSize()`, the first / last registers swap (6 bytes); `Count()` gives 55.
- ObjectNodeEmitterMesh.cpp Render 0x00583640 / RenderPasses 0x00583960 `goto one` and ObjectNodeEmitterSprite.cpp
  `PercentLifeElapsed` `goto dead`: `age < 0 || (fraction = age * inverseLife) >= 1` gives 772 bytes against 787 and
  1293 against 1299.
- ObjectNodeEmitterBlueprint.cpp EvaluateAgeMap 0x005607C0, `volatile upperBlue`: the exe copies w, z and y of the lower
  and upper key to float slots before the first store to `outRgba` (which may alias a key) and computes each blend at
  its store; only the z blend loads the upper term first, and its two slots are exchanged the same way. Without the
  volatile only that z order differs (4). Blend expressions passed to an inline four-float setter, also through a
  nested inline blend, are computed before the stores (500 bytes against 534); eight by-value floats to one inline
  helper give the copies and the late blends, in x..w order and without the z exchange (12).
- ISubmissionOperation.cpp SubmitBatched 0x00470EB0, `volatile` reads of `nodeIndex` (index of the next node, loop test):
  both plain is 6 bytes (the exe loads `nodeIndex` before the node array pointer in `nodes[nodeIndex + 1]`, and the
  loop test loads it into a register before comparing with the count). `nodeCount > nodeIndex` fixes the loop test only
  when the first read is plain too (5 bytes, register order of the array address); with the first read volatile the same
  test form differs (2). `nodes[nextIndex]`, `*(nodes + nodeIndex + 1)`, `(&nodes[nodeIndex])[1]`, `(nodes + 1)[nodeIndex]`,
  a `const` pointer, an `int` index and a swapped declaration order of `nodeIndex` / `batchStart` give the same bytes.
- D3DSwapChain.cpp SaveToFile 0x00879750, `volatile` read of `region.x`: plain is 33 bytes (the exe loads y, then x; stores
  top, bottom, right, left). Locals for top / left / right / bottom in six store orders give 33, 46 or a different size
  (1541 to 1546: x and y are hoisted before the region test).
- SpeedTreeForest.cpp FillLeafMeshVertices 0x0052C8E0, `volatile` reads of `cornerNormals`: plain is 3 bytes (operand order
  of the three element addresses `[eax + ebx + 4]`); `1[...]`, `[1 + i]` and `*(p + i + 1)` forms give the same bytes.
- SpeedTreeForest.cpp BuildGeometry 0x005339E0, `volatile` read of `kind`: plain keeps `kind` in a register (833 bytes
  differ; the exe reloads it from the argument slot for the `or` into `kindMask`). Moving `kindMask |= kind` after the
  vertex element allocation gives the right size and 110 bytes of register differences.
- DDSResourceHelper.cpp CreateCompressedCubeTextureFromDDS 0x0084BD50, `volatile` reference parameter of CompressedSize:
  plain value, `const &` and `&` give 114 bytes; dropping the separate `initialHeight` local gives 98 (the exe keeps the
  height in `esi` with a copy in its stack slot, loaded after the device vtable).
- ObjectNodeMeshBlueprint.cpp Instantiate 0x0057D010, `_ReadWriteBarrier` at the `defaultHidden` flags update: without it
  14 bytes (the exe computes the adjusted `this` for the store before the OR). `IRenderableNode::SetRenderFlag` and a
  `render->flags |= 0x400` form change the whole frame (1068 bytes against 1050). ApplyMorph 0x0057D940: removing either
  barrier regresses the NONMATCHING difference (1267 / 1908 bytes).
- MaterialPass.cpp BuildConstantRanges 0x00504F10 (hack match): with plain locals (no cursor struct, no volatile) and the
  type switch written as an inline helper `bool Classify(int type, bool &isFloat)` the whole control flow matches and the
  frame is 8 bytes smaller (0x3C against 0x44; 384 bytes differ). The exe keeps two float variables: `floatFlag` re-read
  from its slot in the skip and default arms, and `currentFloat` assigned 1 in the float arm (`mov dl, 1` then the store),
  so the arm shape is `currentFloat = floatFlag` / `floatFlag = currentFloat = true`; without an escaping reference the
  compiler folds the first to 0. The `vertex` argument and the `parameters` pointer are read from their argument slots at
  each use; the helper version caches `vertex` in `bl`. The frame has two 4-byte slots (0x2C, 0x30) the helper version lacks.
- ISubmissionOperation.cpp SubmitBatched 0x00470EB0: `int nodeIndex` (helper parameter `int &`) gives a signed loop test
  (`jl` against `jb`); `int` only for the index with `unsigned nodeCount` gives the same 6 bytes as unsigned.
- D3DSwapChain.cpp SaveToFile 0x00879750: writing the `async` block's form (`region.width += region.x`, then the four stores,
  or the direct `x + width` forms) in the second block gives the right size and 47 to 55 bytes starting at +0x44: the plain
  reads of `region` are hoisted above the `async` test, which the exe does not do.
- ObjectNodeEmitterBlueprint.cpp EvaluateAgeMap 0x005607C0: with `upperBlue` plain, the four spellings of the z blend
  (both operand orders, weight first) and moving the `lowerBlue` / `upperBlue` declarations or dropping either local give
  the same 4 bytes, or 267 to 272 when a local is dropped.
- CSpeedTreeWind.cpp LoadWnd 0x00A57680, `GustDuration` pair: two separate `float` locals in either order give 2246 bytes
  against 2286 (the exe keeps both as one 8-byte frame object whose addresses are passed as defaults).
- XMLToGff4Converter.cpp ReadXMLJoint 0x005A5620, the `joint` and `vectors` structs: six 16-byte vectors with equal
  reference counts in a frame over 128 bytes; the exe's order is normal1, axis1, normal2, axis2, anchor2, anchor1, an
  order of ties (dev/compiler_tips.md, "Stack-slot order of locals").
- XMLToGff4Converter.cpp ReadXMLModelNodes 0x005A62B0, four barriers (`_ReadBarrier`, two `_WriteBarrier`,
  `_ReadWriteBarrier`): they keep calls of linker-folded functions apart (dev/compiler_tips.md, the barrier sections).
  The calls after the barriers go to ReadXMLNamedNode 0x005A2830 (NodeLightProbe, NodeUsePoint, NodeSnaptoPoint,
  NodeEmitterTarget) and ReadXMLNodeTerrain 0x005A2360 (NodeTerrain, NodeGUI): the exe's four and two sites call one
  address, so the original most likely had separate functions with identical bodies that the linker folded; without the
  barriers VC8 merges the identical call tails. Only separate source functions would replace them.
- XMLToGff4Converter.cpp `SetCookSource` (two overloads, one call site each, CookPHYMeshShape 0x005996E0): plain
  `inline` gives 858 bytes against 1138 (calls); both bodies written in place give 1132 (the loads of `vertexList` and
  `indexList` move to the function entry instead of after the constructor; the exe loads `indexList` first, then
  `vertexList`, at each use). ReadXMLJoint 0x005A5620 with plain locals instead of the two structs: 2764 bytes against
  2695, the parameter `node` keeps a stack copy in the exe (`mov [esp+0x30], edi`).
- Graphics_ProvideMatrixParameter.cpp ProvideRemoteMaterialParams 0x004F8F50: the exe puts `alpha` in `renderContext`'s
  slot, `invertFresnel` in `usageId`'s slot and `fresnelFalloff` in a new one; the six declaration orders of the three
  plain floats (frame 0x28 against 0x24) all give one parameter slot used (score 41 to 46), and a `{}` block around
  them gives the same.

## src/Resources

Names:
- ErfSource.cpp `noinline vector<Resource>::empty()`: ErfSource::LoadDirectory 0x004D16B0 compiles byte-identically with
  `resources.IsEmpty()`, but the target 0x00648C30 is named `std::vector<Math::CollisionOutputParameter>::empty`.

Engine list members (each removal measured): FileAccess.cpp `list<DirectoryEntry>::push_back` (FindFiles 0x004C97C0),
GdaStore.cpp the `ECString` cursor `pair()` (LoadEnvironmentTables 0x004E0EA0), the `Entry *` cursor `pair()` (the
unannotated `ECList<Entry *>::front` 0x00697BF0, 21 bytes), `list<Entry *>::push_back` and `size` (GetEntry
0x004E1140, ReleaseReference 0x004E1210), M2DA.cpp the cursor `pair()` (AddMatchingParts 0x004ECC90), ResMan.cpp the
cursor `pair()` (ListNames, ResolveFilePath, LoadRimTextures, FindResource) and `list<ResourceSource *>::push_back`
(IndexSourceByType 0x004C7C50).

Shared header or class:
- File.cpp `template <> inline __declspec(noinline) Map<unsigned int, Gff4::Block *>::Begin` 0x004D9840: out of line in the exe
  while Map.h defines it in the class.

Helpers the exe expands:
- File.cpp `static __forceinline ShiftRange` (ShiftData 0x004DC930): the plain `inline` helper is called even at weight
  1/2. Written into ShiftData the first `delete children` weighs 1/8 (two return guards and `if (children)`) and is
  called; the exe expands it, as the helper's own weight 1/4 does. `pos >= size || !OffsetInRange(...)` as one guard
  (1/4) is still called and loses the exe's separate return block.
- File.cpp `static __forceinline AdoptChild` (ConvertValue 0x004DCF00): written in place it is the same size, 186 bytes
  differ (the zero register is ebx instead of esi), with or without a block.
- File.cpp `Gff4::RootedFile::Load` 0x004DF3E0, `void *volatile image`: without the volatile the image pointer is in ebx
  and `dataOffset` in edi (the exe has them the other way round, 21 bytes). Tried: the image passed straight to
  `ImageView`, `ReadTemplates(void *)` and `static_cast<const char *>(image)`, the header cast declared after the
  validity test, `dataOffset` declared before `if (ok)`, `TemplateView` at function scope: the register choice is the
  same or worse (53, 96).
- File.cpp `GetStructListElement` 0x004DB2E0, the volatile alias of `child`: without it the stores are right but the
  type word is loaded into esi and the child into edx (8 bytes); the six orders of `SetStructListRef`'s parameters and
  three direct member stores (117 bytes) do not change it.
- File.cpp `Block::SetChild` 0x004DC530 and the end of `ConvertValue` 0x004DCF00, the `_ReadWriteBarrier`: without it the
  erase path ends in a jump over the insert path (332 bytes against 336; 1065 against 1045). The straight
  `if (found.valid) {...} else if (child) insert` shape moves the registers of the iterator and the child as well
  (ebp/edi exchanged) and the insert block.
- File.cpp `Map<unsigned int, Gff4::Block *>::Begin` 0x004D9840 without `noinline`: the specialisation still matches;
  only ShiftData 0x004DC930 changes (591 bytes against 567), its call to `Begin(Iterator &)` is expanded.
  ShiftRange written into ShiftData (guards: pos, end >= 0, end < size, `if (children)`, weight 1/16) with the
  plain `inline` Begin: 553 bytes against 567, Begin still expanded; so the exe's weight at that call is below 1/16, or
  Begin's threshold is above it; no further guard exists in the exe's body to account for it.
- RIMTree.cpp `HasNoChildren` 0x00A58D40, the `_ReadWriteBarrier`: the exe loads the size into ecx, zeroes eax, tests and
  `sete al` (11 bytes); `size() == 0`, `empty()`, `!n`, `n ? false : true`, an `int` local and a `bool` local all give
  `cmp [ecx+0x24], 0; sete al` (8 or 9 bytes).

## src/Save

Names / engine list members: SaveLoadProxy.cpp `noinline pair<list<DirectoryEntry>::iterator, bool>::pair()`.

Helpers the exe expands:
- SaveGame.cpp `static __forceinline StoryPropertyValue`, `IsStoredItem`, `WriteAbilityList`: as plain `inline` they stay
  out of line (RecordStorySoFarLevelUp 0x00646740, ExportStorySoFar 0x00643F30); IsStoredItem written in place with a
  flag gives 2819 bytes against 2821.
- SaveLoadProxy.cpp `template <class T> static __forceinline ElementOrDefault`: `folders[i]` / `GetOrDefault(i)` swap
  the `lea` operands in RefreshHeroes 0x006CFB60 (4 bytes). As plain `inline` the AddHero uses (weight 2) are expanded
  but the trim loop's two uses at `allowed[j] = allowed[j].Trim()` (computed weight 4: `for i`, a three-operand `&&`,
  `if (table)`, the row `for` and the `for j`) are called. Not explained by the weights.

Not explained:
- SaveGame.cpp gotos in IsSupportedVersion 0x00645510 (nested ifs with a false default: 295 bytes against 286;
  `result = false` in each failing branch: 286 bytes, edi / ebx swapped) and GetAreaStruct 0x006439A0 (nested ifs: 602
  bytes against 586).

## src/Scripting

Names:
- CScriptEvent.cpp `noinline vector<ResourceName>::resize` 0x0069CC70: ForScript_SetEventResource and ReadFromSave inline
  the resize the exe calls. The call is `ECDynArray<ResourceName>::Resize` (0 bytes differ with it), but the address
  library names 0x0069CC70 `std::vector<CScriptEvent::ResourceName>::resize` with no fold for the engine member.

Shared header or class:
- CScriptEvent.cpp `noinline ECDynArray<ResourceName>::GetOrDefault`: GetResource 0x0069C0F0 and
  ForScript_SetEventResource 0x0069CF90 inline it without it (the exe calls 0x0069BD60).
- CVirtualMachine.cpp `__forceinline GrowArrayForElement` under `#pragma inline_depth(0)` for the six typed writes in
  `CVirtualMachineStack::WriteArrayElement` 0x00A2EC20: all six call `size()` at 0x0067D390 and use the
  single-argument `resize` when growing. Without the inline-depth limit VC8 calls the two-argument overload. The
  switch itself matches directly in WriteArrayElement. With the engine members (`if (element >= array.GetSize())
  array.Resize(element + 1);`, no pragma) the body has 0 differing bytes, but 0x0067D390 is named
  `std::vector<unsigned int>::size` and the float array's target 0x00534B10 `std::vector<float>::resize`; as plain
  `inline` that helper is called.

Helpers the exe expands:
- ScriptCommand.cpp `static __forceinline DescribeName`, `EffectObjectId`, `DescribeNumericFields`,
  `DescribeStringFields`: each as plain `inline` changes DescribeGameDefinedStructure 0x00666F10 (object section 6132 /
  6392 / 4952 / 5864 bytes against the matching 6412).

Not explained:
- ScriptCommand.cpp `ReadObjectId(const volatile int &)` and `canAdd || false` in OPENINVENTORY 0x0065FA40: without them
  the container id is loaded before the `setne` and the bool goes to dl instead of al (`mov ecx,[esp+0xc]; setne al;
  push eax; push ecx` in the exe); a named message local is 336 bytes.
  `canAdd != 0`, `canAdd ? true : false`, `!!canAdd`, `(bool)canAdd` and `static_cast<unsigned>(container)` without the
  helper all give the container in eax and the bool in dl (17 bytes).
- ScriptCommand.cpp `EffectObjectId`'s single use in DescribeGameDefinedStructure 0x00666F10 written as `(*array)[i]`
  (the same inline element access): 6420 bytes against 6412, the frame is 4 bytes smaller than the exe's.
- ScriptCommand.cpp GetWeaponCombatStat 0x0066A3B0, the `goto check` / `goto end` exits written as returns: 499 bytes
  against 456 (the push tails are no longer shared).
- ScriptCommand.cpp `(volatile float &)v` in SETCAMERAZOOM 0x00666790: 123 bytes against 124. The exe pops v after the
  range tests (`fstp st(0)`) and reloads it (`fld [esp]`) in the in-range path; the clamp-then-compute forms tried
  (`if (v <= 0) ... else if (v >= 1)`, `!(v > 0)`, nested `!(v < 1)`, a conditional expression, a by-value clamp
  helper) lay the paths out differently (104 to 150 bytes).
  Also tried without the volatile: `if (v <= 0) v = 0; if (v >= 1) v = 1;`, `!(v > 0)` / `!(v < 1)` as else-if, sequential
  and conditional-expression clamps (124 bytes, the in-range path is placed after the clamped path, 42 bytes differ), and
  the original shape with `v * 2.0` or `(v + v)` in the in-range store (123 bytes, the in-range path keeps v in the
  x87 stack instead of reloading it).
- ScriptVariableTable.cpp `const Gff4::BlockRef *__restrict source` in WriteToSave 0x00705A70: without it the three
  words are stored as they are loaded (39 bytes differ); the exe loads all three first, as for a by-value BlockRef
  return. `GenericBlockRef::ResolveStruct` is declared returning `BlockRef *` and is called from seven other units.
- ScriptVariableTable.cpp GenericBlockRef::SetFloat 0x00702800, `new (&value) unsigned int(kFieldTypeFloat32)`: the
  exe stores the field type into the `value` argument's slot after `NewFloatValue(&value)`. SetInt32 / SetUInt32 /
  SetWideString match with a plain `unsigned int type` (their own slot, `push ecx`); for SetFloat a plain local, the
  local declared at the top, a block-scoped local and a temporary behind a `const unsigned int &` cast all keep the
  extra slot (62 bytes against 60).

## src/ThirdParty_AMDMultiGPU

Not explained:
- AMDMultiGPU.cpp FUN_00A1E3D0 / FUN_00A1E480, `volatile gpuCount`: the exe loads the count from the output buffer
  before it loads `pGpuCount` (`mov eax,[out+4]; mov ecx,[pGpuCount]; mov [ecx],eax`). A plain member read loads the
  pointer first (10 and 5 bytes), also through a named local, a pointer to the output, an array element, a cast read,
  `memcpy`, a 32-bit bit-field, a truncated 64-bit member, a reference to `*pGpuCount` and `result = 1` written first.
- AMDMultiGPU.cpp FUN_00A1E480, the `query` struct: the frame is hAdapter +0, the user32 handle's spill +4,
  vidPnSourceId +8, an unused word +0xC, the EnumDisplayDevices pointer's spill +0x10, the escape +0x14, the private
  data +0x30. Plain locals swap vidPnSourceId and the pointer's spill (8 bytes); the assignment written inside the `if`
  changes nothing; vidPnSourceId without its initializer changes the whole body (515).

## src/ThirdParty_DirtySDK

Helpers the exe expands:
- ProtoAries.cpp `static __forceinline WriteHeader12` (three packet headers in ProtoAriesUpdate 0x00446280): as plain
  `inline` it is called (1135 bytes against 1163).

Not explained:
- TagField.cpp TagFieldReserve 0x00443FC0, `volatile nameArg` and the `field` struct: the exe loads `name` into ebp in
  the entry block, before the two record tests, keeps it there to the end, and gives the name length and the has-name
  flag two fresh frame slots (`sub esp,8`; the name's parameter slot is never reused). Plain locals and a plain
  parameter: the load of `name` moves behind both record tests (`push ebp` after them), which renumbers the registers
  (310 bytes). `int nameLength = 0` at the declaration gives the exe's registers but stores the zero at entry and
  still defers ebp (164). A copy `name = nameArg` without volatile: the null test reads the parameter's own register
  and the copy is a second register (152 with the struct). Volatile without the struct: the length's spill takes the
  parameter slot and the frame is 4 bytes (168).
- TagField.cpp `DecodedLength`, `DecodeBuffer`, `FinishField` (one call site each, in TagFieldGetString 0x004444F0 and
  TagFieldSetString 0x00444830): plain `inline` (170 and 248 bytes against 323 and 327) and plain `inline` under /Ob2
  (same sizes) keep the calls; the bodies written at their call sites give 306 and 311 bytes (the expanded copies
  take fresh registers).
- DirtyNetWin.cpp `SocketInfoGlobal` (one call site in SocketInfo 0x004490E0): plain `static inline` 489 bytes against
  706; the body written in the `if (!sock)` block 724: `g_socketState` is loaded into eax and spilled where the exe
  keeps it in ebx.
- CryptMD5.cpp CryptMD5ProcessBlock 0x00450760, `volatile unsigned int *x`: the exe loads every `x[k]` into ebp and then
  adds it, 64 times; it never adds from memory and never keeps a word for a later round. Without the volatile VC8
  keeps the sixteen words in spill slots across the four rounds (frame 0x80, 1717 bytes against 1745).
  In the exe the decode loop leaves its pointer in eax and the rounds address `[eax+4k]` from it, so `x` is a pointer
  variable that the compiler does not resolve to the local array; every round re-reads the words (no value is reused).
- DirtyLibWin.cpp `g_netIdleThreadBusy`, DirtyNetWin.cpp `recvThreadRun` / `thread` (volatile flags written by the idle
  and receive threads and polled by the thread that shuts them down): the exe loads each into a register and tests it
  there (`mov eax,[0xbf1ea4]; test eax,eax` in NetLibDestroy 0x00444C60, `mov ecx,[ebp+0x1058]; test ecx,ecx` in
  SocketRecvThread 0x00448850, whose `*life = 1` store also stays ahead of the `memset` call); a plain variable is
  compared in memory (49 bytes in NetLibDestroy, 376 in SocketRecvThread; SocketCreate 0x00448A10 and SocketDestroy
  0x00449FB0 change too). These read as the program's own volatile flags.

## src/ThirdParty_FaceFX

The thresholds below were measured with the member made plain `inline`, called from straight-line code under 0 to 5
`if`s, in a `for` body, a `while` body and two nested `while`s (weight 1/32 to 64). "never" means called at every
weight up to 64.

Helpers the exe expands (never expanded as plain `inline`; the exe expands each at every site):
- FxCompiledFaceGraph.cpp `applyLinkFn` (FxCompiledFaceGraph::Update 0x00A19B60, a `switch` case and a `do` body).
- FxName.cpp `ReleaseName` (four FxName members).
- include/OC3Ent/Face/FxActor.h `FindAnimGroupIndex`, `GetAnimGroup`, `FindAnimIndex`, `FindAnim` (FindAnim is
  expanded in SeekAnimation 0x00850BB0 at 1/8 and PlayAnim 0x00A0C0A0 at 1).
- FxMemoryAllocationPolicy.cpp `AllocateFromPool` (FxAlloc 0x00A08AC0, weight 1): written in place FxAlloc is 192
  bytes against 210.
- `~FxArrayStorage<FxBone>` (its loop is the body of `~FxArray<FxBone>` 0x00A14C00).

Helpers with a threshold the sites do not reach:
- FxMasterBoneList.cpp `BeginBonePoses` (threshold 4) and `EndBonePoses` (2) in LinkToFaceGraph 0x00A18F60: weight 1,
  the second Begin after the `for` loop 4.
- FxName.cpp `NameBucket` 4 to 8 (Find, Insert, Remove, weight 1).
- FxName.cpp `FxName::operator==(const char *volatile)` 0x00A08FE0: with a plain parameter the body is 38 bytes with
  the argument load (`mov ecx,[esp+4]`) after `mov eax,[eax]` (5 bytes differ). `(*slot)->string == text` in one
  expression, a dereference through `entry` after `if (!entry) entry = NullName.entry` (36), and
  `GetAsString() == text` (22) do not move the load.
  `(*slot)->string == text` with the slot fix-up kept: the argument load comes first as in the exe, but the string
  address is formed in edx (`mov edx,[eax]; add edx,8`) where the exe reuses eax (7 bytes differ). A named
  `const char *argument` first, a named `const FxString &`, and `operator==(string, text)` called directly: 38
  bytes, 5 to 7 differ.
- FxArchive.cpp `SwapBytes` 1 to 2 (SerializeValue instances, three `if`s deep).
- FxString::c_str 1/2 (FxArchive::Open, VisitNode, FUN_00A11620, operator==, operator<<).
- FxList::Begin / End 1/2 (FUN_00A0A7A0 and RemoveActor 0x00A0AAF0 at 1/4; a `for` initializer and `||` guards give
  133 and 145 bytes against 195 and 178).
- FxRealEquality 1/4: with `nearZero` (FxCompiledFaceGraph.cpp) replaced by it Update is 96 bytes shorter although its
  rate test weighs 2: not explained by the weight.
- The pointer copy constructors (NameEntry, ClassVersion, FxMasterBonePose, FxUnknown_00A09060::Entry) and the FxString
  copy constructor expand down to 1/32 when called directly. They are called only through the forced
  `ConstructInline` / `PushBackHashEntry` chain (include/OC3Ent/Face/FxHashBucket.h) of the bucket and array appends,
  and go with it. The FaceFX array-base copy constructor is defined below its class without `inline`
  (FxArrayBaseCopy.h), so it is never expanded.

## src/ThirdParty_Fesl

The `#pragma pointers_to_members` sites are described under "Fesl member-pointer model" below.

Not explained:
- FeslCore.cpp FUN_00420170, `_ReadBarrier` in the value loop: the exe tests `*val` in memory in the loop guard and latch
  (`cmp byte ptr [edi],0`) and loads the byte again for the class tests, as DirtySDK's TagFieldSetString 0x00444830
  does from plain source where the byte indexes a table. Without the barrier VC8 loads cl in the guard and latch and
  reuses it (190 bytes), with or without a named byte, with the tests written on `*val` and with a read through
  `const unsigned char *`.
  Also tried without the barrier: `for` instead of `while`, `const Byte c`, `unsigned c = Byte(*val)`, the tests
  written on `*val` without a named byte, `unsigned char c = *val++` with the table reads on `c`, `rem > 0` tested
  first: 373 to 378 bytes against 372.
- FeslCore.cpp TxnPacket::FUN_0041FB30, `_ReadWriteBarrier` in the chunk walk: the exe compares with `last` in memory
  before and inside the loop; without the barrier `last` is loaded once into eax (75); the guard written as
  `HasChunks()`: 108 bytes against 85.
  Also tried without the barrier: `do { next = node->next; if (next == last) {...; return;} node = next; } while
  (next)`, the same with `break` (the call inside the loop), a `for (;;)` with an early `if (!next) return`, and a
  guard `if (!first || first == last) return`: 86 bytes against 85 with `last` held in eax and `this` / `node`
  swapped (ebx / esi), 95 for the `for (;;)` form.
- FeslCore.cpp ErrorQueue::AddNewErrorCase 0x00420F30, `volatile size`: the exe copies the six callback words as
  load / store pairs through ecx / edx and loads `size` into ecx ahead of the sixth store, while eax still holds the
  destination. A plain struct assignment followed by `if (size > 16)`: the sixth store comes first and the size goes to
  eax (91 bytes); `Printf` before `length = 16`: 86. The sibling overload 0x00420FF0 copies the same six words through
  edx alone.
  Plain `size` with `payloadCallback = callback`, with `length = size` before or after the copy, `Printf(..., size,
  length)`, `size = 16` in the branch, and `length = size > 16 ? 16 : size`: 181 to 187 bytes against 183; the best
  form (184) still stores the sixth word before it loads `size` and passes `size` in eax.
- FeslCore.cpp FUN_0041FEB0 `(volatile char &)DAT_00bf1482`: without the cast the function is 687 bytes against 693,
  the six extra bytes being register renumbering (esi/edi/ebp) after the length loop. The `goto ready` / `goto found`
  flow written as nested blocks (one `while` for the key search, a shared separator append) gives 607 bytes: the exe
  repeats the separator append and the end search on both paths.
  A goto-free form that keeps both separator appends (the `~` path and the unmatched path as separate blocks): 677
  bytes.
- ConnectionManagerImpl.cpp ConnectionStateHandler::FUN_00433F20, `volatile settings` reference: the exe forms the
  settings address before it reads the mode (`mov eax,[ecx+0x7c]; add eax,0x10; mov eax,[eax]`). A plain inline
  `ConnectionStateMachine::GetSessionSettings()` returning `&session->settings` is folded to `mov eax,[eax+0x10]` (91
  bytes), and its declaration flips the tie in FUN_004365F0.
  `const SessionSettings *` local, `(&session->settings)->mode`, `session->settings.mode` on a `ConnectionSession *`
  local: 102 bytes against 104. FUN_00431A10 (vf31) keeps `add eax,0x10` followed by a null test of the sum, so the
  exe forms `&session->settings` as a pointer value there too.
  Layout: `SessionSettings` has no vftable and starts with `mode`; the 16 bytes before it in the session are four
  pointers (countries, two text lists, account), so a second-base layout would need a first base holding those four
  words; nothing in the exe names such a base.
- ConnectionManagerImpl.cpp FUN_00431FA0 `MemberCallback *volatile callback`: models the multiple-inheritance
  member-pointer call. Writing it as a member-pointer call through an existing multiple-inheritance class gives 30
  bytes against 26.
  A plain parameter (same body, one expression, a named `Method` local, a named adjusted receiver): 26 bytes with 17
  differing; the exe loads both arguments before it forms the receiver.
- AriesConnection.h `__forceinline AriesConnection(int)`: with a class `operator new` allocating through the FESL
  allocator (the counterpart of its `operator delete`) and `return new AriesConnection(size);` in FUN_00426D60
  0x00426D60, the plain constructor expands and FUN_00426D60 matches; the added declaration flips the tie in
  FUN_004365F0 (ConnectionManagerImpl.cpp, 8 bytes differ).
- TransactorImpl.h `__declspec(noinline)` member templates SendRequest (0x00433700) and QueueMemberError (0x00438420):
  declared in the class and defined below it without `inline`, the Fesl units match except FUN_004365F0
  (ConnectionManagerImpl.cpp, 516 bytes, 8 differ), with either one moved or both; tools/declcount_probe.py on the
  unchanged unit matches only at k = 0-1 at the top.
- TagArchive.cpp `__forceinline ReadBigEndian16` / `ReadBigEndian32`: ReadBigEndian16 written in place in
  ReadUInt16 0x00436AE0 gives 155 bytes against 147.

## src/ThirdParty_Scaleform

Shared header or class:
- GASMouse.cpp `noinline GASEnvironment::Push<Double>` / `Push<int>`: GASMouseCtorFunction::NotifyListeners 0x009C0300
  calls every Push out of line (0x00936F50, 0x00936EC0, 0x00936F80, 0x00936EF0). A plain explicit instantiation inlines
  the double and int pushes (1051 bytes against 919); the GASString and NULLTYPE pushes stay out of line on their own.
  `GAS_InvokeParsed` 0x009376C0 in GFxAction.cpp inlines the first three pushes and calls the rest, so Push itself is
  inline and the difference is the caller's inline budget.
- GFxMovieRoot.cpp ProcessLoadVars 0x00956640, `#pragma inline_depth(1)` and the LocationInfo built by placement new
  into a `UInt` array, destroyed by an explicit destructor call: the exe calls the LocationInfo destructor out of
  line (0x00913500) where ProcessLoadXML / ProcessLoadCSS inline it. A plain block-local LocationInfo, with or without
  the pragma, a nested block for the file name, and `GPtr<GFile> pfile = *OpenFile(...)` all inline the destructor
  (356 bytes against 309).
- GFxTextField.cpp `__forceinline RestoreLinkText` (one call): written in place, ApplyLinkStyle 0x00925E10 is 980 bytes
  against 972 (`ebx` and `ebp` swap roles: the zero register is set up before the `switch` instead of after).

## src/Video

Names:
- BinkVideo.cpp `noinline vector<VertexStreamEntry>::resize`: `streams.Resize(1)` in BinkVideo::CreateDrawResources
  0x004D7540 gives 0 differing bytes, but the target 0x004D7340 is named
  `std::vector<D3DDriver::D3DStateChange>::resize`.

## src/World

Names:
- CCArea.cpp `noinline vector<StageEntry>::~vector` 0x00680070: ~CCArea 0x0068A7E0 is 1911 bytes against 1869 without
  it. The call is the engine's `~ECDynArray<StageEntry>`: without the instantiation and the inline `~ECDynArray`
  specialization the bytes match, but the address library names 0x00680070 `std::vector<CCArea::StageEntry>::~vector`.
- CSAreaList.cpp `noinline vector<Entry>::resize` 0x006FBE10: ~CSAreaList and ReadAreas change without it. Both calls
  are `entries.Resize(0)` (0 bytes differ), blocked by the address library's name
  `std::vector<CSAreaList::Entry>::resize`.
- D3DUmbraRenderer.cpp `noinline vector<DebugLine>::empty() const`: FlushLines 0x008784E0 is 623 bytes against 595
  without it. The call is `debugLines.IsEmpty()` (0 bytes differ), blocked by the address library's name
  `std::vector<?>::empty` at 0x008777D0.
- World.cpp `noinline vector<CollisionOutputParameter>::empty() const`: RaycastObjectIds 0x00648FC0 is 240 bytes against
  234. The call is `hits.IsEmpty()` (0 bytes differ), blocked by the name `std::vector<Math::CollisionOutputParameter>::empty`
  at 0x00648C30.

Shared header or class:
- CCArea.cpp `inline __declspec(noinline) Vector3::Dot3`: without the definition GetNearestObjects 0x006849C0 is 1041
  bytes against 1039; a non-inline definition gives 1040.
- CCModule.cpp `inline __declspec(noinline) Gff4::CopyVector3` (annotated 0x005FE6A0): non-inline, ReadVector3Checked is
  49 bytes against 51 (register convention); plain inline: 58.
- CRoom.cpp `inline __declspec(noinline) EC::ModelPlacementArray::Data` (annotated 0x005D2120): plain inline or
  non-inline moves TakeInObjects, QueueObjectTasks and CountModelUses.

Helpers the exe expands:
- CCArea.cpp `__forceinline LoadPathfindGrid` (one call site, in LoadPathfindExport 0x0067D6F0; plain `static inline`: 271 bytes
  against 351; the body in place with `resource->GetName().c_str()` in the call: 353, with the two `Get()` locals first: 351 with
  75 differing bytes (the exe forms the name first, then both `Get()` calls); a named `ECString` for the name: 377), `MakeSideVector` (one
  call site, in Combat::LineOfSight 0x0067C750; in place 499 bytes against 503, the exe reloads `n` after the `dir` stores because
  the helper's parameters are references), `CopyHitPoint`, `CopyHitNormal`, `WriteObjectList`,
  `LoadTrigger`, `Query::Visit`: plain `inline` is not expanded (the callers shrink by 25 to 930 bytes); calling
  SpatialQueryNode directly instead of Query::Visit gives 507 against 461.
  All six `static __forceinline` helpers made plain `static inline` together: LineOfSight 0x0067C3F0 291 bytes against
  316, Combat::LineOfSight 438 against 503, LoadPathfindExport 271 against 351, WriteToSave 1847 against 2779,
  RaycastAllSegmentWalk 541 against 593, ReadTriggerList 691 against 1023. `CopyHitPoint` / `CopyHitNormal` (five and
  three call sites), `WriteObjectList` (six) and `LoadTrigger` (two, with different `gff` / `handle` arguments) are
  helpers the exe expands at every site and stay.
- CCModule.cpp `__forceinline SavePlacementString` constructors, `ReadAreaList`: WriteToSave is 458 bytes against 1029,
  ReadCifAreaLists 1292 against 1397 without them. `Gff4::ReadListField(area, FindField(...))` in place of
  ReadAreaList: 1391 against 1397.
- CRoom.cpp `__forceinline TakeObject`, `CopyRoomList`: TakeInObjects 237 bytes against 430, LoadRml 1603 against 1887.
  TakeObject written in place (its one call): TakeInObjects 410 against 430; the exe materialises the helper's bool
  (`setne al; cmp al,1` ... `test al,al`).
- ChunkTile.cpp `__forceinline ReadScatterList`: LoadRml 0x005CEA80 is 641 bytes against 737. Either
  `Gff4::ReadListField` overload in its place: 732 against 737 (`this` spilled early, other register choice).
- IAreaLayout.cpp `__forceinline ReadByteField`: IAreaLayout::Load 0x005D1290 is 2743 bytes against 2734.

Not explained:
- CCArea.cpp `static_cast<volatile float &>(height)` in WalkSegment 0x00685790: 392 to 394 bytes against 396 for five
  rewrites of the height additions; `continue` / `while` for the `goto retry` give 377.
  `const double raise = height` (before or after `startZ`), `double raise` with `pos.z + raise` and `target.z + raise +
  raise`, and a named `lift = raise + raise`: 392 or 394 bytes; the exe loads `height` once onto the x87 stack,
  duplicates it for the two additions and uses `fadd st0,st0` for the doubling.

## include (headers)

- ECBase/ECString.h `__forceinline GetLength`: see src/Online (UnlockAchievementByIndex).
- ECBase/ECDynArray.h `__forceinline operator[]` (non-const and const) and the `noinline` instantiations of it
  (Equipment.cpp 0x007974D0, GameModeExplore.cpp, GroupHostility.cpp 0x0064B580, GameModePartyPicker.cpp 0x00765BF0):
  with plain `inline` operators and the four instantiations without `noinline`, those four units and
  CScriptEvent.cpp (with `GetOrDefault` plain `inline` too) match, and 554 of the 570 units that include the header still
  match. The sites where the exe expands the element access and plain `inline` calls it (our weight is one step below
  the exe's; calls at 1/8 stay out of line, at 1/4 they are expanded): PartyTactics::Save / Load 0x007ADF40 / 0x007AFBF0 (fixed
  by writing the loops as `while`, as committed), ActionJumpToCamera::Update 0x007DF2F0 and CutscenePlayer::Update
  0x007E3D30, ContentManager::RefreshPurchaseState 0x004AB470 and
  AddDownloadingContentForOffer 0x004B0A40, DADM::ProcessPacket 0x004A8690, OnlineFeatures::UnlockAchievementByName
  0x0047D7C0 and InitializeOfflineAchievements 0x00486B80, SpawnVolumeMesh::Sample 0x0053F440, TexturePool::ReleaseTexture
  0x00848410 (the `for` over the pool entries as `while` changes the size to 485 bytes against 634), SaveGame
  RecordStorySoFarLevelUp 0x00646740, GETCURRENTHEALTH / GETARMOUR 0x006D9C30 / 0x006D9D20 and SetCreatureManaOrStamina
  0x0066CD00 / SetCreatureMaxManaOrStamina 0x0066CE90 (here the exe calls and ours expands), GETPRCENABLED 0x0066D6D0,
  ScriptVariableKey::Init 0x004E8750 (`inst->entries[mode] = e` after a `while` with a returning branch; the search
  loop as `while (e && !match)` moves the name register), CCArea::RaycastAllSegmentWalk 0x006851D0. Each needs its own
  loop shape found; `GetOrDefault` as plain `inline` also changes CCItem::GetRequirement 0x00755270 and GameModePartyPicker
  PickEntryUnderCursor 0x007675B0.
- SmartData/Attribute.h `__forceinline RegisterNamedMember`: see src/Input (GroupedInputs).
- MovementAnimController.h `__forceinline Data::Data(AnimBase *)`: see src/Animation.
- PooledList.h `volatile int count`: see src/Core.
- ItemIteratorHandle.h `__forceinline IteratorCurrent`: as plain `inline` the 13 other includers match, but
  ClientScriptCommand.cpp GETITEMSININVENTORY 0x006DA490 (its calls under several guards inside `while` loops) calls it
  out of line (711 bytes differ).
- CCObject.h `__forceinline DeliverNamedEvent` (ECString by value; six call sites in four units, all expanded in the
  exe): kept as a helper.
- ResRef.h `__forceinline ResRef(const char *, unsigned char)` (CResGFF::ReadFieldCResRef 0x00A37130, its one caller):
  as plain `inline` the constructor is called and the body has 0 differing bytes, but the call target 0x00A29E70 is
  named `ResRef::Set` (the constructor's body folds with Set's).
- ECFileAccess/Aliases.h `__forceinline Entry()` and `noinline AliasNode()`: the node as two strings (name, path) with
  `AliasNode()` defined out of line in Aliases.cpp matches Aliases.cpp, and the constructor body equals the exe's
  0x005B6E30 (`std::pair<ECString, ECString>::pair`, with which it folds), but the header's declaration count drops
  and FloatyLayer::Update 0x0063E5B0, ForScript_PreloadCharGen 0x007C0480 and BuildPrimitiveBlueprint 0x00557590 flip
  (4 bytes each). Keeping `Entry` with a plain constructor and the node constructor out of line: PreloadCharGen still
  flips, and the node constructor calls `Entry()` (8 bytes differ at 0x005B6E30). `std::pair` as the entry: the node
  constructor calls the pair constructor instead of being it.
- OC3Ent/Face/FxQuat.h `__forceinline operator*`, `operator*=`, `Normalize` (FacialAnimationPlayer::ApplyPose
  0x0084F550, registered NONMATCHING at 416 bytes): each one alone as plain `inline` is called and ApplyPose differs
  in 2716, 2954 and 2991 bytes. FxSquare's `(float)` cast is needed too (2291 bytes without it).
- CBWCXor.h `__forceinline XorInPlace`, `XorBuffer`: as plain `inline` both are called (Encrypt 0x004EEF80 is 5 bytes
  against 95, EncryptInPlace 0x004EEFE0 5 against 81). Each has two callers (Encrypt / Decrypt and the two in-place
  members, folded to one address each).
- Bezier.h `__forceinline CubicCoordinate`: plain inline is called at both sites (Bezier::SolveParameter 0x007CCDF0 167
  bytes against 247 inside its `while`, ValueAt 0x007CCEF0 39 against 152 at weight 1).
- GUI/ExternalReturnValue.h `__forceinline SetExternalReturnValue` (ten calls in GuiCommands.cpp and GuiFSCommand.cpp):
  plain inline is called at every site (e.g. GuiExternal::IgnoreItemRequirements 0x00713F00 110 bytes against 211).
- AppearanceCache.h, ProjectileCache.h, VisualEffectCache.h `__forceinline` constructors: plain, each dynamic
  initializer calls the constructor (22 bytes against 132).
- GraphicsStructures/ParticleColor.h `__forceinline PackScaledColor`: plain, called in the sprite fills
  (ObjectNodeEmitterSpriteLinked<SpriteParticle>::Fill 0x005850E0 1748 bytes against 1869, FillSplats 549 against 622).
- GraphicsStructures/NodeAttachDependency.h `__forceinline` constructor: plain, AttachEmitterTargetToObjectNode 0x00543660
  is 219 bytes against 227.
- Renderer/FBEffectRequest.h `__forceinline ~FBEffectRequest`: plain, ProcessFBEffectRequests 0x004578D0 433 bytes
  against 455.
- Gff4/BlockRefScalarSetters.h `inline __declspec(noinline) SetUInt8` (0x00478340): plain inline expands it in
  Journal::WriteToSave 0x006ED770 (3296 bytes against 2958).
- General/SafePointer.h `__declspec(noinline) Get`: defined below the class as a non-inline template member,
  `_Unguarded_partition<LightSlot **>` 0x0046A860 in LightState.cpp is 594 bytes against 562.
- Map.h `__forceinline Key`: plain, CreatureAbilities::NextFreeQuickslot 0x0062AD80 leaves calls (419 bytes against
  463); that function's hand-copied cursor loop is the suspect.
- Core/PointerArrayOps.h `inline __declspec(noinline) PointerArray::Free`: a plain definition in ChunkManager.cpp at
  0x005C8650 (its unit in the exe) matches there, but MeleeRing.cpp without the inline body (it then calls the
  declaration) changes NearestUsableRing 0x007CC1A0 (278 bytes against 267) and ClaimNearest 0x007CC5B0 (284 against
  296).
- Gff4/StructReader.h: the `noalias` on ReadDwordById, ReadFloatById, MakeListReader, GetListReaderById,
  ReadFloatVector3ById, GetListPtrById and ReadVector4ById are each needed by their callers (e.g. without the one on
  MakeListReader: AnimClip::GetGobRotation 0x00A38F70, CRoom::LoadRml 0x005D3750, RIMTree::ReadFromStruct 719 bytes
  against 717; on ReadFloatById: PHYLoader::ReadPHYShape 0x00589DB0 1948 against 1382). Plain inline ReadStringPtr:
  expanded (ConversationFile::EndPlotGuid 0x007EEF90 158 against 122); plain inline ReadDword: expanded
  (ClipEventsEntry::GetEventTimeMs 0x00A38780 277 against 221).
- Gff4/ReadList.h `__forceinline ReadListField` (both overloads): plain, the by-value one is called in
  DependencyList::Load 0x005AC3D0 (410 bytes against 461), the out-parameter one in G2DA::FindColumn 0x004ED160 (186
  against 234).
- Math/Vector3Normalized.h: `__restrict` on Normalized's `out` is part of its mangled name (`PIA`) and of the body of
  the out-of-line copy 0x00451A30 (6 bytes differ without it); plain inline NormalizeXYZ moves its callers (e.g.
  SpeedTreeForest::GrowBoundsByInstance 0x00532120 979 bytes against 959).
- ListWithDefault.h and ECResMan/NameList.h: each `__forceinline` alone made plain changes the owner: the
  `~ECList` specialization or `~ListQueue` leaves ~ListWithDefault 0x0048A900 / ~NameList 0x004DFAE0 a 5-byte jump
  (against 107 bytes), the `ListQueue` constructor leaves ListWithDefault::ListWithDefault 0x0048A880 91 bytes against
  119 and NameList::NameList 0x004DFA60 101 against 119.
- FixedArray.h `__forceinline operator[]`: plain inline, every includer's annotated and unannotated bodies stay the
  same except the registered NONMATCHING ObjectNodeMeshBlueprint::ApplyMorph 0x0057D940 (2570 bytes differ against
  46).
- ECFileAccess/DirectoryEntry.h `inline __declspec(noinline) ~ECList<DirectoryEntry>`: plain inline,
  SaveLoadProxy::FindNewestSaveOfKind 0x006CDE50 is 1077 bytes against 972.
- Gff4/RootedFile.h `void *volatile image`: the qualifier is part of the mangled name (`RAX`), so the declaration
  keeps it as long as RootedFile::Load's definition (File.cpp) does.
- WorldMap.cpp `extern template __declspec(noalias) pair<list<ECString>::iterator, bool>::pair()` (the list cursor,
  0x005389F0): without `noalias` LoadMapResources 0x00701990 is 629 bytes against 631, without the line 632.

## Fesl member-pointer model (`#pragma pointers_to_members(full_generality, multiple_inheritance)`)

Sites: src/ThirdParty_Fesl/ConnectionManagerImpl.cpp (two, before the ConnectionState7..13 request builders),
UserManagerImpl.cpp (before FUN_00443B80), FeslCore.cpp (before ServiceHubImpl::FUN_00428900; ConnectFesl 0x00428940
and StartTheaterLookup 0x00430210 need it).

- Exe: member pointers of these receivers are 8 bytes (function, this-adjust). TransactorImpl::SendRequest 0x00433700
  ends `ret 0x18` (six argument words, the member pointer is two of them). It stores the function word and the adjust
  word into the callback storage. FUN_00443B80 writes exactly two storage words (`mov [..],ebx` = 0x004438B0,
  `mov [..],ebp` = 0). The thunk FUN_00431FA0 loads `ecx = [cb+0xC] + [cb+4]` and calls `[cb+8]`: that is a
  multiple-inheritance member-pointer call.
- Not caused by an incomplete class: VC8 gives a member pointer formed on an incomplete class the general 16-byte
  form, which keeps that form after the class is completed. That is four storage words and `ret 0x20`.
- `class __multiple_inheritance UserManagerImpl` is rejected (C2292: the class is single inheritance).
- `/vmg /vmm` for the whole unit fixes FUN_00443B80 but changes FUN_004432C0 and FUN_00443630, which use
  UserManagerListener member pointers (single inheritance in the exe). A pragma moved to the top of
  UserManagerImpl.cpp also changes those two functions.
- An empty second base (`class D : public A, public Empty`) gives exactly the exe's picture in VC8: the same layout
  (members still at +4) and 8-byte member pointers. AchievementManagerImpl and TelemetryManagerImpl get 8-byte member
  pointers from their real listener bases and need no pragma.
- Removed by: the real second (empty, vptr-less) base of UserManagerImpl, of ConnectionStateHandler or its handlers,
  and of ServiceHubImpl. Fesl has no RTTI, so the exe does not name it.

## Removed this way (for reference)

- RawInputWin32's current and previous cursor positions each use a default-constructed `std::pair<int, int>` at +0x04
  and +0x0C. The constructor (0x0087F890) stores the vftable and both coordinate pairs before preparing the pending
  event; ReadMouse (0x0087FF40) and PlatformWin32::HoldCursor (0x00414630) read the coordinates directly. This removed
  five volatile qualifiers and ten casts.
- SendChildren (two loops written in place in ScriptDebugger::SendVariable), StoreMessage (AddMessage uses the real
  ECDynArray members), DispatchMapped (written into InputMapper::Dispatch), the two folded RawInputWin32 getters
  (out-of-line members), and about 85 `__forceinline` helpers replaced by plain `inline`.
- Map `DeleteValues` (0x007F93A0, 0x00519230, 0x00A5E250, 0x00A5E2F0, 0x00686FE0) is a `while` loop over the tree
  followed by `entries.clear()`. Written as a `for` loop, the `clear()` after it has weight 4 and VC8 expands one level
  of `_Tree::_Erase` into the function (174 bytes against 143). The twelve `noinline` `_Erase` instantiations of
  AnimBase.cpp, Console.cpp, SlotItemLocation.cpp, FilteredGroupedItemView.cpp, GuiMovie.cpp,
  MaterialObjectInstance.cpp and CCArea.cpp undid that; they are gone, and so are AreaGridMap.cpp's
  (`AreaGridMap::Clear` 0x00A48600), CreatureAbilities.cpp's and GUISystem.cpp's (`DeletingMap::DeleteAll` 0x0062B530,
  include/DeletingMap.h), CrustHookMap.cpp's (`Map::ClearMapOfOwnedVectors` 0x005BDF30) and ScaleformManager.cpp's
  `MovieTree::_Erase` (`DefaultSet::DeleteAll` 0x00512000, include/DefaultSetOps.h): each is the same `while` loop, as
  is CreatureAbilities::DeleteAndClearMap 0x0062B020. GdaStore::DeleteIndexedTables 0x004DF940 needed no
  `__forceinline` `clear` / `_Erase`: its `clear()` after the `for` loop weighs 4 and expands the level.
- CCCreature::UpdateAbilityEffectStatus 0x006BCF50 is a plain `for (i = 0; i < size; ++i)` loop: its `push_back` under
  one `if` then has weight 2 and is called, as in the exe. The `for (;;)` with a `break` it was written as weighs 8,
  expanded the call, and needed a `noinline` `vector<unsigned int>::push_back`.
- ClearPreloaded 0x00468F20 walks the map with a `for` loop, so the `clear()` after it weighs 4 and expands the list
  clear and the bucket assignment (the four `__forceinline` instantiations are gone). `~DeviceStates` 0x0087DB00 calls
  `std::list::~list` (0x005744E0) as the exe does without the `~ECList` instantiation. The float `Attribute`
  constructor needs no specialization in CClientOptions.cpp.
- `ECDynArray::Resize` replaced the `noinline` `resize` instantiations of the `ChunkPool<T>::Grow` users (AlertPool,
  ScriptCommand, ScriptVariableNames, PhysicsScene and the other pool users) and of MeleeRings::At, CRoom's room lists
  and scene objects, the selected party members, GroupHostility, PartyTactics::ResizeEntries, the projectile and wield
  node lists, PhysicsActor's trigger shapes, ExpatParser's builder stack and PHYToBlueprintBuilder::EndNode.
- Scaleform: the seven `noinline` `garray_base<T>::insert` instantiations (DisplayList, StyledText x2, TextDocView,
  TextField x2, TextHighlighter, TextLineBuffer). `insert` is a plain member of `garray_base` and `GFxButtonRecord` has
  the implicit copy constructor (the forced one made `insert<GFxButtonRecord>` too large to expand at any weight). That
  `insert` expands from weight 2 and is called at 1. `GFxButtonCharacterDef::Read` 0x0096FAC0 finds the insertion
  point with `for (i = 0; i < size(); i++) if (layer > r.layer) break;`: the `for` keeps its weight for the `insert`
  after it, so both inserts expand as in the exe; the `while (i < size() && ...)` form left the second one called.
- GFxFontCompactor.cpp `noinline` `GPodBVector<UByte, 12>::push_back`: the encoder calls `add` everywhere (0x009D8820
  is `add`); it expands from weight 1/4 and is called at 1/8. `GFxPathDataEncoder::WriteLine` 0x009D8F50 tests each
  range as four comparisons (`x >= -32 && x <= 31 && y >= -32 && y <= 31`), which VC8 folds into the exe's
  `lea; cmp; ja` pairs and which weigh 1/16, so the three guarded branches call `add` and the tail expands it;
  `WriteUInt30` 0x009D8AD0 expands the first two branches and calls in the last two with one comparison per guard.
  With the instantiation removed and the pushes expanded, WriteLine was 827 bytes against 649.
- include/gfx/GFile.h `GFile::GFile()` is plain `inline`: `GZLibFile::GZLibFile` 0x00916D70 constructs the GFile base in
  place (`push 1; mov [esi],GFile::vftable; call SetRefCountMode`); GFile.cpp emits it at 0x0041B8F0 and
  ScaleformResourceFile.cpp calls it.
- Pool.cpp / StringPool.cpp GetBlockFlags / SetBlockFlags are plain `inline`: hand-inlined `block->flags |= 2` changes
  `Pool::DebugReport` 0x004BA270 (cases 6/7: the exe loads the flags into a register and stores it back after `or`, 3
  bytes longer than `or byte ptr`) and `StringPool::DebugReport` 0x004BB100.
- Gff4::Template in CCPlaceable::BuildSaveTemplate 0x00751C30 is a plain local `Gff4::Template` with `AddField` calls.
  The exe calls Template::AddField out of line (0x004860F0, `ret 8`), building the by-value FieldType in place (`push
  ecx; mov eax,esp; mov [eax],n`) with no `mov [esp+0x3c],esp`; an adapter class around AddField, a `throw()` copy
  constructor or a constructor-body assignment gave 670 bytes against 614, and a FieldType without a copy constructor
  built the temporary by `mov eax,5; push eax` (286 / 282 bytes differ).
- IndoorStreamPolicy.cpp: the `inline __declspec(noinline) LocString::LocString(const LocString &)` instantiation and
  its emitter are gone.
- ClientScriptCommand::GETLOCALSTRING 0x006D6210: the float result and the script variable key share one stack slot in
  the exe (`FLDZ; FSTP [ESP+0x14]` at 0x006D624B, every branch passes `LEA ECX,[ESP+0x14]` as `&key`, the float branch
  stores back with `FSTP [ESP+0x14]`, object id at +0x1C, frame 0x64). The source now uses block-local
  `ScriptVariableKey key(...)` objects; the earlier `locals` struct (a union of the float and the key storage) and the
  explicit in-place constructor calls are gone.
- ISceneInstance::UpdateSky 0x00538FA0: the local `SkyMatrix { int data[16]; }` for the 64-byte struct copy is gone
  (assigning `Math::Matrix4x4f` had compiled 8 bytes longer).
- SelectionBox::CreateGraphics 0x00555000 uses `L"ScreenSpace"` directly with no `LiteralWString` storage.
- Cutscene.cpp: the volatile loads of `gadRotation` in ActionPlayAnimation::ApplyGadStep 0x007D92E0, the volatile
  `ClipRecord`, model, `crustTarget` and `gadPositionData` casts, and most of the
  `_ReadWriteBarrier` / `_ReadBarrier` calls are gone; PlayerSteering::Update 0x00764150's barrier is gone.
- SaveGame.cpp `GetFieldOffset` volatile and SaveLoadProxy.cpp's barriers, volatiles and extra `noinline` members
  (`list::clear`, `front`, `~vector`, `DefaultSet::Contains` / `Insert`) are gone.
- GeometryQueries.cpp: `LengthSquared` and the NearestPointOnSegment sum no longer carry `__forceinline`.
