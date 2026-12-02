#pragma once

#include "Fesl/FeslUnknown_0041D1C0.h"
#include <stddef.h>

namespace Fesl
{
// 0x00421FF0 reads a definition into this packet and initializes the
// attribute selector. The constructor at 0x00426370 initializes it at +0x44.
struct FeslUnknown_00426370
{
    FeslUnknown_00426370(); // 0x00426370

    char group[32];
    int id;
    char key[32];
    FeslUnknown_0041D1C0 fields;
};

typedef char DefinitionFieldsOffset[offsetof(FeslUnknown_00426370, fields) == 0x44 ? 1 : -1];
typedef char DefinitionSize[sizeof(FeslUnknown_00426370) == 0x90 ? 1 : -1];
} // namespace Fesl
