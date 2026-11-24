# Step 6: ECString.h's missing and mistyped members (2026-11-24)

ECString.h was frozen while the sweeps and waves ran; they recorded what they needed (string-S1/S2/S3, wave-W2/W3,
widestringstream, vector-V1 notes). This step settles each member from the exe, changes the header once, and moves
the units that were waiting.

## Members, from the exe

| Member | Address | Evidence | Done |
|---|---|---|---|
| `ECString operator+(wchar_t) const` | 0x004BF350 | left operand in ecx, result slot and the character pushed, ret 8 (addr-lib: 4452) | declared |
| `unsigned rfind(wchar_t)` | 0x004C1070 | one stack argument (ret 4); `rfind(&ch, npos, 1)` through 0x004C04C0. VC8's own `rfind(_Elem, size_type = npos)` takes two, so this is ECString's. Non-const: preferred over the inherited const two-argument form, no ambiguity | declared |
| `bool EndsWithNoCase(const ECString&, unsigned) const` (name INFERRED) | 0x004C0F10 | EndsWith 0x004C0EC0's frame, then WideEqualNoCase 0x004C0350 on the last `count` characters of both, ret 8 | declared |
| `std::wostream& WriteTo(std::wostream&) const` (name INFERRED) | 0x004C4BC0 | string in ecx, stream pushed, ret 4; calls 0x004C45A0 (VC8's `operator<<(wostream&, const basic_string&)` for the pool string) | declared |
| `Format(void*, const wchar_t*, ...)` | 0x004C3030 | the format is a wide string; the `unsigned short*` form stays as a transitional overload for the units that still cast (all in running forks' sets or with private copies) | declared |
| `Trim(const wchar_t*)` | 0x004C3310 | the set goes to find_first_not_of 0x004C10C0 / find_last_not_of 0x004C1120. Only this form now; `FUN_004C10C0`/`FUN_004C1120` take `const wchar_t*` too | replaced |
| `Crc32Wide(const void*, int)` | 0x004CA9A0 | reads bytes only | replaced |
| `EqualsNoCase(const ECString&)` | 0x004C0A50 | CCPlaceable::HasLosMask passes a temporary built from a narrow literal (ECString(const char*) 0x004C4140); the pointer form stays transitional for its ~90 callers | declared |

Not done, with the reason:
- **`ECMemory::Free`:** nothing needs it. The engine's strings free through the global `operator delete` 0x004136C0,
  which is `jmp ECMemory::Free 0x004B9080`; FacialAnimationPlayer::PlayAnimation's `ECMemory::Free` was its private
  copy's name. Declaring it in StringAllocator.h would clash with the many private `ECMemory` declarations.
- **The explicit specialization of `std::operator+(const wchar_t*, const PoolString&)`** (0x004C26B0, VC8's template):
  its only waiting user, OfferManager::DecodeObfuscatedString, also needs a bounds-checked `At` and a per-function
  rewrite of its private string layout. Left for that rewrite.

## Header-side fixes that came with it
- `include/CSAreaList.h` injected `unsigned rfind(wchar_t)` into ECString through a `replace(...)` macro; that part of
  the injection is gone (the member is real now). 11 includers compile again.
- **Declaration sensitivity:** GraphicsStructures::BuildPrimitiveBlueprint 0x00557590 (score 8 since group 0) MATCHes
  with this header: it is sensitive to the number of declarations (dev/2026-11-24 group 0), this time in our favour.

## Units moved onto the real members
- 0 bytes differing before; MATCH now: AIMaster::AppendCommaText 0x006705F0, CCPlaceable::HasLosMask 0x0074D250,
  ECLog::OpenLogFile 0x004BF3D0, WideStringStream::ResetWideStringStream 0x0050F440 (now on the real class; the
  ostream argument through a reference local gives the exe's register).
- 0 bytes differing, only the rfind name left (addr-lib): ECResMan::GetFileExtension 0x004E6EE0,
  String::StripPathAndExtension 0x0052BEC0.
- Trim callers: 13 units drop `(void*)` casts and declare their character-set globals as `const wchar_t[]`
  (DAT_00adee0c, DAT_00af029c): all as before.
- Format callers: 54 units outside the running forks drop the `(unsigned short*)` casts: all as before.

## Kept
- **CCPlaceable::OnAnimationEvent, AnimBase FindTreeIndex/MoveTreeBefore/RemoveTree, FacialAnimationManager
  GetBlueprint/LoadAnimSetInternal, CAppearance::HeadModels, CCItem::ReadFields, RegisterCreatureAbilitiesAttributes,
  FacialAnimationPlayer::PlayAnimation, ObjectNodeMeshBlueprint::CollectMaterialNames:** each is built on private
  copies beyond the string (private Vector4f/ECDynArray/StringMap/ECList/Resources, VectorIndexOf), so they are
  per-function rewrites for the class phase; their string members now exist.
- **The three units that call 0x004C0F10 through private helper classes and already MATCH** (SetBlendTreePriority,
  ApplyAnimationTree, ErfSource::OpenFile) keep their helpers until the class phase.
- **CMusicThemeContent_FMOD:** W3's kept item. Its members (Format, operator+(wchar_t)) exist now; the move is
  CMusicThemeContent.h + CMusicThemeContent_FMOD.h onto ECString with their 15 units.
- **InstantiateAsCrust 0x00567F80 (wave W1's set, not edited here):** `copy + instanceCount` with an `int` is ambiguous
  between `operator+(long)` and `operator+(wchar_t)`. The original's field must be `long` (an int would be ambiguous
  in the original too): change `int instanceCount; // +0x70` to `long`. One line; it MATCHes again with that.

## Measured
- ECString.h's and StringAllocator.h's whole transitive reach, 2,579 units (4,374 functions), against master
  529a4312c checked in this worktree (scratch/ecs/check.py): MATCH 4,198 -> 4,199. Better: ECLog::OpenLogFile,
  BuildPrimitiveBlueprint. Worse: InstantiateAsCrust only (no-compile until `long instanceCount`, above).
- The 21 waiting units outside that reach: MATCH 22 -> 25 (AppendCommaText, HasLosMask, OpenLogFile), StripPathAndExtension
  16 -> 8 and GetFileExtension 4 (names only), none worse.
- Names for addr-lib: dev/to-addr-lib-2026-11-24-ecstring.tsv (ignored by git; sent through the coordinator).
