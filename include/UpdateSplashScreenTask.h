#pragma once

namespace Multithreading {
class Task {
public:
    virtual ~Task();
    virtual int RunInline();
    virtual int Execute(float unused) = 0;
    virtual Task* RemoveFromQueue(void* owner);
    virtual int GetStageCount();
};
}

class SplashSubobject {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
};

class UpdateSplashScreenTask : public Multithreading::Task {
public:
    virtual int Execute(float dt);  // override slot 2, matched, 0x00401ED0
    int pad4[5];
    SplashSubobject* splash;
};
