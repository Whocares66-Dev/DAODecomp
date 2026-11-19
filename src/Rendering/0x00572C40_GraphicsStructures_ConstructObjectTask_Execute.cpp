namespace std {
class wstring {
public:
    ~wstring();
    int pad0[4];
};
}

namespace Multithreading {

class Task {
public:
    virtual ~Task() {}
    virtual int RunInline(float timeout);
    virtual int Execute(float timeout);
    virtual void RemoveFromQueue();
};

class Mutex {
public:
    bool Lock(int timeout);
    bool Unlock();
};

class Event {
public:
    bool Set();
};

class SynchSafeDeleteQueue {
public:
    static SynchSafeDeleteQueue* Get();
    int pad0[4];
    Mutex mutex;
};

}

namespace ECMemory {
void __cdecl PushPoolId(unsigned int id);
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

class ObjectParams {
public:
    ObjectParams(const ObjectParams& source);
    ~ObjectParams();
    std::wstring name;
    int pad0[31];
};

class PoolScope {
public:
    unsigned int id;
    PoolScope(unsigned int i) { id = i; ECMemory::PushPoolId(i); }
    ~PoolScope() { ECMemory::PopPoolId(id); }
};

class ConstructObjectTask : public Multithreading::Task {
public:
    virtual ~ConstructObjectTask();
    virtual int Execute(float timeout);
    int pad0[5];
    int unk18;
    Multithreading::Event* unk1C;
    ObjectParams unk20;
    int unkAC;
    int unkB0;
};

}

// FUNCTION: 0x00572C40
int GraphicsStructures::ConstructObjectTask::Execute(float timeout)
{
    GraphicsStructures::PoolScope scope(unkB0);
    Multithreading::SynchSafeDeleteQueue* q = Multithreading::SynchSafeDeleteQueue::Get();
    q->mutex.Lock(-1);
    GraphicsStructures::GraphicsStructuresManager* mgr = GraphicsStructuresManager::Get();
    char* self = (char*)this;
    unk18 = mgr->vf10(&unk20, self + 0x3C, *(int*)(self + 0xAC), unkB0,
                      *(int*)(self + 0x58), *(int*)(self + 0x5C), *(int*)(self + 0x60),
                      self + 0x64, self + 0x80, self + 0x9C);
    Multithreading::SynchSafeDeleteQueue* q2 = Multithreading::SynchSafeDeleteQueue::Get();
    q2->mutex.Unlock();
    if (unk1C != 0) {
        unk1C->Set();
    }
    return 3;
}
