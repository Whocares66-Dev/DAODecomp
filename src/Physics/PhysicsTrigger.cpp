#include "Physics/PhysicsTrigger.h"

void __cdecl operator delete(void *) throw();

// From src/Physics/0x00838DE0_Physics_PhysicsTrigger_PhysicsTrigger.cpp
// FUNCTION: 0x00838CC0 Physics::IPhysicsTrigger::~IPhysicsTrigger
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
#include "Physics/TriggerEventObjImp.h"
#ifndef WIN32
#define WIN32
#endif
#pragma push_macro("min")
#pragma push_macro("max")
#undef min
#undef max
#include <NxPhysics.h>
#pragma pop_macro("max")
#pragma pop_macro("min")
#include "Physics/PhysicsTriggerReport.h"
namespace Physics
{
inline TriggerEventObj::~TriggerEventObj()
{
}

unsigned int __cdecl FromNxTriggerFlags(unsigned int *);
class TriggerShape
{
  public:
    virtual void vf00();
    virtual void vf04(TriggerEventObjImp *, unsigned int, TriggerEventObjImp *, unsigned int, unsigned int);
};
} // namespace Physics
// FUNCTION: 0x00838EB0
void Physics::PhysicsTriggerReport::onTrigger(NxShape &a, NxShape &b, NxTriggerFlag flags)
{
    if (handler)
    {
        TriggerEventObjImp evA, evB;
        evA.shape = &a;
        evB.shape = &b;
        unsigned int f = FromNxTriggerFlags((unsigned int *)&flags);
        ((TriggerShape *)handler)->vf04(&evA, a.getGroupsMask().bits0, &evB, b.getGroupsMask().bits0, f);
    }
}
