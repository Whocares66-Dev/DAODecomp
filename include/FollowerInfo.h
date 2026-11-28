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
typedef char FollowerInfo_off_state[offsetof(FollowerInfo, state) == 0x0 ? 1 : -1];
typedef char FollowerInfo_off_substate[offsetof(FollowerInfo, substate) == 0x4 ? 1 : -1];
typedef char FollowerInfo_off_locked[offsetof(FollowerInfo, locked) == 0x8 ? 1 : -1];
typedef char FollowerInfo_off_followPartyLeader[offsetof(FollowerInfo, followPartyLeader) == 0x9 ? 1 : -1];
typedef char FollowerInfo_size[sizeof(FollowerInfo) == 0xC ? 1 : -1];
