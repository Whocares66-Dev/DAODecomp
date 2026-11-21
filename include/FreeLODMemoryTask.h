#pragma once

namespace Multithreading {
class Task {
public:
    Task(int kind);
    virtual ~Task() {}
    virtual int RunInline();
    virtual int Execute(int unused) = 0;
    virtual void RemoveFromQueue();
    virtual int GetStageCount();
    int unk4, unk8, unkC, unk10, unk14;
};
}

class FreeLODMemoryTask : public Multithreading::Task {
public:
    FreeLODMemoryTask(unsigned int a, unsigned int b);
    virtual int Execute(int unused);  // override slot 2, matched, 0x005D1FC0
    void* poolA;
    void* poolB;
};




