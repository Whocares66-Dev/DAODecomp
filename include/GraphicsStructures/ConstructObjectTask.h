#pragma once

#include "GraphicsStructures/ConstructTask.h"
#include "GraphicsStructures/ObjectParams.h"

namespace Multithreading
{
class Event;
}

namespace GraphicsStructures
{
class ConstructObjectTask : public ConstructTask
{
  public:
    virtual ~ConstructObjectTask();     // 0x00576AE0
    virtual int Execute(float timeout); // 0x00572C40

    ConstructObjectTask(Multithreading::Event *event, const ObjectParams *params, int limit, int pool); // 0x005774A0
    void Reset(Multithreading::Event *event, const ObjectParams *params, int limit, int pool);          // 0x00577520
    ConstructObjectTask();                                                                              // 0x00578200
    ConstructObjectTask(Multithreading::Event *event, const ECBase::ECString *name, const ECBase::ECString *objectName,
                        int limit, int pool, int objectId, int actorObjectId, int groupsMask,
                        const ECBase::ECString *replaceNode, const ECBase::ECString *variant); // 0x00578260

    Multithreading::Event *completionEvent; // +0x1C
    ObjectParams objectParams;              // +0x20
    int limit;                              // +0xAC
    int memoryPoolId;                       // +0xB0
};
} // namespace GraphicsStructures
