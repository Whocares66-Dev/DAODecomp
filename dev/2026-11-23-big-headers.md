# The big-header batch: decisions and evidence

Branch of the big-header fork. Stage 1: ECBase::ECString and the pool string. Scripts: `tools/bighdr/`.
Measurements (ignored): `build/bighdr/`.

## Blast radius (step 1)

`tools/bighdr/affected.py` on master 2c2db110a:

| What | Headers | Sources |
|---|---:|---:|
| `namespace std {` block | 171 | 3,343 |
| `#define std\|wstring\|string` | 13 | 377 |
| own `Vector4f` class | 13 | 140 |
| own `ECString` class | 15 (one is ECString.h itself) | 83 |

Affected units: 5,970 of 17,868 (2,988 of them through headers). Baseline on 2c2db110a
(`tools/bighdr/measure.py`): 5,970 units, 5,967 compile, 9,183 functions, 7,181 MATCH.

## Stage 1 scope

A unit is in stage 1 when its stand-in std::wstring calls one of ECString's own functions or the pool string's
(by the checker's binding or its name error), or it carries its own `class ECString` (`tools/bighdr/stage1_select.py`):
1,864 units. 1,303 have the stand-in in the file itself; 561 get it from a shared header.

## Which family each string function belongs to: from the code

`tools/bighdr/string_family.py` reads each wide-string function of the address library (114) and settles its family
from its own instructions: a `_Copy`/`_Grow` that calls `operator_new` 0x00413660 is std::allocator's, one that calls
`ECMemory::AllocateInPool` 0x00413700 is the pool string's; any other function by the `_Copy` it calls (std wchar
0x004057D0, pool wchar 0x00405EB0, pool char 0x004C0C40, std char 0x004012A0) or a settled callee. Freeing does not
decide: both allocators free through `operator_delete` 0x004136C0 (include/ECMemory/StringAllocator.h). Table:
`build/bighdr/string-family.tsv`.

| Library family | Code: pool | Code: std | Undecided by the code |
|---|---:|---:|---:|
| ECString's own | 24 | 0 | 20 |
| pool string | 22 | 0 | 1 |
| std::wstring | 0 | 4 | 21 |
| free std operators | 1 | 0 | 4 |

Contradiction for addr-lib-agent: 0x004C26B0 `std::operator+(const wchar_t*, const std::wstring&)` assigns through
the pool string's `assign` 0x004C1F20 (call at 0x004C270A): it is the pool string's operator+, not std::wstring's.
(0x004C0C40 reads as "pool" only because the script does not tell narrow from wide: it is the pool *char* `_Copy`, as
the library has it.) The undecided ones (destructors, `c_str`, `find`, `compare`...) touch no allocator: both families
compile to the same bytes, so the code cannot name the class; their names stay the library's.

## /GS: why the real string type changes code where the stand-ins did not

`tools/bighdr/gsprobe.py` compiles one function with a local of each shape (game flags):

| Local | Buffer cookie |
|---|---|
| stand-in, anonymous union `{ wchar_t buf[8]; wchar_t* ptr; }` | no |
| stand-in `int pad[7]` | no |
| named union type member (VC8's real `union _Bxty { ... } _Bx;`) | **yes** |
| real `std::wstring` / `ECBase::ECString` named local | **yes** |
| real `ECString` constructed as a temporary argument (`g(ECString(L"x"))`) | no |

So with the real type, a *named* string local (or a struct with a string member) gets a /GS buffer cookie; a
temporary does not. Of the 526 stage-1 files whose real-type version grew in size, 489 grew by exactly that cookie
(`tools/bighdr/gscount.py`). In those functions the exe has no cookie: the original passed a temporary
(`FindMovie(L"conversation")`, `SetTextureParameter(ECString(L"mml_tTintMask"), tex)`), the stand-in files name a
local and pass its address because their stand-in signature took a pointer. `tools/bighdr/temps.py` rewrites the
single-use ones: `T name(args); ... f(&name)` with `f(T*)` declared in the same file becomes `f(const T&)` and
`f(T(args))` (the same machine code: a reference is passed as a pointer).

## Proof of the header below ECString: ECMemory/StringAllocator.h (stage-1 restart)

The exe comparison left `include/ECMemory/StringAllocator.h` unjudged: the allocator is stateless, so it has no layout
to compare. The code it generates decides it. An explicit instantiation of both pool strings with daocheck annotations
at the pool strings' out-of-line members (`build/salloc/a.cpp`):

| Address | Function | Result |
|---|---|---|
| 0x00405EB0 | `basic_string<wchar_t, char_traits, StringAllocator<wchar_t>>::_Copy` | MATCH (136 bytes) |
| 0x00406530 | `basic_string<wchar_t, ...>::_Grow` | MATCH (199 bytes) |
| 0x004C0C40 | `basic_string<char, char_traits, StringAllocator<char>>::_Copy` | MATCH (132 bytes) |
| 0x004C1180 | `basic_string<char, ...>::_Grow` | MATCH (188 bytes) |

Their references, checked against the exe: allocation through `ECMemory::AllocateInPool` 0x00413700, freeing through
0x004136C0. So the header's allocate (AllocateInPool(count * sizeof(T), 1, L"ECSTRINGALLOC", -1)) and deallocate are
proven by bytes.

One correction made with it: deallocate called a free function declared as `operator_delete`, a stand-in for the name
the address library gives 0x004136C0 (its evidence: libcmt calls it `operator delete`). The real call is
`::operator delete(ptr)`: the same four functions still MATCH with it (the name check reads it as unnamed, since the
library spells it `operator_delete`). For addr-lib-agent: 0x004136C0 is `operator delete` (libcmt).

## Stage 1, restart: what was applied and what was held back

Base: master a2888bbd9. The stopped fork's 563 edited files (562 sources and ECString.h) and its untracked scripts were
taken over unchanged, compared by content against its base 2c2db110a (`build/takeover.py`); master changed only
tools/daocheck.py and docs/toolchain.md since then, so nothing conflicted. Baseline re-measured on a clean export of
a2888bbd9 (`build/base-tree`, `tools/bighdr/measure.py --repo`).

Kept: the per-file moves onto the real string type that `tools/bighdr/apply.py` measured no worse, function by
function (448 `ec`, 69 `std`, 44 `ectmp`, 1 `pool`; a second and third pass with new error-driven fixes in
`tools/bighdr/fixes.py`, the inline c_str() reads and the size/length/capacity fields, kept 1 more).

Held back from ECString.h (each made a matched function worse; the gate wins over an unproven member):
- `find(wchar_t, size_type)` 0x004C1000 and `operator<` 0x00414600: both "inferred" in the library and undecided by
  the code (string-family table). Declaring either reorders two instructions in BuildPrimitiveBlueprint 0x00557590
  (4 bytes; a scheduling change, not a call). The 14 callers that name 0x004C1000 keep failing on that name.
- `FromLong` / `FromUnsignedLong` / `FromFloat` (0x004C2770 / 0x004C2840 / 0x004C2910): matched files call them on
  raw storage ("format a number into this", ret 8, returns this), which is a constructor's shape: in the original
  they are probably ECString(long, const wchar_t*) and siblings. Declared as members they break 4 matched files that
  call them as constructors. For addr-lib-agent: check whether these are ECString's converting constructors.
- Inline default and copy constructors over the pool string's 0x004C0D90 / 0x004C2510 (as the Audio fork's
  LookupSoundEventPaths suggests): measured on all 5,970 units, +70 MATCH but 40 matched functions lost (copy
  constructors of classes with string members, ECString::Left/Right: extra EH state and register changes). So the
  exe's callers treat the out-of-line constructor as ECString's own complete constructor, and the pool string's is
  the same code folded with it. Left as master has it (out of line). LookupSoundEventPaths with the inline version
  calls 0x004C0D90 correctly and differs only in the order of two argument loads (score 18).
- StringAllocator.h's deallocate through the real `::operator delete` instead of the declared `operator_delete`: the
  pool string's four functions match either way (the proof above), but GUI::GUICharGen::GUICharGen 0x0073B460 goes from
  score 4 to 2491 with it, so master's spelling stays for now. Two files that called `operator_delete` directly now call
  `::operator delete` and still match (ProcessCommandIni 0x00405A40, OpenBink 0x00468A90).

So stage 1 changes no header: everything gained is per file.

## Stage 1b (base master 7927dbb77)

Baseline: `tools/bighdr/affected.py` recomputed for 7927dbb77, 5,910 units, 9,123 functions, 7,642 MATCH (more than
stage 1's 7,604 because master gained the operator new/delete rewrite and addr-lib's renames and folds since).

**Converting constructor (coordinator's request, commit 99b940744).** addr-lib 37afa94 named 0x004C2770
`ECString(long, const wchar_t*)` (and 4543/4544 its unsigned long / float siblings). ECString.h declares the long one;
five files that reached FromLong through macro-injected declarations now construct `ECString(value, 0)`; 4 gained
(OnPersonaListFailed, OnPersonaListReceived, AddDefaultParameters, INTTOSTRING), none worse over the 1,290 includer
units. The siblings are not declared: nothing calls them by name, and with any two of the three declared,
BuildPrimitiveBlueprint 0x00557590 moves one instruction (`build/bighdr/ctor_probe.py`; one declaration alone is
fine). That function is sensitive to how many members ECString has, not to which, as stage 1 saw with find/operator<.
GameModeDialog 0x0068D050 and GameModeGUI 0x007182E0 keep their own stand-in ECString with a FromLong member: they are
stand-in files of the kind step 3 covers.

**The /GS files: what decides the cookie.** `build/bighdr/gs/probe.py`: VC8 /GS gives a local a buffer cookie when the
local contains a character array inside a *named* union (VC8's `union _Bxty {...} _Bx`, the real string), and none
when the union is anonymous (the stand-ins' `union { wchar_t buf[8]; wchar_t* ptr; }`). So every named real-string
local gets the cookie. Of the 513 files that grew in stage 1, 445 have a cookie the original lacks
(`tools/bighdr/gscount.py`).

**Temporaries alone gain nothing.** temps.py now also takes a local per brace block (the same name declared in sibling
blocks), a declaration that follows a block's `{` on the same line, a callee declared inside a one-line class, and a
`void*` parameter that stood for the string (it becomes `const T&`). Applied to the 445 files (`s2b-ectmp.jsonl`):
0 kept; 357 have no local the rule can take (several uses, or the address passed where the callee's other calls need
the pointer type), 73 convert and stay worse.

**Why: the original's ECString(const wchar_t*) is inline.** SetTintMask 0x00A5D210 shows it. With a temporary, our
compile reuses the out-of-line constructor's return value (`push eax`); the original recomputes the temporary's address
(`lea eax, [esp+0x10]`) after calling 0x004C2480. A constructor `ECString(const wchar_t* t) : BaseString(t) {}` over an
out-of-line base constructor (declared `template<> std::basic_string<wchar_t, std::char_traits<wchar_t>,
ECMemory::StringAllocator<wchar_t> >::basic_string(const wchar_t*);`) gives exactly the original: SetTintMask MATCH.
Measured in a scratch tree (not applied, as the brief says ECString.h's constructors stay):
- with temporaries, 42 of the 445 /GS files become no worse and 38 functions gain;
- the header change alone, over all 1,290 ECString includers: 12 functions lose (8 MATCH lost: EclipseGame ctor
  0x0040DCB0, ECString.cpp 0x004C2E50, GUISystem ctor 0x00524240, GUICommunityFeatures::OnShow 0x00625390,
  AddOfferSource 0x00497670, BuildPrimitiveBlueprint 0x00557590, SQProgramBuilderXML2 0x00472900 / 0x00472BC0,
  FindAllFiles 0x004C9A90, GetObjectsInAreaByTag 0x00601860; scores worse: SoundManager::Update 0x005BD880,
  GUICommunityFeatures ctor 0x006273A0). AddOfferSource's loss is the inline constructor's call being scheduled
  before a branch; EclipseGame's is the empty literal 0xADEF14 (s_emptyChars?) now referenced differently.
So the inline constructor is the likely original, and 0x004C2480 is the pool string's constructor folded with it; the
12 losses need looking at one by one before ECString.h can change. Decision for the coordinator.

**Shared headers (step 4).** `tools/bighdr/hdr_pass.py` over the 78 headers with a stand-in std::wstring
(`build/bighdr/s4-headers.jsonl`): 10 kept, none worse (commit 2): MovementAnimController.h, QuickslotEntry.h,
ECResMan/ReadRequestTask.h, XMLParser2/SimpleXMLBuilder.h onto ECString; FBIDumpRenderTarget.h, FontBuilderXML2.h,
ICameraInternal.h, MaterialTextureDeclaration.h, PlayMovieMessage.h, ScaleformAtlasReader.h onto std::wstring. The rest
break their includers, almost always by "no longer compiles": the includers carry their own stand-ins (fields,
members, other std types) that only make sense against the stand-in header. StdWString.h: ec breaks 364 of 438
includers; Resources.h 71 of 138; Graphics/SceneContainers.h 74 of 74; NamedWStringMap.h 36 of 55; XML_Document_Node.h
34 of 34. A header can only move together with its includers, each moved off its own stand-ins first.

**Step 3 (files that do not compile on the real type): not done in 1b.** First compile error per file (stage 1's r3
log): 24 `std::wstring` redefinition (files that `#define wstring X` around an include and then derive their own
`std::wstring` from it, e.g. ModelAnimationTree::DumpDebug, which also adds `wchar_t gsBuffer[0]` to force the cookie
its original has); 10 `std::pair` and 2 `std::allocator` already defined (other stand-in std types in the file);
10 `wstring` / 3 `~wstring` as members of ECString; 7 `FUN_004C0F10`, 4 `pad`, 3 `Data`, 4 `ToLowerAscii`, 2 `Size`
(stand-in members: each needs its real ECString or pool-string function); 10 conversions from the base string to
ECString; 9 `ECBase` not a namespace (files whose stand-in std block also faked ECBase); 5 `operator new(size_t, void*)`
already defined; 3 `std::ios_base`, 2 `_Container_base`. Each is a stand-in other than the string itself, so each file
needs its other stand-ins moved first: per-file work, or the step after the shared std types.

## Correction (addr-lib-agent, 2026-11-23): 0x004C2480 is ECString's own constructor, not a fold

Stage 1b's measurement suggested `ECString(const wchar_t*)` is inline over the pool string's out-of-line constructor at
0x004C2480 (+38 MATCH, 12 lost). The bytes say otherwise:
- the pool string's `basic_string(const wchar_t*)` is 0x004C2630 (stlmatch, by its call targets): VC8's code exactly,
  no null check;
- 0x004C2480 turns a null argument into `ECString::s_emptyChars` (0x00C2BDFC, at 0x004C24CB/0x004C24CD) and has its
  own EH frame: ECString's own out-of-line constructor. Not identical code, so no fold.
A caller's call bytes are the same for either declaration (the target is a masked relocation); the inline-wrapper
model only changed which declaration binds to 0x004C2480. So the +38 comes from something else the inline wrapper
changes at the call site (the unwind state around the temporary, or exception specification), not from the callee's
identity. Open question; do not adopt the inline wrapper as the model.

## The string temporaries: implicit conversion, not a different constructor (2026-11-23)

What SetTintMask 0x00A5D210 shows after `call 0x004C2480` (the original takes the temporary's address again,
`lea eax,[esp+0x10]`, and loads the vtable first; an explicit `ECString(L"...")` pushes the constructor's eax) is the
*form of the call*, not ECString's declaration. Compiled on master's ECString.h, unchanged:
- `SetTextureParameter(ECBase::ECString(L"mml_tTintMask"), texture)` (explicit temporary): score 73;
- `SetTextureParameter(&ECBase::ECString(L"mml_tTintMask"), texture)` with an `ECString*` parameter: score 73;
- `SetTextureParameter(L"mml_tTintMask", texture)` with `const ECString&`, the compiler converting: **MATCH**.
VC8 builds an implicit-conversion temporary differently from a functional-cast one: it does not reuse the
constructor's returned `this`. So the original passed the literal and let the converting constructor run; ECString's
own out-of-line constructor at 0x004C2480 (addr-lib's reading) is right as master declares it. The previous fork's
inline wrapper reproduced the same shape only because a base-subobject constructor call has the same effect at the
call site; it is not the exe's structure and is not used.

Narrow literals too: `ECString(const char*)` was `explicit` in master's header. Callers passing a `char` literal to a
`const ECString&` parameter compile only without it, and 4 of 6 such /GS files then match (LoadWeapon, LoadMovie,
CommitOptions, SetDefaultCursorName): the original's narrow converting constructor was not explicit. Removed.

`tools/bighdr/temps.py` gains `implicit=True` (`apply.py` variants `ecimp` / `stdimp`): a single-argument temporary at
a call is written as the argument itself; an assignment's right-hand side stays an explicit temporary.

Measured (build/bighdr in the fork's worktree): every unit including ECString.h plus the 445 /GS files, 1,733 units,
3,127 functions, baseline on master 0cac931db: MATCH 2,504 -> 2,559 (+55: 55 of the 445 /GS files now match, 51
`namespace std` / `#define` lines with them), lost 0, score worse 0, annotations unchanged.

The rest of the 445 are not the constructor's: 351 have no single-use local the rule can take. Most hold a struct
with a string member as a local because the stand-in decomposed an assignment (e.g. MessageFactoryRegistry::
RegisterText 0x00489290: `MessageFactoryEntry entry(T::Create, name); slot.create = entry.create; slot.name =
entry.name; ...` where the original assigned a temporary, `entries[key] = MessageFactoryEntry(T::Create, name)`).
Those need the assignment written back by hand (or per-pattern scripts), file by file.


## The remaining /GS files by pattern (2026-11-23)

Of the 351 /GS files the temporaries rule could not take, 315 are one template family: the message-registration
templates MessageFactoryRegistry::RegisterText<T> and Messages::BindingTextRegistry::RegisterBindingText<T> (431 files
in all with the family's other members). Each file carried private copies of the registry classes with a stand-in
string, and the original's one assignment split into member copies through a named local.

include/Messages/MessageFactoryRegistry.h now holds the classes on the real ECString and the template bodies as the
original wrote them: `entries[Crc32Wide(name.c_str(), name.length())] = MessageFactoryEntry(creator, name)`, the
hash_map (0x00488AC0) and map (0x006114F0) operator[] out of line as the exe has them. Each family file is its message
class header plus one explicit instantiation under its annotation (tools/bighdr/registry_text.py, kept only where no
function got worse): 393 files, 393 MATCH (31 before). The message headers disagree on Create's return type (void* in
most, Message* or the class in others); the header's CreatorOf<T>() casts any of them, no code.

Left in the family:
- 23 whose message class names its factory CreateDefault in the address library (PrintToLogMessage 0x00525590 and
  others): a template calls one name, and 316 others are Create, so either these are misnamed or there is a second
  template; for addr-lib-agent.
- 15 whose message header defines a stand-in std::wstring (the header must move first).

Outside the family (36), done: Eclipse::PlatformWin32::LoadCursors (69 cursor names passed as narrow literals).
Left, by cause:
- ECString.h members declared with ECString* where the original passed a const ECString& built by implicit
  conversion: EqualsNoCase(ECString*) (0x004C0A50; ParseEmitterAttachmentType 0x00597000 re-takes the temporary's
  address after the constructor, the implicit-conversion form). Changing the member is an ECString.h change for all
  its includers.
- Shared class headers declaring string parameters as void* (GUIPaperdoll::SetMorphMaterialFloat, 93 includers).
- Hand-coded vtable-slot calls on classes with no header (GuiSystem slot 68 in GameMode::UpdateCursorShape/Enter,
  CCreatureStats::UnregisterAttributes 36 slots): the class header first.
- Stand-in maps and pairs in the same file (CharGenBase, RegisterMessageFactory x2, PRCContent).
- The rest: large constructors (CCCreature 490 lines, PRCInstalledContent, GUICrafting) with several stand-ins each.

## Stage 3a: stand-in vectors onto ECBase::ECDynArray (2026-11-23)

Target from the full check of master: 162 files whose byte-identical functions fail only on
`ECBase::ECDynArray<T>::s_default` / `Back` / `operator[]` (184 functions). Groups by the stand-in's shape: a private
`namespace std { template<class T> class vector }` in the file 129; a file-local class with its own s_default 19; a
stand-in from a shared header 4 (Input/DeviceStates.h 2, CProjectileManager.h 1, D3DDriver/D3DStateCache.h 1); other 10.

`tools/bighdr/ecdyn_switch.py` maps a stand-in's methods onto ECDynArray's by their bodies (out-of-range s_default ->
GetOrDefault, the secure check -> ElementAt, the rest by name; a checked `operator[]` rewrites the subscript sites of
the file's vector-typed names), removes the private vector and any private ECDynArray, and includes
ECBase/ECDynArray.h. `ecdyn_measure.py` / `ecdyn_keep.py` keep a file only if no function gets worse.
Result: 112 std-block files rewritten, 29 kept, +28 MATCH, none worse.

Not reached, std-block group (after the 29):
- 24 rewritten but worse or not compiling: the file's other stand-ins (`std::wstring`, `std::list`, a header's own
  ECDynArray copy) collide with the real <vector>; or the stand-in's layout differed (`{first, last}` without the
  allocator word moves every later field by 4, e.g. CCObject::FindEventEntry).
- 23 read the stand-in's data members (`first`, `last`, `unk0`) directly; the real vector's are protected. Each
  needs its expression rewritten to size()/the accessors by hand.
- 21 stand-ins with fewer than three data words: the containing class's offsets would move.
- 25 with a method no rule maps (`_Tidy` 12, `capacity`, `data`, `clear`...).
File-local group (19): they spell `&v.first[i]` / `std::vector<T>::s_default` inline (e.g. NameEntryPool,
FrameBufferEffect::Refresh) against a header's stand-in vector; the original's accessor shape differs per site.
Shared headers: Input/DeviceStates.h also carries a stand-in std::list in the same block; D3DStateCache.h a stand-in
iterator family (40+ includers); CProjectileManager.h's s_default is FixedArray's. All kept as they are.
