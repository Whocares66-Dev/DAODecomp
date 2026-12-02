#include "GraphicsStructures/ConstructLightmapForExistingModelTask.h"
#include "Multithreading/Event.h"
#include "ECMemory/Pools.h"
#include "GraphicsStructures/GraphicsStructuresManager.h"
#include "Multithreading/Mutex.h"                // verified class header (tools/adopt.py)
#include "Multithreading/SynchSafeDeleteQueue.h" // verified class header (tools/adopt.py)

namespace GraphicsStructures
{
class PoolIdScope
{
  public:
    unsigned int id;
    PoolIdScope(unsigned int i) : id(i)
    {
        ECMemory::PushPoolId(i);
    }
    ~PoolIdScope()
    {
        ECMemory::PopPoolId(id);
    }
};
} // namespace GraphicsStructures

// From
// src/Rendering/0x00572D10_GraphicsStructures_ConstructLightmapForExistingModelTask_Execute.cpp
// FUNCTION: 0x00572D10
int GraphicsStructures::ConstructLightmapForExistingModelTask::Execute(float timeout)
{
    PoolIdScope scope(unkB0);
    Multithreading::SynchSafeDeleteQueue *q = Multithreading::SynchSafeDeleteQueue::Get();
    q->drainMutex.Lock(-1);
    GraphicsStructures::GraphicsStructuresManager *mgr = GraphicsStructures::GraphicsStructuresManager::Get();
    mgr->ApplyLightmapToExistingModel(unk18, &unk20, unkAC, unkB0);
    q = Multithreading::SynchSafeDeleteQueue::Get();
    q->drainMutex.Unlock();
    if (unk1C != 0)
    {
        ((Multithreading::Event *)unk1C)->Set();
    }
    return 3;
}

// From
// src/Rendering/0x00577550_GraphicsStructures_ConstructLightmapForExistingModelTask_ConstructLightmapForExi.cpp
// FUNCTION: 0x00577550
GraphicsStructures::ConstructLightmapForExistingModelTask::ConstructLightmapForExistingModelTask(void *existingObject,
                                                                                                 void *event,
                                                                                                 void *params, int word,
                                                                                                 int pool)
    : GraphicsStructures::ConstructObjectTask(existingObject, event, word, pool)
{
    this->params = params;
}
