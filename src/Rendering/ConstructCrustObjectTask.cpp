#include "GraphicsStructures/ConstructCrustObjectTask.h"
#include "Multithreading/Mutex.h"                // verified class header (tools/adopt.py)
#include "Multithreading/SynchSafeDeleteQueue.h" // verified class header (tools/adopt.py)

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
void __cdecl PushPoolId(unsigned int id);
}

namespace ECMemory
{
void __cdecl PopPoolId(unsigned int id) throw();
}

namespace GraphicsStructures
{
class GraphicsStructuresManager
{
  public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual int Build(std::wstring *a, std::wstring *b, int a3, int a4, int a5, int a6, int a7, int a8);
    static GraphicsStructuresManager *__cdecl Get();
};
} // namespace GraphicsStructures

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
    ScopedPoolId pool(this->unk6C);
    Multithreading::SynchSafeDeleteQueue *q0 = Multithreading::SynchSafeDeleteQueue::Get();
    q0->drainMutex.Lock(-1);
    GraphicsStructures::GraphicsStructuresManager *mgr = GraphicsStructures::GraphicsStructuresManager::Get();
    this->unk18 = (void *)mgr->Build(&this->first, &this->second, this->unk58, this->unk68, this->unk6C, this->unk5C,
                                     this->unk60, this->unk64);
    Multithreading::SynchSafeDeleteQueue *q1 = Multithreading::SynchSafeDeleteQueue::Get();
    q1->drainMutex.Unlock();
    if (this->unk1C != 0)
        this->unk1C->Set();
    return 3;
}
