#pragma once
#include "Physics/ISimulatableNode.h"
#include "Math/Matrix4x4f.h"
#include <xmmintrin.h>

namespace Math
{
struct Vector3f
{
    float x, y, z;
};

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
    CInstancePhysicsNode(Physics::ISimulatable *owner, const Math::Vector3f &p, const float *q);
    virtual void GetWorldMatrix(float *outMatrix);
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

// Preserve legacy callers while using the canonical float-pointer declaration.
#define FromQuaternionTranslation(out, q, t)                                                                           \
    FromQuaternionTranslation(reinterpret_cast<float *>(out), const_cast<float *>(reinterpret_cast<const float *>(q)), \
                              reinterpret_cast<float *>(t))
