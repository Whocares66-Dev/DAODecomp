# Cluster ES: ECString.h's constructor form, and the private String classes (2026-11-24)

## Result

- **ECString's constructors, destructor and assignment stay out of line** (0x004C0D90/0x004C2480/0x004C4140/0x004C0DB0,
  operator= 0x004C2AB0). AD's inline-wrapper hypothesis (cluster-AD) is not supported: it is an artifact of how the two
  AddIn functions were written.
- Added to ECString.h: `ECString ToLowerAscii() const` (0x004C3970, hidden result slot, ret 4) and
  `ECString& ToLowerAscii(ECString& out) const` (0x004C3A50, ret 4). Whole reach (3391 files, 6092 functions, measured
  with `scratch/runcheck.py` against master 89b8f023d exported with git archive): 5863 -> 5865 MATCH, 0 worse, 0 lost,
  BuildPrimitiveBlueprint's score unchanged (no declaration-count flip from the two declarations).
- Final whole-reach run on the branch head (the same 3391 files): 5863 -> 5886 MATCH (name-only 208 -> 187, DIFFERS 21 -> 19).
  Two functions show MATCH -> name-only (ScaleformManager::ScaleformManager 0x00517790 and its copy-constructor 0x00517C50):
  the same two are name-only when the master export is re-run now, i.e. the address library's GFxFileOpener names moved
  after the baseline run; not this branch.
- 44 files lost their private `class String` (and, where needed, their private `namespace std { class wstring }`) and call
  the real members: 38 functions went from name-only to MATCH, none worse (list below).

## Why the inline wrappers are wrong

AD's test (ECString(const wchar_t*) : PoolString(t) {}, ~ECString() {}, over `template<> PoolString::basic_string(...)`
declarations) was applied to ECString.h and the whole reach measured: 5863 -> 5759 MATCH, 102 functions worse (88
files). Variants:

| default / wchar_t* / destructor | result |
|---|---|
| all three inline | 102 worse |
| default and destructor inline, wchar_t* out of line | ~59 worse |
| all out of line (master) | 0 worse |

The regressions are not noise: with an inline wrapper VC8 recomputes the temporary's address after the constructor call
(`lea eax,[esp+..]; push eax`), while the exe has `push eax` straight after `call 0x004C0D90` for the default constructor in
the 59 Attribute<ECString> temporaries (Alert::Alert 0x00627DD0, GUISystem, Journal*, Read*Blueprint ...), and
`lea ecx,[esp+8]` after `call 0x004C2480` for the implicit conversion in CharGen::ReleaseRims 0x007B1880 (matches only
with the out-of-line constructor). The functions that AD saw recompute (ParsePRCItem 0x0049E130, ParsePrereqItem
0x0049E290) are written in the exe as a named local: `ECString msg; ECString::Format(&msg, L"...")` in its own block,
not `Format(&ECString(), ...)`. With that source form both MATCH on master's out-of-line ECString.h (the temporary's
address was the whole difference). So the exe's evidence is: ECString is a class whose own constructor bodies are out of
line (0x004C2480's null-to-empty-text body is not std's); nothing shows an inline layer.

## Still open

- `OnlineFeatures::SaveProfileAddinList` 0x0047BF60: on the real headers with `SetStringById(id, &ECString(L""))` the
  constructor sequence differs only in two things: the exe recomputes the temporary's address after `call 0x004C2480`
  (`lea edx,[esp+0x2c]`) and both empty strings share one slot with different unwind states; mine takes two slots and
  reuses eax. A named local brings an extra /GS cookie that the exe's frame (`sub esp,0x34`) does not have, so the exe's
  strings are temporaries, not named locals. The Legacy hack (ProfileFieldText) stays until the honest source form is found.
- `AddInItem::ParseXml` 0x004A1080: two ECString temporaries' slots swapped (`ECString(narrow).Trim(...)` assigned into
  a member): unchanged from master (name-only/diff there too).
- The 23 AddIn includers of include/Legacy/AddInItemStandIns.h and AddInRecordStandIns.h did not move: with the real
  headers each needs its own rewrite (private ECDynArray/std::vector views with `pad[]` words, hand-written checked
  iterator code such as ClearAddInItems 0x004A2850's inlined `begin()+0` range check before the out-of-line RemoveAt
  0x004A25B0). They are not blocked by ECString.h's constructors. The two Legacy headers stay.

## Absorbed files (private String class onto the real ECString)

Scripted by scratch/absorb.py (not committed): remove `class String { ... }` when all its members are ECString members,
replace the type token with ECBase::ECString, `ToLowerAscii(&x)` -> `ToLowerAscii(x)`, and (second pass) the private
`namespace std { class wstring }` and `std::wstring` with ECBase::ECString; each file kept only when every function it
had still compiled and was no worse (scratch/accept.py). 72 + 42 candidates, 44 kept. Not absorbed: 78 files whose
String has members ECString lacks (IntToWide 65, ToUpperAscii, FloatToWide, IntToText, TextToInt, LowerCaseCrc32,
FUN_004C36C0/4BE0), 20 with data members, 7 with other bases, and 28 whose remaining private types (std::wstring
conversions in the Facial*/ResMan files, SetName/MaterialSemantic signatures) need hand edits.

## Names (exe evidence)

- 0x004C3970 `ECBase::ECString::ToLowerAscii() const` and 0x004C3A50 `ECBase::ECString::ToLowerAscii(ECBase::ECString&)
  const` are declared in ECString.h; the library's `String::ToLowerAscii` names for them are the same functions.
- 0x004C0D90 / 0x004C0DB0 stay `std::wstring::wstring` / `~wstring` in the library: the exe has one default constructor and
  one destructor shared by ECString and the pool string (callers pass either).

## Declaration-count exceptions

None: the whole-reach run shows no function whose only change is a swap of two independent loads.
