#pragma once
#ifndef WIN32
#define WIN32
#endif
#pragma include_alias(                                                                                                 \
    "NxMat34.h",                                                                                                       \
    "C:/toolchains/physx281/PFiles/NVIDIA Corporation/NVIDIA PhysX SDK/v2.8.1/SDKs/Foundation/include/NxMat34.h")
#pragma include_alias(                                                                                                 \
    "NxConvexForceFieldShapeDesc.h",                                                                                   \
    "C:/toolchains/physx281/PFiles/NVIDIA Corporation/NVIDIA PhysX SDK/v2.8.1/SDKs/Physics/include/NxConvexForceFieldShapeDesc.h")
#pragma push_macro("min")
#pragma push_macro("max")
#undef min
#undef max
#include <NxScene.h>
#include <NxActor.h>
#pragma pop_macro("max")
#pragma pop_macro("min")
#include <vector>
#include <string>
#include "ECBase/ECDynArray.h"
namespace Physics
{
class PhysicsActor;
class PhysicsCloth;
class ShapePrototype;
} // namespace Physics
class Quaternion; // Quaternion.h (pointers only here)
namespace ECBase
{
class ECString;
} // namespace ECBase
#include "Graphics/IMemoryFootprint.h"
#include "Physics/IPhysicsObject.h"
#include "Physics/RigidBodyPrototype.h"
#include "Physics/PhysicsActor.h"

namespace Physics
{
class PhysicsScene;
}
namespace Physics
{
class PhysicsObject;
class ISimulatable;
struct ShapeRef;
class ClothDesc
{
  public:
    char pad0[0x68];
    int meshRef;
};
} // namespace Physics
namespace Physics
{
class PhysicsObject : public Physics::IPhysicsObject
{
  public:
    virtual ~PhysicsObject(); // slot 0, 0x0082B970
    virtual void GetMemoryFootprint(int *bytes,
                                    int *other); // override slot 1, matched, 0x00839220
    virtual void SetOwner(void *owner);          // slot 2, a folded setter of +0x28
                                                 // (Stub::SetDword_0x28 0x0054F750); name INFERRED
    virtual Physics::PhysicsActor *CreateActor(Physics::RigidBodyPrototype *desc, const ECBase::ECString &name,
                                               bool flag); // new slot 3, matched, 0x00839DA0
    virtual Physics::PhysicsActor *FindActorByLooseName(
        const ECBase::ECString &name);      // new slot 4, matched, 0x008398F0
    virtual void ReleaseActor(void *actor); // new slot 5, matched, 0x00839BD0
    virtual void RemoveActor(void *actor);  // new slot 6, matched, 0x00839C00
    virtual Physics::PhysicsCloth *CreateCloth(ClothDesc *desc, Physics::PhysicsCloth *arg2,
                                               void *meshData); // new slot 7, matched, 0x00839F10
    virtual void ReleaseCloth(PhysicsCloth *cloth);             // new slot 8, matched, 0x00839C20
    virtual int HasActorsOrCloths();                            // new slot 9, matched, 0x00838FF0
    virtual void CreateJoints();                                // new slot 10, matched, 0x00839020
    virtual void CreateLinkedObjects();                         // new slot 11, matched, 0x00839560
    virtual void AttachCloths();                                // new slot 12, matched, 0x00839600
    virtual int GetColumnCount();                               // new slot 13, matched, 0x004ECF70
    virtual void SetUnk2C(int value);     // slot 14, a folded setter of +0x2C (Stub::SetDword_0x2c
                                          // 0x005552B0); name INFERRED
    virtual void SetPosition(float *pos); // new slot 15, matched, 0x008393B0
    virtual void SetOrientation(Quaternion *q,
                                Quaternion *other);                                  // new slot 16, matched, 0x00839470
    virtual void SetKinematic();                                                     // new slot 17, matched, 0x008396A0
    virtual void SetDynamic();                                                       // new slot 18, matched, 0x00839740
    virtual void AddGroupsMaskBits(unsigned int bits);                               // new slot 19, matched, 0x008397F0
    virtual int GetGroupsMask();                                                     // new slot 20, matched, 0x00839080
    virtual unsigned int GetCombinedGroupsMask();                                    // new slot 21, matched, 0x008390E0
    virtual void SetGroupsMask(unsigned int mask);                                   // new slot 22, matched, 0x008398A0
    virtual void CreateTriggerShapes(float radius);                                  // new slot 23, matched, 0x00839140
    virtual unsigned int GetActorNames(ECBase::ECDynArray<ECBase::ECString> *names); // new slot 24, matched, 0x00839FC0
    virtual void *FindActorByName(const ECBase::ECString &name);                     // new slot 25, matched, 0x008392B0
    virtual void DisableCollisionsBetweenActors();                                   // new slot 26, matched, 0x00839AE0
    virtual void SetRoomId(int roomId);                                              // new slot 27, matched, 0x00839340
    virtual void *FindActorBySimulatableNodeName(void *arg);                         // new slot 28, matched, 0x0082B950
    PhysicsObject(PhysicsScene *scene, void *owner);
    ShapeRef FindShapeByName(void *name);
    ECBase::ECDynArray<PhysicsActor *> actors;
    ECBase::ECDynArray<PhysicsCloth *> cloths;
    ISimulatable *owner;
    int unk2C;
};
} // namespace Physics
