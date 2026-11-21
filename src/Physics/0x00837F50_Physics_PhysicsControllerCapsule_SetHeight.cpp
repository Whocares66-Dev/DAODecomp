#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
namespace Multithreading {

}

namespace Physics {
class PhysicsManager {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void Lock(bool enable);
    virtual void vf0C();
    static PhysicsManager* Get();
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
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual bool vf48(float h);
};

class PhysicsScene {
public:
    char pad0[4];
    Multithreading::Mutex mutex;  // +0x04
};

class PhysicsControllerCapsule {
public:
    virtual void vf00();
    bool SetHeight(float h);
    PhysicsScene* scene;            // +0x04
    IPhysicsControllerShape* shape; // +0x08
};
}

// FUNCTION: 0x00837F50
bool Physics::PhysicsControllerCapsule::SetHeight(float h)
{
    scene->mutex.Lock(-1);
    PhysicsManager* mgr = PhysicsManager::Get();
    mgr->Lock(true);
    bool ok = shape->vf48(h);
    PhysicsScene* s = scene;
    PhysicsManager* mgr2 = PhysicsManager::Get();
    mgr2->vf0C();
    s->mutex.Unlock();
    return ok;
}
