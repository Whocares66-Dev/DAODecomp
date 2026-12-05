#pragma once
// sizeof 0xC (structs.csv / matched files), 0 virtual slots own, 0 overrides.
#include <stddef.h>

class ThreatEntry
{
  public:
    int id;          // +0x0
    float threat;    // +0x4
    float proximity; // +0x8
};
typedef char ThreatEntry_off_id[offsetof(ThreatEntry, id) == 0x0 ? 1 : -1];
typedef char ThreatEntry_off_threat[offsetof(ThreatEntry, threat) == 0x4 ? 1 : -1];
typedef char ThreatEntry_off_proximity[offsetof(ThreatEntry, proximity) == 0x8 ? 1 : -1];
typedef char ThreatEntry_size[sizeof(ThreatEntry) == 0xC ? 1 : -1];
