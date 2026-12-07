#include "PCH/PhysicsPCH.h"
#include "Math/MathEpsilon.h"
#include "Physics/PhysicsContactReport.h"
#include <vector>
#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>

namespace Physics
{
class PhysicsActor;
PhysicsActor *__cdecl GetActorOwner(NxActor *actor); // 0x0081C4C0
NxVec3 __cdecl ToNxVec3(const float *src);           // 0x00837A40
} // namespace Physics

static __forceinline void SetContactVec(Physics::ContactVec3 &dst, const NxVec3 &v)
{
    dst.x = v.x;
    dst.y = v.y;
    dst.z = v.z;
}

// From
// src/Physics/0x0083A0D0_Physics_PhysicsContactReport_PhysicsContactReport.cpp
// FUNCTION: 0x0083A0D0
Physics::PhysicsContactReport::~PhysicsContactReport()
{
}

// From
// src/Physics/0x0083A110_Physics_PhysicsContactReport_PhysicsContactReport.cpp
// FUNCTION: 0x0083A110
Physics::PhysicsContactReport::PhysicsContactReport()
{
}

// folded into Stub::ReturnTrue_8 0x00821560
bool Physics::PhysicsContactReport::AcceptContactPair(NxContactPair &pair, NxU32 events)
{
    return true;
}

// FUNCTION: 0x0083A170
void Physics::PhysicsContactReport::onContactNotify(NxContactPair &pair, NxU32 events)
{
    if (!AcceptContactPair(pair, events))
        return;
    NxContactStreamIterator it(pair.stream);
    while (it.goNextPair())
    {
        while (it.goNextPatch())
        {
            Contact rec;
            SetContactVec(rec.normal, ToNxVec3(&it.getPatchNormal().x));
            while (it.goNextPoint())
            {
                rec.ownerA = GetActorOwner(pair.actors[0]);
                rec.ownerB = GetActorOwner(pair.actors[1]);
                SetContactVec(rec.point, ToNxVec3(&it.getPoint().x));
                contacts.push_back(rec);
            }
        }
    }
}
