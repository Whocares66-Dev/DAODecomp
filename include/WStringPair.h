#pragma once
#include "ECBase/ECString.h"
// Drafted by tools/gen_headers.py for WStringPair: verify and fix; every line
// is from what matched files prove. sizeof 0x3C (structs.csv / matched files),
// 0 virtual slots own, 0 overrides.
#include <string>
#include <stddef.h>

class WStringPair
{
  public:
    WStringPair(); // 0x004F26B0

    int unk0;                // +0x0
    ECBase::ECString first;  // +0x4
    ECBase::ECString second; // +0x20
};
typedef char WStringPair_off_unk0[offsetof(WStringPair, unk0) == 0x0 ? 1 : -1];
typedef char WStringPair_off_first[offsetof(WStringPair, first) == 0x4 ? 1 : -1];
typedef char WStringPair_off_second[offsetof(WStringPair, second) == 0x20 ? 1 : -1];
typedef char WStringPair_size[sizeof(WStringPair) == 0x3C ? 1 : -1];
