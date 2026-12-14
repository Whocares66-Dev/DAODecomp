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
    int state;               // +0x0
    int substate;            // +0x4
    bool locked;             // +0x8
    bool followPartyLeader;  // +0x9
};
