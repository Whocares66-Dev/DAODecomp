# Cluster AT: the animation manager and tree headers (2026-11-24)

Branch worktree-agent-ae8605f65c14f888d (from master 4f9434068).

## Result

| | master | now |
|---|---:|---:|
| MATCH over the 190 units reaching the changed headers or changed files | 306 | 309 |
| units that compile | 190 | 190 |
| MATCH lost / checks worse | | 0 / 0 |
| AnimationManager files on the real header | 0 | 25 of 27 (the two atexit stubs 0x00AD8950/60 stay as they were: they declare a `struct AnimationManager` namespace for a static's name) |
| AnimationTree.h: fake `std::vector`, private list, private Resources/ResourceHandle/Node | yes | gone |
| AnimationManager::GetTree 0x0080F980 on `DAO_SSPL_LEGACY` | yes | no (the unit reads the real list headers) |

Gains: ModelAnimationTree::DumpDebug 0x00814710 (name-only 28 -> MATCH), AnimBase::StopTreeAnimations 0x00A60FC0
(name-only -> MATCH), Object::AddAnimationTree 0x0054D230 (name-only -> MATCH). Measured with scratch/at/measure.py
(daocheck --json per file, 8 jobs) on `git archive HEAD` of master against the worktree; the unit set is every .cpp that
reaches (by include graph) AnimationManager.h, AnimationTree.h, Core/ListQueue.h, ECBase/ECList.h or
Graphics/ISceneInstance.h, plus every changed .cpp and the old AnimationManager/AnimationTree includers.

## New and changed headers

- **include/Animation/AnimationManager.h (new).** `Animation::AnimationManager : IAnimationManager, Graphics::IMemoryFootprint`,
  0x100 bytes, vftable 0x00B26584 with 26 slots (checked against the exe: slot 0 deleting destructor 0x00810620, 1
  GetMemoryFootprint, 2 Update, 3 GetTime, 4 GetFrameDelta, 5 SetPaused, 6 SetTimeScale, 7 GetTree, 8 GetAnimation, 9
  FindAnimation, 10 FindTree, 11 CreateTreeFromXml, 12 ListTreeClips, 13 PopEvent, 14 AddEvent, 15 TakeEventsFor, 16
  ClearEvents, 17 GetAnimationLength, 18 IsAdditive, 19 IsOverride, 20 GetEventTime, 21 FlushCache, 22 PurgeReleased, 23
  RegisterAnimation, 24 RegisterTree, 25 LoadAnimation). Members: `animations` and `trees` are `WStringMap<SynchSafePointer<
  ModelAnimation / AnimationTree>>` (0x30 each, built by 0x008100C0 with a by-value null SynchSafePointer), the clocks, the
  two `Core::ListQueue<void*>` event queues, two Mutexes. A `sizeof == 0x100` check is in the header.
  `HandleArgument<T>` (an aggregate holding one pointer, with a forceinline `AssignTo`) is the by-value form of
  RegisterAnimation/RegisterTree's first parameter: a reference parameter makes cl hoist it into a callee-saved register
  (+2 bytes, push/pop pair); the aggregate stays on the stack as the exe has it. The caller (GetTree) builds it as a local
  aggregate (`HandleArgument<AnimationTree> handle = { &tree };`); a converting constructor costs the caller four more
  instructions than the exe's `lea; push`.
- **include/Animation/AnimationTree.h (rewritten).** On `SynchSafePointerList<AnimationTree>` (the real list header, no
  private base/vector/list), the real `Resources`, `SynchSafePointer<ModelAnimation>[]` for the per-node clip handles and
  `ECBase::ECDynArray` in the three name-list getters. Named members: source (+8), ownedBuffer (+0xC), nameBase (+0x10),
  nodes (+0x18), nodeCount (+0x1C), clips (+0x20), nodeIndex (+0x24, a `hash_map<const wchar_t*, unsigned int>`, 0x30
  bytes with its two trailing words). `Node` is nested (0x1C bytes; +8 event flags, +0x14 count). sizeof 0x8C checked.
  src/Animation/AnimationTree.cpp (11 functions) is MATCH on it; the old private Stub/Qword/SafePointer/ECDynArray views
  there are gone (`GetQword_0x0` is `Gff4::StructReader`'s own; `new SynchSafePointer<ModelAnimation>[n]`).
- **include/Core/ListQueue.h:** `PopFront() throw()`. PopEvent 0x0080E8C0 has no unwind frame around its lock; without
  `throw()` cl wraps the call in an EH frame (133 vs 77 bytes). Measured over all 161 units reaching the header: unchanged.
- **include/ECBase/ECList.h:** `Cursor* erase(void* out, Cursor* position)` (0x0062ABC0, with `using std::list<T>::erase`).
- **include/Graphics/ISceneInstance.h:** its private `Animation::AnimationManager` copy is gone; `IAnimatable::SetTree`
  takes `SynchSafePointer<Animation::AnimationTree>` (it was `<int>`). ISceneInstance.cpp includes the real header.

## Files moved (worktree: 47 edited, 1 new header)

AnimationManager's own files: Update, FlushCache, DeleteEventList, ClearEvents, PopEvent, AddEvent, TakeEventsFor,
FindTree, FindAnimation, GetAnimation, GetTree, CreateTreeFromXml, GetAnimationLength, IsAdditive, IsOverride, both
constructor/destructor files, SetPaused, SetTimeScale, GetTime, GetFrameDelta, Get, NameMap::operator[] (now over
`std::map<ECString, SynchSafePointer<AnimationTree>>`, the explicit instantiation of the library's name), RegisterAnimation,
RegisterTree. AnimationTree includers: AnimationTree.cpp, Seek, GetNodesWithClips, GetClipNames, Advance, DumpDebug
(the macro renames and private wstring/ECDynArray gone), StopTreeAnimations, UpdatePose, Object::AddAnimationTree.
AnimationManager callers: ClientAIMaster::Update, EclipseGame::FrameStep, SetWorldClocksStopped, UnloadModule,
FrameUpdate, GameModeCutscene::Enter, GameModeCharGen::Enter, ReleaseGraphicsCaches, Object::GetFrameDelta,
AnimationTask, GETANIMATIONLENGTH, GETANIMATIONEVENTTIME, ISceneInstance.cpp.

Out-of-line declarations used (explicit specializations of members the exe calls out of line, no `namespace std` block):
`std::list<void*>::push_back` (AnimationManager.h), `std::pair<list<void*>::iterator,bool>::pair()` and
`std::vector<void*>::push_back` (TakeEventsFor), `std::vector<void*>::resize(unsigned)` (GetNodeNames),
`std::vector<ECString>::push_back` (DumpDebug), `std::vector<unsigned int>::push_back` (AddAnimationTree).

## Kept (not moved)

- The two atexit stubs 0x00AD8950, 0x00AD8960 (private `namespace`/struct named AnimationManager and a private wstring).
- Callers holding their own slot-only AnimationManager views and private std/ECDynArray/SynchSafePointer types:
  CCObject::DispatchAnimationEvents 0x0069A600 and VfxManager::DispatchAnimationEvents 0x0079EB00 (private
  `ECDynArray<unk_ptr>` and `std::vector`: TakeEventsFor is their `PlayEvents`, slot 15), Actor::AddAnimationTree
  0x007DD8D0, CutscenePlayer::CutscenePlayer 0x007E10A0 (std::wstring-keyed GetTree), AnimBase::AddTree 0x00A61B10
  (ListTreeClips with private vectors). Each compiles as before and does not include the real header; they need their
  own string/array types settled first.
- Four files keep a file-local `class String { ECString* ToLowerAscii(ECString*); }` cast for ToLowerAscii: FindTree,
  FindAnimation, RegisterTree, RegisterAnimation (still the name-only status they had; 0 bytes differ).
- `Animation::ModelAnimation` has no header: GetAnimationLength/IsAdditive/IsOverride keep a three-member view each
  (the same view as before; 8 files in all). The `Obj90` object at +0x90 stays a one-slot class.

## Overlaps with other owners (not touched)

- include/ECBase/ECString.h lacks `ToLowerAscii(ECString& out) const` (0x004C3A50; the checker's name for it is
  `ECBase::ECString::ToLowerAscii(ECBase::ECString&) const`). With it the four name-only files above become MATCH.
- include/Multithreading/SynchSafePointer.h has no default constructor closure: `new SynchSafePointer<T>[n]` compiles its
  own `??_F` stub; Load 0x00813140 is MATCH with it, the exe's stub is 0x00812E80.
- include/Graphics/ISceneInstance.h (changed here, listed because many forks include it).

## Names (exe evidence; for the address library, not contacted)

- **0x00812E80** `RefHandle::RefHandle`: the default-constructor closure of `SynchSafePointer<Animation::ModelAnimation>`
  (what `__ehvec_ctor` calls in `AnimationTree::Load` 0x00813140 at 0x00813237, after `push 0x538F30` (the destructor)
  and `push 0x812E80` at 0x00813229).
- **0x0080E2F0** `Animation::AnimationManager::DeleteEventList`: its `this` is not the manager but one of the two event
  queues (`Core::ListQueue<void*>`): ClearEvents 0x0080E3A0 calls it with ecx = this+0xA0 or this+0xB0 after
  `cmp [ecx+8],0` (the list's size). The class-honest name is a ListQueue<void*> member; kept under the library's name here.
- **0x00810A60** `Animation::AnimationManager::NameMap::operator[]` is `std::map<ECBase::ECString,SynchSafePointer<
  Animation::AnimationTree>>::operator[]` (RegisterTree 0x00810C40 calls it on this+0x34; RegisterAnimation 0x00810B50 calls
  0x00458D60, the `<ModelAnimation>` instance, on this+0x04). `NameMap` is not a class.
- **0x00458D60** is the same map's operator[] for `SynchSafePointer<Animation::ModelAnimation>`.
- **0x0062ABC0** `ECBase::ECList<?>::erase(void* out, Cursor* position)`: constructs a `pair<iterator,bool>` in the raw
  storage `out` (0x005389F0) and returns it.
- **0x0080F380** TakeEventsFor: third parameter is dword-sized and doubles as the event cursor (the exe reuses its slot).
- **0x00811F70..0x00813510** `Animation::AnimationTree`: `unk10` is the GFF string base (GetNodeName = nameBase+4+offset),
  `unk14` the tree's name string (the key `Object::AddAnimationTree` 0x0054D230 looks the tree up by).

## structs.csv rows (AnimationManager and AnimationTree, field evidence)

Animation::AnimationManager (all from 0x00810210 unless noted):
- +0x04 animations, 0x30, WStringMap<SynchSafePointer<ModelAnimation>>: `lea ecx,[esi+4]; call 0x8100C0` at 0x00810258 after the null handle at 0x00810253; FindAnimation 0x0080F780 reads it.
- +0x34 trees, 0x30, WStringMap<SynchSafePointer<AnimationTree>>: `lea ecx,[esi+0x34]; call 0x8100C0` at 0x00810275; FindTree 0x0080F650; RegisterTree `add esi,0x34` at 0x00810CB9.
- +0x68 lastTime (double): `fstp [esi+0x68]` 0x008102E4; Update 0x0080E280 `fsub qword [ecx+0x68]`.
- +0x70 time70, +0x78 time78: `fst [esi+0x70]` 0x008102D5, `fst [esi+0x78]` 0x008102DF; GetTime 0x00810320 returns +0x78 for game.
- +0x80 frameDelta80, +0x88 frameDelta88: Update; GetFrameDelta 0x00810340.
- +0x90 unk90 (pointer to an object with a deleting destructor in slot 0): `mov [esi+0x90],0` 0x0081028A; ~AnimationManager 0x00810360 `call [vtable]` with push 1.
- +0x94 paused (byte): `mov byte [esi+0x94],0` 0x008102D8; SetPaused 0x00810300.
- +0x98 timeScale (double): `fld1; fstp [esi+0x98]` 0x008102E7; SetTimeScale 0x00810310; Update multiplies by it.
- +0xA0 listA0, +0xB0 listB0 (Core::ListQueue<void*>, 0x10 each): `lea ecx,[esi+0xA0]/[esi+0xB0]; call 0x4C5C60` (push 0) at 0x00810294, 0x008102A6.
- +0xC0 mutexC0, +0xE0 mutexE0 (Mutex, 0x20): `push 6; push 1; lea ecx,[esi+0xC0]/[esi+0xE0]; call 0x4CB280` at 0x008102BA, 0x008102CE.
- sizeof 0x100: mutexE0 (+0xE0, 0x20) is the last member the constructor builds.
- vftable 0x00B26584 at +0 (26 slots); IMemoryFootprint base vftable 0x00AF26D4 is stored first in ~AnimationManager.

Animation::AnimationTree:
- sizeof 0x8C: GetMemoryFootprint 0x00812030 `add *bytes, 0x8C`.
- +0x04 SynchSafePointerList<AnimationTree> (vftable_at_4 0x00B26644), virtual base SynchSafePointerListBase at +0x54 (vftable_at_54 0x00B26650), own vftable 0x00B2665C at +0.
- +0x08 source (Resources, 4 bytes): 0x00813300 `source = resources`; GetMemoryFootprint tests it and calls Resources::Size 0x004D57B0.
- +0x0C ownedBuffer: 0x008133E0 stores it, 0x00813030 `operator delete` it.
- +0x10 nameBase: Load 0x00813140 `[esi+0x10] = image + [image+0x18]`; GetNodeName 0x00811F70 adds it plus 4 plus the record's word.
- +0x14 unk14: Load stores the ReadStringPtr of field 0xFB6; Object::AddAnimationTree 0x0054D230 looks the tree up by it.
- +0x18 nodes: Load `[esi+0x18] = list.first + 4` (field 0xFB5); GetNodeName reads `nodes[index*7]`.
- +0x1C nodeCount: Load `[esi+0x1C] = *list.first`; GetClipNames loops to it.
- +0x20 clips: Load `operator new[](nodeCount*8+4)` with the SynchSafePointer vector constructor (0x00538F30 destructor, 0x00812E80 constructor closure); ~AnimationTree `delete[]`.
- +0x24 nodeIndex (hash_map, 0x30): Load `operator[]` 0x00812E90 keyed by the node-name pointer.
- Node record 0x1C bytes: +0 name offset, +4 clip-name offset (`index*7` words), +8 event flags (Seek 0x00813B00 passes it to Entry::FireEvents), +0x14 count (CreateInstance 0x00813510 `count > 0` marks the entry active).
