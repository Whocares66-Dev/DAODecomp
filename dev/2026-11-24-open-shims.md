# Open shims to retire (2026-11-24)

Forms merged because they reproduce the exe's bytes, with no evidence the original source looked like this.
Each must be replaced by the original form once found; none should be copied into new work.

| Where | Shim | Why it's there | Merged in |
|---|---|---|---|
| include/ECBase/ECDynArray.h | `FirstWord()` accessor read through a volatile reference | Actor::Reset 0x007D8920 and ApplyLookAtHeight 0x007DE060 re-read the start word at every access | cluster AC |
| src/Audio (SoundEventInstance::Start) | `#pragma strict_gs_check(on)` | the /GS buffer layout comes out reversed on the real ECString without it | cluster SE |
| src/Physics/PhysicsScene.cpp | `template<> __declspec(noinline) pair<set<PhysicsActor*>::const_iterator,bool>::pair()` | keeps 0x005389F0 an out-of-line call for FetchResults | PSU2 |
| src/Rendering/MaterialBuilderXML2.cpp | `__declspec(noalias)` on the out-of-line `vector<unsigned int>::push_back` | StartElement's cleanup-state stores move without it (258) | MT2/MT3 |
| src/Rendering/MaterialBuilderXML2.cpp | `SlotPrefix<N>` / `ResultSlot<R,N>` templates | call result-bearing virtual slots that standalone headers declare void | from master's per-class file |
| several | `class String { int WideToLong(); }` etc. | call library names (`String::WideToLong` 0x004C0990) on an ECString | from master |

Likely common cause for several: a callee's body visible or not in the original unit (see docs/compiler_tips.md,
pattern RI), or the original unit's grouping (same-file effects).
