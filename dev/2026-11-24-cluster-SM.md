# Cluster SM: GUI::ScaleformManager on real types (2026-11-24)

Branch `worktree-agent-ab58abab336bb5d8d`, off master d2be53601.

## The constructor 0x00517790: bytes identical on real types

Master d2be53601: 903 (989 bytes against 1109; the SG merge's recorded exception). Now: 0 bytes differ, score 12,
three names that only the address library can settle (below). The unit's fake std::wstring, vector and set, its
private SmartData (IAttribute, SmartObject, Attribute specialisations, TokenManager) and its SmartPtr/ViewPtr and
GuiMovieDefCache/GuiMovieViewCache stand-ins are gone. It is on the real ECString, ECDynArray, SynchSafePointer,
MessageReceiver, SmartObject, Attribute<bool>/<ECString>, WStringMap and the new TokenManager.h and DefaultSet.h.

What made the four registration strings keep their own slots (+0x28, +0x64, +0x44, +0x80) and EH states (0x1A..0x1D),
with no second /GS cookie:
- **They are by-value parameters of small inline helpers**, built in place from the literal
  (`RegisterObject(ECString(L"Scaleform"))`). A named `ECString` local brings a /GS buffer cookie (its `_Buf` array),
  which the exe does not have; a reference-bound temporary or a `const ECString&` helper parameter is read through the
  constructor's returned pointer, and packed into fewer slots. The by-value parameter is read in place, as the exe does
  (`cmp [esp+0x40],8; mov eax,[esp+0x2C]; jae; lea eax,[esp+0x2C]`).
- **The two attributes go through the attribute table's own inline AddNamedMember** (its out-of-line copy is
  0x004564F0): `this` is adjusted to the table (`lea edi,[esi+0x154]`) with no null check, and edi is kept for the second
  call. A pointer or reference to the table taken in ScaleformManager's code adds a null check.
- **The Scaleform registration is TokenManager's inline RegisterToken** (out-of-line copy 0x00456540): Get, the hash,
  SetObject, then the member table's SetMemberName (slot 0x14).
- **"PC" is a by-value parameter too** (`SetPlatform(ECString(L"PC"))`, then the attribute's Set, slot 0x54).
With those, the zero register (ebx), the magic constant in ebp and the `mov byte ptr [esi+0x14], bl` stores follow.

## New and changed headers

- `include/SmartData/TokenManager.h` (new): 0xA8 bytes (Get 0x00455BF0), vftable 0x00AFFD44 (GetName 0x005C7440), the
  named member table at +4, the lookups at +0x40, the placeholder SmartObject at +0x50 (constructor 0x005C7470); inline
  RegisterToken. About 120 src files still carry their own TokenManager copy; they move to this header as the class's
  own cluster.
- `include/DefaultSet.h` (new): the address library's DefaultSet<T> (0x0052A8D0 / 0x0052A980, Begin 0x006AD480, Next
  0x006AD4D0): a std::set<T> and the default value on the heap at +0xC. Constructor and destructor are out of line.
- `include/SmartData/Attribute.h`: the hash-map attribute table gains inline AddNamedMember(const ECString&,
  IAttribute*), the body of 0x004564F0. Unused elsewhere; its reach (5 units) is unchanged.
- The unit checks ScaleformManager's size (0x204) and member offsets, and TokenManager's, at compile time.

## Measured

Every unit reaching the changed headers plus the changed source (5 units), here and in an export of master d2be53601
checked the same way: MATCH 4 → 4, no-compile 0 → 0, none worse; 0x00517790 better (903 → name-only, 0 bytes).
Stand-ins added: none (the unit drops its fake std and private SmartData; what stays local is listed below).

## For the address library (checked in the exe)

1. **0x00515030** `std::set<void*>::set` → `DefaultSet<GuiMovie*>::DefaultSet`: one stack argument (`ret 4`), the
   empty tree (`_Buynode` 0x00511590, nil byte, head linked to itself, size 0), then `new` 4 bytes holding the argument at
   +0xC; the same shape as DefaultSet<?>::DefaultSet 0x0052A8D0. ScaleformManager::SetRunning 0x005118C0 walks this
   member with DefaultSet<?>::Begin/Next.
2. **0x00827A30** `std::list<T>::~list` is also `DefaultSet<GuiMovie*>::~DefaultSet` (a fold): `delete [this+0xC]`,
   then the tree's erase(begin, end) (0x00512D50) and the head freed; ~ScaleformManager calls it on +0x70 (0x00518007).
3. **0x00515CE0** `GuiMovieDefCache::GuiMovieDefCache` → `WStringMap<GPtr<GFxMovieDef>>::WStringMap` and **0x00515E40**
   `GuiMovieViewCache::GuiMovieViewCache` → `WStringMap<GPtr<GFxMovieView>>::WStringMap` (structs.csv already retypes
   both members): the tree head (nil byte +0x2D), size, the key string at +0xC, the default at +0x28 assigned from the
   by-value counted pointer (AddRef 0x00419120 / Release 0x0090BB60 for the defs). Their destructors 0x00515DA0 and
   0x00515F10 likewise.
With these four, 0x00517790 should MATCH.

## Not done, and why

- **include/GUI/ScaleformManager.h**: the class still lives in the unit. Three member types have no real header yet:
  GuiCommands (GuiCommands.h carries a fake std::string/wstring/_Tree; N3's notes: GuiCommands.cpp needs a whole
  rewrite on ECString and the real Map), GUI::ScaleformAtlas (ScaleformAtlas.h carries a fake std and private
  StringMap/DefaultHashMap), and GFxLoader with its three states (the game's loader layer, newer than include/gfx; root
  GFxLoader.h still has its own GFxSharedState). A shared ScaleformManager.h that includes those headers cannot be
  included beside the real <string>; declared locally they stay opaque (as on master).
- **The movie-definition map holds GPtr<GFxResource>**: its values are GFxMovieDefs, but gfx/GFxMovieDef.h cannot be
  included beside the root GFxResource.h (C2011), which waits for the root GFxResource.h move.
- **The other 64 ScaleformManager units** (54 MATCH on master, 10 name-only): moving them onto the real member types
  calls the four functions above under their new names, so each would fail on names until the library is renamed.
  They follow the renames, and the shared header.
