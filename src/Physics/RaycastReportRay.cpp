#include "Physics/RaycastReportRay.h"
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

static __forceinline void SetRayHitPoint(Math::CollisionOutputParameter &out, const Vector3f &v)
{
    out.point.x = v.x;
    out.point.y = v.y;
    out.point.z = v.z;
    out.writtenFields |= 1;
}

static __forceinline void SetRayHitNormal(Math::CollisionOutputParameter &out, const Vector3f &v)
{
    out.normal.x = v.x;
    out.normal.y = v.y;
    out.normal.z = v.z;
    out.writtenFields |= 2;
}

// FUNCTION: 0x00829900
bool Physics::RaycastReportRay::onHit(const NxRaycastHit &hit)
{
    bool found = false;
    NxActor &actor = hit.shape->getActor();
    actor.getName();
    actor.getGroup();
    unsigned id = GetActorObjectId(&actor);
    if (ignored && id != ~0u)
    {
        for (std::vector<unsigned>::iterator it = ignored->begin(); !found && it != ignored->end(); ++it)
        {
            if (*it == id)
                found = true;
        }
    }
    if (!found)
    {
        Math::CollisionOutputParameter storage;
        Math::CollisionOutputParameter *__restrict record = &storage;
        PhysicsActor *owner = GetActorOwner(&actor);
        if (owner)
        {
            ISimulatable *value = owner->GetOwnerSimulatable();
            record->ownerSimulatable = value;
            record->writtenFields |= 8;
        }
        SetRayHitPoint(*record, reinterpret_cast<Vector3f(__cdecl *)(const NxVec3 &)>(&ToNxVec3)(hit.worldImpact));
        SetRayHitNormal(*record, reinterpret_cast<Vector3f(__cdecl *)(const NxVec3 &)>(&ToNxVec3)(hit.worldNormal));
        unsigned mask = hit.shape->getGroupsMask().bits0;
        record->collisionMask = mask;
        record->writtenFields |= 4;
        record->objectId = id;
        record->writtenFields |= 16;
        record->roomId = GetActorRoomId(&actor);
        record->soundMaterial = GetActorSoundMaterial(&actor);
        results->push_back(*record);
    }
    return true;
}
