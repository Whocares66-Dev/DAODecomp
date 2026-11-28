#pragma once
// sizeof 0x18 (structs.csv / matched files), 0 virtual slots own, 0 overrides.
#include <stddef.h>

class ItemLocationOut
{
  public:
    char pad_0000[0x8]; // +0x0 nothing proves a field here
    int unk8;           // +0x8
    char pad_000C[0xC]; // +0xC to the end, nothing proves a field
};
typedef char ItemLocationOut_off_unk8[offsetof(ItemLocationOut, unk8) == 0x8 ? 1 : -1];
typedef char ItemLocationOut_size[sizeof(ItemLocationOut) == 0x18 ? 1 : -1];
