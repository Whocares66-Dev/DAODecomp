#include "../../include/GraphicsStructures/ConstructMergeObjectTask.h"

namespace Multithreading {
class Mutex {
public:
    bool Lock(int timeout);
    bool Unlock();
private:
    int pad[1];
};
}

namespace Multithreading {
class Event {
public:
    bool Set();
};
}

namespace Multithreading {
class SynchSafeDeleteQueue {
public:
    static SynchSafeDeleteQueue* Get();
    char pad0[0x10];
    Mutex mutex;
};
}

namespace GraphicsStructures {
class GraphicsStructuresManager {
public:
    static GraphicsStructuresManager* Get();
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual int vf30(ECBase::ECDynArray<ECBase::ECString>* a, std::wstring* b, int c, int d, int e, int f, int g);
};
}

void __cdecl PushPoolId(unsigned int id);

void __cdecl PopPoolId(unsigned int id) throw();

struct PoolIdScope {
    unsigned int id;
    PoolIdScope(unsigned int i) : id(i) { PushPoolId(i); }
    ~PoolIdScope() { PopPoolId(id); }
};

namespace std {
template<class T>
class vector {
public:
    ~vector();
private:
    int pad[3];
};
}

// From src/Rendering/0x00572A60_GraphicsStructures_ConstructMergeObjectTask_ConstructMergeObjectTask.cpp
// FUNCTION: 0x00572A60
GraphicsStructures::ConstructMergeObjectTask::ConstructMergeObjectTask()
    : GraphicsStructures::ConstructTask(5)
{
    unk20 = 0;
}

// From src/Rendering/0x00572E90_GraphicsStructures_ConstructMergeObjectTask_Execute.cpp
// FUNCTION: 0x00572E90
int GraphicsStructures::ConstructMergeObjectTask::Execute(float timeout)
{
    PoolIdScope scope(unk50);
    Multithreading::SynchSafeDeleteQueue* q = Multithreading::SynchSafeDeleteQueue::Get();
    q->mutex.Lock(-1);
    GraphicsStructures::GraphicsStructuresManager* mgr = GraphicsStructures::GraphicsStructuresManager::Get();
    unk18 = mgr->vf30(unk20, &name, unk4C, unk50, unk40, unk44, unk48);
    q = Multithreading::SynchSafeDeleteQueue::Get();
    q->mutex.Unlock();
    if (unk1C != 0) {
        ((Multithreading::Event*)unk1C)->Set();
    }
    return 3;
}

// From src/Rendering/0x00576B60_GraphicsStructures_ConstructMergeObjectTask_ConstructMergeObjectTask.cpp
// FUNCTION: 0x00576B60
GraphicsStructures::ConstructMergeObjectTask::~ConstructMergeObjectTask()
{
    if (unk20 != 0) {
        delete (std::vector<std::wstring>*)unk20;
        unk20 = 0;
    }
}

// From src/Rendering/0x00576FA0_GraphicsStructures_ConstructMergeObjectTask_ConstructMergeObjectTask.cpp
// FUNCTION: 0x00576FA0
GraphicsStructures::ConstructMergeObjectTask::ConstructMergeObjectTask(void* event, const ECBase::ECDynArray<ECBase::ECString>& partNames,
        const std::wstring& nameArg, int limit, int pool, int w0, int w1, int w2)
    : GraphicsStructures::ConstructTask(5), unk1C(event), unk20(0), name(nameArg)
{
    unk40 = w0;
    unk44 = w1;
    unk48 = w2;
    unk4C = limit;
    unk50 = pool;
    unk20 = new ECBase::ECDynArray<ECBase::ECString>(partNames);
}

// From src/Rendering/0x00577070_GraphicsStructures_ConstructMergeObjectTask_Reset.cpp
// FUNCTION: 0x00577070
void GraphicsStructures::ConstructMergeObjectTask::Reset(void* event, const ECBase::ECDynArray<ECBase::ECString>& partNames,
                                                         const std::wstring& nameArg, int limit, int pool, int w0, int w1, int w2)
{
    unk1C = event;
    if (unk20 != 0) {
        delete (std::vector<std::wstring>*)unk20;
        unk20 = 0;
    }
    unk20 = new ECBase::ECDynArray<ECBase::ECString>(partNames);
    name = nameArg;
    unk4C = limit;
    unk50 = pool;
    unk40 = w0;
    unk44 = w1;
    unk48 = w2;
}

