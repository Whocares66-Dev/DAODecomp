#include "Physics/PhysicsObject.h"
#include "Physics/PhysicsScene.h"

namespace Physics {
class PhysicsManager { public: virtual void vf00(); virtual void vf04(); virtual void Lock(int); virtual void Unlock(); static PhysicsManager* Get(); };
NxVec3 ToNxVec3(const float* v);
NxForceMode ToNxEnum(int* mode);
}

// FUNCTION: 0x0081DFB0
void Physics::PhysicsActor::AddLocalForceAtLocalPos(const float* force, const float* pos, int mode)
{
    // the scene that owns this actor's NxScene (its user data)
    PhysicsScene* owner = (PhysicsScene*)scene->nxScene->userData;
    owner->mutex.Lock(-1);
    PhysicsManager* mgr = PhysicsManager::Get();
    mgr->Lock(1);
    NxVec3 f = ToNxVec3(force);
    NxVec3 p = ToNxVec3(pos);
    NxForceMode m = ToNxEnum(&mode);
    nxActors[0]->addLocalForceAtLocalPos(f, p, m, true);
    mgr = PhysicsManager::Get();
    mgr->Unlock();
    owner->mutex.Unlock();
}