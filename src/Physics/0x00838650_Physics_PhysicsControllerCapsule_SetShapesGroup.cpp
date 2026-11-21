#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
namespace Multithreading {

}

namespace Physics {

class PhysicsManager {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08(int on);
    virtual void vf0C();
    static PhysicsManager* Get();
};

class IPhysicsShape {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08(int group);
};

class IPhysicsActor {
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
    virtual void vf48();
    virtual int vf4C();
    virtual IPhysicsShape** vf50();
};

class IPhysicsControllerShape {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual IPhysicsActor* vf18();
};

class PhysicsScene {
public:
    int pad0;
    Multithreading::Mutex mutex;  // +0x04
};

class IPhysicsControllerCapsule {
public:
};

class PhysicsControllerCapsule : public Physics::IPhysicsControllerCapsule {
public:
    virtual ~PhysicsControllerCapsule();
    virtual void GetMemoryFootprint(unsigned int* size, unsigned int* extra);
    virtual void vf08();
    virtual void QueueRelease();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual bool vf1C(const float* pos);
    virtual float* vf20(float* dst);
    virtual void vf24(float offset);
    virtual void vf28(int enabled);
    virtual void vf2C(int value);
    virtual int vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void SetUserObject(void* userObject);
    virtual void* GetUserObject();
    virtual void SetTrigger(int trigger);
    virtual void SetActorUserData(void* userData);
    virtual void SetActorGroup(int group);
    virtual void SetShapesGroup(int arg);
    virtual void SetGroupsMask(unsigned int mask);
    virtual void vf60();
    virtual float GetRadius();
    virtual bool SetRadius(float r);
    virtual float GetHeight();
    virtual bool SetHeight(float h);

    PhysicsScene* scene;              // +0x04
    IPhysicsControllerShape* shape;   // +0x08
};

}

// FUNCTION: 0x00838650
void Physics::PhysicsControllerCapsule::SetShapesGroup(int arg)
{
    scene->mutex.Lock(-1);
    PhysicsManager* mgr = PhysicsManager::Get();
    mgr->vf08(1);
    IPhysicsActor* actor = shape->vf18();
    IPhysicsShape** shapes;
    unsigned int count = actor->vf4C();
    actor = shape->vf18();
    shapes = actor->vf50();
    unsigned int i;
    i = count;
    while (i--) {
        shapes[i]->vf08(arg);
    }
    PhysicsScene* s = scene;
    mgr = PhysicsManager::Get();
    mgr->vf0C();
    s->mutex.Unlock();
}
