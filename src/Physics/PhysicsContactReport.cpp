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
            float normal[3];
            const float *n =
                reinterpret_cast<float *(__cdecl *)(float *, const float *)>(&ToNxVec3)(normal, &it.getPatchNormal().x);
            rec.normal.x = n[0];
            rec.normal.y = n[1];
            rec.normal.z = n[2];
            while (it.goNextPoint())
            {
                rec.ownerA = GetActorOwner(pair.actors[0]);
                rec.ownerB = GetActorOwner(pair.actors[1]);
                float point[3];
                const float *p =
                    reinterpret_cast<float *(__cdecl *)(float *, const float *)>(&ToNxVec3)(point, &it.getPoint().x);
                rec.point.x = p[0];
                rec.point.y = p[1];
                rec.point.z = p[2];
                contacts.push_back(rec);
            }
        }
    }
}
