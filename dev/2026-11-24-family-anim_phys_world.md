# Family anim_phys_world: notes

## Done
- Merged C2's branch; CClientExoApp.h conflict resolved toward master (app family owns it). C2's `GetAreaOfEffectObjectById` returning CCObject* is not in master's header (void*): RemoveFromArea casts at the call. Initialize, UpdateSoundEmitters, GameModeDialog::Leave, RemoveFromArea MATCH.
- SyncAlign.h: real types only (SyncRecord, SyncAlign; no CCCreature/AnimNode/CCAnimBase views; the partner/owner and rate/unk0C aliases are one name each: `partner`, `rate`). CCCreature.h gets `SyncAlign syncAlign` at +0x744 (record at +0x750; followerId at +0x748 is what the old view called unk748).
- SyncAlign.cpp (16 functions) MATCH on the real CCCreature, AnimBase (`GetAnimation()` is SEffectsHolder slot 24, +0x70), CClientExoApp, ECString, GraphicsStructures::Object. New include/AnimModelLods.h (`currentModel` +4 is the Object's IBaseObject; `FindCrustHookNode(3)` is the old `vf1F(3)`). Quirks: Rebase and the root-node lookup go through small forceinline helpers; the exe has no /GS cookie in UpdateRecord, so the "root" string must be a literal converted at the call, not a named local.
- The 14 includers of the old SyncAlign.h (11 gameobj, 1 gui, 1 scripting, 1 more) now include include/SyncAlignLegacy.h: the old private CCCreature view minus SyncRecord/SyncAlign. Delete it when those files are on the real CCCreature.h. All MATCH as before.

## Left (not started)
OnPositionChanged's GetCellData define, MovementAnimController private AnimBase/LeanController views, JumpToObject, InitMembers, CCCreature clone ctor views, MapTrail.h, PlotDestinationMap.h, MapItemIteratorImpl.h, LodBand.h, MeleeRing.h's Vec3/Vec4a/Centre/Vec4f private structs, ChunkPool.h's `struct Core` stand-in and TemporaryRings (MeleeRings.h), all class headers and Phase 3.
