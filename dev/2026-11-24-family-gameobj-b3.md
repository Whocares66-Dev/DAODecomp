# 2026-11-24: family gameobj, part B3

## Headers made real (one commit each, asserts on offsets and size, move_view sample run and reverted)
- CCPlayer.h (0x8C; the Initialize allocation pad): sample 6 of 10 moved; the 4 left have private SmartData::Attribute
  stand-ins (absorb_smartdata's job).
- CCCombatData.h (0x78): threatTable is 16 raw bytes (structs.csv: a vector of 12-byte entries at +0xC; entry type has no
  header yet). Sample 6 of 10 moved.
- EffectsManager.h: now declares the lifecycle entry points on SEffectsHolder/CGameEffect (ForEachMatchingEffect,
  SelectTopEffectVisual, FitDurationToVisual, StartEffectVisual, RemoveVisualEffectKeep, EndEffect, EndMatchingEffects,
  AgeEffect, RemoveEffectKeep, Update, RemoveAll*, ApplyAllEffects, AddEffect; static __stdcall IsVisualUnstarted,
  IsHeldOrNonVisualEffect, StartHeldVisualCallback, RemoveEffectAndDrop). Every file that included it still MATCHes.
  move_view with `--sub "(EffectsManager::\w+)\(void\* holder, void\* effect\)=>\1(SEffectsHolder* holder, CGameEffect* effect)"
  --sub "\bEffectHolder\*=>SEffectsHolder*"` moves 7 of 40; the rest keep private `EffectHolder`/`EffectInstance` structs whose
  bodies (vtbl[13] calls, flag5) need rewriting on SEffectsHolder. EffectHolder is just the old name of SEffectsHolder
  (not a class of its own): its draft is worthless. MarkStaticsInitialized (0x0079F110/0x0079F120) is left undeclared: one
  file has it static with a member, the other a noinline member (0x0079F120 is not a match).

## Not real headers, and why
- Already had headers: ProjectileCache, AttackRecordList, CreatureProperty*, CCModule, CCCreatureStats, Inventory.
- Room (draft 0x18), CDataArraysData, EffectHolder, FloatyLayer, CCommand: the draft is a different class or a view.
  Room in CCArea is a big class with a vtable (>= 0xD0); the 0x18 Room is the cutscene's. CDataArraysData is the
  data at CDataArrays+4 (already in CDataArrays.h). FloatyLayer is the static Get() facade of GUI::GUIFloatyLayer
  (unk15/stageWidth are GUIScene members); GUIFloatyLayer's draft has no verified size.
- InventoryFlagGuard/FlagsGuard/FlagRestore/FlagsScope: RAII classes over g_inventoryFlags with different masks
  (0x400, 0x424, 0x100, ctor argument): one class with the mask as constructor argument would do, but each caller's
  inline constants would have to be rewritten.
- SaveTemplate, RulesData, CCreatureAttribute drafts verify (0x20, 0x8, 0x98) but the files that carry private copies
  are not on a `class X {` block move_view recognises; promoted headers were not committed (no consumers moved).

## CITEM_EXTERNAL_TYPES (not removed)
0x00755F60 CCItem::~CCItem rewritten on the real CCItem.h/CCObject.h/CClientExoApp.h/CCModule.h/AIMaster.h reaches 832
bytes vs 778: the real headers inline the member destructors (vector<void*> _Tidy, ECDynArray, Attribute dtors) where the
exe calls the shared out-of-line COMDATs (0x0046C760, 0x005E05A0, 0x004039F0, ...), and the rune-slot walk allocates ebx/ebp
the other way round (array via Stub::GetAddress_0xC gives the same call; operator[] shapes did not change it).
The switch stays until those destructors are made out-of-line in CCItem.h (explicit specialisation declarations at those
addresses); the 4 files cannot go off it before that.
