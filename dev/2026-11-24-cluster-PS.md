# Cluster PS: Physics::PhysicsScene from its vftable (2026-11-24)

## The class, from the exe

- RTTI (COL 0x00B8195C): `PhysicsScene : IPhysicsScene`, single inheritance, no offset.
- IPhysicsScene's own vftable 0x00B26E4C: 38 slots (destructor 0x00821410/deleting 0x00821420, then 37 `_purecall`).
- PhysicsScene's vftable 0x00B272D4: 39 slots; slots 0-37 override IPhysicsScene's, slot 38 is Step 0x0082D7F0 (calls
  Simulate, tail-jumps to FetchResults: no arguments). The dword after slot 38 is string data, not a slot.
- Size 0x19C (constructor 0x0082DA80).

| slot | +off | address | name | ret | signature (source) |
|---|---|---|---|---|---|
| 0 | 00 | 0x0082DE90 | scalar deleting destructor (~ 0x0082D410) | 4 | |
| 1 | 04 | 0x0082C400 | CreatePhysicsObject | 8 | `PhysicsObject*(const float* position, void* owner)`: library row says `int a`; the body ignores it, SpeedTreeInstance::AttachToPhysicsScene passes &position |
| 2 | 08 | 0x00821AD0 | CreateTrigger | 8 | `PhysicsTrigger*(int, int)` (library) |
| 3 | 0C | 0x00821B40 | CreateController | 4 | `PhysicsController*(PhysicsControllerDesc*)` (matched unit) |
| 4 | 10 | 0x0082DEB0 | RaycastClosestSegment | 0x14 | `bool(RaycastResult*, const float*, const float*, unsigned, bool)` |
| 5 | 14 | 0x0082E1C0 | RaycastClosestSegmentMasked | 0x18 | `bool(void*, const float*, const float*, unsigned, unsigned, bool)` |
| 6 | 18 | 0x0082E420 | RaycastAllSegment | 0x18 | `void(void* hits, ..., unsigned, int, bool)`; World::RaycastObjectIds passes &hits |
| 7 | 1C | 0x0082E620 | RaycastClosestRay | 0x14 | `bool(RaycastResult*, const float*, const float*, unsigned, unsigned)` |
| 8 | 20 | 0x0082E830 | RaycastAllRay | 0x14 | library |
| 9 | 24 | 0x00821120 | RaycastAnySegment | 0x10 | matched unit |
| 10 | 28 | 0x008212F0 | RaycastAnyRay | 0x10 | library |
| 11 | 2C | 0x00822210 | RaycastActor | 0x14 | matched unit |
| 12 | 30 | 0x0082E980 | OverlapSphere | 0x14 | `bool(void* hits, const float*, float, unsigned, void* filter)` |
| 13 | 34 | 0x0082EC20 | OverlapCapsule | 0x18 | `bool(const float*, const float*, float, unsigned, void* hits, void* filter)`; CCCreature::UpdateControllerExtents passes &filter last |
| 14 | 38 | 0x0082F0D0 | OverlapBox | 0x1C | not decompiled; parameters unread |
| 15 | 3C | 0x0082F600 | SweepCapsule | 0x18 | not decompiled |
| 16 | 40 | 0x0082FA20 | SweepBox | 0x1C | not decompiled |
| 17 | 44 | 0x0082D0B0 | CreateMaterial | 4 | `unsigned(MaterialPrototype*)` |
| 18 | 48 | 0x0082D800 | ReleaseMaterial | 4 | `void(void* name)` |
| 19 | 4C | 0x00829B30 | ReleaseMaterialAndPrototype | 4 | `void(void* name)` |
| 20 | 50 | 0x0082D270 | ReleaseAllMaterials | 0 | |
| 21-23 | 54-5C | 0x0082D7B0/C0/D0 | Enable/DisableSimulation, IsSimulationEnabled | 0 | +0xAC |
| 24-25 | 60-64 | 0x00821030/40 | Pause, Resume | 0 | +0xAD |
| 26 | 68 | 0x008224F0 | SetTriggerReport | 4 | `void(int)` |
| 27-28 | 6C-70 | 0x00821000/10 | vfunction28 (+0x189 == 0), vfunction29(bool) | 0/4 | |
| 29 | 74 | 0x00821020 | SetMuteActorPoseErrors | 4 | +0x188 |
| 30-31 | 78-7C | 0x00821050/60 | Get/SetPromoteStaticToKinematic | 0/4 | +0x18A |
| 32 | 80 | 0x00826CD0 | GetContacts | 8 | `void(void* filter, void* out)` |
| 33 | 84 | 0x00826E60 | GetFilteredContacts | 4 | |
| 34 | 88 | 0x00822B10 | LoadEnvStatPhys | 4 | `void(Gff4::StructReader*)` |
| 35 | 8C | 0x0082A830 | SaveStaticPhysics | 0x10 | not decompiled |
| 36 | 90 | 0x0082B990 | LoadStaticPhysics | 8 | `bool(void*, bool)` |
| 37 | 94 | 0x0082D7E0 | IsStaticPhysicsLoaded | 0 | +0x18B |
| 38 | 98 | 0x0082D7F0 | Step | 0 | |

Fields declared: mutex +4 (Multithreading::Mutex, 0x20), nxScene +0x24, controllerManager +0x28, world +0x2C,
simulationEnabled +0xAC, paused +0xAD, resultsPending +0xD0 (FetchResults), the four flags +0x188..+0x18B. The
containers between (a WStringMap +0x30, a hash_map, vectors, a std::set +0xD4, the filter stacks) are padding with
comments: the scene's own units still carry fake std containers, and declaring the real ones belongs with moving them.
A list or hit-vector parameter is `void*` in the interface for the same reason.

## What moved

- include/Physics/IPhysicsScene.h: typed (was argumentless placeholders behind `DAO_PHYSICS_TYPED_CREATE_MATERIAL`).
- include/Physics/PhysicsScene.h: the real class on IPhysicsScene (was 38 `vfNN` placeholders, no Step, no base).
- ISceneInstance.h, PhysicsObject.h, PhysicsCloth.h, PhysicsSpriteParticle.h: they only hold a pointer, so they now
  forward-declare the scene; the 11 units that call scene members include Physics/PhysicsScene.h (after their PhysX
  headers: Mutex.h brings windows.h). `vf78()`/`vf94()`/`vf60()`/`vf64()` calls now use the slot names.
- PhysicsControllerCapsule.h: its PhysicsScene view is gone (real header; PushFilter is
  `(bool, const NxGroupsMask&, const NxGroupsMask&)`, ret 0xC).
- PhysicsControllerBox.h: its "PhysicsScene" view was really the PhysX controller (slot 12 = NxController::getUserData,
  whose user data's first word receives the box). The constructor is `(PhysicsScene* scene, NxController* controller)`
  (CreateController passes `this` and the new controller); the MutexHolder and ControllerData views of the scene are gone.
- The four units with PhysicsScene renames: UpdateControllerExtents (calls OverlapCapsule by name now),
  CreateController (defined on the real class), GetFilteredContacts and ~PhysicsScene (renames around PhysicsObject.h).
- FetchResults and PhysicsActor::CreateShapeDesc: on the real mutex/flags; FetchResults keeps its set view at +0xD4.

## Kept

- SpeedTreeInstance.h: its global `::PhysicsScene` is not the scene. By its slots (0 deleting destructor, 3 create
  actor with a RigidBodyPrototype, 5 release actor) and its source (`AttachToPhysicsScene` stores the result of
  scene slot 1 CreatePhysicsObject), +0xE0 is a Physics::PhysicsObject. Moving it needs PhysicsObject.h without its
  own RigidBodyPrototype/PhysicsActor copies (SpeedTreeInstance.cpp includes the real RigidBodyPrototype.h).
- The scene's own ~90 units (0x00819900..0x0082FA20) keep their private PhysicsScene layouts with fake std containers;
  they are one original source file and move together with the real containers.
