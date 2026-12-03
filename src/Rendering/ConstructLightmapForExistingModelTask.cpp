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
