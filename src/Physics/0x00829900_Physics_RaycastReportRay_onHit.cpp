#ifndef WIN32
#define WIN32
#endif
#include "Physics/PhysicsObject.h"
#include <NxPhysics.h>
#include "CWalkHitInfo.h"

inline Math::CollisionOutputParameter::~CollisionOutputParameter() {}

template<> void std::vector<Math::CollisionOutputParameter>::push_back(const Math::CollisionOutputParameter&);

struct __declspec(align(16)) Vec3 {
    float x, y, z;
    ~Vec3() {}
};

namespace Physics {
unsigned GetActorObjectId(NxActor*);
void* GetActorOwner(NxActor*);
int GetActorRoomId(NxActor*);
int GetActorSoundMaterial(NxActor*);
Vec3 ToNxVec3(const NxVec3&);

class RaycastReportRay : public NxUserRaycastReport {
public:
    virtual bool onHit(const NxRaycastHit& hit);
    std::vector<Math::CollisionOutputParameter>* results;
    std::vector<unsigned>* ignored;
};

__forceinline void SetPoint(Math::CollisionOutputParameter& out, const Vec3& v)
{
    out.unk8.x = v.x;
    out.unk8.y = v.y;
    out.unk8.z = v.z;
    out.unk4 |= 1;
}

__forceinline void SetNormal(Math::CollisionOutputParameter& out, const Vec3& v)
{
    out.unk14.x = v.x;
    out.unk14.y = v.y;
    out.unk14.z = v.z;
    out.unk4 |= 2;
}

// FUNCTION: 0x00829900
bool RaycastReportRay::onHit(const NxRaycastHit& hit)
{
    bool found = false;
    NxActor& actor = hit.shape->getActor();
    actor.getName();
    actor.getGroup();
    unsigned id = GetActorObjectId(&actor);
    if (ignored && id != ~0u) {
        for (std::vector<unsigned>::iterator it = ignored->begin(); !found && it != ignored->end(); ++it) {
            if (*it == id) found = true;
        }
    }
    if (!found) {
        Math::CollisionOutputParameter storage;
        Math::CollisionOutputParameter* __restrict record = &storage;
        void* owner = GetActorOwner(&actor);
        if (owner) {
            typedef unsigned (__thiscall *GetOwnerValue)(void*);
            unsigned value = ((GetOwnerValue)(*(void***)owner)[18])(owner);
            record->unk24 = value;
            record->unk4 |= 8;
        }
        SetPoint(*record, ToNxVec3(hit.worldImpact));
        SetNormal(*record, ToNxVec3(hit.worldNormal));
        unsigned mask = hit.shape->getGroupsMask().bits0;
        record->unk20 = mask;
        record->unk4 |= 4;
        record->unk28 = id;
        record->unk4 |= 16;
        record->unk34 = GetActorRoomId(&actor);
        record->unk38 = GetActorSoundMaterial(&actor);
        results->push_back(*record);
    }
    return true;
}
}
