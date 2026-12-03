#pragma once
#include "GraphicsStructures/ConstructTask.h"

#include "ECBase/ECString.h"

namespace Multithreading
{
class Event;
}

namespace Graphics
{
class IBaseObject;
}

namespace GraphicsStructures
{
class ConstructCrustObjectTask : public ConstructTask
{
  public:
    Multithreading::Event *doneEvent;
    ECBase::ECString first;
    ECBase::ECString second;
    Graphics::IBaseObject *crustTarget;
    int paramA;
    int paramB;
    int groupsMask;
    int maxLimit;
    int poolId;
    ConstructCrustObjectTask();
    void SetParameters(Multithreading::Event *doneEvent, const ECBase::ECString &name,
                       const ECBase::ECString &effectName, Graphics::IBaseObject *target, int maxInt, int pool, int a4,
                       int a5, int groupsMask); // 0x005724A0
    virtual ~ConstructCrustObjectTask();
    virtual int Execute(float timeout);
};
} // namespace GraphicsStructures
