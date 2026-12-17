#pragma once

#include "Fesl/AchievementService.h"
#include "Fesl/FeslDateTime.h"

namespace Fesl
{
struct AchievementHistoryPacket;

// 0x00437920 copies a pair of dates and two 32-byte identifiers.
struct AchievementHistoryEntry
{
    // 0x004373D0: the history entry built from a response record (owner, both dates, both texts, unk68).
    explicit AchievementHistoryEntry(const AchievementHistoryPacket *record);
    AchievementService::Owner owner;
    FeslDateTime from, to;
    int count;
    char name[32], group[32];
};
} // namespace Fesl
