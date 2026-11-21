#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
namespace Multithreading {

}

namespace Physics {
class PhysicsManager {
public:
    static PhysicsManager* Get();
    virtual void vf00();
    virtual void vf04();
    virtual void vf08(int flag);
    virtual void vf0C();
};

class ActorUserData {
public:
    int unk00;
    void* userData;   // +0x04
};

class IPhysicsControllerShape {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual ActorUserData* vf18();
};

class PhysicsScene {
public:
    int unk00;
    Multithreading::Mutex mutex;   // +0x04
};

class IPhysicsControllerCapsule {
public:
    virtual void vf00();
};

class PhysicsControllerCapsule : public Physics::IPhysicsControllerCapsule {
public:
    void SetActorUserData(void* userData);
    PhysicsScene* scene;             // +0x04
    IPhysicsControllerShape* shape;  // +0x08
};
}

// FUNCTION: 0x00838070
void Physics::PhysicsControllerCapsule::SetActorUserData(void* userData)
{
    scene->mutex.Lock(-1);
    Physics::PhysicsManager::Get()->vf08(1);
    ActorUserData* d = shape->vf18();
    d->userData = userData;
    PhysicsScene* s = scene;
    Physics::PhysicsManager::Get()->vf0C();
    s->mutex.Unlock();
}
