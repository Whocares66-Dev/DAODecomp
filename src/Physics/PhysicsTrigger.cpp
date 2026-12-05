// The original translation unit of the object 0x00838CF0..0x00838E60 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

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

} // namespace Physics
#define FromNxVec3(v) (reinterpret_cast<Vector3f(__cdecl *)(const NxVec3 &)>(&Physics::ToNxVec3)(v))
#include "Physics/PhysicsTriggerReport.h"
#include "Physics/PhysicsControllerCapsule.h"
#include "Physics/TriggerEventObj.h"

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
        linearVelocity = FromNxVec3(shape->getActor().getLinearVelocity());
    }
    else
    {
        linearVelocity.x = 0.0f;
        linearVelocity.y = 0.0f;
        linearVelocity.z = 0.0f;
    }
    groupsMaskBits0 = shape->getGroupsMask().bits0;
    globalPosition = FromNxVec3(shape->getActor().getGlobalPosition());
}

// FUNCTION: 0x00838DC0
Physics::PhysicsTriggerReport::PhysicsTriggerReport()
{
    handler = 0;
}

Physics::TriggerEventObjImp *CreateTriggerEventObjImpForVerification();

// From src/Physics/0x00838DD0_Physics_TriggerEventObj_TriggerEventObj.cpp
// FUNCTION: 0x00838DD0
inline Physics::TriggerEventObj::~TriggerEventObj()
{
}

// folded in the exe with Stub::SetDword_0x4 (0x00837BF0)
__declspec(noinline) void Physics::PhysicsTriggerReport::SetHandler(void *h)
{
    handler = h;
}

// folded in the exe with Stub::SetDword_0x4 (0x00837BF0)
__declspec(noinline) void Physics::ControllerUserSlot::SetUserObject(void *obj)
{
    userObject = obj;
}

// folded in the exe with Stub::GetDword_0x4 (0x00A222A0)
__declspec(noinline) void *Physics::ControllerUserSlot::GetUserObject()
{
    return userObject;
}

// FUNCTION: 0x00838DE0
Physics::PhysicsTrigger::PhysicsTrigger(int p)
{
    unk4 = p;
}

#pragma inline_depth(0)
void dao_emit_TriggerEventObj_dtor(Physics::TriggerEventObj *p)
{
    p->Physics::TriggerEventObj::~TriggerEventObj();
}

#pragma inline_depth()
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
