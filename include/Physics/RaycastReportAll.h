#pragma once
// Drafted by tools/gen_headers.py for Physics::RaycastReportAll: verify and
// fix; every line is from what matched files prove. sizeof 0x34 (structs.csv /
// matched files), 0 virtual slots own, 0 overrides.
#ifndef WIN32
#define WIN32
#endif
#pragma push_macro("min")
#pragma push_macro("max")
#undef min
#undef max
#include <NxUserRaycastReport.h>
#include <NxRay.h>
#pragma pop_macro("max")
#pragma pop_macro("min")
#include <stddef.h>
#include <vector>
#include "Math/CollisionOutputParameter.h"
#include "Math/Vector4f.h"

namespace Physics
{
class IPhysicsActor;
class RaycastReportAll : public NxUserRaycastReport
{
  public:
    virtual bool onHit(const NxRaycastHit &hits); // slot 0, 0x00828400
    RaycastReportAll(std::vector<Math::CollisionOutputParameter> *hits, float distance, unsigned include, unsigned exclude, const NxRay *segmentRay,
                     bool edgeAngle); // 0x00822070
    float AngleToSphereEdgeDegrees(const Math::Vector4f *start, const Math::Vector4f *end, const Math::Vector4f *point,
                                   float distance); // 0x008220D0

    std::vector<Math::CollisionOutputParameter> *results; // +0x4
    unsigned includeMask;                                 // +0x8
    unsigned excludeMask;                                 // +0xC
    IPhysicsActor *hitOwner;                               // +0x10
    float maxDistance;                                    // +0x14
    NxRay ray;                                            // +0x18
    bool computeEdgeAngle;                                // +0x30
    bool pad_0031, pad_0032,
        pad_0033; // +0x31 to the end, nothing proves a field (scalars, not
                  // char[], to avoid /GS cookie)
};
} // namespace Physics
typedef char Physics__RaycastReportAll_off_results[offsetof(Physics::RaycastReportAll, results) == 0x4 ? 1 : -1];
typedef char
    Physics__RaycastReportAll_off_includeMask[offsetof(Physics::RaycastReportAll, includeMask) == 0x8 ? 1 : -1];
typedef char
    Physics__RaycastReportAll_off_excludeMask[offsetof(Physics::RaycastReportAll, excludeMask) == 0xC ? 1 : -1];
typedef char Physics__RaycastReportAll_off_hitOwner[offsetof(Physics::RaycastReportAll, hitOwner) == 0x10 ? 1 : -1];
typedef char
    Physics__RaycastReportAll_off_maxDistance[offsetof(Physics::RaycastReportAll, maxDistance) == 0x14 ? 1 : -1];
typedef char Physics__RaycastReportAll_off_ray[offsetof(Physics::RaycastReportAll, ray) == 0x18 ? 1 : -1];
typedef char
    Physics__RaycastReportAll_off_computeEdgeAngle[offsetof(Physics::RaycastReportAll, computeEdgeAngle) == 0x30 ? 1
                                                                                                                 : -1];
typedef char Physics__RaycastReportAll_size[sizeof(Physics::RaycastReportAll) == 0x34 ? 1 : -1];
