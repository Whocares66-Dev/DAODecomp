#pragma once
// PartyStoredItem: promoted from the generated draft; offsets and size asserted
// below. sizeof 0xC (structs.csv / matched files), 0 virtual slots own, 0
// overrides.
#include <stddef.h>

class PartyStoredItem
{
  public:
    PartyStoredItem() : ownerId(0), slot(0), weaponSet(0)
    {
    }

    unsigned int ownerId; // +0x0
    unsigned int slot;    // +0x4 structs.csv
    int weaponSet;        // +0x8
};
typedef char PartyStoredItem_off_ownerId[offsetof(PartyStoredItem, ownerId) == 0x0 ? 1 : -1];
typedef char PartyStoredItem_off_slot[offsetof(PartyStoredItem, slot) == 0x4 ? 1 : -1];
typedef char PartyStoredItem_off_weaponSet[offsetof(PartyStoredItem, weaponSet) == 0x8 ? 1 : -1];
typedef char PartyStoredItem_size[sizeof(PartyStoredItem) == 0xC ? 1 : -1];
