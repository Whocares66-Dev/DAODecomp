#ifndef NOMINMAX
#define NOMINMAX
#endif
#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
#ifndef WIN32
#define WIN32
#endif
// Isolate the repository's thin declaration before loading the PhysX SDK.
#define NxMat34 DAO_Excluded_NxMat34
#include <NxMat34.h>
#undef NxMat34
#include "C:/toolchains/physx281/PFiles/NVIDIA Corporation/NVIDIA PhysX SDK/v2.8.1/SDKs/Foundation/include/NxMat34.h"
#include <NxPhysics.h>
void __cdecl _invalid_parameter_noinfo();
namespace ECBase { template<class T> class ECDynArray { public: static T s_default; }; }
namespace Physics {
class PhysicsManager { public: static PhysicsManager* Get(); virtual void Slot0(); virtual void Slot1(); virtual void Lock(int); virtual void Unlock(); };
class PhysicsScene { public: int pad0; Multithreading::Mutex mutex; };
class PhysicsSceneLink { public: int pad0; PhysicsScene* scene; };
class Holder24 { public: int pad0[9]; PhysicsSceneLink* unk24; };
struct Vec3 { float x,y,z; };
NxVec3 ToNxVec3(const Vec3&);
int ToNxEnum(int*);
class PhysicsActor { public: int pad0[2]; Holder24* owner; int pad0C; NxActor** actorFirst; NxActor** actorLast; void AddLocalForceAtPos(const Vec3&, const Vec3&, int); };
}
// FUNCTION: 0x0081DEF0
void Physics::PhysicsActor::AddLocalForceAtPos(const Vec3& a, const Vec3& b, int mode) {
    PhysicsScene* scene = owner->unk24->scene;
    scene->mutex.Lock(-1);
    PhysicsManager* mgr = PhysicsManager::Get();
    mgr->Lock(1);
    NxVec3 va = ToNxVec3(a);
    NxVec3 vb = ToNxVec3(b);
    int em = ToNxEnum(&mode);
    NxActor** target;
    unsigned n = 0;
    if (actorFirst != 0) n = (unsigned)(actorLast - actorFirst);
    if (n != 0) {
        if (!(0u < n)) _invalid_parameter_noinfo();
        target = actorFirst;
    } else target = &ECBase::ECDynArray<NxActor*>::s_default;
    (*target)->addLocalForceAtPos(va, vb, (NxForceMode)em, true);
    mgr = PhysicsManager::Get();
    mgr->Unlock();
    scene->mutex.Unlock();
}
