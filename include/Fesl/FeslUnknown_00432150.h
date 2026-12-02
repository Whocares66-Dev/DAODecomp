#pragma once
#include "Fesl/FeslUnknown_004311F0.h"

namespace Fesl
{

// The type-3 activation record (0x4AC bytes) passed to handler 8 (FeslUnknown_00431E30, key 8), built on the
// stack by 0x00434340 with the constructor 0x00432150.
struct FeslUnknown_00432150
{
    FeslUnknown_00432150(const char *a, const char *b, const char *c, char flag); // 0x00432150

    int type;                  // +0x000, 3
    FeslUnknown_004311F0 data; // +0x004
};

typedef char FeslUnknown_00432150_size[sizeof(FeslUnknown_00432150) == 0x4AC ? 1 : -1];

} // namespace Fesl
