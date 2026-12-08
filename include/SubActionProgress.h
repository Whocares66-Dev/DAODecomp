#pragma once

#include "ClampedUnitFloat.h"

// Same fields as ClampedUnitFloat (+0x0 subActionType, +0x4 progress, +0x14 interrupted); the constructor
// 0x006A9640 calls SetValue on itself.
class SubActionProgress : public ClampedUnitFloat
{
  public:
    SubActionProgress();
};
typedef char SubActionProgress_size[sizeof(SubActionProgress) == 0x18 ? 1 : -1];
