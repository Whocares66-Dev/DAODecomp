#pragma once
// Drafted by tools/gen_headers.py for Physics::RaycastReportRay: verify and
// fix; every line is from what matched files prove. sizeof 0xC (structs.csv /
// matched files), 0 virtual slots own, 0 overrides.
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
#include <NxUserRaycastReport.h>
#pragma pop_macro("max")
#pragma pop_macro("min")
#include <stddef.h>
#include <vector>
#include "Math/CollisionOutputParameter.h"

namespace Physics
{
class RaycastReportRay : public NxUserRaycastReport
{
  public:
    // inline: PhysicsScene::RaycastAllRay 0x0082E830 builds it on its stack
    // (vftable, the result list, 0)
    RaycastReportRay(int hits)
        : results(reinterpret_cast<std::vector<Math::CollisionOutputParameter> *>(hits)), ignored(0)
    {
    }
    virtual bool onHit(const NxRaycastHit &hit); // slot 0, 0x00829900

    // onHit 0x00829900 push_backs one record per hit
    // (std::vector<Math::CollisionOutputParameter>::push_back 0x00539F50)
    std::vector<Math::CollisionOutputParameter> *results; // +0x4
    std::vector<unsigned> *ignored;                       // +0x8 (onHit: hits on an actor whose object
                                                          // id is listed are skipped)
};
} // namespace Physics
typedef char Physics__RaycastReportRay_off_results[offsetof(Physics::RaycastReportRay, results) == 0x4 ? 1 : -1];
typedef char Physics__RaycastReportRay_off_ignored[offsetof(Physics::RaycastReportRay, ignored) == 0x8 ? 1 : -1];
typedef char Physics__RaycastReportRay_size[sizeof(Physics::RaycastReportRay) == 0xC ? 1 : -1];
