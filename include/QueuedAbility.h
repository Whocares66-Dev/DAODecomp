#pragma once

// An ability use waiting in a creature's command queue (a type 0x19 command: the ability id and the object that
// supplies it). CCCreatureStats::RefreshQueuedAbilities (0x0071E1D0) collects them; CreatureAbilities::
// RefreshReadyFlags (0x0062E7D0) and AbilityChains::CollectEntriesNotIn (0x0062E2C0) read them.
// Not std::pair: its default is {0, -1} (ECDynArray<QueuedAbility>(unsigned) 0x0062D2A0 resizes with it, and
// ECDynArray<QueuedAbility>::s_default 0x00BFF9E4 holds it), where the ECDynArray<std::pair<...> >(unsigned)
// constructors fill {0, 0} (0x005E36C0); equality tests the object before the id (Contains 0x0062B0C0, IndexOf
// 0x0062B140).
struct QueuedAbility
{
    unsigned int abilityId; // +0x0
    unsigned int objectId;  // +0x4

    QueuedAbility() : abilityId(0), objectId(0xFFFFFFFF)
    {
    }
    bool operator==(const QueuedAbility &other) const
    {
        return objectId == other.objectId && abilityId == other.abilityId;
    }
};
