#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
namespace Multithreading {

}

namespace Physics {
class PhysicsManager {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void Lock(bool enabled);
    virtual void Unlock();
    static PhysicsManager* Get();
};

class PhysicsScene {
public:
    int unk00;
    Multithreading::Mutex mutex;  // +0x04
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
    virtual float GetHeight();  // +0x40
};

class IPhysicsControllerCapsule {
public:
    virtual void vf00();
};

class PhysicsControllerCapsule : public Physics::IPhysicsControllerCapsule {
public:
    float GetHeight();
    PhysicsScene* scene;            // +0x04
    IPhysicsControllerShape* shape; // +0x08
};
}

// FUNCTION: 0x00837F00
float Physics::PhysicsControllerCapsule::GetHeight()
{
    scene->mutex.Lock(-1);
    PhysicsManager* mgr = PhysicsManager::Get();
    mgr->Lock(true);
    float h = shape->GetHeight();
    PhysicsScene* s = scene;
    mgr = PhysicsManager::Get();
    mgr->Unlock();
    s->mutex.Unlock();
    return h;
}
