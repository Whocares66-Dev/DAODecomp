#pragma once

#include <windows.h>

namespace Multithreading {
class Task {
public:
    virtual ~Task();
    virtual int RunInline();
    virtual int Execute(float unused) = 0;
    virtual Multithreading::Task * RemoveFromQueue(void* owner);
    virtual int GetStageCount();
    int unk4[5];
    Task(int kind);
};
}

class ModelDeleteTask : public Multithreading::Task {
public:
    virtual int Execute(float unused);  // override slot 2, matched, 0x00A67AD0
    ModelDeleteTask(void* m) : Multithreading::Task(1), model(m) {}
    static void __stdcall Queue(void* model);
    void* model;
};
