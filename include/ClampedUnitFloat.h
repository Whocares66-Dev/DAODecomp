#pragma once
#include <stddef.h>
#include "SmartData/Attribute.h"

class ClampedUnitFloat
{
  public:
    ClampedUnitFloat() : progress(0.0f)
    {
    }
    void SetValue(float value); // 0x0069F8D0

    int subActionType;
    SmartData::Attribute<float> progress;
    unsigned char interrupted;
};
typedef char ClampedUnitFloat_off_subActionType[offsetof(ClampedUnitFloat, subActionType) == 0x0 ? 1 : -1];
typedef char ClampedUnitFloat_off_progress[offsetof(ClampedUnitFloat, progress) == 0x4 ? 1 : -1];
typedef char ClampedUnitFloat_off_interrupted[offsetof(ClampedUnitFloat, interrupted) == 0x14 ? 1 : -1];
