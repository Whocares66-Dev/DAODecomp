#pragma once
// sizeof 0xC (structs.csv / matched files), 0 virtual slots own, 0 overrides.
#include <stddef.h>

class ThreatEntry {
public:

    int id;  // +0x0
    float a;  // +0x4
    float b;  // +0x8
};
typedef char ThreatEntry_off_id[offsetof(ThreatEntry, id) == 0x0 ? 1 : -1];
typedef char ThreatEntry_off_a[offsetof(ThreatEntry, a) == 0x4 ? 1 : -1];
typedef char ThreatEntry_off_b[offsetof(ThreatEntry, b) == 0x8 ? 1 : -1];
typedef char ThreatEntry_size[sizeof(ThreatEntry) == 0xC ? 1 : -1];
