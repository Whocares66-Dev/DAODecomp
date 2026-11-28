#pragma once
// Drafted by tools/gen_headers.py for Items: verify and fix; every line is from
// what matched files prove. sizeof 0x8 (structs.csv / matched files), 0 virtual
// slots own, 0 overrides.
#include <stddef.h>

class Items
{
  public:
    int entries; // +0x0
    int count;   // +0x4
};
typedef char Items_off_entries[offsetof(Items, entries) == 0x0 ? 1 : -1];
typedef char Items_off_count[offsetof(Items, count) == 0x4 ? 1 : -1];
typedef char Items_size[sizeof(Items) == 0x8 ? 1 : -1];
