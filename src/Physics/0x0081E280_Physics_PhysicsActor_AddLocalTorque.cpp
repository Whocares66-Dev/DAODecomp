#include <windows.h>
#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)

namespace Multithreading {

}

namespace Physics {
class NxActor;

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

struct Holder4 {
    int pad0;
    PhysicsScene* scene;  // +4
};

struct Holder24 {
    int pad0[9];
    Holder4* unk24;  // +0x24
};

float* __cdecl ToNxVec3(float* dst, const float* src);
int __cdecl ToNxEnum(int* mode);
}

void __cdecl _invalid_parameter_noinfo();

namespace ECBase {
template<class T> class ECDynArray {
public:
    static T s_default;
};
}

namespace Physics {
class PhysicsActor {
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
    int pad4;
    Holder24* owner;      // +8
    int pad0C;
    NxActor** actorFirst; // +0x10
    NxActor** actorLast;  // +0x14
};
}

// FUNCTION: 0x0081E280
void Physics::PhysicsActor::AddLocalTorque(const float* v, int mode)
{
    float vec[3];
    PhysicsScene* s = owner->unk24->scene;
    s->mutex.Lock(-1);
    PhysicsManager* mgr = PhysicsManager::Get();
    mgr->Lock(1);
    ToNxVec3(vec, v);
    int m = ToNxEnum(&mode);
    NxActor** target;
    int n = (actorFirst == 0) ? 0 : (int)(actorLast - actorFirst);
    if (n != 0) {
        if ((unsigned)n <= 0) {
            _invalid_parameter_noinfo();
        }
        target = actorFirst;
    } else {
        target = &ECBase::ECDynArray<NxActor*>::s_default;
    }
    typedef void (__thiscall *Fn)(void*, float*, int, int);
    void* obj = *target;
    ((Fn)(*(void***)obj)[75])(obj, vec, m, 1);
    mgr = PhysicsManager::Get();
    mgr->Unlock();
    s->mutex.Unlock();
}
