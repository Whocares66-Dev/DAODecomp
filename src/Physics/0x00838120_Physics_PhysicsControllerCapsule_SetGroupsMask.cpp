// Candidate for 0x00838120 Physics::PhysicsControllerCapsule::SetGroupsMask.

#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
struct SetMaskArgs {
    unsigned int w0;
    unsigned int w1;
    unsigned int w2;
    unsigned int w3;
};

struct MaskTarget {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
    virtual void slot20();
    virtual void slot21();
    virtual void slot22();
    virtual void slot23();
    virtual void slot24();
    virtual void slot25();
    virtual void slot26();
    virtual void slot27();
    virtual void slot28();
    virtual void slot29();
    virtual void slot30();
    virtual void slot31();
    virtual void slot32();
    virtual void slot33();
    virtual void slot34();
    virtual void SetGroupsMaskBits(SetMaskArgs* args);
};

struct MaskHolder {
    MaskTarget* target;
};

struct MaskSource {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
    virtual MaskHolder* GetMaskHolder();
};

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

class PhysicsScene {
public:
    int pad0;
    Multithreading::Mutex mutex;  // +4
};

class IPhysicsControllerShape {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual MaskSource* GetMaskSource();  // slot 6 (+0x18)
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
    virtual void SetGroupsMask(unsigned int mask);  // slot 23 (+0x5C)
    PhysicsScene* scene;              // +0x04
    IPhysicsControllerShape* shape;   // +0x08
};
}

// FUNCTION: 0x00838120
void Physics::PhysicsControllerCapsule::SetGroupsMask(unsigned int mask)
{
    SetMaskArgs args;
    args.w0 = mask;
    args.w1 = 0;
    args.w2 = 0;
    args.w3 = 0;
    scene->mutex.Lock(-1);
    PhysicsManager* mgr = PhysicsManager::Get();
    mgr->vf08(1);
    MaskSource* src = shape->GetMaskSource();
    MaskHolder* holder = src->GetMaskHolder();
    holder->target->SetGroupsMaskBits(&args);
    PhysicsScene* s = scene;
    mgr = PhysicsManager::Get();
    mgr->vf0C();
    s->mutex.Unlock();
}
