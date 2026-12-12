#pragma once
// Physics::UserDataEncoder: the NXU_userNotify PhysicsScene::LoadStaticPhysics
// 0x0082B990 hands NXU::instantiateCollection (on its stack: constructed with
// 6000 and the scene, destroyed by 0x00826740). vftable 0x00B27154, RTTI base
// NXU_userNotify (NxuStream2's interface, global namespace): slot 6
// NXU_notifyActor 0x0082A6F0 and slot 10 NXU_notifyTriangleMesh 0x0082A810 are
// its own, the other slots NXU's inline defaults. Fields from the constructor
// 0x0082A2B0 (ECDynArray count constructors <ActorUserRecord> 0x00827B70,
// <ShapeUserRecord> 0x00827BE0, <unsigned int> 0x0040D610) and NXU_notifyActor.
#ifndef WIN32
#define WIN32
#endif
#pragma include_alias(                                                                                                 \
    "NXU_helper.h",                                                                                                    \
    "C:/toolchains/physx281/PFiles/NVIDIA Corporation/NVIDIA PhysX SDK/v2.8.1/Tools/NxuStream2/NXU_helper.h")
#include "NXU_helper.h"
#include "ECBase/ECDynArray.h"
#include "Physics/ActorUserRecord.h"
#include "Physics/ShapeUserRecord.h"

// The record arrays use the one-argument vector::resize (0x00826B30 and 0x00826BC0).
template <> inline __declspec(noinline) ECBase::ECDynArray<Physics::ActorUserRecord>::ECDynArray(unsigned int count)
{
    if (count > 0)
    {
        this->resize(count);
    }
}

template <> inline __declspec(noinline) ECBase::ECDynArray<Physics::ShapeUserRecord>::ECDynArray(unsigned int count)
{
    if (count > 0)
    {
        this->resize(count);
    }
}

namespace Physics
{
class PhysicsScene;
class UserDataEncoder : public NXU_userNotify
{
  public:
    UserDataEncoder(int count, PhysicsScene *scene); // 0x0082A2B0, ret 8
    virtual ~UserDataEncoder();                      // 0x00826740 (scalar deleting 0x00827030)
    // slot 6: copies the properties ("actor id,shape id,..."), records the actor
    // in the scene and points its and its shapes' userData at the scene's next
    // actor / shape user record when the id is not -1
    virtual void NXU_notifyActor(NxActor *actor, const char *userProperties);
    virtual void NXU_notifyTriangleMesh(NxTriangleMesh *mesh,
                                        const char *userProperties); // slot 10
    const char *EncodeUserProperties(NxActor *actor);                // 0x0082A370, ret 4

    unsigned int actorRecordCount;                      // +0x04: the scene's actor user records handed out
    unsigned int shapeRecordCount;                      // +0x08: the scene's shape user records handed out
    ECBase::ECDynArray<ActorUserRecord> actorRecords;   // +0x0C: resized to the constructor's count
    ECBase::ECDynArray<ShapeUserRecord> shapeRecords;   // +0x1C: resized to twice the count
    ECBase::ECDynArray<const char *> encodedProperties; // +0x2C: reserved for twice the count
    char *properties;                                   // +0x3C: NXU_notifyActor's copy of the properties (operator
                                                        // new, grown to fit)
    int propertiesCapacity;                             // +0x40
    PhysicsScene *scene;                                // +0x44: NXU_notifyActor does nothing without it
};
} // namespace Physics