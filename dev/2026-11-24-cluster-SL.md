# Cluster SL: SynchSafePointer list headers, the DAO_SSPL_LEGACY switch (2026-11-24)

Target: SynchSafePointerListBase.h / SynchSafePointerList.h without private ECDynArray, Mutex, SafePointer or
SynchSafePointer copies; retire `DAO_SSPL_LEGACY`.

## State found (master a233f34ca)

Both headers are already real by default: the private ECDynArray / std::vector / Mutex / SafePointer / SynchSafePointer
copies exist only in the `#else` (legacy) branch, selected by a unit defining `DAO_SSPL_LEGACY` before its first include.
Two units still do: ~Morph 0x0056EC40 and CCCreature::HandleMessage_AcquireItemMessage 0x006A70E0. Every other header
and unit already reads the real ones, so the switch can go only when those two move. Neither can, for reasons outside
the list headers (nothing was changed in the tree; the legacy branches stay for exactly these two).

## ~Morph 0x0056EC40 on the real headers: not matching (score 257, 447 bytes against 432)

The unit rewritten on include/GraphicsStructures/Morph.h (real Morph, StringMap, ECString, ECDynArray) compiles. The
walk over `nodes` (StringMap::First/GetValue/Next) matches the exe up to +0xBC. What differs:

1. `targets.map.clear()`: the library's hash_map::clear calls `vector::assign` -> `_Assign_n`, which stays out of line
   under /Ob1 (call to std::vector<>::_Assign_n). The exe has `vector::erase(begin,end)` and `_Insert_n(begin, 9, copy)`
   expanded in place (calls 0x5cd480 erase, 0x564ab0 _Insert_n). A StringMap member that expands it
   (`list.clear(); copy = end(); erase(begin(), end()); insert(begin(), 9, copy)`, reaching the protected `_List/_Vec/
   _Mask/_Maxidx` through a derived view) gives the same call sequence as the exe, in the same order; /Ob2 instead
   inlines the whole of erase/_Insert_n (685 bytes) and is worse.
2. Even with that, the frame is 0x18 against the exe's 0x14: the compiler holds `&unk90` (lea ebx,[esi-0xb4]) from the
   first `Clear(false)` to the `~ECDynArray` of the unwind path, which costs a register in the inlined erase and spills
   the vector's end pointer ([esp+0x18]); the exe recomputes `lea ecx,[esi-0xb4]` and keeps the end pointer in ebx.
   (Removing the clear altogether shows the same prefix difference: ebx/edi swap at +0xBA.) Making
   `ECDynArray::~ECDynArray` an in-class inline body changed nothing. The exe's unwind calls std::vector<wstring>::
   ~vector at 0x4072e0 directly; ours calls ECDynArray<ECString>::~ECDynArray, so the member types in Morph.h
   (ECDynArray<ECString> at +0x90/+0xA0) may differ from the exe's `std::vector<std::wstring>` shape, or the
   ECDynArray destructor is folded there. Not settled.

The legacy file (private std::wstring/list/hash_map/vector stand-ins) MATCHES; it stays on `DAO_SSPL_LEGACY` until the
register/frame difference is understood. Next step for whoever continues: the real ~Morph with the StringMap expansion
above (not committed: it is unused while the unit is on the legacy view) and a probe of the unk90/unkA0 element type.

### Follow-up: retyping unk90/unkA0 (coordinator's lead)

With `unk90/unkA0` as `ECDynArray<std::wstring>` (scratch copy of Morph.h; the exe names the Clear 0x4A68B0 and the
destructor 0x4072E0 on `std::wstring`) and the StringMap expansion, ~Morph improves from 257 to 246 (437 bytes against
432); as plain `std::vector<std::wstring>` (inline vector destructor) it is worse (323, 514 bytes). The remaining
differences are all register allocation inside the expanded `_Assign_n`: frame 0x18 against 0x14, the exe keeps the
bucket vector's end pointer in ebx where ours spills it, and `&unk90` is held in a register to the destructor call
(the exe recomputes it). Variants tried: copy as a by-reference parameter (the old stand-in's shape), `insert` against
`_Insert_n` (protected, not reachable), /Ob2. None matches, so Morph.h and StringMap.h are unchanged: retyping to
std::wstring would give up the real ECString for no match. ~Morph stays on `DAO_SSPL_LEGACY`.

## HandleMessage_AcquireItemMessage 0x006A70E0: blocked on include/ItemMove.h (agent GO2's; GO2 commit a9aaac502 takes it off the switch)

Dropping the switch: ItemMove.h declares its own `ECBase::ECDynArray`, `std::vector : ECDynArray`, CCItem and
ItemLocation, which collide with the real ECDynArray.h that the real list base includes (C2953 on ECDynArray at
ItemMove.h line 15). The only ways out are to put ItemMove.h on the real ECDynArray/std::vector, or a renaming #define
in the unit (banned). ItemMove.h is off limits to this cluster, so the unit stays on the switch; whoever finishes
ItemMove.h removes the `#define DAO_SSPL_LEGACY` line (first line of the file) and re-checks the one function.

## Result

No source change; no MATCH moved. The switch retires when ItemMove.h is real (AcquireItemMessage) and ~Morph's frame
difference is resolved; then the `#else` branches of both list headers (about 200 lines of private ECDynArray, vector,
Mutex, SafePointer, Core and SynchSafePointer stand-ins) go in one commit.
