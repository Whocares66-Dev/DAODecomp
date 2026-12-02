#include "GraphicsStructures/ConstructCrustObjectTask.h"
#include "Multithreading/Event.h"
#include "ECMemory/Pools.h"
#include "GraphicsStructures/GraphicsStructuresManager.h"
#include "Multithreading/Mutex.h"                // verified class header (tools/adopt.py)
#include "Multithreading/SynchSafeDeleteQueue.h" // verified class header (tools/adopt.py)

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
// src/Rendering/0x00572AD0_GraphicsStructures_ConstructCrustObjectTask_ConstructCrustObjectTask.cpp
// FUNCTION: 0x00572AD0
GraphicsStructures::ConstructCrustObjectTask::ConstructCrustObjectTask() : GraphicsStructures::ConstructTask()
{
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

// From
// src/Rendering/0x00572F50_GraphicsStructures_ConstructCrustObjectTask_Execute.cpp
// FUNCTION: 0x00572F50
int GraphicsStructures::ConstructCrustObjectTask::Execute(float timeout)
{
    ScopedPoolId pool(this->poolId);
    Multithreading::SynchSafeDeleteQueue *q0 = Multithreading::SynchSafeDeleteQueue::Get();
    q0->drainMutex.Lock(-1);
    GraphicsStructures::GraphicsStructuresManager *mgr = GraphicsStructures::GraphicsStructuresManager::Get();
    this->unk18 = mgr->CreateCrustObjectDirect(&this->first, &this->second, this->crustTarget, this->unk68,
                                               this->poolId, this->unk5C, this->unk60, this->groupsMask);
    Multithreading::SynchSafeDeleteQueue *q1 = Multithreading::SynchSafeDeleteQueue::Get();
    q1->drainMutex.Unlock();
    if (this->doneEvent != 0)
        this->doneEvent->Set();
    return 3;
}
