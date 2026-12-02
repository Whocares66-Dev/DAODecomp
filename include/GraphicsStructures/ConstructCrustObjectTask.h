#pragma once
#include "GraphicsStructures/ConstructTask.h"

#include "VC8StringOperations.h"

namespace Multithreading
{
class Event;
}

namespace ECBase
{
class ECString;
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
    std::wstring first;
    std::wstring second;
    Graphics::IBaseObject *crustTarget;
    int unk5C;
    int unk60;
    int groupsMask;
    int unk68;
    int poolId;
    ConstructCrustObjectTask();
    void SetParameters(Multithreading::Event *doneEvent, const ECBase::ECString &name,
                       const ECBase::ECString &effectName, Graphics::IBaseObject *target, int maxInt, int pool, int a4,
                       int a5, int groupsMask); // 0x005724A0
    virtual ~ConstructCrustObjectTask();
    virtual int Execute(float timeout);
};
} // namespace GraphicsStructures
