// Keep the consolidated header's string declaration alongside the STL vector.
#define wstring MsvcWideString
#include <string>
#undef wstring
#define vector MorphTaskLegacyVector
#include "../../include/GraphicsStructures/ConstructMorphMergeObjectTask.h"
#undef vector
#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
#include "Multithreading/SynchSafeDeleteQueue.h"  // verified class header (tools/adopt.py)



extern template class std::vector<std::wstring>;

namespace ECMemory {
void __cdecl PushPoolId(unsigned int id);
}

namespace ECMemory {
void __cdecl PopPoolId(unsigned int id) throw();
}

namespace GraphicsStructures {
class GraphicsStructuresManager {
public:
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
    virtual MorphObject* Slot12(void* a, void* b, int c, unsigned int d, int e, int f, int g);
    static GraphicsStructuresManager* Get();
};
}

class PoolScope {
public:
    unsigned int id;
    PoolScope(unsigned int i) : id(i) { ECMemory::PushPoolId(id); }
    ~PoolScope() throw() { ECMemory::PopPoolId(id); }
};

void* operator_new(unsigned int size);

void operator delete(void* p);

// From src/Rendering/0x00572DC0_GraphicsStructures_ConstructMorphMergeObjectTask_Execute.cpp
// FUNCTION: 0x00572DC0
int GraphicsStructures::ConstructMorphMergeObjectTask::Execute(float timeout)
{
    PoolScope scope(field5C);
    Multithreading::SynchSafeDeleteQueue* q = Multithreading::SynchSafeDeleteQueue::Get();
    q->drainMutex.Lock(-1);
    GraphicsStructuresManager* mgr = GraphicsStructuresManager::Get();
    field18 = mgr->Slot12(field20, &field30, field58, field5C, field4C, field50, field54);
    field18->Slot49(&field24, field2C);
    q = Multithreading::SynchSafeDeleteQueue::Get();
    q->drainMutex.Unlock();
    if (field1C != 0) {
        field1C->Set();
    }
    return 3;
}

// From src/Rendering/0x005794F0_GraphicsStructures_ConstructMorphMergeObjectTask_ConstructMorphMergeObjectTask.cpp
// FUNCTION: 0x005794F0
GraphicsStructures::ConstructMorphMergeObjectTask::ConstructMorphMergeObjectTask(Multithreading::Event* event, ECBase::ECDynArray<ECBase::ECString>* partNames, Multithreading::SynchSafePointer<MorphObject> morphHandle, unsigned char flag, const std::wstring& name, int w58, int pool, int w4c, int w50, int w54)
    : ConstructTask(), field1C(event), field20(0), field24(morphHandle), field2C(flag), field30(name)
{
    field4C = w4c;
    field50 = w50;
    field54 = w54;
    field58 = w58;
    field5C = pool;
    field20 = new ECBase::ECDynArray<ECBase::ECString>(*partNames);
}

// From src/Rendering/0x005795F0_GraphicsStructures_ConstructMorphMergeObjectTask_ConstructMorphMergeObjectTask.cpp
// FUNCTION: 0x005795F0
GraphicsStructures::ConstructMorphMergeObjectTask::~ConstructMorphMergeObjectTask()
{
    std::vector<std::wstring>* v = reinterpret_cast<std::vector<std::wstring>*>(field20);
    if (v) {
        v->~vector();
        ::operator delete(v);
        field20 = 0;
    }
}

