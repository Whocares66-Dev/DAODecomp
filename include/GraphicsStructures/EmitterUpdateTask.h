#pragma once

namespace Multithreading {
class Task {
public:
    virtual ~Task();
    virtual int RunInline();
    virtual int Execute(void* unused) = 0;
    virtual Task* RemoveFromQueue(void* owner);
    virtual int GetStageCount();
    int unk04, unk08, unk0C, unk10, unk14;
};
}

namespace GraphicsStructures {
class EmitterUpdateTask : public Multithreading::Task {
public:
    virtual int Execute(void* unused);
    void* emitter;
};
}
