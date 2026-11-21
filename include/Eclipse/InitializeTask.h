#pragma once

namespace Multithreading {
class Task {
public:
    Task(int kind);
    virtual ~Task();
    virtual int RunInline();
    virtual int Execute(float) = 0;
    virtual Task* RemoveFromQueue(void*);
    virtual int GetStageCount();
    int pad4[5];
};
}

namespace Eclipse {
class InitializeTask : public Multithreading::Task {
public:
    InitializeTask();
    virtual int Execute(float dt);  // override slot 2, matched, 0x00410BF0
    virtual const char* GetName();  // new slot 5, matched, 0x004027A0
};
}

