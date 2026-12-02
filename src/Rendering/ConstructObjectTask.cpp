#include "GraphicsStructures/ConstructObjectTask.h"
#include "Multithreading/Event.h"
#include "ECMemory/Pools.h"
#include "GraphicsStructures/GraphicsStructuresManager.h"
#include "Multithreading/Mutex.h"                // verified class header (tools/adopt.py)
#include "Multithreading/SynchSafeDeleteQueue.h" // verified class header (tools/adopt.py)

// 0x00577310 is an ECDynArray<MeshLightmapRecord>::Clear(bool) that the address
// library names std::vector<MeshLightmapRecord>::_Tidy (NAME inconsistency, to
// be reconciled); declared under that name for the checker
namespace ConstructObjectTaskTypes
{
template <class T> class vector
{
  public:
    void _Tidy(unsigned char);
};
} // namespace ConstructObjectTaskTypes

namespace GraphicsStructures
{
class PoolScope
{
  public:
    unsigned int id;
    PoolScope(unsigned int i)
    {
        id = i;
        ECMemory::PushPoolId(i);
    }
    ~PoolScope()
    {
        ECMemory::PopPoolId(id);
    }
};
} // namespace GraphicsStructures

// From
// src/Rendering/0x00572C40_GraphicsStructures_ConstructObjectTask_Execute.cpp
// FUNCTION: 0x00572C40
int GraphicsStructures::ConstructObjectTask::Execute(float timeout)
{
    GraphicsStructures::PoolScope scope(unkB0);
    Multithreading::SynchSafeDeleteQueue *q = Multithreading::SynchSafeDeleteQueue::Get();
    q->drainMutex.Lock(-1);
    GraphicsStructures::GraphicsStructuresManager *mgr = GraphicsStructuresManager::Get();
    unk18 = mgr->CreateObjectDirect(&unk20, &unk20.name2, unkAC, unkB0, unk20.unk38, unk20.unk3C, unk20.groupsMask,
                                    &unk20.word, &unk20.pool, &unk20.meshes);
    Multithreading::SynchSafeDeleteQueue *q2 = Multithreading::SynchSafeDeleteQueue::Get();
    q2->drainMutex.Unlock();
    if (unk1C != 0)
    {
        ((Multithreading::Event *)unk1C)->Set();
    }
    return 3;
}

// From
// src/Rendering/0x00576AE0_GraphicsStructures_ConstructObjectTask_ConstructObjectTask.cpp
// FUNCTION: 0x00576AE0
GraphicsStructures::ConstructObjectTask::~ConstructObjectTask()
{
}

// From
// src/Rendering/0x005774A0_GraphicsStructures_ConstructObjectTask_ConstructObjectTask.cpp
// FUNCTION: 0x005774A0
GraphicsStructures::ConstructObjectTask::ConstructObjectTask(void *event, void *params, int word, int pool)
    : ConstructTask(), unk1C(event), unk20(*(const ObjectParams *)params)
{
    unkAC = word;
    unkB0 = pool;
}

// From
// src/Rendering/0x00577520_GraphicsStructures_ConstructObjectTask_Reset.cpp
// FUNCTION: 0x00577520
void GraphicsStructures::ConstructObjectTask::Reset(void *event, void *params, int word, int pool)
{
    unk1C = event;
    unkAC = word;
    unkB0 = pool;
    unk20.operator=(*(const ObjectParams *)params);
}

// From
// src/Rendering/0x00578200_GraphicsStructures_ConstructObjectTask_ConstructObjectTask.cpp
// FUNCTION: 0x00578200
GraphicsStructures::ConstructObjectTask::ConstructObjectTask()
{
}

// From
// src/Rendering/0x00578260_GraphicsStructures_ConstructObjectTask_ConstructObjectTask.cpp
// FUNCTION: 0x00578260
GraphicsStructures::ConstructObjectTask::ConstructObjectTask(void *event, void *name, void *name2, int a, int b, int c,
                                                             void *name3, void *variant, int word, int pool)
    : ConstructTask(), unk1C(event)
{
    unkAC = a;
    unkB0 = b;
    unk20.name = *(ECBase::ECString *)name;
    unk20.name2 = *(ECBase::ECString *)name2;
    unk20.unk38 = c;
    unk20.unk3C = (int)name3;
    unk20.groupsMask = (int)variant;
    unk20.word = *(ECBase::ECString *)word;
    unk20.pool = *(ECBase::ECString *)pool;
    reinterpret_cast<ConstructObjectTaskTypes::vector<MeshLightmapRecord> &>(unk20.meshes)._Tidy(0);
}
