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

### Step 2, cause 3/5 (37 units, this branch): the helper-with-literal rule

The rule, for AGENTS.md: **a string the original builds from a literal only to pass it on is a temporary, converted at
the call, never a named local.** When the name goes to more than one place (hash it, then register it), write an inline
helper that takes `const ECBase::ECString&` and call it with the literal:

```cpp
// The member name is the caller's temporary, converted from the literal at the call (no /GS buffer cookie, as the
// original): an inline helper taking const ECString&.
__forceinline void RegisterNamedMember(NamedMembers* table, const ECBase::ECString& name, void* attr)
{
    unsigned int h = Crc32Wide((void*)name.c_str(), name.size());
    table->AddMember(h, attr);
    table->SetMemberName((ECBase::ECString*)&name, h);
}
...
RegisterNamedMember(&smartObject.namedMembers, L"IsPlaceable", &isPlaceable);
```

When the name goes to one callee that takes `const ECString&`, pass the literal straight to it (`SetStringById(id,
L"")`, `RegisterText<T>(L"...")`, `InvokeCallbackMessage(L"inventory", L"Inventory.FlashFullOverlay", text)`). When
the callee is declared with a pointer, wrap it in a one-line helper taking `const ECString&` and passing `&name`
(`PopInputMode`, `DeactivateInputMode`, `FindEffectResource`). Keep the call and the use of its result in one full
expression when the original destroys the temporary after the use (ReadPendingScreenshot's
`found->aF8.SetValue(ExifValue(file.exif, L"Hero"))`).

Why: VC8 /GS (`/GS` is on) treats an ECString local as a buffer as soon as its `_Bx._Buf` address is taken inline
(`c_str()`, `size()`/compare through `_Myptr()`, an inlined map compare). A buffer gets its own cookie
(`mov eax,[__security_cookie]; xor eax,esp; mov [esp+N],eax` right after `sub esp`) and a slot above the other locals.
The originals have no buffer cookie, only the EH frame's. Probes (`build/cb/gsprobe2`, VC8 SP1 with the game's flags):

| form | buffer cookie |
|---|---|
| named local, inline `c_str()` | yes |
| named local, passed by address to a free, member or virtual function | yes |
| named single-use local passed to an inline template | yes |
| temporary from a literal through an inline helper's `const ECString&` | no |
| the same with `/GL` + `/LTCG` | unchanged |

It is also what the source most plausibly was: a string literal at a `const ECString&` parameter.

Proof, per unit: master's score -> this branch (all on the real ECString; MATCH = byte-identical, names agree):

| unit | before | after |
|---|---|---|
| CCPlaceable::InitFields 0x0074EA90 | 28 | MATCH |
| PRCGUIShared::PRCGUIShared 0x004B4E50 | 40 | MATCH |
| RegisterText / RegisterBindingText 0x00611960, 0x00611A20, 0x00611C60, 0x00786960 | 4 each | MATCH |
| GUILogin::HandleMessage_DoLogoutMessage 0x0061AE50 | 8 | MATCH |
| SaveLoadProxy::AddSaveFileInfo 0x006CF550 | 16 | MATCH |
| ScriptCommand::TAKESCREENSHOT 0x00653700 | 40 | MATCH |
| LocString::SetText 0x004D1BB0 (takes const ECString&) | 4 | MATCH |
| TlkString::ReadFromStruct 0x0062ED60, LocalisedString::ReadGFF4 0x0075BD30 | 4, 4 | MATCH |
| ScriptCommand::GETPLACEABLEPOPUPTEXT 0x0065F2E0 | 4 | MATCH |
| CCWayPoint::CCWayPoint 0x007C3A30, SaveToStruct 0x007C3C30 | 8, 4 | MATCH |
| CCCreature::HandleMessage_AcquireAllItemsMessage 0x006A1FD0 | 8 | MATCH |
| Store::BuyItem 0x007ECF00 | 8 | MATCH |
| CCCreature::HandleMessage_UnequipItemMessage 0x006BC050 | 12 | MATCH |
| GameModePartyPicker::~GameModePartyPicker 0x0076A980 | 4 | MATCH |
| TutorialControl::~TutorialControl 0x00693DE0 | 8 | MATCH |
| GameModePregame::Leave 0x0064CF30 | 4 | MATCH |
| FilteredGroupedItemView::Entry::Entry 0x007F8800 | 12 | MATCH |
| GameModeDialog::Update 0x0068DDD0 | 4 | MATCH |
| GameModeDialog::Leave 0x006910D0 | 8 | MATCH |
| CClientExoApp::ShutdownGame 0x005D7180 | 16 | MATCH |
| CClientExoApp::Initialize 0x005DB7F0 | 40 | MATCH |
| CClientExoApp::CClientExoApp 0x005DC510 | 40 | 12 (code identical; three vftable names from shared headers) |
| GUICommunityFeatures::ReadPendingScreenshot 0x00626D00 | 48 | MATCH |
| GUICommunityFeatures::HandleMessage_UploadSelectedScreenshotsMessage 0x006233B0 | 8 | MATCH |
| ScriptCommand::SHOWPOPUP 0x00663810 | 4 | MATCH |
| GUICommunityFeatures::UpdateAchievementText 0x006220A0, CCCreatureStats::GetStringAttr_0x7C 0x00719F90 | MATCH | MATCH |
| Input::AllowModes 0x006DC880, AllowInputModes 0x006DC8C0, GroupByName 0x00890E50 | MATCH | MATCH |
| TextSet 0x0088F5A0 / 0x0088F930 / 0x0088F9A0, GameModePregameData::FreeContents 0x0064D180 | MATCH | MATCH |

Other forms the same pass found:
- **Return by value**: GetStringAttr_0x7C returns `ECBase::ECString` by value. Its `volatile int` stand-in for the
  return flag is gone.
- **Real headers, not local stand-ins**: SHOWPOPUP and UpdateAchievementText take `Format` and `c_str()` from
  ECString.h, not from a local `namespace ECString` or a hand-read buffer. GameModePregameData.cpp loses its empty
  `class ECMemory`.
- **A value pair as a temporary**: TextSet::Insert passes its key/flag pair to the map insert as a temporary.
- **Renamed std namespaces**: InputModes.h re-included `<xutility>` under its `std` rename. With ECString.h it is
  already in, so the renamed std needs `pair` brought in (`using ::std::pair`), as GameModeDialog::Leave already did.

Header changes on this branch (uncommitted, combined later):
- InvokeCallbackMessage's constructor takes three `const ECString&`. The class file defines it so, and all 10 of its
  functions match.
- LocString::SetText takes `const ECString&`: the exe assigns through 0x004C2AB0.
- ECString.h gets `append(long)` at 0x004C3700, `PoolCharString` and `ToNarrow() const` at 0x004C3AE0.

Later on this branch:
- **LocString::AssignText** is one function: `LocString& AssignText(const ECString&)` at 0x004D1C30 (Reset, SetText,
  return *this). Its callers pass the string. RefreshActionLabels moved onto the real LocString.h and ECString, so its
  own std::wstring and LocString are gone (score 24 -> MATCH).
- **ToNarrow callers** (0x004C3AE0): six files called `ToUtf8()` (0x004C2CC0, the UTF-8 conversion). They now call
  `ToNarrow()` into an `ECBase::PoolCharString`.
- **InvokeCallbackMessage callers** on the reference constructor: DISPLAYPORTRAITMESSAGE (20 -> MATCH) and
  AcquireItemMessage (12 -> MATCH), from helper 2's fixes. HandleLoginState comes from helper 2's ee6f28d0e.

Final measurement, ECString.h's whole reach (2207 units, with this branch's uncommitted headers):
- MATCH: master 3454 of 3715 functions; this branch 3517.
- Worse than master: 38 units, all on the helpers' lists (22 helper 1, 16 helper 2).
- `build/cb/ecs-base.jsonl` holds master's results, `build/cb/ecs-final.jsonl` this branch's.

### CTlkTable.h's private ECDynArray: what the exe says (not applied; blocked on three library names)

CTlkTable's `entries` (+0x24) is an `ECBase::ECDynArray<CTlkTable::TlkEntry>`. The private vector and ECDynArray copies
in CTlkTable.h stand in for it. Read in the exe (Ghidra, 2026-11-23):

- **0x004E4B10** (library: `CTlkTable::EraseVectorElementAt<CTlkTable::TlkEntry>`) is
  `ECBase::ECDynArray<CTlkTable::TlkEntry>::RemoveAt`. It is instruction for instruction
  `ECDynArray<OnlineRec24>::RemoveAt` 0x00482290; only the element size differs (12 against 0x24: the `/12`
  multiplier 0x2AAAAAAB and `sar 1` against 0x38E38E39 and `sar 3`, `+0xC` against `+0x24`, and the erase callee
  0x004E4AA0 against 0x004818D0).
- **0x004E56E0** (library: `CTlkTable::InsertVectorElementAt<CTlkTable::TlkEntry>`) is
  `ECBase::ECDynArray<CTlkTable::TlkEntry>::InsertAt`. It has the shape of `ECDynArray<void*>::InsertAt` 0x006CE860:
  insert before the index (0x004E5230 against 0x006F1160), or push_back past the end (0x004E5570 against 0x006F1340).
- **0x00C2C0D0** (library: `CTlkTable::s_defaultEntry`) is `ECBase::ECDynArray<CTlkTable::TlkEntry>::s_default`.
  - Its only readers are the element-or-default lookups in GetString 0x004E4990, UnloadFile 0x004E4BD0, ~CTlkTable
    0x004E4CA0 and 0x004E5CF0. Each is `i < size ? &first[i] : &s_default`, the inlined form of the out-of-line
    `ECDynArray<CSAreaList::Entry>::At` 0x005FE590 (which returns `&ECDynArray<CSAreaList::Entry>::s_default`
    0x00BFA2F8).
  - Like that s_default, it has no dynamic initialiser and no atexit destructor.

So UnloadFile's lookup is ECDynArray's inline element-or-default (`At` / `operator[] const` in ECBase/ECDynArray.h),
not a CTlkTable helper or a free inline. The same misnaming is likely in `AddInsManager::EraseVectorElementAt<...>`
0x005F1A70 and 0x005F1F10, and `CCModule::InsertVectorElementAt` 0x00601B10: not checked.

What follows once the library has the three names:
1. CTlkTable.h drops its private `std::vector` (the real one is renamed `VCVector` around `<vector>`) and its
   ECDynArray. It includes ECBase/ECDynArray.h, and `entries` becomes `ECBase::ECDynArray<TlkEntry>`.
2. CTlkTable.cpp's 19 functions are rewritten on the ECDynArray API: lookups through ECDynArray's element-or-default,
   0x004E4B10 and 0x004E56E0 as the ECDynArray members.
3. RIMTreeManager.h moves off its own `ECString : std::wstring` and ECDynArray in the same change, since
   UnloadModuleResources includes both (12 units reach RIMTreeManager.h, 262 CTlkTable.h).
Done before the renames, the checker would score every affected function worse on names.

### CTlkTable.h and RIMTreeManager.h on ECDynArray.h (committed: deba9a787)

This applies the change described above, after addr-lib-agent's renames (commit 8352abb). The diff is
`ctlktable-ecdynarray.patch` in this folder: 19 files against this branch's head. It includes the uncommitted step-2
state of MemberFunctionMessageHandler.h and UnloadModuleResources.

- **CTlkTable.h**
  - Includes ECBase/ECDynArray.h; `entries` is an `ECBase::ECDynArray<TlkEntry>`.
  - The private `std::vector`, its `VCVector` rename and the private ECDynArray are gone, as are `s_defaultEntry` and the
    `*VectorElementAt` members.
  - TlkEntry is `{ TlkFile* file; Resources res; bool female; }`. The `union { bool female; unsigned char flag; }`
    copied the byte twice (SetGender 165 -> 4); the original copies it once.
- **CTlkTable.cpp**: RemoveAt 0x004E4B10 and InsertAt 0x004E56E0 are defined as ECDynArray<TlkEntry> members. GetString,
  UnloadFile, ~CTlkTable and SetGender read through ECDynArray's element-or-default `operator[] const`. 17 of 19 match;
  GetString, UnloadFile, ~CTlkTable, LoadFile, LoadTables and CreateGlobal are better than master.
- **MemberFunctionMessageHandler.h** no longer includes CTlkTable.h, and no longer has the `std`/`Messages`/
  `MessageRegistry` renames or the `VCVector` include it needed for it: nothing in it used CTlkTable. It `#undef`s
  windows.h's `GetClassInfo`/`RegisterClass`, as CTlkTable.h did. MemberFunctionMessageHandler.cpp, the one unit
  that names CTlkTable, includes CTlkTable.h itself under the `Messages` rename: CTlkTable.h still has its own message
  hierarchy.
- **RIMTreeManager.h**
  - On ECBase/ECString.h and ECBase/ECDynArray.h; its own `std::wstring`, `std::vector`, ECString and ECDynArray and the
    `DAO_LIST_SWAP_TYPES` switch are gone.
  - The five tree lists are `ECBase::ECDynArray<RIMTree*>`: their reads fall back to ECDynArray<T>::s_default.
  - Core::Vector gets `VectorContains`.
- **RIMTreeManager.cpp**: all 12 functions match. FindNode calls `empty()` out of line in the original; an
  explicit-specialization declaration `template<> bool std::vector<RIMTree*>::empty() const;` keeps it out of line.
- **The other units**: RIMTree::Load and UpdateUnload, the three ModuleResourceManager files, both
  SharedCharacterStage constructors, SetLeader, ShutdownGame and Initialize match.
  - ModuleResourceManager's `packageNames` is a `std::vector<ECBase::ECString>`.
  - SharedCharacterStage's `objects` is an `ECDynArray<unsigned int>`.
  - ReadRimTreesFromCifs and UpdateAreaListSwap are no worse. UnloadModuleResources is 14, master 16.
  - CSAreaList.h and Messages/Private/ObserverArray.h still define their own ECDynArray, so UpdateAreaListSwap and
    SharedCharacterStage 0x007070F0 include one side under a rename.

Measured over the union reach (CTlkTable.h, RIMTreeManager.h, MemberFunctionMessageHandler.h: 273 units):

| | MATCH |
|---|---|
| master | 285 |
| this branch before the change | 290 |
| with the change | 293 |

Worse than before: only CTlkTable's two constructors, 0x004E5EF0 and 0x004E6060, at 4 each. Their bytes are identical;
the one problem is a name. They call ECDynArray<TlkEntry>'s constructors out of line, at addresses the library names
as std::vector's:
- 0x004E5670 (library: `std::vector<CTlkTable::TlkEntry>::vector`) is `ECDynArray<CTlkTable::TlkEntry>::ECDynArray(unsigned)`.
  Its body is instruction for instruction that of `ECDynArray<General::SafePointer<?>>::ECDynArray` 0x004FDFB0.
- 0x004E5610 (library: `std::vector<CTlkTable::TlkEntry>::vector(const vector&)`) is
  `ECDynArray<CTlkTable::TlkEntry>::ECDynArray(const ECDynArray&)`. It is instruction for instruction
  `ECDynArray<ECBase::ECString>::ECDynArray(const ECDynArray&)` 0x004AC430.
- The constructor's instruction order agrees: an inline ECDynArray layer computes `lea ecx` before `push 0`; only an
  out-of-line ECDynArray constructor call gives the original's order. SharedCharacterStage 0x007072E0 matches that way
  with ECDynArray<unsigned int>.

Worse than master, and unchanged by this: five helper units that did not compile before either (LocString::Resolve,
SetModuleTalkTable, GUIPRCDialogResultMessage, AttachRuneToItemMessage, SelectPreviousCharacterMessage).
ECDynArray.h is unchanged (RemoveAt and InsertAt were already declared), so its reach is not touched.

addr-lib-agent renamed 0x004E5670 and 0x004E5610 as ECDynArray<CTlkTable::TlkEntry>'s own count and copy constructors (eccfe3f): VC8's vector(n) and copy constructor never call resize or operator=, and these do. Both CTlkTable constructors match now, so the 273-unit total is 295 MATCH, none worse than before.
