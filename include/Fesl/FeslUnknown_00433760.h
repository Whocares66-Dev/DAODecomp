#pragma once
#include "Fesl/FeslUnknown_00431710.h"

namespace Fesl
{

// The type-7 activation record (0x50 bytes): a copy of a FeslUnknown_00431710 record at +4. 0x00427582 and
// 0x004348D2 build one with the constructor 0x00433760.
struct FeslUnknown_00433760
{
    explicit FeslUnknown_00433760(const FeslUnknown_00431710 *source); // 0x00433760

    int type;                    // +0x00, 7
    FeslUnknown_00431710 record; // +0x04
};

typedef char FeslUnknown_00433760_size[sizeof(FeslUnknown_00433760) == 0x50 ? 1 : -1];

} // namespace Fesl
