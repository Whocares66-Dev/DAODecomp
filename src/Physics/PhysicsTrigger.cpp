// The original translation unit of the object 0x00838CF0..0x00838E60 (tools/tu_map.py; one object with
// 0x00838E60..0x00838FF0: GetActorUserData, the deleting destructors and onTrigger, whose only out-of-line helper
// ~TriggerEventObj 0x00838DD0 and TriggerEventObjImp's vftable 0x00B27780 sit in this object), functions in exe order
// (tools/tu_restore.py).

#include "PCH/PhysicsPCH.h"
#ifndef WIN32
#define WIN32
#endif
#include "Physics/PhysicsTrigger.h"

void __cdecl operator delete(void *) throw();

#include "Physics/TriggerEventObjImp.h"
#pragma push_macro("min")
#pragma push_macro("max")
#undef min
#undef max
#include <NxPhysics.h>
#pragma pop_macro("max")
#pragma pop_macro("min")

namespace Physics
{
NxVec3 __cdecl ToNxVec3(const float *src);
Vector3f __cdecl ToNxVec3(const NxVec3 &v);

} // namespace Physics
#include "Physics/PhysicsTriggerReport.h"
#include "Physics/PhysicsControllerCapsule.h"
#include "Physics/TriggerEventObj.h"
namespace Graphics { class IMemoryFootprint; }

// From src/Physics/0x00838DE0_Physics_PhysicsTrigger_PhysicsTrigger.cpp
// FUNCTION: 0x00838CC0 Physics::IPhysicsTrigger::~IPhysicsTrigger
// From src/Physics/0x00838CF0_Physics_TriggerEventObjImp_ReadShape.cpp
// FUNCTION: 0x00838CF0
void Physics::TriggerEventObjImp::ReadShape()
{
    actor = &shape->getActor();
    actorGroup = shape->getActor().getGroup();
    if (shape->getActor().isDynamic())
    {
        linearVelocity = ToNxVec3(shape->getActor().getLinearVelocity());
    }
    else
    {
        linearVelocity.x = 0.0f;
        linearVelocity.y = 0.0f;
        linearVelocity.z = 0.0f;
    }
    groupsMaskBits0 = shape->getGroupsMask().bits0;
    globalPosition = ToNxVec3(shape->getActor().getGlobalPosition());
}

// FUNCTION: 0x00838DC0
Physics::PhysicsTriggerReport::PhysicsTriggerReport()
{
    handler = 0;
}

// The evA/evB unwind funclets of onTrigger (0x00838EB0) call it out of line.
// FUNCTION: 0x00838DD0 Physics::TriggerEventObj::~TriggerEventObj

// folded in the exe with Stub::SetDword_0x4 (0x00837BF0)
void Physics::PhysicsTriggerReport::SetHandler(void *h)
{
    handler = h;
}

// folded in the exe with Stub::SetDword_0x4 (0x00837BF0)
void Physics::ControllerUserSlot::SetUserObject(Graphics::IMemoryFootprint *obj)
{
    userObject = obj;
}

// folded in the exe with Stub::GetDword_0x4 (0x00A222A0)
Graphics::IMemoryFootprint *Physics::ControllerUserSlot::GetUserObject()
{
    return userObject;
}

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

namespace Physics
{
unsigned int __cdecl FromNxTriggerFlags(unsigned int *);

class TriggerShape
{
  public:
    virtual void vf00();
    virtual void vf04(TriggerEventObjImp *, unsigned int, TriggerEventObjImp *, unsigned int, unsigned int);
};

} // namespace Physics

// FUNCTION: 0x00838E80
void *Physics::TriggerEventObjImp::GetActorUserData()
{
    if (actor != 0)
    {
        return actor->userData;
    }
    return 0;
}

// FUNCTION: 0x00838E90
Physics::PhysicsTrigger *Physics::PhysicsTrigger::ScalarDelete(unsigned char flags)
{
    this->PhysicsTrigger::~PhysicsTrigger();
    if (flags & 1)
        operator delete(this);
    return this;
}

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
