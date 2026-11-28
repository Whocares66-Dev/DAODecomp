#pragma once
// Drafted by tools/gen_headers.py for PtrVector: verify and fix; every line is
// from what matched files prove. sizeof 0x10 (structs.csv / matched files), 0
// virtual slots own, 0 overrides.
#include <stddef.h>

class PtrVector
{
  public:
    void DeleteAll(unsigned char release); // 0x00843090

    int unk0;           // +0x0
    char pad_0004[0xC]; // +0x4 to the end, nothing proves a field
};
typedef char PtrVector_off_unk0[offsetof(PtrVector, unk0) == 0x0 ? 1 : -1];
typedef char PtrVector_size[sizeof(PtrVector) == 0x10 ? 1 : -1];
