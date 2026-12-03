// The original translation unit of the object 0x00572A60..0x00572C40 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "Multithreading/SynchSafeDeleteQueue.h"
#include "Multithreading/Event.h"
#include "GraphicsStructures/ConstructMergeObjectTask.h"
#include "GraphicsStructures/GraphicsStructuresManager.h"
#include "Multithreading/Mutex.h" // verified class header (tools/adopt.py)

void __cdecl PushPoolId(unsigned int id);

void __cdecl PopPoolId(unsigned int id) throw();

struct PoolIdScope
{
    unsigned int id;
    PoolIdScope(unsigned int i) : id(i)
    {
        PushPoolId(i);
    }
    ~PoolIdScope()
    {
        PopPoolId(id);
    }
};

#include "GraphicsStructures/ConstructCrustObjectTask.h"
#include "ECMemory/Pools.h"

class ScopedPoolId
{
  public:
    unsigned int id;
    ScopedPoolId(unsigned int value) : id(value)
    {
        ECMemory::PushPoolId(id);
    }
    ~ScopedPoolId() throw()
    {
        ECMemory::PopPoolId(id);
    }
};

// From
// src/Rendering/0x00572A60_GraphicsStructures_ConstructMergeObjectTask_ConstructMergeObjectTask.cpp
// FUNCTION: 0x00572A60
GraphicsStructures::ConstructMergeObjectTask::ConstructMergeObjectTask() : GraphicsStructures::ConstructTask()
{
    mergePartNames = 0;
}

// From
// src/Rendering/0x00572AD0_GraphicsStructures_ConstructCrustObjectTask_ConstructCrustObjectTask.cpp
// FUNCTION: 0x00572AD0
GraphicsStructures::ConstructCrustObjectTask::ConstructCrustObjectTask() : GraphicsStructures::ConstructTask()
{
}

// FUNCTION: 0x005724A0
void GraphicsStructures::ConstructCrustObjectTask::SetParameters(Multithreading::Event *event,
                                                                 const ECBase::ECString &name,
                                                                 const ECBase::ECString &effectName,
                                                                 Graphics::IBaseObject *target, int maxInt, int pool,
                                                                 int a4, int a5, int mask)
{
    doneEvent = event;
    first = name;
    second = effectName;
    crustTarget = target;
    maxLimit = maxInt;
    poolId = pool;
    paramA = a4;
    paramB = a5;
    groupsMask = mask;
}

// The original destructor omits the vftable store; keep constructor emission
// above.

namespace GraphicsStructures
{
class __declspec(novtable) ConstructCrustObjectTask;

}

// From
// src/Rendering/0x00572B40_GraphicsStructures_ConstructCrustObjectTask_ConstructCrustObjectTask.cpp
// FUNCTION: 0x00572B40
GraphicsStructures::ConstructCrustObjectTask::~ConstructCrustObjectTask()
{
}
