#pragma once

namespace GraphicsStructures {
class Object;
}

namespace Multithreading {
class Task {
public:
    Task(int kind);
    virtual ~Task();
    virtual int RunInline();
    virtual int Execute(float unused);
    virtual void RemoveFromQueue();
    virtual int GetStageCount();
    int unk4[5];
};
}


namespace Animation {
class AnimationTask : public Multithreading::Task {
public:
    virtual int Execute(float unused);  // override slot 2, matched, 0x008154D0
    virtual const char* GetName();  // new slot 5, matched, 0x008154C0
    AnimationTask(void* object);
    GraphicsStructures::Object* object;  // +0x18 own, 2 files
};
}
