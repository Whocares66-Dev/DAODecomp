#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
namespace Multithreading {

}

namespace Physics {

class PhysicsManager {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void Lock(int mode);
    virtual void Unlock();
    static PhysicsManager* Get();
};

class NxActor {
public:
    virtual void vf0();   virtual void vf1();   virtual void vf2();   virtual void vf3();
    virtual void vf4();   virtual void vf5();   virtual void vf6();   virtual void vf7();
    virtual void vf8();   virtual void vf9();   virtual void vf10();  virtual void vf11();
    virtual void vf12();  virtual void vf13();  virtual void vf14();  virtual void vf15();
    virtual void vf16();  virtual void vf17();  virtual void vf18();  virtual void vf19();
    virtual void vf20();  virtual void vf21();  virtual void vf22();  virtual void vf23();
    virtual void vf24();  virtual void vf25();  virtual void vf26();  virtual void vf27();
    virtual void vf28();  virtual void vf29();  virtual void vf30();  virtual void vf31();
    virtual void vf32();  virtual void vf33();  virtual void vf34();  virtual void vf35();
    virtual void vf36();  virtual void vf37();  virtual void vf38();  virtual void vf39();
    virtual void vf40();  virtual void vf41();  virtual void vf42();  virtual void vf43();
    virtual void vf44();  virtual void vf45();  virtual void vf46();  virtual void vf47();
    virtual void vf48();  virtual void vf49();  virtual void vf50();  virtual void vf51();
    virtual void vf52();  virtual void vf53();  virtual void vf54();  virtual void vf55();
    virtual void vf56();  virtual void vf57();  virtual void vf58();  virtual void vf59();
    virtual void vf60();  virtual void vf61();  virtual void vf62();  virtual void vf63();
    virtual void vf64();  virtual void vf65();  virtual void vf66();  virtual void vf67();
    virtual void vf68();  virtual void vf69();  virtual void vf70();  virtual void vf71();
    virtual void AddForceNx(float* force, int mode, int flag);
};

class PhysicsScene {
public:
    int pad0;
    Multithreading::Mutex mutex;
};

class PhysicsSceneLink {
public:
    int pad0;
    PhysicsScene* scene;
};

class IMemoryFootprint {
public:
    int pad0[9];
    PhysicsSceneLink* unk24;
};

class PhysicsActor {
public:
    void AddForce(float* force, int mode);
private:
    int pad0[2];
public:
    IMemoryFootprint* memoryOwner;
private:
    int pad1;
public:
    NxActor** actorFirst;
    NxActor** actorLast;
};

}

namespace ECBase {
template<class T> class ECDynArray {
public:
    static T s_default;
};
}

namespace Physics {
float* __cdecl ToNxVec3(float* dst, const float* src);
int __cdecl ToNxEnum(int* mode);
}

void __cdecl _invalid_parameter_noinfo();

// FUNCTION: 0x0081E070
void Physics::PhysicsActor::AddForce(float* force, int mode)
{
    PhysicsScene* scene = memoryOwner->unk24->scene;
    scene->mutex.Lock(-1);
    Physics::PhysicsManager* pm = Physics::PhysicsManager::Get();
    pm->Lock(1);
    float v[3];
    Physics::ToNxVec3(v, force);
    int e = Physics::ToNxEnum(&mode);
    NxActor** p;
    unsigned n = 0;
    if (actorFirst != 0) n = (unsigned)(actorLast - actorFirst);
    if (n != 0) {
        if (!(0u < n)) _invalid_parameter_noinfo();
        p = actorFirst;
    } else {
        p = &ECBase::ECDynArray<NxActor*>::s_default;
    }
    NxActor* a = *p;
    a->AddForceNx(v, e, 1);
    Physics::PhysicsManager* pm2 = Physics::PhysicsManager::Get();
    pm2->Unlock();
    scene->mutex.Unlock();
}
