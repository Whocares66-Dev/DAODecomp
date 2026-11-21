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

class PhysicsScene {
public:
    int unk00;
    Multithreading::Mutex mutex;   // +0x04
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
    virtual void vf1C(float value);
    virtual void SetCollision(unsigned char enabled);
};

class IPhysicsControllerCapsule {
public:
    virtual void vf00();
};

class PhysicsControllerCapsule : public Physics::IPhysicsControllerCapsule {
public:
    void SetStepOffset(float offset);
    PhysicsScene* scene;      // +0x04
    IPhysicsControllerShape* shape; // +0x08
};
}

// FUNCTION: 0x00837DD0
void Physics::PhysicsControllerCapsule::SetStepOffset(float offset)
{
    scene->mutex.Lock(-1);
    PhysicsManager* m = PhysicsManager::Get();
    m->vf08(1);
    shape->vf1C(offset);
    PhysicsScene* s = scene;
    m = PhysicsManager::Get();
    m->vf0C();
    s->mutex.Unlock();
}
