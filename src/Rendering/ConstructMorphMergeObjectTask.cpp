#include "GraphicsStructures/ConstructMorphMergeObjectTask.h"
#include "GraphicsStructures/GraphicsStructuresManager.h"
#include "Multithreading/Mutex.h"
#include "Multithreading/SynchSafeDeleteQueue.h"

template <> std::vector<ECBase::ECString>::~vector();
template <> inline ECBase::ECDynArray<ECBase::ECString>::~ECDynArray()
{
}

namespace ECMemory
{
void __cdecl PushPoolId(unsigned int id);
void __cdecl PopPoolId(unsigned int id) throw();
} // namespace ECMemory

class PoolScope
{
  public:
    unsigned int id;
    PoolScope(unsigned int i) : id(i)
    {
        ECMemory::PushPoolId(id);
    }
    ~PoolScope() throw()
    {
        ECMemory::PopPoolId(id);
    }
};

// From
// src/Rendering/0x00572DC0_GraphicsStructures_ConstructMorphMergeObjectTask_Execute.cpp
// FUNCTION: 0x00572DC0
int GraphicsStructures::ConstructMorphMergeObjectTask::Execute(float timeout)
{
    PoolScope scope(field5C);
    Multithreading::SynchSafeDeleteQueue *q = Multithreading::SynchSafeDeleteQueue::Get();
    q->drainMutex.Lock(-1);
    GraphicsStructuresManager *mgr = GraphicsStructuresManager::Get();
    unk18 = mgr->CreateMergeObjectDirect(field20, &field30, field58, field5C, field4C, field50, field54);
    static_cast<MorphObject *>(unk18)->Slot49(&field24, field2C);
    q = Multithreading::SynchSafeDeleteQueue::Get();
    q->drainMutex.Unlock();
    if (field1C != 0)
    {
        field1C->Set();
    }
    return 3;
}

// From
// src/Rendering/0x005794F0_GraphicsStructures_ConstructMorphMergeObjectTask_ConstructMorphMergeObjectTask.cpp
// FUNCTION: 0x005794F0
GraphicsStructures::ConstructMorphMergeObjectTask::ConstructMorphMergeObjectTask(
    Multithreading::Event *event, ECBase::ECDynArray<ECBase::ECString> *partNames,
    Multithreading::SynchSafePointer<MorphObject> morphHandle, unsigned char flag, const ECBase::ECString &name,
    int w58, int pool, int w4c, int w50, int w54)
    : ConstructTask(), field1C(event), field20(0), field24(morphHandle), field2C(flag), field30(name)
{
    field4C = w4c;
    field50 = w50;
    field54 = w54;
    field58 = w58;
    field5C = pool;
    field20 = new ECBase::ECDynArray<ECBase::ECString>(*partNames);
}

// From
// src/Rendering/0x005795F0_GraphicsStructures_ConstructMorphMergeObjectTask_ConstructMorphMergeObjectTask.cpp
// FUNCTION: 0x005795F0
GraphicsStructures::ConstructMorphMergeObjectTask::~ConstructMorphMergeObjectTask()
{
    std::vector<ECBase::ECString> *v = field20;
    if (v)
    {
        v->~vector();
        ::operator delete(v);
        field20 = 0;
    }
}
