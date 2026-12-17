#pragma once

#include "ECBase/ECDynArray.h"
#include "Physics/IPhysicsObject.h"
#include "Physics/RigidBodyPrototype.h"
#include "Physics/PhysicsActor.h"

namespace GraphicsStructures
{
class ClothDescription;
}

namespace Physics
{
struct MeshFootprint;
class PhysicsCloth;
class ISimulatable;

class PhysicsObject : public Physics::IPhysicsObject
{
  public:
    virtual ~PhysicsObject(); // slot 0, 0x0082B970
    virtual void GetMemoryFootprint(int *bytes,
                                    int *other); // override slot 1, matched, 0x00839220
    virtual void SetOwner(ISimulatable *owner);  // slot 2, a folded setter of +0x28
                                                 // (Stub::SetDword_0x28 0x0054F750); name INFERRED
    virtual Physics::PhysicsActor *CreateActor(Physics::RigidBodyPrototype *desc, const ECBase::ECString &name,
                                               bool flag); // new slot 3, matched, 0x00839DA0
    virtual Physics::PhysicsActor *FindActorByLooseName(
        const ECBase::ECString &name);              // new slot 4, matched, 0x008398F0
    virtual void ReleaseActor(PhysicsActor *actor); // new slot 5, matched, 0x00839BD0
    virtual void RemoveActor(PhysicsActor *actor);  // new slot 6, matched, 0x00839C00
    virtual Physics::PhysicsCloth *CreateCloth(GraphicsStructures::ClothDescription *desc,
                                               const ECBase::ECString *nodeName,
                                               Physics::MeshFootprint *meshData); // new slot 7, matched, 0x00839F10
    virtual void ReleaseCloth(PhysicsCloth *cloth);                               // new slot 8, matched, 0x00839C20
    virtual int HasActorsOrCloths();                                              // new slot 9, matched, 0x00838FF0
    virtual void CreateJoints();                                                  // new slot 10, matched, 0x00839020
    virtual void CreateLinkedObjects();                                           // new slot 11, matched, 0x00839560
    virtual void AttachCloths();                                                  // new slot 12, matched, 0x00839600
    virtual int GetColumnCount();                                                 // new slot 13, matched, 0x004ECF70
    virtual void SetUnk2C(int value);     // slot 14, a folded setter of +0x2C (Stub::SetDword_0x2c
                                          // 0x005552B0); name INFERRED
    virtual void SetPosition(float *pos); // new slot 15, matched, 0x008393B0
    virtual void SetOrientation(const Quaternion *q,
                                Quaternion *other);                                  // new slot 16, matched, 0x00839470
    virtual void SetKinematic();                                                     // new slot 17, matched, 0x008396A0
    virtual void SetDynamic();                                                       // new slot 18, matched, 0x00839740
    virtual void AddGroupsMaskBits(unsigned int bits);                               // new slot 19, matched, 0x008397F0
    virtual int GetGroupsMask();                                                     // new slot 20, matched, 0x00839080
    virtual unsigned int GetCombinedGroupsMask();                                    // new slot 21, matched, 0x008390E0
    virtual void SetGroupsMask(unsigned int mask);                                   // new slot 22, matched, 0x008398A0
    virtual void CreateTriggerShapes(float radius);                                  // new slot 23, matched, 0x00839140
    virtual unsigned int GetActorNames(ECBase::ECDynArray<ECBase::ECString> *names); // new slot 24, matched, 0x00839FC0
    virtual Physics::PhysicsActor *FindActorByName(const ECBase::ECString &name);    // new slot 25, matched, 0x008392B0
    virtual void DisableCollisionsBetweenActors();                                   // new slot 26, matched, 0x00839AE0
    virtual void SetRoomId(int roomId);                                              // new slot 27, matched, 0x00839340
    virtual PhysicsActor *FindActorBySimulatableNodeName(
        const ECBase::ECString *name); // new slot 28, matched, 0x0082B950
    PhysicsObject(PhysicsScene *scene, ISimulatable *owner);
    ShapeRef FindShapeByName(ECBase::ECString *name);
    ECBase::ECDynArray<PhysicsActor *> actors;
    ECBase::ECDynArray<PhysicsCloth *> cloths;
    ISimulatable *owner;
    // +0x2C: 0 from the constructor 0x0082B8D0; Object::CreateNodePhysicsActors 0x0054D730
    // sets 1 around the node actors' creation, Object::AttachToPhysicsScene 0x0054E880 sets 2
    // once joints, linked objects and cloths are attached; BindEmittersToPhysics 0x0054DD80
    // waits while it is 1
    int buildState;
};
} // namespace Physics
