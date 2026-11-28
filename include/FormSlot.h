#pragma once
// sizeof 0x40 (structs.csv / matched files), 0 virtual slots own, 0 overrides.
#include <stddef.h>

class FormSlot
{
  public:
    char pad_0000[0x38]; // +0x0 nothing proves a field here
    char loaded;         // +0x38
    char pad_0039[0x7];  // +0x39 to the end, nothing proves a field
};
typedef char FormSlot_off_loaded[offsetof(FormSlot, loaded) == 0x38 ? 1 : -1];
typedef char FormSlot_size[sizeof(FormSlot) == 0x40 ? 1 : -1];
