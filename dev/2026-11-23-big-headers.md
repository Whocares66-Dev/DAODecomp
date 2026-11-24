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
