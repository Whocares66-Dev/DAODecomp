#pragma once
// sizeof 0x24 (structs.csv / matched files), 0 virtual slots own, 0 overrides.
#include "ECBase/ECString.h"
#include <stddef.h>

class NameSlot
{
  public:
    char pad_0000[0x8];    // +0x0 nothing proves a field here
    ECBase::ECString text; // +0x8
};
