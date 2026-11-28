#pragma once

namespace Physics
{
class IPhysicsTriggerReport
{
  public:
    virtual ~IPhysicsTriggerReport()
    {
    }
    virtual void OnTrigger() = 0;
    IPhysicsTriggerReport *DeletingDestructor(unsigned char flags);
};
} // namespace Physics
