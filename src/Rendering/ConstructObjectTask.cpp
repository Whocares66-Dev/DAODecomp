#include "../../include/GraphicsStructures/ConstructObjectTask.h"
#undef vector
// Keep the task header's legacy container names for its out-of-line calls.
#define vector MsvcVector
#define wstring MsvcWideString
#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
#include "Multithreading/SynchSafeDeleteQueue.h"  // verified class header (tools/adopt.py)
#undef wstring
#undef vector

namespace Multithreading {
class Event {
public:
    bool Set();
};
}

namespace ECMemory {
void __cdecl PushPoolId(unsigned int id);
}

namespace ECMemory {
void __cdecl PopPoolId(unsigned int id) throw();
}

namespace GraphicsStructures {
class GraphicsStructuresManager {
public:
    static GraphicsStructuresManager* Get();
    virtual ~GraphicsStructuresManager();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual int vf10(void* a0, void* a1, int a2, int a3, int a4, int a5, int a6, void* a7, void* a8, void* a9);
};
}

namespace GraphicsStructures {
class PoolScope {
public:
    unsigned int id;
    PoolScope(unsigned int i) { id = i; ECMemory::PushPoolId(i); }
    ~PoolScope() { ECMemory::PopPoolId(id); }
};
}

// From src/Rendering/0x00572C40_GraphicsStructures_ConstructObjectTask_Execute.cpp
// FUNCTION: 0x00572C40
int GraphicsStructures::ConstructObjectTask::Execute(float timeout)
{
    GraphicsStructures::PoolScope scope(unkB0);
    Multithreading::SynchSafeDeleteQueue* q = Multithreading::SynchSafeDeleteQueue::Get();
    q->drainMutex.Lock(-1);
    GraphicsStructures::GraphicsStructuresManager* mgr = GraphicsStructuresManager::Get();
    char* self = (char*)this;
    unk18 = mgr->vf10(&unk20, self + 0x3C, *(int*)(self + 0xAC), unkB0,
                      *(int*)(self + 0x58), *(int*)(self + 0x5C), *(int*)(self + 0x60),
                      self + 0x64, self + 0x80, self + 0x9C);
    Multithreading::SynchSafeDeleteQueue* q2 = Multithreading::SynchSafeDeleteQueue::Get();
    q2->drainMutex.Unlock();
    if (unk1C != 0) {
        ((Multithreading::Event*)unk1C)->Set();
    }
    return 3;
}

// From src/Rendering/0x00576AE0_GraphicsStructures_ConstructObjectTask_ConstructObjectTask.cpp
// FUNCTION: 0x00576AE0
GraphicsStructures::ConstructObjectTask::~ConstructObjectTask()
{
}

// From src/Rendering/0x005774A0_GraphicsStructures_ConstructObjectTask_ConstructObjectTask.cpp
// FUNCTION: 0x005774A0
GraphicsStructures::ConstructObjectTask::ConstructObjectTask(void* event, void* params, int word, int pool)
    : ConstructTask(), unk1C(event), unk20(*(const ObjectParams*)params)
{
    unkAC = word;
    unkB0 = pool;
}

// From src/Rendering/0x00577520_GraphicsStructures_ConstructObjectTask_Reset.cpp
// FUNCTION: 0x00577520
void GraphicsStructures::ConstructObjectTask::Reset(void* event, void* params, int word, int pool)
{
    unk1C = event;
    unkAC = word;
    unkB0 = pool;
    unk20.operator=(params);
}

// From src/Rendering/0x00578200_GraphicsStructures_ConstructObjectTask_ConstructObjectTask.cpp
// FUNCTION: 0x00578200
GraphicsStructures::ConstructObjectTask::ConstructObjectTask()
{
}

// From src/Rendering/0x00578260_GraphicsStructures_ConstructObjectTask_ConstructObjectTask.cpp
// FUNCTION: 0x00578260
GraphicsStructures::ConstructObjectTask::ConstructObjectTask(void* event, void* name, void* name2, int a, int b, int c, void* name3, void* variant, int word, int pool)
    : ConstructTask(), unk1C(event)
{
    unkAC = a;
    unkB0 = b;
    unk20.name = *(ConstructObjectTaskTypes::wstring*)name;
    unk20.name2 = *(ConstructObjectTaskTypes::wstring*)name2;
    unk20.unk38 = c;
    unk20.name3 = name3;
    unk20.variant = variant;
    unk20.word = *(ConstructObjectTaskTypes::wstring*)word;
    unk20.pool = *(ConstructObjectTaskTypes::wstring*)pool;
    unk20.meshes._Tidy(0);
}

