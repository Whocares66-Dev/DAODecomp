#pragma once

#include "Fesl/FeslUnknown_0041D1C0.h"
#include <stddef.h>

namespace Fesl
{

// An achievement group definition: 0x00422100 constructs it and FeslUnknown_00422230::FUN_00422120 fills it from
// achiGrpDefs.<n>.name and the attribs.{...} selector (both called by 0x00441B90).
struct FeslUnknown_00422100
{
    FeslUnknown_00422100(); // 0x00422100

    char name[32];               // +0x00
    FeslUnknown_0041D1C0 fields; // +0x20
};

typedef char FeslUnknown_00422100_off_fields[offsetof(FeslUnknown_00422100, fields) == 0x20 ? 1 : -1];
typedef char FeslUnknown_00422100_size[sizeof(FeslUnknown_00422100) == 0x6C ? 1 : -1];

} // namespace Fesl
