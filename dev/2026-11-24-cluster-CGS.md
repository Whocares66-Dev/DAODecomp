# Cluster CG: CGameObject.h onto the real SmartData/Attribute.h

Status: the header switch is NOT committed. Switching (CGameObject.h includes SmartData/Attribute.h, legacy block gone)
leaves about 40 of the 283 reach units broken; the dual-safe migrations below are committed.

## Committed (each matches under the old and the switched header)
- BuildModel 0x006BDC70, InitBodyBagFromCreature 0x007526F0: real std::wstring (ctor/dtor specialisations).
- ReadSoundList 0x0079A000: <new> placement new instead of a private definition.
- AIMaster/LevelList.h: no class named Core (it collided with namespace Core); the vector helpers are members.
- Messages/Observable.h: no `namespace Core` forward declaration; `observers` is void* (Observable.cpp and the Data
  Attribute units view it as Core::Vector* / void*). Measured over the header's 552-unit reach.
- RemoveObjectFromTeam 0x00687A50 (real vector, empty() out of line), PlayLine 0x006FE4A0 (CClientOptions+0x78 is an
  int attribute: real Get returns T, signed compare), CCSoundObjectPannable::AIUpdate 0x007C2EE0 (real vector).
- Merged origin/master (Observable() sets observers; 15 Data units resolved keeping master's removal + void*).

## Pending, valid only with the switch: dev/2026-11-24-cluster-CGS-pending.patch
The patch (against the pre-merge tree) holds the header switch plus: MovementPath.h on the real <vector>
(+ AI/MovementPath.cpp, PathBlocker, JumpToObject, GameModeDialog::Leave dropping their `#define vector/std` renames),
PortraitRenderer::Render 0x007F46E0 (real Attribute<ECString>; added `GetValueAddress()` to the ECString specialisation
in SmartData/Attribute.h; pad sized by sizeof), CCParty::OnItemAdded 0x006313A0 (Stub.h, Set, qualified
ItemLocation::GetItemCount), CCModule::CCModule 0x00604410 (vf54 -> Set), ImportHeroMessage 0x007386B0
(GetValueAddress, no pad after the 0x34-byte attribute). All MATCH on the switched tree.
MovementPath.h blocker: MovementController::~MovementController 0x00A63020 includes MovementAnimController.h (not mine),
whose private std::wstring collides with the real <string> that MovementPath.h now pulls.

## Still broken after the switch (not migrated)
- Whole-unit stand-ins needing real classes whose shape is unknown or needs header work: CCObject ctor/dtor/SaveToStruct,
  CCCreature ctor/InitMembers, CCPlaceable ctors/dtor (real CCPlaceable.h lacks fields the copy ctor copies), CCItem
  ctors/LoadFromStruct/CreateItemsFromTemplate, CCArea ctors/AddObject/AddPooledObject/ObjectsNearCreature/
  UpdateTriggersAtListener, CCParty ctor / AddToPool / RemoveFromPartyPool, CAmbientDialogManager EndEntry/Update,
  CCAreaOfEffectObject ctor/GetCreaturesInside/AttachToObject, CProjectile::QueueAbilityCastImpact, Store ctor, MapObject,
  MapLocation, CCWayPoint ctor, SharedCharacterStage ctor, CCTriggerAudio* and CCSoundObject ctor (HasMember/GetMemberId
  macro tricks), ScriptCommand/ClientScriptCommand::GETRESREF.
- AddPooledObject: the exe calls `StringMap<?>::Insert/FindOrDefault` and a bool `hash_map::count` as out-of-line engine
  functions; ECHashMap<ECString,...> lacks them.
- SnapToGround 0x006B1790, OnPositionChanged 0x006B5EF0: Physics/PhysicsControllerCapsule.h declares `namespace Stub`,
  colliding with Stub.h's class Stub.
- ExitListedCreatures 0x007E5560: on the real ECDynArray scores ~183 (frame 0xc vs 0x10, inline element accessor); left
  as the old file.
- LoadFromSaveStruct 0x007C2BE0: real CCSoundObject.h/BlockRef.h version scores 127: the exe reuses one string temporary
  slot for both GetStringById results (frame 0x20 vs 0x3c); noalias on GetStringById, ECString::operator= and
  ~basic_string did not change it.
