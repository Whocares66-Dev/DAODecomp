#pragma once

namespace Physics
{
struct TriggerEventObjImp;
class IPhysicsTriggerReport
{
  public:
    virtual ~IPhysicsTriggerReport()
    {
    }
    virtual void OnTrigger(TriggerEventObjImp *a, unsigned int flags, TriggerEventObjImp *b, unsigned int c, unsigned int d) = 0;
    IPhysicsTriggerReport *DeletingDestructor(unsigned char flags);
};
} // namespace Physics
