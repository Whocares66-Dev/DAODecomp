// Candidate for 0x00838010 Physics::PhysicsControllerCapsule::GetUserObject.

#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
namespace Multithreading {

}

class Stub {
public:
    void* GetDword_0x4();
};

struct Holder {
    int pad0;
    Stub stub;   // +0x04
};

namespace Physics {

class PhysicsManager {
public:
    static PhysicsManager* Get();
    virtual void vf00();
    virtual void vf04();
    virtual void vf08(int enable);
    virtual void vf0C();
};

class IPhysicsControllerShape {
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
    virtual void* vf2C();
    virtual struct Holder* vf30();
};

class PhysicsScene {
public:
    int unk00;
    Multithreading::Mutex mutex;   // +0x04
};

class IPhysicsControllerCapsule {
public:
};

class PhysicsControllerCapsule : public Physics::IPhysicsControllerCapsule {
public:
    virtual void* GetUserObject();
    PhysicsScene* scene;            // +0x04
    IPhysicsControllerShape* shape; // +0x08
};
}

// FUNCTION: 0x00838010
void* Physics::PhysicsControllerCapsule::GetUserObject()
{
    scene->mutex.Lock(-1);
    Physics::PhysicsManager* mgr = Physics::PhysicsManager::Get();
    mgr->vf08(1);
    Holder* h = shape->vf30();
    void* result = h->stub.GetDword_0x4();
    PhysicsScene* s = scene;
    Physics::PhysicsManager* mgr2 = Physics::PhysicsManager::Get();
    mgr2->vf0C();
    s->mutex.Unlock();
    return result;
}
