#include "Physics/PhysicsTrigger.h"

void __cdecl operator delete(void *) throw();

// From src/Physics/0x00838DE0_Physics_PhysicsTrigger_PhysicsTrigger.cpp
// FUNCTION: 0x00838DE0
Physics::PhysicsTrigger::PhysicsTrigger(int p)
{
    unk4 = p;
}

// From src/Physics/0x00838E00_Physics_PhysicsTrigger_PhysicsTrigger.cpp
// FUNCTION: 0x00838E00
Physics::PhysicsTrigger::~PhysicsTrigger()
{
    delete (Physics::IPhysicsTrigger *)unk4;
}

// From
// src/Physics/0x00838E90_Physics_PhysicsTrigger_scalardeletingdestructor.cpp
// FUNCTION: 0x00838E90
Physics::PhysicsTrigger *Physics::PhysicsTrigger::ScalarDelete(unsigned char flags)
{
    this->PhysicsTrigger::~PhysicsTrigger();
    if (flags & 1)
        operator delete(this);
    return this;
}

// From src/Physics/0x00838EB0_Physics_PhysicsTriggerReport_onTrigger.cpp
#include "Physics/TriggerEventObjImp.h" // verified class header (tools/adopt.py)
// TriggerEventObjImp.h also declares the base. Isolate the repeated
// declaration.
namespace StandaloneHeader
{
#include "Physics/TriggerEventObj.h" // verified class header (tools/adopt.py)
}
#ifndef WIN32
#define WIN32
#endif
#include <NxUserContactReport.h>
#include <new>
namespace Physics
{
inline TriggerEventObj::~TriggerEventObj()
{
}

__declspec(align(16)) struct LocalTriggerEvent
{
    unsigned storage[sizeof(TriggerEventObjImp) / sizeof(unsigned)];
    TriggerEventObjImp &get()
    {
        return *reinterpret_cast<TriggerEventObjImp *>(storage);
    }
    LocalTriggerEvent()
    {
        TriggerEventObjImp &event = *new (storage) TriggerEventObjImp;
        event.linearVelocity.x = 0.0f;
        event.linearVelocity.y = 0.0f;
        event.linearVelocity.z = 0.0f;
        event.globalPosition.x = 0.0f;
        event.globalPosition.y = 0.0f;
        event.globalPosition.z = 0.0f;
    }
    ~LocalTriggerEvent()
    {
        get().TriggerEventObjImp::~TriggerEventObjImp();
    }
};

unsigned int __cdecl FromNxTriggerFlags(unsigned int *);
class TriggerShape
{
  public:
    virtual void vf00();
    virtual void vf04(TriggerEventObjImp *, unsigned int, TriggerEventObjImp *, unsigned int, unsigned int);
};
class PhysicsTriggerReport : public NxUserTriggerReport
{
  public:
    virtual void onTrigger(NxShape &a, NxShape &b, NxTriggerFlag flags);
    TriggerShape *unk4;
};
} // namespace Physics
// FUNCTION: 0x00838EB0
void Physics::PhysicsTriggerReport::onTrigger(NxShape &a, NxShape &b, NxTriggerFlag flags)
{
    if (unk4)
    {
        LocalTriggerEvent aStorage, bStorage;
        TriggerEventObjImp &evA = aStorage.get();
        TriggerEventObjImp &evB = bStorage.get();
        evA.shape = reinterpret_cast<PhysicsObjectStandIn *>(&a);
        evB.shape = reinterpret_cast<PhysicsObjectStandIn *>(&b);
        unsigned int f = FromNxTriggerFlags((unsigned int *)&flags);
        unk4->vf04(&evA, a.getGroupsMask().bits0, &evB, b.getGroupsMask().bits0, f);
    }
}
