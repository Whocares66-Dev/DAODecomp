# Cluster HA: private class copies in engine headers

Measure: each group over the reach of its changed headers plus changed files, master exported with git archive vs the branch commit, 8 jobs (scratch/measure.py in the worktree; not committed).

| Header | State | Evidence / blocker |
|---|---|---|
| AlertPool.h | done | real ECDynArray (continued from the earlier agent's diff); Notifications units adjusted |
| CCVisualEffectPool.h | done | real ECDynArray<void*> / ECDynArray<CCVisualEffect*>; the VfxManager units use ECDynArray<pair<unsigned,CCVisualEffect*>> (`kept`), `ECDynArray::Reserve` (0x0079DE70) declared; 0x00548C40 is named by the library `Core::GetVectorRange<..>` so ReleaseListedEffects keeps a one-member `struct Core` and calls it on the array |
| SaveGameMessage.h, PopGUIScreenMessage.h | done | real Messages/GameMessage.h; InitType returns void (base slot 2); the inline `GameMessage::GetType` copies in the .cpp files became the guard expansion DeleteSaveGameMessage.cpp uses |
| CNetLayerIdQueue.h | done | `std::list<unsigned short> ids` + tag (0x00A41FE0 ctor, PopFront via front/pop_front); includers call `ids.size()` and declare `template<> void std::list<unsigned short>::push_back(const unsigned short&)` (out of line in the exe) |
| FinalizeVFXTask.h | done | Multithreading/Task.h, SmartData/Attribute<unsigned int> |
| CreaturePropertyAttribute.h, CreaturePropertyDepletable.h, CreaturePropertyDerived.h | done | new CreaturePropertySimple.h; real CreatureProperty.h and DerivedFunctionality.h (those two still carry std stand-ins of their own, not in this list; <string> and <vector> are included first so their guards skip them); `unk44` was `DerivedFunctionality::owner`; SaveGame::PrepareTemplates loses its rename #defines |
| ArrayItemIteratorImpl.h | done | real ECDynArray<CCItem*> |
| CEzLcd.h | done | real CLCDOutput/CLCDManager (Update -> Update/Draw, FUN_00898C40/00898D50 -> the Initialize overloads taking lgLcdConnectContextW/ExW); CEzLcdPage pad is `0x9c - sizeof(CLCDManager)` |
| MaterialObjectRef.h | done | Stub.h (gains `GetAddress_0x8`, 0x004F9390); casts in the .cpp |
| AnimWeightRequests.h | done | real ECDynArray<Request>, forward-declared AnimBase (the real AnimBase.h keeps weightRequests opaque); the library names the empty request `AnimWeightRequests::s_defaultRequest`, so Get() keeps that static; `resize(n)` is out of line (0x007F4CC0) |
| CooldownEntry.h | left | real ECString/Attribute<float> make the entry itself match, but the five CooldownManager units each carry stand-in Core/ECList/Attribute/std::list declarations (Tick is a recorded NAME give-up) |
| ListWithDefault.h | left | bytes match with ECString/std::list, but the library names 0x00479A70 `std::list<Elem68>::_Buyheadnode` (VC8's list has only `_Buynode`): a name the checker holds against it |
| CursorTarget.h | done | not derived from Attribute: the constructor stores no vftable, so it is a plain class holding `SmartData::Attribute<int>` at +0 (size 0x10 checked); `center(0,0,0)`/`direction(0,0,0)` with the real Math::Vector4f(x,y,z); `unk68` is an ECString. Both functions match |
| AreaObjectsIterator.h | left | real CCArea/CCObject compile, but CollectCandidates calls non-virtual `CCObject::Area` (0x00695180), `std::vector<void*>::empty` (0x0086BEE0), out-of-line `size` (0x0067D390); CCObject.h would need the member (reach of the whole game) |
| ChunkPool.h | left | the pool's `size()`/`resize`/`push_back` are out-of-line specializations on std::vector<unsigned>; with a real ECDynArray 6 of 8 functions change shape (0x006B3FC0, 0x006C37F0, ...) |
| MovementAnimController.h, MeleeRing.h, PooledListNodePool.h, MapTrail.h, PlotDestinationMap.h, MapItemIteratorImpl.h, LodBand.h, SyncAlign.h | left | each defines std::vector/wstring/map/list stand-ins that the matched .cpp files (and their includers: renaming #defines in PooledList.h, `#define std` in the Journal units, a map built with a comparator object in LodBand) depend on; SyncAlign.h carries a partial CCCreature whose members (animIface at +0x70, syncRecord at +0x750) are not in the real CCCreature.h |
| DerivedFunctionality.h, MessageRegistryRows.h | already clean on master | |

<<<<<<< HEAD
## Second pass (coordinator asked to continue on the remaining headers)

| Header | Result |
|---|---|
| AreaObjectsIterator.h | real CCArea.h/CCObject.h, `CCObject::Area()` (0x00695180) declared, `template<>` empty/size declarations: all but CollectCandidates match; there the exe keeps the array in esi and the index in edi, mine the other way round (score 103, same instructions). Declaration order, a for loop, a reference, an inline-checked element access were tried; reverted |
| ChunkPool.h | stand-in ECDynArray removed, helpers for the inline size/element access: Grow x2, ReleaseAll, ctors match; Release, Acquire and the destructor do not: the stand-in's checked element access (`if (i < size) { if (!(i < size)) _invalid(); return first[i]; }`) folds its second test away, the same text over the real ECDynArray (RawFirst/RawLast) keeps it (337 vs 274 bytes), dropping it gives 254 bytes. Reverted |
| PooledListNodePool.h (and PooledList.h's renaming defines) | real ECDynArray/vector, `vector<void*>::at` (0x00A37EB0), push_back, `vector<unsigned>::resize` declared: FreeNode, FreeAll, AllocateSlot and both constructors match; the destructor and Grow hit the same folded-check shape as ChunkPool. Reverted |
| CooldownEntry.h, SyncAlign.h, MovementAnimController.h, MeleeRing.h, MapTrail.h, PlotDestinationMap.h, MapItemIteratorImpl.h, LodBand.h | not reached in the second pass |
=======
## HA3 (second pass): pools, AreaObjectsIterator

Measured over the union reach of the changed headers (1477 translation units) against master exported with git archive, 8 jobs.

The accessor question: VC8's `std::vector::operator[]` is `_SCL_SECURE_VALIDATE_RANGE(_Pos < size()); return *(_Myfirst + _Pos)`, and ECDynArray's existing `operator[]` / `CheckedAt` are written the same way, so the real accessor was not wrong. What fails is the exe's mix of an out-of-line `std::vector<T>::size` (0x0067D390) in a loop condition with the inline element access in the same iteration (`ChunkPool<160>::~ChunkPool` 0x006C3A30): with `this->size()` inside the accessor, an explicit `size()` specialization also turns the accessor's test into a call. `ECDynArray::InlineSize()` (vector::size()'s body written out) is now what `operator[]` and `CheckedAt` test, so the accessor is unaffected by a `size()` specialization. Same bytes everywhere else. The earlier "keeps the inner test" result came from the RawFirst/RawLast spelling, not from the accessor.

Also found: the exe's ChunkPool<160>::Acquire calls `ECDynArray<unsigned>::operator[]` out of line (0x00616C40) for the second access and inlines the first; the pool declares that one specialization out of line and Release/ReleaseAll/Acquire's first access use a file-local `RecordAt` helper (`InlineSize`/`CheckedAt`). Making `operator[]` a plain `inline` instead reproduces Acquire without the helper but breaks ScriptVariableKey's Init (0x004E8750, wants it inlined), so it stays `__forceinline`.

| Header | State | Notes |
|---|---|---|
| ChunkPool.h | done | real ECDynArray<void*> chunks, ECDynArray<ChunkRecord<N>::Type> records; the 8-byte pool's records are another element type (the default element is 0x00C355F8, not 0x00C33AE4; both 4 bytes, type unknown, `int` stands for it); out-of-line `vector<void*>::size`, `push_back`, `vector<unsigned>::resize`/`vector<int>::resize`; Grow<160> keeps the exe's offset-in-the-parameter-slot loop (`RecordAtOffset` in the .cpp: start read, barrier, offset added from its stack slot). CameraRig units (RemoveBehaviour, ReleaseAllBehaviours, Update) adjusted to the real accessor (they still carry their own CameraRig copies) |
| PooledListNodePool.h, PooledList.h | done | real ECDynArray<unsigned> nodes / ECDynArray<void*> freeList; `IndexOf(*node)`, out-of-line `vector<void*>::at` (0x00A37EB0), `push_back`, `resize`; PooledList.h's renaming defines are gone. All 7 units MATCH, FreeNode gained its match (the name check) |
| AreaObjectsIterator.h | done | real CCArea/CCObject/CClientExoApp/<vector>; CollectCandidates matches with the real accessor (the esi/edi swap came from the stand-in's accessor); `CCObject::Area` (0x00695180) declared non-virtual in CCObject.h, `CClientExoApp::GetControlledCreature` (0x005D5CC0) in CClientExoApp.h; TargetIterator.cpp moved onto ECDynArray<CCObject*> (StepSortedTarget keeps the exe's repeated size computation through RawFirst/RawLast, and `_Sort` over `void**`) |
| CooldownEntry.h | left | CooldownEntry (ECString, Attribute<float>) and five of the six CooldownManager units match on real headers (new CooldownManager.h with Core::ListQueue known/running; Remove, SetCooldown, DestroyEntries, entry ctor/dtor), but FindOrCreate 0x0071D6D0 stays at score 1: the exe stores the new entry into the parameter's own stack slot (+0x28), every spelling tried (parameter by pointer reused as the entry; reference alias; `owner` copy; `__restrict`) puts it one slot lower. Tick (0x0071C840) and Find/ctor not started. The attempt is kept as scratch/cooldown.patch (not committed); landing it needs that one slot |
| SyncAlign.h | left | not started: SyncAlign.cpp itself and 14 includers carry private CClientExoApp/std::wstring/CCCreature copies; needs animIface (+0x70) and syncRecord (+0x750) in the real CCCreature.h and every includer moved to it |
| MovementAnimController.h, MeleeRing.h, MapTrail.h, PlotDestinationMap.h, MapItemIteratorImpl.h, LodBand.h | left | not started this pass (17/6/6/4/2/5 includers); MapTrail.cpp is on master with operator=, the default constructor and LoadFromResource already not matching |
>>>>>>> worktree-agent-a97a4b5ef246d1b18
