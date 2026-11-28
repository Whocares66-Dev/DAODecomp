#pragma once
// PartyStoredItem: promoted from the generated draft; offsets and size asserted
// below. sizeof 0xC (structs.csv / matched files), 0 virtual slots own, 0
// overrides.
#include <stddef.h>

class PartyStoredItem
{
  public:
    PartyStoredItem() : unk0(0), slot(0), unk8(0)
    {
    }

    unsigned int unk0; // +0x0
    unsigned int slot; // +0x4 structs.csv
    unsigned int unk8; // +0x8
};
typedef char PartyStoredItem_off_unk0[offsetof(PartyStoredItem, unk0) == 0x0 ? 1 : -1];
typedef char PartyStoredItem_off_slot[offsetof(PartyStoredItem, slot) == 0x4 ? 1 : -1];
typedef char PartyStoredItem_off_unk8[offsetof(PartyStoredItem, unk8) == 0x8 ? 1 : -1];
typedef char PartyStoredItem_size[sizeof(PartyStoredItem) == 0xC ? 1 : -1];
