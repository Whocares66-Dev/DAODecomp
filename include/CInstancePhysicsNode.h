#pragma once
#include "Physics/ISimulatableNode.h"
#include "Math/Matrix4x4f.h"
#include <xmmintrin.h>

namespace Math
{
class VectorUA4f;
} // namespace Math
class NxActor;
namespace Physics
{
class PhysicsActor;
class ISimulatable;
} // namespace Physics

class CInstancePhysicsNode : public Physics::ISimulatableNode
{
  public:
    CInstancePhysicsNode(Physics::ISimulatable *owner, const Math::VectorUA4f &p, float *q);
    virtual void GetWorldMatrix(void *outMatrix);
    virtual Physics::PhysicsActor *GetPhysicsActor();
    virtual Physics::ISimulatable *GetOwnerSimulatable();
    virtual void ClearPhysicsActor();
    virtual void MarkPhysicsMoved();
    virtual void Update();
    Physics::PhysicsActor *unk4;
    int pad8[2];
    __m128 worldRows[4];
    Physics::ISimulatable *owner; // +0x50: the SpeedTreeInstance that made the node
};
