#pragma once

#include "Fesl/TagFieldReader.h"
#include <stddef.h>

namespace Fesl
{

// An achievement group definition: 0x00422100 constructs it and NextChunkReader::FUN_00422120 fills it from
// achiGrpDefs.<n>.name and the attribs.{...} selector (both called by 0x00441B90).
struct AchievementGroupDefinition
{
    AchievementGroupDefinition(); // 0x00422100

    char name[32];               // +0x00
    TagFieldReader fields; // +0x20
};

typedef char FeslUnknown_00422100_off_fields[offsetof(AchievementGroupDefinition, fields) == 0x20 ? 1 : -1];
typedef char FeslUnknown_00422100_size[sizeof(AchievementGroupDefinition) == 0x6C ? 1 : -1];

} // namespace Fesl
