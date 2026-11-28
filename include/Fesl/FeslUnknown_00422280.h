#pragma once

#include "Online/DatedRecord.h"
#include <stddef.h>

namespace Fesl
{
// 0x00422280 initializes the name, type and date of a change in the server response.
struct FeslUnknown_00422280
{
    FeslUnknown_00422280(); // 0x00422280
    char name[32];
    int type;
    FeslDateTime date;
};
typedef char ChangeDateOffset[offsetof(FeslUnknown_00422280, date) == 0x24 ? 1 : -1];
typedef char ChangeSize[sizeof(FeslUnknown_00422280) == 0x30 ? 1 : -1];
} // namespace Fesl
