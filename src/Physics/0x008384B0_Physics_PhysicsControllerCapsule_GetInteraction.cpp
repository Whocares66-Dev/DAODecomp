// Candidate for 0x008384B0 Physics::PhysicsControllerCapsule::GetInteraction. Check: python tools/daocheck.py <this file>

#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
namespace Multithreading {

}

namespace Physics {
class PhysicsManager {
public:
    static PhysicsManager* Get();
    virtual void vf00();
    virtual void vf04();
    virtual void Lock(unsigned char enabled);
    virtual void Unlock();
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
    virtual int GetInteraction();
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
    PhysicsScene* scene;      // +0x04
    IPhysicsControllerShape* shape; // +0x08
};
}

// FUNCTION: 0x008384B0
int Physics::PhysicsControllerCapsule::GetInteraction()
{
    scene->mutex.Lock(-1);
    Physics::PhysicsManager* mgr = Physics::PhysicsManager::Get();
    mgr->Lock(1);
    int result = shape->GetInteraction();
    Physics::PhysicsScene* s = scene;
    Physics::PhysicsManager::Get()->Unlock();
    s->mutex.Unlock();
    return result;
}
