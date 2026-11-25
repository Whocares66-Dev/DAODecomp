# 2026-11-24: CGameEffect real header

include/CGameEffect.h: `class CGameEffect : public CDataArrays` (include/CDataArrays.h), 0x7C bytes, vftable 0x00B59700
(slot 0 deleting destructor 0x00A65360, slots 1-2 CDataArrays::Equals/NotEquals), second CDataArrays `engineParams` at +0x54.
classcheck: vftable, RTTI, size 124 pass. Members are the signatures their matched files compile with.

## Moved
66 units dropped their private CGameEffect (and CDataArrays) classes; 5 units dropped `#define CDataArrays ...` renames
(SETACTIVE, SETOBJECTACTIVE, Fly, OnItemEquipped, OnAnimEventProjectileLoad) and macro member injections
(EventHandler, OnSyncEffectApplied, Update, EndShared). 350 units reaching the header measured before/after
(daocheck): no MATCH lost, none worse (scratch/ge_*.py).

## Kept as the exe has it
- `GetAnimation()` 0x00A53690 (folded getter of +0x34) is declared and defined in GetAnimationPriority's file: the exe's
  caller keeps ecx across the call, which only an in-unit definition lets the compiler assume.
- 0x00A650C0..: other units reach folded getters (+0x34, +0x3C) as `Stub::GetDword_0x34/_0x3C`.

## Left, with cause
- IsHolderCreator 0x0079F4F0, SyncPartner 0x0079F510: still private views. `this` (ecx) is not a CGameEffect: 0x0079F4F0
  calls virtual slot 8 (GetId) on it and callers pass their own this. Names look wrong (library: CGameEffect::). The
  header carries them as thiscall members of the shape callers use.
- GetVisualParams 0x0079F540 ignores ecx (`self` is its first stack argument); also not a CGameEffect member by `this`.
- WriteToSave/ReadFromSave files keep private Gff4::BlockRef/Triple views (Gff4 family, not CGameEffect).
- consolidate_class.py CGameEffect --dry: fails to compile (the IsHolderCreator/SyncPartner private views collide with the
  header's members; two files define `Triple`). Not merged.
