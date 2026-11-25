# 2026-11-24: family gameobj, part B (the non-CC* classes)

## Real headers written (each compiles, offsets and sizeof asserted against structs.csv; committed on worktree-agent-a8bb41680879dfbd2)
- AbilityInstance.h (SmartObject base, 12 attributes + cooldownEntry, 0x17C). ResetAttributes and ~AbilityInstance MATCH on it.
  The constructor does not yet: the exe passes the ECString temporaries by address (`lea edx,[esp+0x1c]` before the push)
  where the real ECString ctor returns this in eax and the compiler uses it (differs from the old stand-in);
  SetCooldownEntry differs in the register of the SetMemberName call. Both stay on their private copies.
- CooldownEntry.h (ECString tag, Attribute<float> x2, 0x44) and CooldownManager.h (two Core::ListQueue + stats, 0x24);
  CooldownEntry.cpp (consolidated) MATCH on the real header.
- SlotItemLocation.h (Map<unsigned, CCItem*> slots at +8, noSlot at +0x1C, 0x20), EquipmentSet.h, Equipment.h (bases
  ItemLocation + DirtyFlaggable, activeWeaponSet, owner, slots, weaponSets, switching, 0x58), Inventory.h (backpack,
  plotItems, money, craftingRecipes, 0x54), PartyTacticEntry.h (0x160), PartyTactics.h (SmartObject, out-of-line class
  info, 0xF4), CSSubActionHandler.h (pool, handler tables, progressTypes, CombatAnimPicker; every handler member; 0xC8).
- CSubActionController.h: Execute(void* owner, SubAction*) (slot 2) instead of the old `Execute()`; the four private
  CSSubActionHandler files that declared the old form were updated (MATCH).
- CSCommandHandler.h: its private CombatAnimTable replaced by CombatAnimTable.h (Load added). Master's AIMaster ctor/dtor
  files (which include both CSCommandHandler.h and CSSubActionHandler.h) MATCH on the merged result.
- Merge note: master had a 12-line CSSubActionHandler.h (pad[0x31]); the full header replaces it.
- Equipment::GetItemCount rewritten on Equipment.h: `slots.ItemLocation::GetItemCount()` (a qualified call, MATCH).

## Sweeps (tools/move_view.py over all of src/)
CooldownManager 3, SlotItemLocation 12, Equipment 3, Inventory 4, PartyTacticEntry 2, PartyTactics 5, CSSubActionHandler 16.
Most rejects ("compile error after the move") are files whose bodies use stand-ins for other classes' members
(Stub::GetAddress_0xC, a private SmartData::Attribute, ECList::GetNext_0xC): they wait for the class they stand in for or
for body rewrites, not a header problem. Private layouts that put Equipment::weaponSets at 0x48 or SlotItemLocation::noSlot
at 0x14 contradict structs.csv (0x44 is the ECDynArray with its proxy word at +0 and begin at +4; noSlot is at 0x1C).

## GameObject
The small `GameObject` view in ~79 files (vftable of 5-7 virtuals, a type byte at +0x14, CGameObjectArray::GetGameObject
returning it) is CGameObject (include/CGameObject.h: typeId at +0x14, slots 0..28; slot 1 SetId, slot 2 vf08...). A file
that only reads the type can use CGameObject directly; the move needs `GameObject` renamed to `CGameObject`
(--sub 'GameObject=>CGameObject'), a job for F-gameobj2's CGameObject.h switch.

## Commands
The library's `Commands` class (46 members: AttackStart, AttackEnd, ...) is the handler set stored in CSCommandHandler's
startHandlers/endHandlers tables (`int (Commands::*)(void*, void*)`); its `this` has endImmediate at +0x4C and endResult
at +0x50, the same as CSCommandHandler, so it is CSCommandHandler's own non-virtual members under a second name, except
Commands::Start/End at 0x0064A500/0x0064A510 (target at +0x6C: not CSCommandHandler, whose +0x6C is combatAnimTable).
Not settled; needs a library decision (addr-lib), not a header.

## Not done
Store (a CCObject subclass: needs F-gameobj2's CCObject virtual list settled), CreatureAbilities (needs AbilityGUIInfo,
QuickslotEntry and the std::map<int, QuickslotEntry*>[5] member), CProjectile/ProjectileCache, EffectsManager (header
exists and is partial: 39 methods vs 15 declared), CreatureProperty*/DerivedFunctionality, AttackRecord*, CAppearance.
