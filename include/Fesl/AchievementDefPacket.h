#pragma once

#include "Fesl/TagFieldReader.h"
#include <stddef.h>

namespace Fesl
{
// 0x00421FF0 reads a definition into this packet and initializes the
// attribute selector. The constructor at 0x00426370 initializes it at +0x44.
struct AchievementDefPacket
{
    AchievementDefPacket(); // 0x00426370

    char group[32];
    int id;
    char key[32];
    TagFieldReader fields;
};
} // namespace Fesl
