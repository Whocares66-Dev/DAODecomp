// Candidate for 0x005D1FC0 FreeLODMemoryTask::Execute.

namespace ECMemory {
void FreeSubPool(void* p);
}

namespace Multithreading {
class Task {
public:
    virtual ~Task();
    virtual int RunInline();
    virtual int Execute(float unused);
    virtual void RemoveFromQueue();
    virtual int GetStageCount();
};
}

class FreeLODMemoryTask : public Multithreading::Task {
public:
    virtual int Execute(int unused);
    int pad0[5];
    void* poolA;
    void* poolB;
};

// FUNCTION: 0x005D1FC0
int FreeLODMemoryTask::Execute(int unused)
{
    ECMemory::FreeSubPool(this->poolA);
    ECMemory::FreeSubPool(this->poolB);
    delete this;
    return 3;
}
