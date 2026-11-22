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
struct Vec3 { float x,y,z; };
namespace Physics {
class PhysicsManager { public: static PhysicsManager* Get(); virtual void Slot0(); virtual void Slot1(); virtual void Lock(int); virtual void Unlock(); };
NxVec3 __cdecl ToNxVec3(const Vec3&);
int __cdecl ToNxEnum(int*);
class PhysicsScene { public: int pad0; Multithreading::Mutex mutex; };
class PhysicsSceneLink { public: int pad0; PhysicsScene* scene; };
class Holder24 { public: int pad0[9]; PhysicsSceneLink* scene; };
class PhysicsActor { public:
 virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Slot4();
 virtual void AddForceAtLocalPos(const Vec3& pos, const Vec3& force, int mode);
 int pad4; Holder24* owner; int pad0C; NxActor** actorFirst; NxActor** actorLast;
};
}
// FUNCTION: 0x0081DE30
void Physics::PhysicsActor::AddForceAtLocalPos(const Vec3& pos, const Vec3& force, int mode)
{
    PhysicsScene* scene = owner->scene->scene;
    scene->mutex.Lock(-1);
    PhysicsManager* mgr = PhysicsManager::Get();
    mgr->Lock(1);
    NxVec3 a = ToNxVec3(pos);
    NxVec3 b = ToNxVec3(force);
    int m = ToNxEnum(&mode);
    NxActor** first = actorFirst;
    unsigned count = 0;
    NxActor** elem;
    if (first == 0 || (count = actorLast - first) == 0) {
        elem = &ECBase::ECDynArray<NxActor*>::s_default;
    } else {
        if (!(0 < count)) _invalid_parameter_noinfo();
        elem = actorFirst;
    }
    (*elem)->addForceAtLocalPos(a, b, (NxForceMode)m, true);
    mgr = PhysicsManager::Get();
    mgr->Unlock();
    scene->mutex.Unlock();
}
