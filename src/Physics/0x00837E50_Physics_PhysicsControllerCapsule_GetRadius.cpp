#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
namespace Multithreading {

}

namespace Physics {
class PhysicsManager {
public:
    static PhysicsManager* Get();
    virtual void vf00();
    virtual void vf04();
    virtual void Lock(int a);
    virtual void Unlock();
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
    virtual float vf38();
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
    PhysicsScene* scene;      // +0x04
    IPhysicsControllerShape* shape; // +0x08
    unsigned char flag0C, flag0D, flag0E;
    unsigned char flag0F;     // +0x0F
    float GetRadius();
};
}

// FUNCTION: 0x00837E50
float Physics::PhysicsControllerCapsule::GetRadius()
{
    scene->mutex.Lock(-1);
    PhysicsManager* mgr = PhysicsManager::Get();
    mgr->Lock(1);
    float r = shape->vf38();
    PhysicsScene* s = scene;
    mgr = PhysicsManager::Get();
    mgr->Unlock();
    s->mutex.Unlock();
    return r;
}
