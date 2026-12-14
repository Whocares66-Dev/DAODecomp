#pragma once
// sizeof 0xC, no virtual slots.
#include <stddef.h>

class ThreatEntry
{
  public:
    int id;          // +0x0
    float threat;    // +0x4
    float proximity; // +0x8
};

// An empty threat entry: no object (id -1), no threat, no proximity.
inline ThreatEntry MakeDefaultThreatEntry()
{
    ThreatEntry entry;
    entry.id = -1;
    entry.threat = 0.0f;
    entry.proximity = 0.0f;
    return entry;
}
