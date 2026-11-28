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
typedef char EquipSlotKey_off_index[offsetof(EquipSlotKey, index) == 0x0 ? 1 : -1];
typedef char EquipSlotKey_off_group[offsetof(EquipSlotKey, group) == 0x4 ? 1 : -1];
typedef char EquipSlotKey_off_slot[offsetof(EquipSlotKey, slot) == 0x8 ? 1 : -1];
typedef char EquipSlotKey_off_weaponSet[offsetof(EquipSlotKey, weaponSet) == 0xC ? 1 : -1];
typedef char EquipSlotKey_off_unk10[offsetof(EquipSlotKey, unk10) == 0x10 ? 1 : -1];
typedef char EquipSlotKey_off_unk14[offsetof(EquipSlotKey, unk14) == 0x14 ? 1 : -1];
typedef char EquipSlotKey_size[sizeof(EquipSlotKey) == 0x18 ? 1 : -1];
