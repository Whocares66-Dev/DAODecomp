#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
namespace Multithreading {

}

namespace Physics {
class PhysicsManager {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08(int enable);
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
    virtual void vf20(int enabled);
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
    virtual void unk10();
    virtual void unk14();
    virtual void unk18();
    virtual void unk1C();
    virtual void unk20();
    virtual void unk24();
    virtual void SetCollisionEnabled(int enabled);
    PhysicsScene* scene;            // +0x04
    IPhysicsControllerShape* shape; // +0x08
};
}

// FUNCTION: 0x00838410
void Physics::PhysicsControllerCapsule::SetCollisionEnabled(int enabled)
{
    scene->mutex.Lock(-1);
    PhysicsManager::Get()->vf08(1);
    shape->vf20(enabled);
    PhysicsScene* s = scene;
    PhysicsManager::Get()->vf0C();
    s->mutex.Unlock();
}
