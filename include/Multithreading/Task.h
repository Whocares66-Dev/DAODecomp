#pragma once

namespace Multithreading {
class Task {
public:
    Task(int kind);
    virtual ~Task();
    virtual int RunInline();
    virtual int Execute(float dt) = 0;
    virtual Task* RemoveFromQueue(void* owner);
    virtual int GetStageCount();

    int unk4;
    Task* unk8;
    union { unsigned int index; int priority; };
    int unk10[2];
};
}
