#pragma once
// Drafted by tools/gen_headers.py for NxUserRaycastReport: verify and fix; every line is from what matched files prove.
// sizeof 0x4 (structs.csv / matched files), 2 virtual slots own, 0 overrides.
#include <stddef.h>

class NxUserRaycastReport {
public:
    virtual void onHit() = 0;  // new slot 0, 0x008E17D6
    virtual void vf04();  // new slot 1, 0x008221F0

};
typedef char NxUserRaycastReport_size[sizeof(NxUserRaycastReport) == 0x4 ? 1 : -1];
