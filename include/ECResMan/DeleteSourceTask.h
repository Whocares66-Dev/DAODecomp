#pragma once

namespace Multithreading {
class Task {
public:
    Task(int kind);
    virtual ~Task();
    virtual int RunInline();
    virtual int Execute(float unused) = 0;
    virtual void RemoveFromQueue();
    virtual int GetStageCount();
};
}

namespace ECResMan {
class DeleteSourceTask : public Multithreading::Task {
public:
    DeleteSourceTask(void* source);
    virtual int Execute(float unused);
    int pad4[5];
    void* unk18;
};
}
