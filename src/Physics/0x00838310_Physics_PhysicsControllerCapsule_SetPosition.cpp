#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
namespace Multithreading {

}

namespace Physics {
class PhysicsManager {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void Lock(int value);   // slot 2 (+0x8)
    virtual void Unlock();          // slot 3 (+0xC)
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    static PhysicsManager* Get();
};

class PhysicsScene {
public:
    int unk00;
    Multithreading::Mutex mutex;    // +0x04
};

class IPhysicsControllerShape {
public:
    virtual void vf00();
    virtual void vf04();
    virtual bool SetPosition(double* p);  // slot 2 (+0x8)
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
    virtual bool SetPosition(const float* pos);  // slot 7 (+0x1C)
    PhysicsScene* scene;              // +0x04
    IPhysicsControllerShape* shape;   // +0x08
};
}

namespace Physics {
double* ToNxExtendedVec3(double* out, const float* in);
}

// FUNCTION: 0x00838310
bool Physics::PhysicsControllerCapsule::SetPosition(const float* pos)
{
    scene->mutex.Lock(-1);
    Physics::PhysicsManager* mgr = Physics::PhysicsManager::Get();
    mgr->Lock(1);
    double buf[3];
    bool result = shape->SetPosition(Physics::ToNxExtendedVec3(buf, pos));
    PhysicsScene* s = scene;
    mgr = Physics::PhysicsManager::Get();
    mgr->Unlock();
    s->mutex.Unlock();
    return result;
}
