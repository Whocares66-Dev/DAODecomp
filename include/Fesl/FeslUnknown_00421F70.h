#pragma once
#include "Fesl/AchievementService.h"
#include "Online/DatedRecord.h"
namespace Fesl
{
// Parsed by 0x004263A0 from achievements.N.ownerId, count, name and date.
struct FeslUnknown_00421F70
{
    FeslUnknown_00421F70(); // 0x00421F70
    char name[32];
    AchievementService::Owner owner;
    int count;
    FeslDateTime date;
};
typedef char ResponseSize[sizeof(FeslUnknown_00421F70) == 0x40 ? 1 : -1];
} // namespace Fesl
