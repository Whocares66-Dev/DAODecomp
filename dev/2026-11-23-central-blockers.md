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

## Step 2: CTlkTable.h, MemberFunctionMessageHandler.h, StdWString.h (not merged: 90 units still worse)

Reach: every transitive includer of CTlkTable.h, Messages/Private/MemberFunctionMessageHandler.h, StdWString.h,
LocString.h and the six message headers moved with it: 470 units, baseline 455 MATCH (on the step-1 commit;
`build/cb/s2x-base.jsonl`).

What was applied, in order (all in `step2-wip.patch` in this folder, against 52131e723):
1. MemberFunctionMessageHandler.h includes ECString.h before its container renames; CTlkTable.h includes it and drops
   its own `ECBase::ECString : std::wstring` copy.
2. 35 registration files lose their own `__forceinline void* operator new(unsigned, void*)` (the real one from <new>
   now reaches them; `build/cb/fix_placement.py`): all match again.
3. StopMovieMessage.h, SetClientOptionMessage.h, GUI/InvokeCallbackMessage.h, HideGUIScreenMessage.h,
   DisplayFloatyMessage.h, LoadExternalSaveMessage.h onto ECString (`tools/bighdr/hdr_to_ec.py`).
4. StdWString.h onto ECString across its 454-file reach (`tools/bighdr/stdwstring_switch.py`, group A's).
5. Rename hacks (`#define ECString TlkECString`) removed and stand-in string fields read as members (`.size`, `.cap`)
   turned into the real calls (`build/cb/fix_round.py`).

Result: 470 units, MATCH 455 -> 435 overall, 34 functions gained, 90 units worse: 66 no longer compile, 24 score
worse. The list, with each one's first error or differing function, is `step2-worse.txt`. Kinds:
- headers that define their own ECBase::ECString / std::wstring / ios_base / char_traits besides the real ones
  (RIMTreeManager.h, PlotManager files, UploadCharacterInfo, GameModeDialog's AddResponse);
- files that rename `std` around VC8 headers (xstring/xmemory syntax errors, typeinfo's `exception`, cstdlib's div_t);
- stand-in string internals read directly (`ptr`, `cap`, a `wstring` member of ECString, `CallbackStringBody`);
- call sites built for the stand-in signatures of the moved message headers (InvokeCallbackMessage,
  StopMovieMessage, SetClientOptionMessage: pointer vs const reference);
- 24 functions whose bytes change with the real string (e.g. CClientExoApp ctor, ShutdownGame, LocString::SetText,
  the message registration and LoadExternalSaveMessage/SetClientOptionMessage class files).
Each is a file rewrite on the real types; no further script reached them. Kept at master's state until that is done.
