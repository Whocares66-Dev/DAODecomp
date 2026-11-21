#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
namespace Multithreading {

}

namespace Physics {

class PhysicsManager {
public:
    virtual void vf00(); virtual void vf01();
    virtual void Lock(int mode);   // slot 2
    virtual void Unlock();         // slot 3
    static PhysicsManager* Get();
};

class PhysicsScene {
public:
    int pad0;
    Multithreading::Mutex mutex;   // at +4
};

class KinematicTarget {
public:
    virtual void vf00(); virtual void vf01(); virtual void vf02(); virtual void vf03();
    virtual void vf04(); virtual void vf05(); virtual void vf06(); virtual void vf07();
    virtual void vf08(); virtual void vf09(); virtual void vf0A(); virtual void vf0B();
    virtual void vf0C(); virtual void vf0D(); virtual void vf0E(); virtual void vf0F();
    virtual void vf10(); virtual void vf11(); virtual void vf12(); virtual void vf13();
    virtual void vf14(); virtual void vf15(); virtual void vf16(); virtual void vf17();
    virtual void vf18(); virtual void vf19(); virtual void vf1A(); virtual void vf1B();
    virtual void vf1C(); virtual void vf1D(); virtual void vf1E(); virtual void vf1F();
    virtual void vf20(); virtual void vf21(); virtual void vf22(); virtual void vf23();
    virtual void vf24(); virtual void vf25(); virtual void vf26(); virtual void vf27();
    virtual void vf28(); virtual void vf29(); virtual void vf2A(); virtual void vf2B();
    virtual void vf2C(); virtual void vf2D(); virtual void vf2E(); virtual void vf2F();
    virtual void vf30(); virtual void vf31(); virtual void vf32(); virtual void vf33();
    virtual void vf34(); virtual void vf35(); virtual void vf36(); virtual void vf37();
    virtual void vf38(); virtual void vf39(); virtual void vf3A(); virtual void vf3B();
    virtual void vf3C(); virtual void vf3D(); virtual void vf3E(); virtual void vf3F();
    virtual void vf40(); virtual void vf41(); virtual void vf42(); virtual void vf43();
    virtual void vf44(float* a, float* b, int mode, int wake);   // slot 0x110
};

class PhysicsParticleActor {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void AddForceAtPos(const float* force, const float* pos, int mode);
    PhysicsScene* unk4;
    KinematicTarget* unk8;
};

int ToNxEnum(int* mode);
float* ToNxVec3(float* dst, const float* src);

}

// FUNCTION: 0x00819BF0
void Physics::PhysicsParticleActor::AddForceAtPos(const float* force, const float* pos, int mode)
{
    unk4->mutex.Lock(-1);
    Physics::PhysicsManager* mgr = Physics::PhysicsManager::Get();
    mgr->Lock(1);
    float vecA[3];
    float vecB[3];
    Physics::ToNxVec3(vecA, force);
    Physics::ToNxVec3(vecB, pos);
    int m = Physics::ToNxEnum(&mode);
    unk8->vf44(vecA, vecB, m, 1);
    Physics::PhysicsScene* s = unk4;
    mgr = Physics::PhysicsManager::Get();
    mgr->Unlock();
    s->mutex.Unlock();
}
