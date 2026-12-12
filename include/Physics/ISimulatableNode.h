#pragma once

namespace Math
{
class Matrix4x4f;
}
namespace Physics
{
class PhysicsActor;
class ISimulatable;
class ISimulatableNode
{
  public:
    virtual ~ISimulatableNode()
    {
    }
    virtual void GetWorldMatrix(Math::Matrix4x4f *outMatrix) = 0;
    virtual PhysicsActor *GetPhysicsActor() = 0;
    virtual ISimulatable *GetOwnerSimulatable() = 0;
    virtual void ClearPhysicsActor() = 0;
    virtual void MarkPhysicsMoved()
    {
    }
    virtual void Update()
    {
    }
};
} // namespace Physics
