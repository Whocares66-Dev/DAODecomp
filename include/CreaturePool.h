#pragma once

#include "ECBase/ECString.h"

class CreaturePool
{
  public:
    CreaturePool(const ECBase::ECString &name);
    ECBase::ECString nameMember; // +0x0 own, 1 files; also: ECBase::ECString name
                                 // (structs.csv, 1 files)
    bool flag1C;                 // +0x1C own, 1 files; also: bool available (structs.csv, 1 files)
    char pad_001D[0x3];          // +0x1D to the end, unproven
};
