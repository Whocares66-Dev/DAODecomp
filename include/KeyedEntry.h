#pragma once
// sizeof 0xC (structs.csv / matched files), 0 virtual slots own, 0 overrides.
#include <stddef.h>
class Releasable;

class KeyedEntry
{
  public:
    unsigned key;    // +0x0
    Releasable *obj; // +0x4
    unsigned value;  // +0x8
};
typedef char KeyedEntry_off_key[offsetof(KeyedEntry, key) == 0x0 ? 1 : -1];
typedef char KeyedEntry_off_obj[offsetof(KeyedEntry, obj) == 0x4 ? 1 : -1];
typedef char KeyedEntry_off_value[offsetof(KeyedEntry, value) == 0x8 ? 1 : -1];
typedef char KeyedEntry_size[sizeof(KeyedEntry) == 0xC ? 1 : -1];
