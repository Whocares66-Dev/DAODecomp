#pragma once
// A record with two FeslDateTime values, read from its constructor 0x004221B0
// (no RTTI, no library name). The three callers 0x00438C30, 0x00439050 and
// 0x00439160 construct it on the stack. The constructor zeroes the dwords at
// +0, +4, +8, constructs the dates at +0x50 and +0x5C and the source at +0x70
// (0x0041CCB0, inlined), then clears the texts at +0x10 and +0x30 and the
// type id at +0x68.
#include "Fesl/FeslDateTime.h"
#include "Fesl/AchievementSource.h"
#include <stddef.h>

namespace Fesl
{
struct AchievementHistoryPacket
{
    AchievementHistoryPacket(); // 0x004221B0

    AchievementService::Owner owner; // +0x00
    char name[32];                   // +0x10: "histories.%d.name" (0x00426520, 0x00426790)
    char groupName[32];              // +0x30: "histories.%d.groupName"
    FeslDateTime date;               // +0x50: "histories.%d.date"
    FeslDateTime expireDate;         // +0x5C: "histories.%d.expireDate"
    int typeId;                      // +0x68: "histories.%d.typeId" (0x00426520)
    int reserved6C;
    AchievementSource source;
};
} // namespace Fesl
