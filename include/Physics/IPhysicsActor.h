#pragma once
#include "Graphics/IMemoryFootprint.h"
#include "ECBase/ECDynArray.h"
#include <vector>

class NxActor;
struct Vector3f;
namespace Math
{
class Matrix4x4f;
}

namespace Physics
{
class ISimulatable;
class ISimulatableNode;
class IPhysicsJoint;

// No vftable of its own in the exe (RTTI: PhysicsActor : IPhysicsActor :
// Graphics::IMemoryFootprint, and PhysicsParticleActor the same). Slots 2-31
// are the ones both implementations share, in the exe's order; slot 32 on
// differs between them and stays on the classes.
class IPhysicsActor : public Graphics::IMemoryFootprint
{
  public:
    virtual Math::Matrix4x4f GetGlobalPose() = 0;                                                        // 2
    virtual void SetGlobalPose(const float *pose) = 0;                                                   // 3
    virtual void AddForceAtPos(const float *force, const float *pos, int mode) = 0;                      // 4
    virtual void AddForceAtLocalPos(const float *force, const float *pos, int mode) = 0;                 // 5
    virtual void AddLocalForceAtPos(const float *force, const float *pos, int mode) = 0;                 // 6
    virtual void AddLocalForceAtLocalPos(const float *force, const float *pos, int mode) = 0;            // 7
    virtual void AddForce(const float *force, int mode) = 0;                                             // 8
    virtual void AddLocalForce(const float *force, int mode) = 0;                                        // 9
    virtual void AddTorque(const float *torque, int mode) = 0;                                           // 10
    virtual void AddLocalTorque(const float *torque, int mode) = 0;                                      // 11
    virtual void SetKinematic(bool on) = 0;                                                              // 12
    virtual int GetMode() = 0;                                                                           // 13
    virtual bool IsDynamic() = 0;                                                                        // 14
    virtual bool IsKinematic() = 0;                                                                      // 15
    virtual bool IsStatic() = 0;                                                                         // 16
    virtual bool Slot17() = 0;                                                                           // 17
    virtual ISimulatable *GetOwnerSimulatable() = 0;                                                     // 18
    virtual void SetSimulatableNode(ISimulatableNode *value) = 0;                                        // 19
    virtual ISimulatableNode *GetSimulatableNode() = 0;                                                  // 20
    virtual void GetJointsWithActor(IPhysicsActor *actor, ECBase::ECDynArray<IPhysicsJoint *> &out) = 0; // 21
    virtual void SetGroupsMaskBits(unsigned int mask, bool on) = 0;                                      // 22
    virtual bool HasGroupsMaskBits(unsigned int mask) = 0;                                               // 23
    virtual void SetGroupsMask(unsigned int mask) = 0;                                                   // 24
    virtual unsigned int GetGroupsMask() = 0;                                                            // 25
    virtual int GetActorGroup() = 0;                                                                     // 26
    virtual Vector3f *GetRandomPointInside(Vector3f *out) = 0;                                           // 27
    virtual NxActor *GetNxActor(unsigned int index) = 0;                                                 // 28
    virtual void ReleaseOwner() = 0;                                                                     // 29
    virtual void RemoveFromScene() = 0;                                                                  // 30
    virtual void SetRoomId(int roomId) = 0;                                                              // 31
};
} // namespace Physics
