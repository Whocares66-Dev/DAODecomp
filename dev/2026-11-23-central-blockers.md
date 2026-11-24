# Central blockers, steps 1 and 2 (2026-11-23)

## Step 1: ECString.h

Reach: every transitive includer of ECString.h, CastRecord.h, GUI/ScaleformTokenObserver.h, SmartData/TokenPath.h,
MeshChunk.h (`tools/bighdr/cb_reach.py`): 1,774 units, 3,200 functions. Baseline on master ee9f42d65: 3,020 MATCH.
Final: 3,026 MATCH, gained 6, lost 0, no score worse (`tools/bighdr/measure.py`, `compare.py`; ReadClothMeshGroup
re-checked after its fix).

Changes to ECString.h, all from the exe:
- `using BaseString::operator=` dropped: the original assigns a literal through the implicit conversion and
  ECString::operator=(const ECString&) 0x004C2AB0 (CProjectile::QueueAbilityCastImpact 0x007E71C0 now MATCH).
- `ECString& append(unsigned long)` at 0x004C3780 (it builds ECString(value, 0) and appends it).
- `size_type find(wchar_t, size_type) const` at 0x004C1000, out of line.

Headers moved with them (group D's prepared patches): CastRecord.h (its stand-in wstring -> ECString; CastRecord.cpp
3/3 MATCH, was 0/3) and GUI/ScaleformTokenObserver.h (Rebind 0x00524B80 MATCH; AddTokenObserverWithID byte-identical).
ReadClothMeshGroup 0x0058ECE0, which reached CastRecord.h's old stand-in default constructor, now builds its default
argument as `ECBase::ECString()` (out of line, 0x004C0D90): MATCH (was score 4).

**BuildPrimitiveBlueprint 0x00557590 reacts to the number of declarations in its unit, not to what they are.**
With ECString(long) already declared, adding any one more member to ECString moves one load in its first loop
(4 bytes; `build/cb/probe_bpb.py`). Removing two unrelated members restores it; moving the new ones elsewhere in the
class does not. A VC8 tie-break on internal declaration numbering, not a fact about ECString. A search over single-line
deletions in its own file (`build/cb/bpb_search.py`) found that dropping its unused `#include <math.h>` restores the
match; that include is gone (nothing in the file uses math.h). Expect this function to move again whenever its unit's
declaration count changes; it is evidence of nothing.

Not done in step 1: SmartData/TokenPath.h. Switching it to ECString breaks all 5 of its units: TokenPath.cpp reads the
stand-in's `pad` words, GetAbilityAttributes constructs TokenPath from a stand-in string. File rewrites, left.
