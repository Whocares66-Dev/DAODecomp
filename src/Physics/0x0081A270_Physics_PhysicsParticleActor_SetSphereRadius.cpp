#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
namespace Multithreading {

}

namespace Physics {
class PhysicsManager {
public:
    static PhysicsManager* Get();
    virtual void Slot0();
    virtual void Slot1();
    virtual void Lock(int a);
    virtual void Unlock();
};

class PhysicsScene {
public:
    int pad0;
    Multithreading::Mutex mutex;  // +4
};

class PhysicsParticleActor {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void AddLocalTorque(const float* v, int mode);
    void SetSphereRadius(float value);
    PhysicsScene* unk4;
    void* unk8;
};
}

// FUNCTION: 0x0081A270
void Physics::PhysicsParticleActor::SetSphereRadius(float value)
{
    typedef void* (__thiscall *GetFn)(void*);
    typedef void* (__thiscall *Fn27)(void*, int);
    typedef void (__thiscall *Fn39)(void*, float);
    unk4->mutex.Lock(-1);
    PhysicsManager* mgr = PhysicsManager::Get();
    mgr->Lock(1);
    void** pp = (void**)((GetFn)(*(void***)unk8)[20])(unk8);
    void* o = *pp;
    void* r = ((Fn27)(*(void***)o)[27])(o, 1);
    if (r) {
        ((Fn39)(*(void***)r)[39])(r, value);
    }
    PhysicsScene* s = unk4;
    mgr = PhysicsManager::Get();
    mgr->Unlock();
    s->mutex.Unlock();
}
