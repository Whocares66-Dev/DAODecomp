#include "Physics/RaycastReportClosest.h"
#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>
#include "Math/Vector3f.h"
#include "Physics/PhysicsActor.h"

namespace Physics
{
PhysicsActor *__cdecl GetActorOwner(NxActor *actor);   // 0x0081C4C0
int __cdecl GetActorSoundMaterial(NxActor *actor);     // 0x0081C4F0
int __cdecl GetActorRoomId(NxActor *actor);            // 0x0081C560
unsigned int __cdecl GetActorObjectId(NxActor *actor); // 0x0081C970
Vector3f ToNxVec3(const NxVec3 &v);                    // 0x00837A40
} // namespace Physics

static __forceinline void SetHitPoint(Math::CollisionOutputParameter *out, const Vector3f &v)
{
    out->point.CopyFrom(reinterpret_cast<const Math::CollisionOutputParameter::Point3 &>(v));
    out->i4 |= 1;
}

static __forceinline void SetHitNormal(Math::CollisionOutputParameter *out, const Vector3f &v)
{
    out->normal.CopyFrom(reinterpret_cast<const Math::CollisionOutputParameter::Point3 &>(v));
    out->i4 |= 2;
}

// FUNCTION: 0x00821F10
bool Physics::RaycastReportClosest::onHit(const NxRaycastHit &hit)
{
    if (!(hit.distance < maxDistance))
        return true;
    if (!(hit.distance < closestDistance))
        return true;
    if ((hit.shape->getGroupsMask().bits0 & includeMask) && !(hit.shape->getGroupsMask().bits0 & excludeMask) &&
        hit.shape->userData)
    {
        closestDistance = hit.distance;
        NxActor *actor = &hit.shape->getActor();
        hitOwner = GetActorOwner(actor);
        if (hitOwner)
        {
            result->i3C = (int)hitOwner;
            int v = hitOwner->GetOwnerSimulatable();
            Math::CollisionOutputParameter *rec = result;
            rec->i4 |= 8;
            rec->i24 = v;
        }
        SetHitPoint(result, ToNxVec3(hit.worldImpact));
        SetHitNormal(result, ToNxVec3(hit.worldNormal));
        Math::CollisionOutputParameter *rec;
        unsigned cv = hit.shape->getGroupsMask().bits0;
        rec = result;
        rec->i4 |= 4;
        rec->i20 = cv;
        unsigned id = GetActorObjectId(actor);
        rec = result;
        rec->i4 |= 16;
        rec->i28 = id;
        result->i34 = GetActorRoomId(actor);
        result->i38 = GetActorSoundMaterial(actor);
    }
    return true;
}
