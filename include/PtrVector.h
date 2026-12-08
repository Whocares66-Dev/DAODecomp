#pragma once
// Drafted by tools/gen_headers.py for PtrVector: verify and fix; every line is
// from what matched files prove. sizeof 0x10 (structs.csv / matched files), 0
// virtual slots own, 0 overrides.
#include <stddef.h>
#include <vector>

class PtrVector
{
  public:
    void DeleteAll(unsigned char release); // 0x00843090

    std::vector<void *> items; // +0x0
};
typedef char PtrVector_off_items[offsetof(PtrVector, items) == 0x0 ? 1 : -1];
typedef char PtrVector_size[sizeof(PtrVector) == 0x10 ? 1 : -1];
