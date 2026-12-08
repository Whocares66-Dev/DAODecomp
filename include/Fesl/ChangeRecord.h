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
} // namespace Fesl
