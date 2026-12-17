#pragma once
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "GraphicsStructures/ConstructTask.h"
namespace Multithreading
{
class Event;
}

namespace GraphicsStructures
{
class ConstructMergeObjectTask : public ConstructTask
{
  public:
    ConstructMergeObjectTask();
    ConstructMergeObjectTask(Multithreading::Event *event, const ECBase::ECDynArray<ECBase::ECString> &partNames,
                             const ECBase::ECString &nameArg, int limit, int pool, int objectId, int actorObjectId,
                             int groupsMask);
    virtual ~ConstructMergeObjectTask();
    virtual int Execute(float timeout);
    void Reset(Multithreading::Event *event, const ECBase::ECDynArray<ECBase::ECString> &partNames,
               const ECBase::ECString &name, int limit, int pool, int objectId, int actorObjectId, int groupsMask);

  private:
    Multithreading::Event *completionEvent;
    ECBase::ECDynArray<ECBase::ECString> *mergePartNames;
    ECBase::ECString name;
    int objectId, actorObjectId, groupsMask, limit, memoryPoolId; // +0x40..+0x50 (Reset 0x00577070; Execute
                                                                  // 0x00572E90 passes them to CreateMergeObjectDirect)
};
} // namespace GraphicsStructures
