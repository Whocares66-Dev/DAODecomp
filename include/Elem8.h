#pragma once

// A queued ability and the object that supplied it. CCCreatureStats::RefreshQueuedAbilities
// fills both words before appending the entry.
class Elem8
{
  public:
    int abilityId;
    unsigned int itemId;
};
