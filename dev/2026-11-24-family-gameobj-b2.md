# 2026-11-24: family gameobj, part B2

## Headers made real (each compiles alone; offsets and sizeof asserted)
TintBlock.h (0xBC; colours kept as raw float storage + Colour(i): a member array of Math::VectorUA4f would add a loop over
its out-of-line default constructor that the exe's constructor does not have), CAppearance.h (0x1F0), CreatureAbilities.h
(0x1B4), Money.h (0xA4), CurrentActionQueue.h (0x1C), Backpack.h (0x50), PartyFollow.h (0x2C), FollowerInfo.h,
PartyStoredItem.h, EffectGUIInfo.h (0x98), CreaturePoolRef.h, AttackRecord.h (result at +0), Store.h (0x4A0; draft's
markUp/markDown char[16] became Attribute<int>, which also fixed its sizeof).
CreatureProperty.h: the fake std::wstring/std::vector views are gone (real <string>/<vector>, VC8StringOperations.h);
Create takes ECBase::ECString*; 0x7C Attribute ctor zeroes modifier/modifierAsCleared inline. CreatureProperty.cpp Create
was not matching before and still differs by the stack slot order only (the list pointer spill sits below the ECString
temporary; the exe has it above).
CItem.h: no fake wstring or ItemLocation any more. Units that still carry private CCObject/CCItem copies define
CITEM_EXTERNAL_TYPES and supply CItemString/CItemLocationKey themselves (4 files, matches unchanged); 2 files rewritten on
the real std::wstring (needs VC8StringOperations.h so the destructor stays out of line).
CProjectile.h: generated draft was worse than the existing header (no GetCastRecord, no comments); kept the existing one.

## Evidence on the earlier note (Equipment::weaponSets 0x48 vs 0x44, noSlot 0x14 vs 0x1C)
Not checked in the exe this round (out of budget).

## Not done
EffectsManager, ProjectileCache (draft offsets unverified), CreatureProperty* family sweep, AttackRecordList,
Commands (library decision). CAppearance: 39 files remain on private copies; most carry fake std::wstring/std::vector or
private CCObject/TintFile views (rewrite bodies on real types).
Earlier in this session move_view sweeps were committed (TintBlock 2, CAppearance 10 files); after the rule change none are.
