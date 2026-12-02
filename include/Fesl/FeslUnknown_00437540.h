#pragma once

#include <stddef.h>

namespace Fesl
{
// An achievement definition (0x44 bytes). OnlineFeatures keeps 400 of them at +0x140 (its
// OnlineAchievementDefEntry view) and fills them through 0x00437540 and 0x00437560.
class FeslUnknown_00437540
{
  public:
    void FUN_00437540(const char *source); // 0x00437540: copies at most 32 bytes into name
    void FUN_00437560(const char *source); // 0x00437560: copies at most 32 bytes into description

    char name[32];        // +0x00
    char description[32]; // +0x20
    int id;               // +0x40
};

typedef char FeslUnknown_00437540_size[sizeof(FeslUnknown_00437540) == 0x44 ? 1 : -1];
} // namespace Fesl
