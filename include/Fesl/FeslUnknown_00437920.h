#pragma once

#include "Fesl/AchievementService.h"
#include "Fesl/FeslDateTime.h"

namespace Fesl
{
struct FeslUnknown_004221B0;

// 0x00437920 copies a pair of dates and two 32-byte identifiers.
struct FeslUnknown_00437920
{
    FeslUnknown_00437920(const FeslUnknown_00437920 &); // 0x00437920
    // 0x004373D0: the history entry built from a response record (owner, both dates, both texts, unk68).
    explicit FeslUnknown_00437920(const FeslUnknown_004221B0 *record);
    FeslUnknown_00437920 &operator=(const FeslUnknown_00437920 &); // 0x004379D0
    AchievementService::Owner owner;
    FeslDateTime from, to;
    int unk28;
    char name[32], group[32];
};
} // namespace Fesl
