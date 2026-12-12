#pragma once
// FollowerInfo is 0xC bytes, including two trailing alignment bytes.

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
};
