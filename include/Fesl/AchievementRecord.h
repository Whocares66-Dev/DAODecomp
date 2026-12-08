#pragma once
#include "Fesl/AchievementService.h"
#include "Fesl/FeslDateTime.h"
namespace Fesl
{
// Parsed by 0x004263A0 from achievements.N.ownerId, count, name and date.
struct AchievementRecord
{
    AchievementRecord(); // 0x00421F70
    ~AchievementRecord()
    {
    }
    char name[32];
    AchievementService::Owner owner;
    int count;
    FeslDateTime date;
};
} // namespace Fesl
