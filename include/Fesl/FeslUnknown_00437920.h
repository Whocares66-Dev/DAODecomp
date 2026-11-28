#pragma once

#include "Fesl/AchievementService.h"
#include "Online/DatedRecord.h"

namespace Fesl
{
// 0x00437920 copies a pair of dates and two 32-byte identifiers.
struct FeslUnknown_00437920
{
    FeslUnknown_00437920(const FeslUnknown_00437920 &); // 0x00437920
    AchievementService::Owner owner;
    FeslDateTime from, to;
    int unk28;
    char name[32], group[32];
};
} // namespace Fesl
