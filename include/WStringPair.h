#pragma once
#include "ECBase/ECString.h"
// sizeof 0x3C; 0 virtual slots of its own, 0 overrides.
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
