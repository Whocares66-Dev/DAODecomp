#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
namespace Multithreading {

}

namespace Physics {
class PhysicsManager {
public:
    static PhysicsManager* Get();
    virtual void vf00();
    virtual void vf04();
    virtual void Lock(int v);
    virtual void Unlock();
    virtual void vf10();
};

class IPhysicsActor {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void SetActorGroup(int group);
};

class IPhysicsControllerShape {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual IPhysicsActor* GetActor();
};

class PhysicsScene {
public:
    int pad0;
    Multithreading::Mutex mutex;  // +0x04
};

class IPhysicsControllerCapsule {
public:
};

class PhysicsControllerCapsule : public Physics::IPhysicsControllerCapsule {
public:
    virtual ~PhysicsControllerCapsule();
    virtual void GetMemoryFootprint();
    virtual void vf08();
    virtual void QueueRelease();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual int GetInteraction();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void SetUserObject(void* userObject);
    virtual void* GetUserObject();
    virtual void vf4C();
    virtual void vf50();
    virtual void SetActorGroup(int group);
    PhysicsScene* scene;             // +0x04
    IPhysicsControllerShape* shape;  // +0x08
};
}

// FUNCTION: 0x008380C0
void Physics::PhysicsControllerCapsule::SetActorGroup(int group)
{
    scene->mutex.Lock(-1);
    Physics::PhysicsManager* mgr = Physics::PhysicsManager::Get();
    mgr->Lock(1);
    Physics::IPhysicsActor* actor = shape->GetActor();
    actor->SetActorGroup(group);
    Physics::PhysicsScene* s = scene;
    mgr = Physics::PhysicsManager::Get();
    mgr->Unlock();
    s->mutex.Unlock();
}
