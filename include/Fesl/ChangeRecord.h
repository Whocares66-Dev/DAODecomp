#pragma once

#include "Fesl/FeslDateTime.h"
#include <stddef.h>

namespace Fesl
{
// 0x00422280 initializes the name, type and date of a change in the server response.
struct ChangeRecord
{
    ChangeRecord(); // 0x00422280
    char name[32];
    int type;
    FeslDateTime date;
};
typedef char ChangeDateOffset[offsetof(ChangeRecord, date) == 0x24 ? 1 : -1];
typedef char ChangeSize[sizeof(ChangeRecord) == 0x30 ? 1 : -1];
} // namespace Fesl
