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
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual int* vf14();            // slot 5 (+0x14): returns 6 dwords (3 doubles)
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual bool SetRadius(float r);  // slot 15 (+0x3C)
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
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void SetUserObject(void* userObject);
    virtual void* GetUserObject();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void SetGroupsMask();
    virtual void vf60();
    virtual void GetRadius();
    virtual bool SetRadius(float r);  // slot 26 (+0x68)
    virtual void vf6C();
    virtual void vf70();
    virtual float* GetDebugPosition(float* dst);  // slot 8 (+0x20)
    PhysicsScene* scene;              // +0x04
    IPhysicsControllerShape* shape;   // +0x08
};

float* ToNxVec3FromDoubles(float* dst, const double* src);
}

struct DebugPosBuf {
    int d0, d1, d2, d3, d4, d5;
};

// FUNCTION: 0x00838380
float* Physics::PhysicsControllerCapsule::GetDebugPosition(float* dst)
{
    scene->mutex.Lock(-1);
    Physics::PhysicsManager* mgr = Physics::PhysicsManager::Get();
    mgr->Lock(1);
    int* src = shape->vf14();
    DebugPosBuf buf;
    buf.d0 = src[0];
    buf.d1 = src[1];
    buf.d2 = src[2];
    buf.d3 = src[3];
    buf.d4 = src[4];
    buf.d5 = src[5];
    PhysicsScene* s = scene;
    mgr = Physics::PhysicsManager::Get();
    mgr->Unlock();
    s->mutex.Unlock();
    Physics::ToNxVec3FromDoubles(dst, (const double*)&buf);
    return dst;
}
