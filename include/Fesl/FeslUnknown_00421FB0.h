#pragma once
#include "Fesl/AchievementRecord.h"
namespace Fesl
{
struct FeslUnknown_00421FB0 : AchievementRecord
{
    FeslUnknown_00421FB0(); // 0x00421FB0
    char group[32];         // achievements.N.groupName at 0x004261B0
};
typedef char GroupAchievementSize[sizeof(FeslUnknown_00421FB0) == 0x60 ? 1 : -1];
} // namespace Fesl
