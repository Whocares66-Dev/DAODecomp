namespace Multithreading {

class Mutex {
public:
    bool Lock(int timeout);
    bool Unlock();
private:
    int pad[1];
};

class Event {
public:
    bool Set();
};

class SynchSafeDeleteQueue {
public:
    static SynchSafeDeleteQueue* Get();
    char pad0[0x10];
    Mutex mutex;
};

class Task {
public:
    Task(int kind);
    virtual ~Task();
    virtual int RunInline(float timeout);
private:
    int pad[5];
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
    virtual int vf30(int a, int* b, int c, int d, int e, int f, int g);
};

class ConstructTask : public Multithreading::Task {
public:
    ConstructTask(int kind) : Multithreading::Task(kind) { unk18 = 0; }
    int unk18;
};

class ConstructMergeObjectTask : public GraphicsStructures::ConstructTask {
public:
    ConstructMergeObjectTask();
    virtual ~ConstructMergeObjectTask();
    virtual int Execute(float timeout);
private:
    Multithreading::Event* unk1C;
    int unk20;
    int unk24[7];
    int unk40;
    int unk44;
    int unk48;
    int unk4C;
    int unk50;
};

}

void __cdecl PushPoolId(unsigned int id);
void __cdecl PopPoolId(unsigned int id) throw();

struct PoolIdScope {
    unsigned int id;
    PoolIdScope(unsigned int i) : id(i) { PushPoolId(i); }
    ~PoolIdScope() { PopPoolId(id); }
};


// FUNCTION: 0x00572E90
int GraphicsStructures::ConstructMergeObjectTask::Execute(float timeout)
{
    PoolIdScope scope(unk50);
    Multithreading::SynchSafeDeleteQueue* q = Multithreading::SynchSafeDeleteQueue::Get();
    q->mutex.Lock(-1);
    GraphicsStructures::GraphicsStructuresManager* mgr = GraphicsStructures::GraphicsStructuresManager::Get();
    unk18 = mgr->vf30(unk20, unk24, unk4C, unk50, unk40, unk44, unk48);
    q = Multithreading::SynchSafeDeleteQueue::Get();
    q->mutex.Unlock();
    if (unk1C != 0) {
        unk1C->Set();
    }
    return 3;
}
