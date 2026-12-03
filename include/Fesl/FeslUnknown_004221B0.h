#pragma once
// A record with two FeslDateTime values, read from its constructor 0x004221B0
// (no RTTI, no library name). The three callers 0x00438C30, 0x00439050 and
// 0x00439160 construct it on the stack. The constructor zeroes the dwords at
// +0, +4, +8, constructs the dates at +0x50 and +0x5C and the source at +0x70
// (0x0041CCB0, inlined), then clears the texts at +0x10 and +0x30 and the
// dword at +0x68.
#include "Fesl/FeslDateTime.h"
#include "Fesl/FeslUnknown_0041CCB0.h"
#include <stddef.h>

namespace Fesl
{
struct AchievementHistoryPacket
{
    AchievementHistoryPacket(); // 0x004221B0

    int ownerIdLow;
    int ownerIdHigh;
    int ownerType;
    int reserved0C;
    char text10[32];
    char text30[32];
    FeslDateTime date50;
    FeslDateTime date5C;
    int count;
    int reserved6C;
    AchievementSource source;
};
} // namespace Fesl

typedef char Fesl__FeslUnknown_004221B0_off_date50[offsetof(Fesl::AchievementHistoryPacket, date50) == 0x50 ? 1 : -1];
typedef char Fesl__FeslUnknown_004221B0_off_source[offsetof(Fesl::AchievementHistoryPacket, source) == 0x70 ? 1 : -1];
typedef char Fesl__FeslUnknown_004221B0_size[sizeof(Fesl::AchievementHistoryPacket) == 0x98 ? 1 : -1];
