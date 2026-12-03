#pragma once
#include "Fesl/AchievementRecord.h"
namespace Fesl
{
struct AchievementDefinitionRecord : AchievementRecord
{
    AchievementDefinitionRecord(); // 0x00421FB0
    char group[32];                // achievements.N.groupName at 0x004261B0
};
typedef char GroupAchievementSize[sizeof(AchievementDefinitionRecord) == 0x60 ? 1 : -1];
} // namespace Fesl
