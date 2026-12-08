#pragma once
// sizeof 0x28 (structs.csv / matched files), 0 virtual slots own, 0 overrides.
#include "ECBase/ECString.h"
#include <stddef.h>

class SavedBark
{
  public:
    unsigned int owner;    // +0x0 object id
    int otherId;           // +0x4
    ECBase::ECString text; // +0x8
    int startStrref;       // +0x24
};
