# Pattern RI: the register-held find result (2026-11-24)

## Finding

The exe loads a by-value Find result's iterator words lazily (when first needed) and keeps them in callee-saved
registers across the checked iterator's `_invalid_parameter_noinfo` calls; our builds re-read them from the stack after
every call. The cause is the callee's body: when a caller passes an object's address to a callee (a by-value result's
hidden return slot, or a `const T&` argument), VC8 treats the address as escaped unless it can see the callee's body.
With the body visible (a template member defined out of class in the header, not `inline`: still one out-of-line COMDAT
per instantiation), the slot does not escape and the words stay in registers.

Smallest case, WStringMap::FindValue 0x005B8060: 44-45 with Find declared only, in every form tried; MATCH as soon as
Find's body is visible. Tried without effect while Find was only declared:
- by-value result vs out-pointer; a constructor on FindResult; `std::pair<iterator,bool>`; FindResult deriving from
  the iterator;
- `const FindResult`, `const FindResult&`, a `const` iterator copy, by-value helper functions;
- `__declspec(noalias)` on `_invalid_parameter_noinfo`; /Oa, /Ow, /Ox, /Ob2, no /GS, no /EHsc.
Copying the iterator into a fresh local holds it in registers too, but loads both words at the copy, which the exe
does not.

A second, smaller rule (FindTree, FindAnimation, FindCachedTexture): copying the found value into the result through a
reference (`const SynchSafePointer<T>& v = r.it->second; out = v;`) gives the exe's register choice; `out =
r.it->second;` swaps `this` (edi) and the return slot (esi).

## Header changes

- WStringMap.h: Find's body (matches 0x00A5E9F0: `FindResult r; r.found = false; it = map.find(key); if (it != end)
  {found = true; r.it = it;} return r;`). Whole reach (120 units) measured: only FindValue changes (name-only -> MATCH).
- Map.h: TryFind's and ValueOrDefault's bodies (both match the exe's 0x004F2F00 and 0x0050B4D0 for
  Map<unsigned int, void*>, checked through named annotations).

## Cases

| Function | Master | Now |
|---|---|---|
| WStringMap::FindValue 0x005B8060 | name-only (private views) | MATCH on WStringMap.h |
| SoundManager::GetProjectGroupProperty 0x005B80B0 | name-only | MATCH on SoundManager.h / CContentBank.h |
| SoundProjectMap::LoadProject 0x005B9620 | MATCH through volatile views | MATCH, volatile views and private Node/Head/Iter gone |
| SoundManager::AddSoundSetEntries 0x005B8970 | name-only (2 bytes off on real types) | MATCH on Map.h (TryFind visible) |
| AnimationManager::FindTree 0x0080F650 | name-only (fake wstring/_Tree, volatile copy) | MATCH on WStringMap<SynchSafePointer<int>> |
| AnimationManager::FindAnimation 0x0080F780 | name-only | MATCH |
| TextureManager::FindCachedTexture 0x00845600 | name-only | MATCH; its second map at +0x34 is a WStringMap (GetOrDefault 0x004F7140) |
| CCObject::AddAttachedObject 0x00698C70 | name-only | unchanged, see below |
| ~SoundEventInstance 0x005BA350 | 8 | unchanged: needs the SoundEventInstance class settled (strings, ducks, pauseCategories, music) and SoundManager's +0xB8 map typed |

The AnimationManager and TextureManager classes stay declared in their units (as on master), now over the real
WStringMap and SynchSafePointer; their own headers are a cluster of their own.

## AddAttachedObject and ECDynArray::IndexOf (not changed)

AddAttachedObject matches when IndexOf's body is visible and push_back is std's own (no out-of-line specialization
declaration): VC8 then keeps objectId in ebx across both calls. But with IndexOf's body in ECDynArray.h, ListItemLocation::
FindItemLocation 0x007CAA00 (MATCH on master with IndexOf declared) drops to 126: the exe stores the item back into its
argument slot before IndexOf, the escaped-address behaviour. So in the original, IndexOf's body was visible in
CCObject's unit and not in ListItemLocation's. The library's earlier name for 0x0063C4B0 was Core::VectorIndexOf<unsigned
int>: a free helper with a body in some header (folded with ECDynArray<unsigned int>::IndexOf by identical-code folding)
would explain it. Left as master's until that helper's header is known. Gff4::Template's IndexOf (0x004DBA20, std::find
0x004DB380) also needs Template's operator== (0x004D5150 on the header words, then vector<Field>::operator== 0x004DA850)
before an IndexOf body can be generic.

## For the coordinator

- MT3's AddParam/AddInternalParam (TryFind's key copy and result slots) may follow from Map.h's visible TryFind.
- The many `template<> void vector<T>::push_back(const T&);` declarations hide std's body; where a caller keeps a
  by-address argument in a register across push_back, the declaration is what breaks it.
