#pragma once

namespace Multithreading {
class Task {
public:
    Task(int kind);
    virtual ~Task();
    virtual int RunInline();
    virtual int Execute(float unused) = 0;
    virtual Task* RemoveFromQueue(void* owner);
    virtual int GetStageCount();
    int unk4;
    Task* unk8;
    int pad[3];
};
}

namespace Eclipse {
class ShutdownTask : public Multithreading::Task {
public:
    ShutdownTask() : Multithreading::Task(1) {}
    virtual int Execute(float dt);  // override slot 2, matched, 0x00404F90
    virtual const char* GetName();  // new slot 5, matched, 0x004027B0
};
}

