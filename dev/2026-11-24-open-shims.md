# Open shims to retire (2026-11-24)

Forms merged because they reproduce the exe's bytes, with no evidence the original source looked like this.
Each must be replaced by the original form once found; none should be copied into new work.

| Where | Shim | Why it's there | Merged in | Status (SH, 2026-11-24) |
|---|---|---|---|---|
| include/ECBase/ECDynArray.h | `FirstWord()` accessor read through a volatile reference | Actor::Reset 0x007D8920 and ApplyLookAtHeight 0x007DE060 re-read the start word at every access | cluster AC | **solved** (WS): gone from ECDynArray.h |
| src/Audio (SoundEventInstance::Start) and ~170 files | `#pragma strict_gs_check(on)` | the /GS buffer layout comes out reversed on the real ECString without it | cluster SE, and the earliest matches | partly retired (below) |
| src/Physics/PhysicsScene.cpp | `template<> __declspec(noinline) pair<set<PhysicsActor*>::const_iterator,bool>::pair()` | keeps 0x005389F0 an out-of-line call for FetchResults | PSU2 | understood, still open (below) |
| src/Rendering/MaterialBuilderXML2.cpp | `__declspec(noalias)` on the out-of-line `vector<unsigned int>::push_back` | StartElement's cleanup-state stores move without it (258) | MT2/MT3 | replaced by the visible body (below) |
| src/Rendering/MaterialBuilderXML2.cpp | `SlotPrefix<N>` / `ResultSlot<R,N>` templates | call result-bearing virtual slots that standalone headers declare void | from master's per-class file | **solved** |
| several (187 files) | `class String { int WideToLong(); }` etc. | call library names (`String::WideToLong` 0x004C0990) on an ECString | from master | **WideTo* solved** (WS); others not proposed |

## Solved

- **SlotPrefix / ResultSlot (MaterialBuilderXML2.cpp).** Every use is a real virtual slot of a real header:
  slot 3 is `MaterialBuilderTemp::GetKind`, slot 4 is `MaterialLogicTestTemp::GetTestFlags`,
  `MaterialRequiredStreamTemp::GetName` or `MaterialEffectParamTemp::GetParam`, slot 6 is `MaterialTemp::GetMaterial`.
  MaterialEffectParamTemp.h declared its slot 4 as `void vf10()`; its vftable 0x00AF4B84 slot 4 is 0x0096CDA0,
  `mov eax,[ecx+0xB4]; ret`, the parameter at +0xB4, so it is now `MaterialParam* GetParam()`. EndElement 0x0050C7E0
  matches on the real calls; the file is 86 of 88 as before (the two recorded exceptions).
- **FirstWord in ApplyLookAtHeight 0x007DE060.** The honest form is ECDynArray's own `operator[]` with no out-of-line
  `size()` specialization declared: VC8 runs out of inline budget in this function and calls the loop condition's
  `size()` out of line by itself (0x008714C0) while the operator's own `size()` stays inline. The declared
  specialization took both out of line, and the volatile read was compensating. MATCH.

## Understood, still open

- **Actor::Reset 0x007D8920.** The honest form, `for (; i < clipRecords.size(); ++i)
  RemoveAnimation(&clipRecords[i].name, &clipRecords[i].desc);` on the real operator[] (no reference local: a
  `ClipArray& records = clipRecords;` local changes the code), compiles to the exe's bytes. Its only failure is the
  name of 0x00C38E90, which the library calls `EC::Cutscene::Actor::ClipRecord::s_empty`; it is the clip array's
  out-of-range element, i.e. `ECBase::ECDynArray<EC::Cutscene::Actor::ClipRecord>::s_default`. Once renamed, Reset
  moves to the honest form and `FirstWord()` leaves ECDynArray.h.
- **The noinline pair constructor (PhysicsScene.cpp) and the noalias push_back (MaterialBuilderXML2.cpp)** are one
  phenomenon. The exe calls in-class STL members out of line: `std::pair<_Tree_iterator,bool>`'s default constructor
  0x005389F0 from 104 call sites, `vector<unsigned int>::push_back` 0x0049D170 everywhere. Our VC8 inlines both in a
  plain function (tested, also with an EH frame). And the callers match only when the optimizer can see the body:
  declared without a body, FetchResults is 449 bytes against 438 (StartElement 2150 against 2142); inlined, 451. With
  the body visible and not inlined, both match. So `noalias` was standing in for "the body is visible": it is now
  replaced by the visible STL body, `template<> inline __declspec(noinline)`, the same form as the pair constructor
  (`inline` keeps one COMDAT per instantiation for the link). Still open: why the original's compiler did not inline
  these in-class members. Not a global flag difference that we know of.
- **strict_gs_check.** Forcing it on every unit (`/FI` a header with the pragma) is wrong: over the first 4,854 files
  (5,842 functions) it broke 1,483 matching functions and fixed none. So it is a per-function property of the
  original, not a project-wide setting. Each of the 170 files carrying the pragma was checked with and without it:
  in 162 it changes nothing (left over from early agents) and is removed. Seven still need it (5 matches and 2
  scores depend on it): Language::CodeToLocaleName 0x00402390, CClientOptions::SaveToDragonAgeIni 0x005E6280 and
  LoadFromDragonAgeIni 0x005E6600, SoundEventInstance::Start 0x005BAC80, GUICharGenBase's CharGenEndMessage handler
  0x007FCA90, CCObject::UpdatePlotMarker 0x006979A0, Renderer::FBParseAssignment 0x00460590. Start is itself
  built on other shims (a `char outbuf[12]` beside the ECString to place Find's result, a volatile slot load): its
  honest form needs a rewrite on WStringMap's real FindResult (pattern RI). Open: what per-function difference gave
  the original's /GS layout in these seven.
- **The String name shims.** 0x004C0950 `String::WideToLongSigned`, 0x004C0990 `String::WideToLong` and 0x004C09D0
  `String::WideToFloat` are thiscall on a wide string: each reads the buffer at `[ecx+4]`, the size at `[ecx+0x14]` and
  the capacity at `[ecx+0x18]`, the ECString layout. Proposed `ECBase::ECString::WideToLongSigned/WideToLong/WideToFloat`.
  The other `String::` names (TextToInt, IntToText, ToFloat, FromFloat, IntToWide, FloatToWide, ToUpper/LowerAscii,
  StripPathAndExtension, LowerCaseCrc32, EqualsNoCase) don't read that layout through ecx; not proposed.

## Solved by WS (after addr-lib's renames)

- **FirstWord / Actor::Reset 0x007D8920.** addr-lib renamed 0x00C38E90 to
  `ECBase::ECDynArray<EC::Cutscene::Actor::ClipRecord>::s_default`. Reset is now the honest loop over
  `clipRecords.size()` / `clipRecords[i]` on the real operator[] and MATCHes; `FirstWord()` is removed from
  ECDynArray.h (no other user).
- **String::WideTo\*.** addr-lib renamed 0x004C0950/0x004C0990/0x004C09D0 to ECBase::ECString::WideToLongSigned,
  WideToLong and WideToFloat. ECString.h declares them (out of line, const); their own files
  (src/Core/0x004C09[59D]0_ECBase_ECString_*.cpp) are written on the real ECString and MATCH. 44 caller files call
  the members (their private `String` WideTo* declarations gone, `(String*)` casts now `(ECBase::ECString*)`).
  25 files kept master's form: they carry a fake std::wstring/ECString that the real ECString.h can't sit beside
  (AddInRecord.h and its users, the script commands, the Online/AddIn units, ReadPHYMeshShape, ReadXMLNodeLight,
  ReadXMLStreamData, LoadFromRow, ...); their String shim goes with their rewrite. Many converted callers still
  cast a non-ECString object (an XML attribute string) to ECString: those casts are true only where the object is
  an ECString in the original, which each file's own rewrite settles.

## Declaration-count sensitivity (2026-11-24)

BuildPrimitiveBlueprint 0x00557590 flips between MATCH and DIFFERS (score 8, 4 bytes) with the number of member
declarations in ECBase/ECString.h: any one of WS's three WideTo* declarations keeps it matching, all three break it,
and moving the block within the class doesn't help. It flipped the same way earlier (the CO clusters). It is a
compiler-internal ordering effect in that file, not a fault of the header; it should settle once the unit's real
headers are complete (the original saw the original header's declaration set). Recorded exception since WS.
