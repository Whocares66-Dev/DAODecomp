#pragma once
// sizeof 0x18 (structs.csv / matched files), 0 virtual slots own, 0 overrides.
#include <stddef.h>

class EquipSlotKey
{
  public:
    EquipSlotKey(int *pair); // 0x00652340

    unsigned int index; // +0x0
    unsigned int group; // +0x4
    unsigned int slot;  // +0x8
    int weaponSet;      // +0xC
    int unk10;          // +0x10
    int unk14;          // +0x14
};
