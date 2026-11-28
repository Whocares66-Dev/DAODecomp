#pragma once
// sizeof 0x18 (structs.csv / matched files), 0 virtual slots own, 0 overrides.
#include <stddef.h>

class ItemKey
{
  public:
    int index;          // +0x0
    int group;          // +0x4
    unsigned int slot;  // +0x8
    char pad_000C[0x4]; // +0xC nothing proves a field here
    int unk10;          // +0x10
    int unk14;          // +0x14
};
typedef char ItemKey_off_index[offsetof(ItemKey, index) == 0x0 ? 1 : -1];
typedef char ItemKey_off_group[offsetof(ItemKey, group) == 0x4 ? 1 : -1];
typedef char ItemKey_off_slot[offsetof(ItemKey, slot) == 0x8 ? 1 : -1];
typedef char ItemKey_off_unk10[offsetof(ItemKey, unk10) == 0x10 ? 1 : -1];
typedef char ItemKey_off_unk14[offsetof(ItemKey, unk14) == 0x14 ? 1 : -1];
typedef char ItemKey_size[sizeof(ItemKey) == 0x18 ? 1 : -1];
