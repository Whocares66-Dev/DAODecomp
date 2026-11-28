#include "GraphicsStructures/ConstructLightmapForExistingModelTask.h"
#include "Multithreading/Mutex.h"                // verified class header (tools/adopt.py)
#include "Multithreading/SynchSafeDeleteQueue.h" // verified class header (tools/adopt.py)

namespace Multithreading
{
}

namespace Multithreading
{
}

namespace Multithreading
{
class Event
{
  public:
    bool Set();
};
} // namespace Multithreading

namespace ECMemory
{
void PushPoolId(unsigned int id);
}

namespace ECMemory
{
void PopPoolId(unsigned int id) throw();
}

namespace GraphicsStructures
{
class GraphicsStructuresManager
{
  public:
    static void *Get();
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Method14(void *a, void *b, int c, int d);
};
} // namespace GraphicsStructures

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
    PoolIdScope scope(*(unsigned int *)((char *)this + 0xB0));
    Multithreading::SynchSafeDeleteQueue *q = Multithreading::SynchSafeDeleteQueue::Get();
    ((Multithreading::Mutex *)((char *)q + 0x10))->Lock(-1);
    void *mgr = GraphicsStructures::GraphicsStructuresManager::Get();
    ((GraphicsStructures::GraphicsStructuresManager *)mgr)
        ->Method14(*(void **)((char *)this + 0x18), (char *)this + 0x20, *(int *)((char *)this + 0xAC),
                   *(int *)((char *)this + 0xB0));
    q = Multithreading::SynchSafeDeleteQueue::Get();
    ((Multithreading::Mutex *)((char *)q + 0x10))->Unlock();
    void *ev = *(void **)((char *)this + 0x1C);
    if (ev != 0)
    {
        ((Multithreading::Event *)ev)->Set();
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
