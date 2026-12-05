#pragma once
// sizeof 0xC (structs.csv / matched files), 0 virtual slots own, 0 overrides.
#include <stddef.h>

class ThreatEntry
{
  public:
    int id; // +0x0
    // Temporary anonymous unions keep legacy names `a`/`b` compiling for ScriptCommand.cpp:978-979
    // until the coordinator updates that caller outside this branch's ownership.
    union {
        float threat; // +0x4
        float a;
    };
    union {
        float proximity; // +0x8
        float b;
    };
};
typedef char ThreatEntry_off_id[offsetof(ThreatEntry, id) == 0x0 ? 1 : -1];
typedef char ThreatEntry_off_threat[offsetof(ThreatEntry, threat) == 0x4 ? 1 : -1];
typedef char ThreatEntry_off_proximity[offsetof(ThreatEntry, proximity) == 0x8 ? 1 : -1];
typedef char ThreatEntry_size[sizeof(ThreatEntry) == 0xC ? 1 : -1];
