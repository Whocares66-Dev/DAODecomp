#pragma once
// Physics::RaycastReportClosest: an NxUserRaycastReport that keeps the closest
// hit (onHit 0x00821F10).
#ifndef WIN32
#define WIN32
#endif
#pragma include_alias(                                                                                                 \
    "NxMat34.h",                                                                                                       \
    "C:/toolchains/physx281/PFiles/NVIDIA Corporation/NVIDIA PhysX SDK/v2.8.1/SDKs/Foundation/include/NxMat34.h")
#pragma push_macro("min")
#pragma push_macro("max")
#undef min
#undef max
#include "C:/toolchains/physx281/PFiles/NVIDIA Corporation/NVIDIA PhysX SDK/v2.8.1/SDKs/Physics/include/NxUserRaycastReport.h"
#pragma pop_macro("max")
#pragma pop_macro("min")
#include "Math/CollisionOutputParameter.h"

namespace Physics
{
class PhysicsActor;
class RaycastReportClosest : public NxUserRaycastReport
{
  public:
    // inline: PhysicsScene::RaycastClosestSegmentMasked 0x0082E1C0 builds it on
    // its stack
    RaycastReportClosest(void *o, unsigned a, unsigned b, float d)
        : result(static_cast<Math::CollisionOutputParameter *>(o)), includeMask(a), excludeMask(b), hitOwner(0),
          maxDistance(d), closestDistance(3.4028234663852886e+38f)
    {
    }
    virtual bool onHit(const NxRaycastHit &hit); // 0x00821F10

    Math::CollisionOutputParameter *result; // +0x4 (onHit 0x00821F10 fills it: flags +4, point, normal, ...)
    unsigned includeMask;                   // +0x8 (onHit: the shape's groups mask must share a bit)
    unsigned excludeMask;                   // +0xC (onHit: ... and share none with this)
    PhysicsActor *hitOwner;                 // +0x10 (onHit: GetActorOwner of the hit actor)
    float maxDistance;                      // +0x14
    float closestDistance;                  // +0x18 (onHit 0x00821F10 compares against it); extent
                                            // 0x1C
};
} // namespace Physics
