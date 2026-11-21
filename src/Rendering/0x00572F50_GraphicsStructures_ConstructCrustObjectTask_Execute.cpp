namespace std {
class wstring {
public:
    int unk0[7];
    wstring();
    ~wstring();
};
}

namespace Multithreading {
class Task {
public:
    virtual ~Task() {}
    virtual int RunInline(float timeout);
    Task(int kind);
};

class Mutex {
public:
    bool Lock(int timeout);
    bool Unlock() throw();
};

class Event {
public:
    bool Set();
};

class SynchSafeDeleteQueue {
public:
    char pad0[0x10];
    Mutex mutex;
    static SynchSafeDeleteQueue* Get() throw();
};
}

namespace ECMemory {
void __cdecl PushPoolId(unsigned int id);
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
    virtual int Build(std::wstring* a, std::wstring* b, int a3, int a4, int a5, int a6, int a7, int a8);
    static GraphicsStructuresManager* __cdecl Get();
};

class __declspec(novtable) ConstructTask : public Multithreading::Task {
public:
    int unk4[5];
    int unk18;
    ConstructTask(int kind) : Multithreading::Task(kind) { unk18 = 0; }
};

class ConstructCrustObjectTask : public GraphicsStructures::ConstructTask {
public:
    Multithreading::Event* unk1C;
    std::wstring first;
    std::wstring second;
    int unk58;
    int unk5C;
    int unk60;
    int unk64;
    int unk68;
    int unk6C;
    ConstructCrustObjectTask();
    virtual ~ConstructCrustObjectTask() {}
    virtual int Execute(float timeout);
};
}

class ScopedPoolId {
public:
    unsigned int id;
    ScopedPoolId(unsigned int value) : id(value) { ECMemory::PushPoolId(id); }
    ~ScopedPoolId() throw() { ECMemory::PopPoolId(id); }
};

// FUNCTION: 0x00572F50
int GraphicsStructures::ConstructCrustObjectTask::Execute(float timeout)
{
    ScopedPoolId pool(this->unk6C);
    Multithreading::SynchSafeDeleteQueue* q0 = Multithreading::SynchSafeDeleteQueue::Get();
    q0->mutex.Lock(-1);
    GraphicsStructures::GraphicsStructuresManager* mgr = GraphicsStructures::GraphicsStructuresManager::Get();
    this->unk18 = mgr->Build(&this->first, &this->second, this->unk58, this->unk68, this->unk6C, this->unk5C, this->unk60, this->unk64);
    Multithreading::SynchSafeDeleteQueue* q1 = Multithreading::SynchSafeDeleteQueue::Get();
    q1->mutex.Unlock();
    if (this->unk1C != 0) this->unk1C->Set();
    return 3;
}

