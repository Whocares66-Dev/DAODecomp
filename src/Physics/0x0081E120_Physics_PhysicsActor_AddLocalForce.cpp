#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
namespace Multithreading {

}

namespace Physics {

class IPhysicsActor {
public:
};

class IMemoryFootprint {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Release();
};

class PhysicsManager {
public:
    virtual ~PhysicsManager();
    virtual void vf4();
    virtual void Lock(int mode);
    virtual void Unlock();
    static PhysicsManager* Get();
};

class PhysicsScene {
public:
    int unk0;
    Multithreading::Mutex mutex;
};

class PhysicsShape {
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
    virtual void vf25();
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
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf124(float* v, int mode, int one);  // slot 73 (+0x124)
};

class NxActor;

}

void __cdecl _invalid_parameter_noinfo();

namespace ECBase {
template<class T> class ECDynArray {
public:
    static T s_default;
};
}

namespace Physics {

float* __cdecl ToNxVec3(float* dst, const float* src);
int __cdecl ToNxEnum(const int* mode);

struct SceneRef {
    int pad0;
    PhysicsScene* scene;
};

struct OwnerRef {
    int pad0[9];
    SceneRef* ref;
};

class PhysicsActor : public Physics::IPhysicsActor {
public:
    void AddLocalForce(const float* v, int mode);
private:
    int pad0[2];
public:
    IMemoryFootprint* memoryOwner;
    int pad1;
    NxActor** actorFirst;
    NxActor** actorLast;
};

}

// FUNCTION: 0x0081E120
void Physics::PhysicsActor::AddLocalForce(const float* v, int mode)
{
    int m;
    PhysicsScene* scene = ((OwnerRef*)memoryOwner)->ref->scene;
    scene->mutex.Lock(-1);
    Physics::PhysicsManager::Get()->Lock(1);
    float vec[3];
    Physics::ToNxVec3(vec, v);
    m = Physics::ToNxEnum(&mode);
    NxActor** p;
    if (actorFirst == 0 || ((((int)actorLast - (int)actorFirst) >> 2) == 0)) {
        p = &ECBase::ECDynArray<NxActor*>::s_default;
    } else {
        int count = ((int)actorLast - (int)actorFirst) >> 2;
        if (!(0u < (unsigned)count)) {
            _invalid_parameter_noinfo();
        }
        p = actorFirst;
    }
    ((PhysicsShape*)*p)->vf124(vec, m, 1);
    Physics::PhysicsManager* pm = Physics::PhysicsManager::Get();
    pm->Unlock();
    scene->mutex.Unlock();
}
