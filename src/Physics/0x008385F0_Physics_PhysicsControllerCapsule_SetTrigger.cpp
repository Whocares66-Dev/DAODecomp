#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
namespace Multithreading {

}

namespace Physics {
class PhysicsManager {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08(int enabled);
    virtual void vf0C();
    static PhysicsManager* Get();
};

class PhysicsScene {
public:
    int unk00;
    Multithreading::Mutex mutex;  // +0x04
};

class IActorHandle;

class IPhysicsObject {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void SetFlag(int a, int b);  // slot 5 (+0x14)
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
    virtual IPhysicsObject** GetHandle();  // slot 20 (+0x50)
};

class IPhysicsControllerShape {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual IPhysicsObject* GetBody();  // slot 6 (+0x18)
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
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void SetUserObject(void* userObject);
    virtual void* GetUserObject();
    virtual void SetTrigger(int trigger);  // slot 19 (+0x4C)
    PhysicsScene* scene;                   // +0x04
    IPhysicsControllerShape* shape;        // +0x08
};
}

// FUNCTION: 0x008385F0
void Physics::PhysicsControllerCapsule::SetTrigger(int trigger)
{
    scene->mutex.Lock(-1);
    PhysicsManager* mgr = PhysicsManager::Get();
    mgr->vf08(1);
    IPhysicsObject* body = shape->GetBody();
    IPhysicsObject* obj = *body->GetHandle();
    obj->SetFlag(7, trigger);
    PhysicsScene* s = scene;
    PhysicsManager::Get()->vf0C();
    s->mutex.Unlock();
}
