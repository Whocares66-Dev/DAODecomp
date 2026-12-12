#pragma once

class CCObject;
class NxActor;
class NxShape;

namespace Physics
{
class IPhysicsActor;

CCObject *__cdecl GetControllerUser(NxActor *actor);                   // 0x0081C490
IPhysicsActor *__cdecl GetActorOwner(NxActor *actor);                  // 0x0081C4C0
unsigned int __cdecl GetActorObjectId(NxActor *actor);                 // 0x0081C970
int __cdecl GetActorRoomId(NxActor *actor);                            // 0x0081C560
int __cdecl GetActorSoundMaterial(NxActor *actor);                     // 0x0081C4F0
void __cdecl SetActorOwner(NxActor *actor, IPhysicsActor *owner);      // 0x0081C620
void __cdecl SetActorObjectId(NxActor *actor, int objectId);           // 0x0081C5C0
void __cdecl SetActorRoomId(NxActor *actor, int roomId);               // 0x0081C6E0
void __cdecl SetActorSoundMaterial(NxActor *actor, int soundMaterial); // 0x0081C680
void __cdecl DestroyActorUserRecord(NxActor *actor);                   // 0x0081C8E0

IPhysicsActor *__cdecl GetShapeOwner(NxShape *shape);                        // 0x0081C7B0
float __cdecl GetShapeVolume(NxShape *shape);                                // 0x0081C770
unsigned char __cdecl GetShapeAllowEmitterSpawn(NxShape *shape);             // 0x0081C790
void __cdecl SetShapeOwner(NxShape *shape, IPhysicsActor *owner);            // 0x0081C880
void __cdecl SetShapeVolume(NxShape *shape, float volume);                   // 0x0081C7D0
void __cdecl SetShapeAllowEmitterSpawn(NxShape *shape, unsigned char allow); // 0x0081C830
void __cdecl DestroyShapeUserRecord(NxShape *shape);                         // 0x0081C940
} // namespace Physics
