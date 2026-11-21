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

namespace GraphicsStructures {
class Object {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void UpdatePhase(double dt, unsigned phase);
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual bool IsVisible();
    virtual bool TakeNewOrSwappedFlag();
    char pad0[0x258];
    unsigned unk260 : 13; unsigned clockFlag : 1; unsigned unk260Rest : 18;
    char pad1[0x2E8 - 0x264];
    double animationSpeed;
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
