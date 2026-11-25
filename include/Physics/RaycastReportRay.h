#pragma once
// Drafted by tools/gen_headers.py for Physics::RaycastReportRay: verify and fix; every line is from what matched files prove.
// sizeof 0xC (structs.csv / matched files), 0 virtual slots own, 0 overrides.
#ifndef WIN32
#define WIN32
#endif
#pragma push_macro("min")
#pragma push_macro("max")
#undef min
#undef max
#include <NxUserRaycastReport.h>
#pragma pop_macro("max")
#pragma pop_macro("min")
#include <stddef.h>

namespace Physics {
class RaycastReportRay : public NxUserRaycastReport {
public:
    // inline: PhysicsScene::RaycastAllRay 0x0082E830 builds it on its stack (vftable, hitMask, 0)
    RaycastReportRay(int hit) : hitMask(hit), unk(0) {}
    virtual bool onHit(const NxRaycastHit& hit);  // slot 0, 0x00829900

    int hitMask;  // +0x4
    int unk;  // +0x8
};
}
typedef char Physics__RaycastReportRay_off_hitMask[offsetof(Physics::RaycastReportRay, hitMask) == 0x4 ? 1 : -1];
typedef char Physics__RaycastReportRay_off_unk[offsetof(Physics::RaycastReportRay, unk) == 0x8 ? 1 : -1];
typedef char Physics__RaycastReportRay_size[sizeof(Physics::RaycastReportRay) == 0xC ? 1 : -1];
