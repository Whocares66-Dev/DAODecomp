# Shared members for the long tail (2026-11-24)

The tail waves T1-T4 and U1-U3 kept six headers back because some shared headers were missing members. This pass
reads those members from the exe and adds them. It then moves the waiting headers whose units now build on the real
types.

**Result:** 3 of the 6 waiting headers moved: AnimSceneManagerDefault.h, AttackRecordList.h and FBFloat32Resource.h.
The other 3 are blocked by headers outside this set; the reasons are below.

**Measurement:** the union of the 10 touched headers' transitive reach was measured on both trees, plus the edited
units: 100 units, 191 functions. It was checked on this branch and on an export of master f936acbc2.

- MATCH: 173 on master, 173 here.
- Nothing worse, no unit lost, no stand-in added.

## Members

### Multithreading/TaskGroup.h

- `void Begin()` 0x004D7D60, out of line. If the ThreadManager is not shutting down, it sets `unk1C.Exchange(size - 1)`
  and `unk20.Exchange(size)`.
  - `unk20` (+0x20) is an `AtomicInt`, not an int: Begin calls AtomicInt::Exchange 0x004EBB40 on it.
  - The constructor 0x004D7EA0 stores 0 there through AtomicInt's inline constructor.
- `void Wait()` 0x004D7CD0, out of line. It runs RunNextTask until `unk1C` goes negative, then yields until `unk18` is
  set. It then yields while `unk20` > 0, for at most 1000 ms (GetTickCount).
- `void RunNextTask()` 0x004D7C40, declared (Wait calls it).
- `AtomicInt::Get() const` 0x004621C0 is the one-instruction getter `mov eax,[ecx]; ret`. Wait reads +0x1C and +0x20
  through it. The address is shared by many tiny getters (the library's `Stub::GetDword_0x0`), so the name is
  INFERRED and nothing goes to addr-lib.
- The Begin and Wait files are now on the real header. They used to carry local TaskGroup copies.

### FixedArray.h

- `void Resize(unsigned int)` 0x007CB2F0 (`<unsigned int>`), out of line, ret 4. It allocates `new T[count]` zeroed,
  copies `min(count, old)` elements, then deletes the old storage. 0x007CB370 is the `<std::pair<unsigned,float>>`
  copy.
- The destructor is inline: `~FixedArray() throw() { Free(); }`. The exe has no ~FixedArray of its own: the owners'
  destructors call Core::PointerArray::Free 0x005C8CA0 on the array directly. Seen in ~ClusterEntry 0x00669E60 and
  ~AttackRecordList 0x00697150 (0x006971FB).
- Typed element access: `T* Data() const` and `unsigned int Size() const`, both inline.
  - The class still derives from Core::PointerArray (`void* data`, count).
  - No out-of-range accessor was added. The library names the default slot two ways: `FixedArray<unsigned int>::s_default`
    0x00C34BCC, but `ECBase::ECStaticArray<AttackRecord*>::s_default` 0x00C35340 (see "For addr-lib").

### CutscenePlayer.h

- `CutscenePlayer(const ECBase::ECString& name)` 0x007E26E0, ret 4. The name is assigned to the string at +0x2C
  (ECString::operator= 0x004C2AB0) and passed to Resources::Find.
- `~CutscenePlayer()` 0x007E10A0, out of line. There is no vftable, so there is no deleting destructor.
- `bool SetStageByTag(const ECBase::ECString& tag)` 0x007D2AA0, ret 4.
  - It reads the tag's length at +0x14 and passes the tag to CCArea::FindNearestNamedEntry.
  - GameModeLoading::AreaLoadSteps 0x006C8EF0 passes EclipseGame's stage ECString.
- `bool BindObjectIdToActorByTag(const ECBase::ECString& tag, int objectId, bool putBack)` 0x007E3390, ret 0xC.
  ScriptCommand::LOADCUTSCENE needs it.
- `int state` at +0x94 (structs.csv): 2 in the constructor, 0 after Load, 6 when Load fails.
  GameModeCutsceneData::Create tests it.
- **Kept out:** the second constructor 0x007E2A70 (gff4Struct, name), ret 8. Its first argument goes only to Load
  0x007E1910, whose own first parameter type is not settled.

### FloatRamp.h

- `FloatRamp()`, inline: `t, active, elapsed, duration, +0x10 = 0`, in that order.
- `void Stop()`, inline: `active, t, elapsed, duration = 0`.
- Evidence: Renderer::FBFloat32Resource's constructor 0x0045F180 and SetValue 0x0045ED90 do these stores in their own
  bodies, with no call. Both MATCH on the global header.
- +0x10 is now `float unk10`; it was `char pad_0010[4]`.

### WStringMap.h

- `FindResult Find(const ECBase::ECString& key)` 0x00A5E9F0, out of line, ret 8 (hidden result pointer, then the key).
  - `FindResult` is `{ Map::iterator it; bool found; }`.
  - The result is cleared, and the tree's std::map::find 0x00512A10 runs on `this`. When the iterator is not end()
    (checked), found is set to 1 and the iterator stored.
  - It is declared only: no unit can call it under this name until addr-lib renames the address (see "For addr-lib").
- `void ClearAndDeleteValues()` 0x005B7BC0, out of line. 0x005B8120 and 0x005B8330 are jmp thunks to it.
  - It walks a checked const_iterator (`_Inc` 0x0045F110) and deletes each value through its virtual destructor
    (`push 1; call [vftable]`).
  - Then it does the tree's clear(): `_Erase` 0x0045F730 of the root, the head relinked, size 0.
  - It is for pointer values; ~SoundProjectMap 0x005B8B50 calls it.
- `explicit UIntMap(const T& value) { defaultValue = value; }`, inline.
  - CombatAnimPicker's constructor 0x007AAA50 zeroes two registers for `std::pair<unsigned,unsigned>()` before the
    tree's _Buynode, and stores them at +0x10/+0x14 after it. +0xC is not written.
  - On the real `UIntMap<std::pair<unsigned,unsigned>>` with this constructor, `CombatAnimPicker() :
    lastPickByAttacker(std::pair<unsigned,unsigned>()) {}` MATCHes 0x007AAA50. The default constructor scored 102.
  - With `_Tree::erase(iterator, iterator)` declared out of line, `~CombatAnimPicker() {}` MATCHes 0x007AAAD0.
- UIntMap was not renamed to Map (that waits for the ObjectNode branch).

## Headers moved

| Header | Units | Result |
|---|---|---|
| Animation/AnimSceneManagerDefault.h | AnimSceneManagerDefault.cpp, ISceneSubManager.cpp | on the real TaskGroup (its private TaskGroup removed); 10/10 MATCH |
| AttackRecordList.h | its 7 units, plus ClusterEntry.cpp in FixedArray.h's reach | on the real FixedArray (its private FixedArray and Core::PointerArray removed); 11/11 MATCH |
| Renderer/FBFloat32Resource.h | FBFloat32Resource.cpp and FloatRamp.h's 22-unit reach | on the global FloatRamp (its private Renderer::FloatRamp removed); 8/8 MATCH in the two files |

In AnimSceneManagerDefault.cpp:

- BeginUpdate reads `GetStageCount()` into an unsigned local; the exe compares with `jbe`.
- The push_back specialisation is now `std::vector<Multithreading::Task*>`.

## Blocked: the members are in, the headers wait

- **GameModeCutsceneData.h.** With the real CutscenePlayer.h:
  - GameModeCutsceneData.cpp (FreeContents, Create) MATCH.
  - AreaLoadSteps 0x006C8EF0 MATCHes, with SetStageByTag taking the ECString.
  - ScriptCommand::LOADCUTSCENE 0x0066D230 cannot compile. It includes ScriptArray.h, which defines a fake
    `std::vector` (34-unit reach), and CutscenePlayer.h brings ECDynArray.h's real <vector>.
  - Next step: ScriptArray.h on the real <vector>.
  - LOADCUTSCENE also needs ECDynArray::At out of line. The exe calls it at 0x00A2DAB0 (`<wstring*>`) and 0x005C1770
    (`<unsigned int>`); ECDynArray.h has it inline (a need for ECDynArray.h's owner). This is master's one reference
    problem in that unit (score 4).
  - Set back.
- **CombatAnimPicker.h.** Both of its functions MATCH on the real UIntMap (above). The three CSSubActionHandler units
  that include it still cannot compile:
  - SubActionPool.h (6-unit reach) defines a fake `ECBase::ECDynArray` and `std::vector`.
  - 0x007AB8D0 Initialize wraps CombatAnimPicker.h in `#define std CombatPickerTypes`.
  - Next step: SubActionPool.h on the real ECDynArray, then CombatAnimPicker.h is the two-file switch above.
  - Set back.
- **SoundProjectMap.h.** The real members are in. SoundProjectMap::LoadProject 0x005B9620 MATCHes on master by calling
  0x00A5E9F0 under the library's name `std::map<std::wstring,?>::find`. The real Find is a WStringMap member, so the
  move would turn that MATCH into a name difference. It waits for the rename below.

## For addr-lib (checked in the exe)

1. **0x00A5E9F0 `std::map<std::wstring,?>::find` is the engine map's Find, not std::map::find.**
   - It writes a 12-byte result `{iterator (8), bool found}` through a hidden pointer (ret 8). std::map::find returns
     an 8-byte iterator.
   - It calls the real std::map::find 0x00512A10 on its own `this`, then sets found when the result is not end().
   - Callers pass a WStringMap as `this`: SoundProjectMap::LoadProject 0x005B965F, 0x005B8060 (ecx passed through),
     and AnimBase::RemoveTree (AnimBase::s_treesByName is a WStringMap<void*>).
   - Proposed: `WStringMap<?>::Find`.
   - 0x005B8060, now `WStringMap<?>::Find`, returns the found value or 0 and would need another name; proposed
     `WStringMap<?>::FindValue` (INFERRED).
2. **0x00C35340 `ECBase::ECStaticArray<AttackRecord*>::s_default` is a FixedArray's default slot.**
   - AttackRecordList's +0 array is built by FixedArray<unsigned int>::FixedArray 0x00455B30 (0x006970EA), resized by
     FixedArray<unsigned int>::Resize 0x007CB2F0 (0x006970FB) and freed by Core::PointerArray::Free (0x006971FB).
   - ~AttackRecordList and Get read 0x00C35340 as its out-of-range element.
   - The library names the same container's statics `FixedArray<unsigned int>::s_default` 0x00C34BCC and
     `FixedArray<Graphics::RenderTarget*>::s_default`.
   - Proposed: `FixedArray<AttackRecord*>::s_default`.
