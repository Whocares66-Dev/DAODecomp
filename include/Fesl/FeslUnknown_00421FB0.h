#pragma once
#include "Fesl/FeslUnknown_00421F70.h"
namespace Fesl
{
struct FeslUnknown_00421FB0 : FeslUnknown_00421F70
{
    FeslUnknown_00421FB0(); // 0x00421FB0
    char group[32];         // achievements.N.groupName at 0x004261B0
};
typedef char GroupAchievementSize[sizeof(FeslUnknown_00421FB0) == 0x60 ? 1 : -1];
} // namespace Fesl
