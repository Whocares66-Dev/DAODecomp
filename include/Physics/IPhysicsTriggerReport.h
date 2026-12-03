#pragma once

struct TriggerObj;

namespace Physics
{
class IPhysicsTriggerReport
{
  public:
    virtual ~IPhysicsTriggerReport()
    {
    }
    virtual void OnTrigger(TriggerObj *a, unsigned char flags, TriggerObj *b, unsigned char c, unsigned char d) = 0;
    IPhysicsTriggerReport *DeletingDestructor(unsigned char flags);
};
} // namespace Physics
