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

float* __cdecl ToNxVec3(float* dst, const float* src);
int __cdecl ToNxEnum(int* mode);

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
    PhysicsScene* unk4;
    void* unk8;
    void AddLocalForceAtLocalPos(const float* a, const float* b, int mode);
};
}

// FUNCTION: 0x00819DA0
void Physics::PhysicsParticleActor::AddLocalForceAtLocalPos(const float* a, const float* b, int mode)
{
    float vecA[3];
    float vecB[3];
    unk4->mutex.Lock(-1);
    PhysicsManager* mgr = PhysicsManager::Get();
    mgr->Lock(1);
    ToNxVec3(vecA, a);
    ToNxVec3(vecB, b);
    int m = ToNxEnum(&mode);
    typedef void (__thiscall *Fn)(void*, float*, float*, int, int);
    void* obj = unk8;
    ((Fn)(*(void***)obj)[71])(obj, vecA, vecB, m, 1);
    PhysicsScene* s = unk4;
    mgr = PhysicsManager::Get();
    mgr->Unlock();
    s->mutex.Unlock();
}
