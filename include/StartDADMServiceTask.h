#pragma once

namespace Multithreading {
class Task {
public:
    Task(int kind);
    virtual ~Task();
    virtual int RunInline();
    virtual int Execute(int arg) = 0;
    virtual void RemoveFromQueue();
    virtual int GetStageCount();
};
}

class DADM {
public:
    bool StartService();
};

class StartDADMServiceTask : public Multithreading::Task {
public:
    StartDADMServiceTask(DADM* service);
    virtual int Execute(int arg);
    char pad0[0x18 - 4];
    DADM* dadm;
    unsigned char started;
};


