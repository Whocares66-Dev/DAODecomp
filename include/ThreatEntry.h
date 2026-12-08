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

// An empty threat entry: no object (id -1), no threat, no proximity.
__forceinline ThreatEntry MakeDefaultThreatEntry()
{
    ThreatEntry entry;
    entry.id = -1;
    entry.threat = 0.0;
    entry.proximity = 0.0;
    return entry;
}
