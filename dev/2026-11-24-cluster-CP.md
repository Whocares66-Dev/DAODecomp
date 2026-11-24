# Cluster CP: CProjectileManager.h through to a clean header (2026-11-24)

Target: include/CProjectileManager.h with no private copies, its includers on the real types.

## The chain (surveyed first)

| Piece | Was | Now |
|---|---|---|
| CProjectileManager.h | private ProjectileContainers list/vector, Core::PointerArray, FixedArray, ECList, ListQueue, one-parameter SmartData::Attribute, a 113-slot placeholder CProjectile, CClientExoApp, Task, ProjectileLoadTask, TwoDimArrayCache | the class only, on the real FixedArray.h, Core/ListQueue.h, ECBase/ECDynArray.h; CProjectile and CCArea forward-declared |
| CProjectile | placeholder slots in the manager header | new include/CProjectile.h on the real CCObject, fields from structs.csv (below) |
| TwoDimArrayCache.h (g_projectileCache) | fake std::list/std::map and its own ListQueue | real Core::ListQueue + ECBase::ECHashMap (the map is a stdext::hash_map: find 0x004DF9D0 tests its list size at +0xC and walks lower_bound 0x00891200; ~TwoDimArrayCache frees the bucket vector at +0x2C) |
| ProjectileInitTask.h | private SmartData::Attribute and ProjectileObj | the real task on CProjectile/CCArea, inline constructor |
| ProjectileLoadTask.h | (CProjectile*, void*) | (CProjectile*, CCArea*), per the exe's mangled name |
| CCObject.h | lacked SEffectsHolder's pure slots 8-11 (so no CCObject-derived class could be instantiated), and GetProjectileQueue | overrides declared (no new primary slots), GetProjectileQueue 0x006984F0 |

## The classes (structs.csv evidence rows, each with its instruction, already in the address library)

- CProjectileManager: 0x3C bytes (0x005D50FC push 0x3C), vftable 0x00B0D928: RemoveProjectile, RemoveAllProjectiles,
  scalar deleting destructor 0x00679C60, Update. hitHooks +4 (0x00679CAA), missHooks +0xC (0x00679CBA), result4Hooks
  +0x14 (0x00679CCC), active Core::ListQueue<unsigned> +0x1C (0x00679CE3), loading ECDynArray<unsigned> +0x2C
  (0x00679CF2).
- CProjectile: 0x510 (0x00679691 push 0x510), RTTI CProjectile : CCObject (CGameObject, SmartObject +0x18,
  SEffectsHolder +0x70). vftable 0x00B23BB4, 114 slots: CCObject's 112 (0..111) with 0, 8, 86, 87 overridden, then
  112 (folded Stub::ReturnZero_8) and 113 Update(float) 0x007E9630. Fields +0x440..+0x508 as structs.csv names them.
  VC8 gives a new overload the slot after its name's first declaration in the class: slot 112 is declared before
  the Update overrides so that Update(float) lands in 113 (probe: scratch).
  Slot 8's override is not declared: CGameObject.h calls slot 8 vf20, which collides with SmartData::Attribute's
  own vf20 in another base.
- 0x00679670 is CProjectileManager::NewProjectile (addr-lib renamed it during this pass): all four callers load ecx
  with the manager.

## Files

- src/Game/CProjectileManager.cpp is the manager's whole object 0x00679670..0x00679EA0 in address order: NewProjectile,
  ProjectileLoadTask's constructor and Execute, the manager's members, ProjectileInitTask::Execute. 14/14 MATCH
  (master: 12 MATCH + 2 name-only). The three per-function files (0x00679670, ProjectileLoadTask.cpp,
  ProjectileInitTask.cpp) are merged into it.
- What the exe needed, found on the real types:
  - Update 0x00679D20: no out-of-line vector::push_back declaration. VC8 inlines one of the two push_backs and calls
    the other out of line by itself (its inline budget).
  - AddProjectile 0x00679EA0: the two ids are block-scoped (the new task's temporary reuses the first id's slot).
  - RemoveProjectile 0x00679B90: the tail call through the id's slot needs the id not to escape, so
    ECDynArray::VectorContains's body is now visible in ECDynArray.h (out of class, still a call) and
    Core::ListQueue::ListRemoveValue's too (0x00745230: size test, then std::list::remove).
- src/Resources/TwoDimArrayCache.cpp on the real header: all five bytes-identical; GetEntry and ReleaseReference fail
  only on 0x004DF9D0's library name (std::map<?,?>::find_or_default; it is ECHashMap<unsigned int,Entry*>::Find).
  ECHashMap::Find's body is now visible in ECHashMap.h (out of class): with only a declaration a caller treats the
  key as escaped and re-reads it. GetEntry keeps master's _ReadWriteBarrier between the key store and Load (open:
  VC8 otherwise loads the vtable first), and needs its pushed copy of the entry in a block-scoped local.
- The includers: FireProjectile 0x00661C70, FIREPROJECTILE 0x006D96B0, CCPlaceable::OnAnimEventProjectileLoad
  0x00751410, ClientAIMaster::Update 0x0064A2D0, CClientExoApp::LoadModuleResources 0x005D5080 /
  UnloadModuleResources 0x005D5290 (score 14 as on master), CCCreature::SetAppearance 0x006C1400,
  CutscenePlayer::Update 0x007E3D30 (needed only a forward declaration), CCCreature::OnAnimEventProjectileLoad
  0x006B6F60: all on the new header; every `#define CClientExoApp/std/Core/SmartData/LoadModel/GetGameMode`
  injection around it is gone.
- CCPlaceable 0x00751410 matches with list<unsigned>::push_back's STL body visible but not inlined
  (`template<> inline __declspec(noinline)`, the open-shim form SH recorded; master used noalias).

## Not done (with causes)

- CCCreature::OnAnimEventProjectileLoad 0x006B6F60 still declares its own views: the creature, its command (typed as
  a CCItem), a one-parameter SmartData::Attribute (moved here from the old manager header) and the projectile's
  fields. Moving it onto CCCreature.h/CProjectile.h is the CCCreature cluster: CCCreature.h lacks equipment +0xBE0,
  GetLookAt 0x0069E9D0, GetMainHandAttackRecord 0x006A0160, GetCastRecord 0x006A0180, RaiseAbilityImpact 0x006AF430.
- CCPlaceable::OnAnimEventProjectileLoad keeps a CCPlaceable view (include/CCPlaceable.h is flat, no bases), now on
  the real CCObject.
- FireProjectile/FIREPROJECTILE call the item's slot 40 through the vtable: CItem.h declares only two slots.
- Their CVirtualMachine views: no real header exists.
- MemberFunctionMessageHandler.h's private CClientExoApp (and a dozen other handler-only class views, 250 units):
  not attempted; it is a hub of message-handler stubs whose real classes are not includable everywhere it is.

## Names for the coordinator (to check, then addr-lib)

- 0x004DF9D0 (std::map<?,?>::find_or_default) is ECBase::ECHashMap<unsigned int, TwoDimArrayCache::Entry*>::Find:
  ret 4, list size at +0xC, lower_bound 0x00891200, default at +0x2C.
- 0x00749590 (TwoDimArrayCache::DeleteEntries) is called with ecx = the entry list (this+8) by ~TwoDimArrayCache
  0x00749D4C, so it belongs to the list's class.
- 0x007E68B0 (CastRecordHolder::Get`adjustor{1160}') is a CProjectile member: add ecx,0x488; jmp 0x006972A0 (the
  records' cast record). Our header calls it CProjectile::GetCastRecord.
- TwoDimArrayCache's entryMap is an ECHashMap (0x30), so the class is 0x48: structs.csv has it as a 0xC std::map.

## Measured

1148 units: every unit reaching a changed header (CProjectileManager.h, CProjectile.h, TwoDimArrayCache.h,
Core/ListQueue.h, ECBase/ECDynArray.h, ECBase/ECHashMap.h, CCObject.h, ProjectileLoadTask.h, ProjectileInitTask.h)
plus every changed or deleted file, checked here and in an export of master 0fe577dc5 (scratch/cp/measure.py).

| | MATCH | no-compile |
|---|---|---|
| master | 2310 of 2401 | 0 |
| branch | 2314 of 2401 | 0 |

Gained 6 (FireProjectile, FIREPROJECTILE, both OnAnimEventProjectileLoads, RemoveProjectile, ProjectileInitTask::
Execute); lost 2, both byte-identical and failing only on 0x004DF9D0's library name (TwoDimArrayCache::GetEntry
0x004E1140, ReleaseReference 0x004E1210). No non-matching function scores worse.

TwoDimArrayCache's constructor is inline (g_projectileCache's dynamic initializer 0x00AD3370 builds the list with
ListQueue(0) and the hash itself), so the caches' vftable-emitting helpers compile again; VfxManager::Update no longer
renames std::list around <list>.
