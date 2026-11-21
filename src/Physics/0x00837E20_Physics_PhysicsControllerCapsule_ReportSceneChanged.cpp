#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
namespace Multithreading {

}

namespace Physics {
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
};

class PhysicsManager {
public:
    static PhysicsManager* Get();
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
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
    virtual void vf08();
    virtual void QueueRelease();
    void ReportSceneChanged();
    PhysicsScene* scene;      // +0x04
    IPhysicsControllerShape* shape; // +0x08
};
}

// FUNCTION: 0x00837E20
void Physics::PhysicsControllerCapsule::ReportSceneChanged()
{
    shape->vf2C();
    PhysicsScene* s = scene;
    PhysicsManager* mgr = PhysicsManager::Get();
    mgr->vf0C();
    s->mutex.Unlock();
}
