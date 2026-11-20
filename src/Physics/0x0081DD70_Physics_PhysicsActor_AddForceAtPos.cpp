#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>
struct Vec3 { float x,y,z; };
namespace Multithreading { class Mutex { public: bool Lock(int); bool Unlock(); }; }
namespace ECBase { template<class T> class ECDynArray { public: static T s_default; }; }
namespace Physics {
class PhysicsManager { public: virtual void vf00(); virtual void vf04(); virtual void Lock(int); virtual void Unlock(); static PhysicsManager* Get(); };
class PhysicsScene { public: int pad0; Multithreading::Mutex mutex; };
class SceneRef { public: int pad0; PhysicsScene* scene; };
class Holder24 { public: int pad0[9]; SceneRef* sceneRef; };
class PhysicsActor { public: virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void AddForceAtPos(const Vec3&, const Vec3&, int); int pad4; Holder24* owner; int pad0C; NxActor** actorFirst; NxActor** actorLast; };
NxVec3 ToNxVec3(const Vec3&);
NxForceMode ToNxEnum(int*);
}
void __cdecl _invalid_parameter_noinfo();
// FUNCTION: 0x0081DD70
void Physics::PhysicsActor::AddForceAtPos(const Vec3& force, const Vec3& pos, int mode)
{
    PhysicsScene* scene = owner->sceneRef->scene;
    scene->mutex.Lock(-1);
    PhysicsManager* mgr = PhysicsManager::Get();
    mgr->Lock(1);
    NxVec3 vecA = ToNxVec3(force);
    NxVec3 vecB = ToNxVec3(pos);
    NxForceMode m = ToNxEnum(&mode);
    NxActor** elem;
    unsigned count;
    if (actorFirst == 0 || (count = actorLast - actorFirst) == 0) {
        elem = &ECBase::ECDynArray<NxActor*>::s_default;
    } else {
        if (!(count > 0)) _invalid_parameter_noinfo();
        elem = actorFirst;
    }
    (*elem)->addForceAtPos(vecA, vecB, m, true);
    mgr = PhysicsManager::Get();
    mgr->Unlock();
    scene->mutex.Unlock();
}
