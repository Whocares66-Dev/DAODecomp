#pragma once

namespace Multithreading {
class Task {
public:
    Task(int kind);
    virtual ~Task();
    virtual int RunInline();
    virtual int Execute(void* arg) = 0;
    virtual void RemoveFromQueue();
    virtual int GetStageCount();
    int unk4[5];
};
}

namespace ECResMan {
class RIMLoadTask : public Multithreading::Task {
public:
    virtual int Execute(void* arg);  // override slot 2, matched, 0x004C8520
    RIMLoadTask(void* source, int a, int b);
    void* source;
    int a;
    int b;
};
}

