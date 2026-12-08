#pragma once
// FollowerInfo: promoted from the generated draft; offsets and size asserted
// below. sizeof 0xC (structs.csv / matched files), 0 virtual slots own, 0
// overrides.
#include <stddef.h>

class FollowerInfo
{
  public:
    // the constructor builds the unlocked, flagged default (CCParty::AddToPool
    // inserts one per new follower)
    FollowerInfo() : state(0), substate(0), locked(false), followPartyLeader(true)
    {
    }
    int state;               // +0x0 structs.csv
    int substate;            // +0x4 structs.csv
    bool locked;             // +0x8 structs.csv
    bool followPartyLeader;  // +0x9 structs.csv
    unsigned short pad_000A; // +0xA to the end, nothing proves a field
};
