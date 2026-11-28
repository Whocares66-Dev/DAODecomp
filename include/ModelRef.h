#pragma once
// sizeof 0x1C (structs.csv / matched files), 0 virtual slots own, 0 overrides.
#include <stddef.h>
class Holder;

class ModelRef
{
  public:
    char pad_0000[0x18]; // +0x0 nothing proves a field here
    Holder *holder;      // +0x18
};
typedef char ModelRef_off_holder[offsetof(ModelRef, holder) == 0x18 ? 1 : -1];
typedef char ModelRef_size[sizeof(ModelRef) == 0x1C ? 1 : -1];
