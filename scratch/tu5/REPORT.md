# q5 report (Animation + CameraConstants after the split)

Branch tu5/q5, commit d7debd1abc (on 3a4160cb63). No full builds after the protocol change.

## Done
Removed 4 body-less `template <>` declarations (none had a same-file specialization body):
- FacialAnimationManager.cpp: `FacialAnimSetMap::Map::_Mybase::erase`, `BoneHashMap::_Mybase::insert`
- ModelAnimationTree.cpp: `ECDynArray<ECString>::InsertAt`, `ECDynArray<unsigned>::ReserveIfAboveSize`
- SyncAlign_SyncAlign.cpp: `SmartData::Attribute<unsigned>::Get`
Proof: tools/daocheck.py per file, MATCH counts identical before/after (44, 42, 14, no DIFFERS); lint --strict clean.
Before this the batch was also built and checked at the baseline (exe_accuracy TOTAL 864,617 B / 9.942%, same as coordinator baseline);
no after-link was run (protocol change).

## Tried and kept (removal makes the exe's out-of-line calls inline: DIFFERS)
- AnimBase.cpp: all 7 decls (removal alone of `basic_string<wchar_t>::resize` already breaks FindTreeIndex,
  SetBlendTreePriority, MoveTreeBefore, AddTree, RemoveTree; the ECDynArray<ECString> ones are not isolated).
- AnimationManager.cpp (`list<void*>::push_back`, `vector<ECString>::push_back`): 1 DIFFERS.
- ModelAnimation.cpp (`vector<SynchSafePointer<void>*>::empty`): SynchSafePointerList dtor differs (177 vs 185).
- MovementAnimController.cpp (`basic_string<wchar_t>::resize`, out of line at 0x004C3F90): 1 DIFFERS.
Need the documented `template __declspec(noinline)` form in the calling unit or a header-level change; not done.

## Left
Data rows (data_q5.md) and the .CRT$XCU rows: not started. Finding: the Animation CRT rows ("ours 0 live") are objects
staged as .lib members (stage_ulibs), which rdl does not attribute to a unit; likely a measurement artifact, re-check
after the coordinator's rdl run. Physics/Camera files went to the other agent.
