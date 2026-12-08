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
