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
    virtual void AddForceAtLocalPos(const float* pos, const float* force, int mode);
    PhysicsScene* unk4;
    void* unk8;
};
}

// FUNCTION: 0x00819C80
void Physics::PhysicsParticleActor::AddForceAtLocalPos(const float* pos, const float* force, int mode)
{
    float a[3];
    float b[3];
    unk4->mutex.Lock(-1);
    PhysicsManager* mgr = PhysicsManager::Get();
    mgr->Lock(1);
    ToNxVec3(a, pos);
    ToNxVec3(b, force);
    int m = ToNxEnum(&mode);
    typedef void (__thiscall *Fn)(void*, float*, float*, int, int);
    void* obj = unk8;
    ((Fn)(*(void***)obj)[69])(obj, a, b, m, 1);
    PhysicsScene* s = unk4;
    mgr = PhysicsManager::Get();
    mgr->Unlock();
    s->mutex.Unlock();
}
