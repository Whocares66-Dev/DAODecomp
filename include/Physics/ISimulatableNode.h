#pragma once

namespace Physics
{
class PhysicsActor;
class ISimulatableNode
{
  public:
    virtual ~ISimulatableNode()
    {
    }
    virtual void GetWorldMatrix(void *outMatrix) = 0;
    virtual PhysicsActor *GetPhysicsActor() = 0;
    virtual void *GetOwnerSimulatable() = 0;
    virtual void ClearPhysicsActor() = 0;
    virtual void MarkPhysicsMoved()
    {
    }
    virtual void Update()
    {
    }
};
} // namespace Physics
