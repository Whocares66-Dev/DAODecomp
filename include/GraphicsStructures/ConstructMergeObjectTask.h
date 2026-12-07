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
                             const ECBase::ECString &nameArg, int limit, int pool, int w0, int w1, int w2);
    virtual ~ConstructMergeObjectTask();
    virtual int Execute(float timeout);
    void Reset(Multithreading::Event *event, const ECBase::ECDynArray<ECBase::ECString> &partNames, const ECBase::ECString &name,
               int limit, int pool, int w0, int w1, int w2);

  private:
    Multithreading::Event *completionEvent;
    ECBase::ECDynArray<ECBase::ECString> *mergePartNames;
    ECBase::ECString name;
    int unk40, unk44, groupsMask, unk4C, memoryPoolId;
};
} // namespace GraphicsStructures
