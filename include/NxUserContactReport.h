#pragma once
// Drafted by tools/gen_headers.py for NxUserContactReport: verify and fix; every line is from what matched files prove.
// sizeof 0x4 (structs.csv / matched files), 2 virtual slots own, 0 overrides.
#include <stddef.h>

class NxUserContactReport {
public:
    virtual void onContactNotify() = 0;  // new slot 0, 0x008E17D6
    virtual ~NxUserContactReport();  // new slot 1, 0x0083A0B0

};
typedef char NxUserContactReport_size[sizeof(NxUserContactReport) == 0x4 ? 1 : -1];
