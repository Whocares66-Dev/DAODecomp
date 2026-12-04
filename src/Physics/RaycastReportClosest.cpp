#include "Physics/RaycastReportClosest.h"
#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>
#include "Math/Vector3f.h"
#include "Math/Vector4f.h"
#include "Physics/PhysicsActor.h"

namespace Physics
{
PhysicsActor *__cdecl GetActorOwner(NxActor *actor);   // 0x0081C4C0
int __cdecl GetActorSoundMaterial(NxActor *actor);     // 0x0081C4F0
int __cdecl GetActorRoomId(NxActor *actor);            // 0x0081C560
unsigned int __cdecl GetActorObjectId(NxActor *actor); // 0x0081C970
NxVec3 __cdecl ToNxVec3(const float *v);               // 0x00837A40
} // namespace Physics

static __forceinline void SetHitPoint(Math::CollisionOutputParameter *out, const Vector3f &v)
{
    Math::CollisionOutputParameter::Point3 &pt = out->point;
    pt.x = v.x;
    pt.y = v.y;
    pt.z = v.z;
    out->writtenFields |= 1;
}

static __forceinline void SetHitNormal(Math::CollisionOutputParameter *out, const Vector3f &v)
{
    Math::CollisionOutputParameter::Point3 &pt = out->normal;
    pt.x = v.x;
    pt.y = v.y;
    pt.z = v.z;
    out->writtenFields |= 2;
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
            result->physicsActor = (int)hitOwner;
            ISimulatable *v = hitOwner->GetOwnerSimulatable();
            Math::CollisionOutputParameter *rec = result;
            rec->writtenFields |= 8;
            rec->ownerSimulatable = v;
        }
        SetHitPoint(result, reinterpret_cast<Vector3f(__cdecl *)(const NxVec3 &)>(&ToNxVec3)(hit.worldImpact));
        SetHitNormal(result, reinterpret_cast<Vector3f(__cdecl *)(const NxVec3 &)>(&ToNxVec3)(hit.worldNormal));
        Math::CollisionOutputParameter *rec;
        unsigned cv = hit.shape->getGroupsMask().bits0;
        rec = result;
        rec->writtenFields |= 4;
        rec->collisionMask = cv;
        unsigned id = GetActorObjectId(actor);
        rec = result;
        rec->writtenFields |= 16;
        rec->objectId = id;
        result->roomId = GetActorRoomId(actor);
        result->soundMaterial = GetActorSoundMaterial(actor);
    }
    return true;
}
