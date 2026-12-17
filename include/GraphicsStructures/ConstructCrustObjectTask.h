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
    int objectId;      // +0x5C (SetParameters 0x005724A0; Execute 0x00572F50 passes it to CreateCrustObjectDirect)
    int actorObjectId; // +0x60 (SetParameters 0x005724A0; Execute 0x00572F50 passes it to CreateCrustObjectDirect)
    int groupsMask;
    int maxLimit;
    int poolId;
    ConstructCrustObjectTask();
    void SetParameters(Multithreading::Event *doneEvent, const ECBase::ECString &name,
                       const ECBase::ECString &effectName, Graphics::IBaseObject *target, int maxInt, int pool,
                       int objectId, int actorObjectId, int groupsMask); // 0x005724A0
    virtual int Execute(float timeout);
};
} // namespace GraphicsStructures
