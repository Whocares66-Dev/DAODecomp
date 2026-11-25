#pragma once
// Drafted by tools/gen_headers.py for Physics::RaycastReportRay: verify and fix; every line is from what matched files prove.
// sizeof 0xC (structs.csv / matched files), 0 virtual slots own, 0 overrides.
#include <stddef.h>

namespace Physics {
class RaycastReportRay {
public:
    // virtual bool onHit(const NxRaycastHit& hit);  // override slot 0, 0x00829900 (not declared: base has no header)

    char base_NxUserRaycastReport[4];  // +0x0 NxUserRaycastReport, no real header yet
    int hitMask;  // +0x4
    int unk;  // +0x8
};
}
typedef char Physics__RaycastReportRay_off_hitMask[offsetof(Physics::RaycastReportRay, hitMask) == 0x4 ? 1 : -1];
typedef char Physics__RaycastReportRay_off_unk[offsetof(Physics::RaycastReportRay, unk) == 0x8 ? 1 : -1];
typedef char Physics__RaycastReportRay_size[sizeof(Physics::RaycastReportRay) == 0xC ? 1 : -1];
