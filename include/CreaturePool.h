#pragma once

#include "ECBase/ECString.h"

class CreaturePool
{
  public:
    CreaturePool(const ECBase::ECString &name);
    ECBase::ECString nameMember; // +0x0
    bool flag1C;                 // +0x1C
    char pad_001D[0x3];          // +0x1D to the end, unproven
};
