#pragma once
// PartyStoredItem: promoted from the generated draft; offsets and size asserted
// below. sizeof 0xC (structs.csv / matched files), 0 virtual slots own, 0
// overrides.
#include <stddef.h>

class PartyStoredItem
{
  public:
    unsigned int ownerId; // +0x0
    unsigned int slot;    // +0x4 structs.csv
    unsigned int weaponSet; // +0x8
};
