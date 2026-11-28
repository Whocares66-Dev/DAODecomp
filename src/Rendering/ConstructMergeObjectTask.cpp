#include "Multithreading/SynchSafeDeleteQueue.h"
#include "Multithreading/Event.h"
#include "GraphicsStructures/ConstructMergeObjectTask.h"
#include "GraphicsStructures/GraphicsStructuresManager.h"
#include "Multithreading/Mutex.h" // verified class header (tools/adopt.py)

template <> std::vector<ECBase::ECString>::~vector();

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

// From
// src/Rendering/0x00572A60_GraphicsStructures_ConstructMergeObjectTask_ConstructMergeObjectTask.cpp
// FUNCTION: 0x00572A60
GraphicsStructures::ConstructMergeObjectTask::ConstructMergeObjectTask() : GraphicsStructures::ConstructTask()
{
    mergePartNames = 0;
}

// From
// src/Rendering/0x00572E90_GraphicsStructures_ConstructMergeObjectTask_Execute.cpp
// FUNCTION: 0x00572E90
int GraphicsStructures::ConstructMergeObjectTask::Execute(float timeout)
{
    PoolIdScope scope(memoryPoolId);
    Multithreading::SynchSafeDeleteQueue *q = Multithreading::SynchSafeDeleteQueue::Get();
    q->drainMutex.Lock(-1);
    GraphicsStructures::GraphicsStructuresManager *mgr = GraphicsStructures::GraphicsStructuresManager::Get();
    unk18 = mgr->CreateMergeObjectDirect(mergePartNames, &name, unk4C, memoryPoolId, unk40, unk44, groupsMask);
    q = Multithreading::SynchSafeDeleteQueue::Get();
    q->drainMutex.Unlock();
    if (completionEvent != 0)
    {
        completionEvent->Set();
    }
    return 3;
}

// From
// src/Rendering/0x00576B60_GraphicsStructures_ConstructMergeObjectTask_ConstructMergeObjectTask.cpp
// FUNCTION: 0x00576B60
GraphicsStructures::ConstructMergeObjectTask::~ConstructMergeObjectTask()
{
    if (mergePartNames != 0)
    {
        delete static_cast<std::vector<ECBase::ECString> *>(mergePartNames);
        mergePartNames = 0;
    }
}

// From
// src/Rendering/0x00576FA0_GraphicsStructures_ConstructMergeObjectTask_ConstructMergeObjectTask.cpp
// FUNCTION: 0x00576FA0
GraphicsStructures::ConstructMergeObjectTask::ConstructMergeObjectTask(
    void *event, const ECBase::ECDynArray<ECBase::ECString> &partNames, const ECBase::ECString &nameArg, int limit,
    int pool, int w0, int w1, int w2)
    : GraphicsStructures::ConstructTask(), completionEvent(static_cast<Multithreading::Event *>(event)),
      mergePartNames(0), name(nameArg)
{
    unk40 = w0;
    unk44 = w1;
    groupsMask = w2;
    unk4C = limit;
    memoryPoolId = pool;
    mergePartNames = new ECBase::ECDynArray<ECBase::ECString>(partNames);
}

// From
// src/Rendering/0x00577070_GraphicsStructures_ConstructMergeObjectTask_Reset.cpp
// FUNCTION: 0x00577070
void GraphicsStructures::ConstructMergeObjectTask::Reset(void *event,
                                                         const ECBase::ECDynArray<ECBase::ECString> &partNames,
                                                         const ECBase::ECString &nameArg, int limit, int pool, int w0,
                                                         int w1, int w2)
{
    completionEvent = static_cast<Multithreading::Event *>(event);
    if (mergePartNames != 0)
    {
        delete static_cast<std::vector<ECBase::ECString> *>(mergePartNames);
        mergePartNames = 0;
    }
    mergePartNames = new ECBase::ECDynArray<ECBase::ECString>(partNames);
    name = nameArg;
    unk4C = limit;
    memoryPoolId = pool;
    unk40 = w0;
    unk44 = w1;
    groupsMask = w2;
}
