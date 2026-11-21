#pragma once

namespace Multithreading {
class Task {
public:
    virtual ~Task();
    virtual int RunInline();
    virtual int Execute(float unused) = 0;
    virtual Task* RemoveFromQueue(void* owner);
    virtual int GetStageCount();
    int unk4, unk8, unkC, unk10, unk14;
};
}

namespace Eclipse {
class UpdateTask : public Multithreading::Task {
public:
    virtual int Execute(float step);  // override slot 2, matched, 0x00413310
    virtual const char* GetName();  // new slot 5, matched, 0x00402790
    unsigned char flag18;  // +0x18 own, 2 files
};
}


