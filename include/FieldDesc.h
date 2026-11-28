#pragma once
// sizeof 0xC (structs.csv / matched files), 0 virtual slots own, 0 overrides.
#include <stddef.h>

class FieldDesc
{
  public:
    int unk0;    // +0x0
    int size4;   // +0x4
    int offset8; // +0x8
};
typedef char FieldDesc_off_unk0[offsetof(FieldDesc, unk0) == 0x0 ? 1 : -1];
typedef char FieldDesc_off_size4[offsetof(FieldDesc, size4) == 0x4 ? 1 : -1];
typedef char FieldDesc_off_offset8[offsetof(FieldDesc, offset8) == 0x8 ? 1 : -1];
typedef char FieldDesc_size[sizeof(FieldDesc) == 0xC ? 1 : -1];
