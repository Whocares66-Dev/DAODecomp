#pragma once
#include "Physics/ISimulatableNode.h"
#include "Math/Matrix4x4f.h"

namespace Math
{
class VectorUA4f;
} // namespace Math

class CInstancePhysicsNode : public Physics::ISimulatableNode
{
  public:
    CInstancePhysicsNode(Physics::ISimulatable *owner, const Math::VectorUA4f &p, float *q);
    virtual void GetWorldMatrix(Math::Matrix4x4f *outMatrix);
    virtual Physics::PhysicsActor *GetPhysicsActor();
    virtual Physics::ISimulatable *GetOwnerSimulatable();
    virtual void ClearPhysicsActor();
    virtual void MarkPhysicsMoved();
    virtual void Update();
    Physics::PhysicsActor *physicsActor; // +0x04
    Math::Matrix4x4f worldMatrix;        // +0x10
    Physics::ISimulatable *owner;        // +0x50: the SpeedTreeInstance that made the node
};
