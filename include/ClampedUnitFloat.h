#pragma once
#include <stddef.h>
#include "SmartData/Attribute.h"

class ClampedUnitFloat
{
  public:
    void SetValue(float value); // 0x0069F8D0

    int subActionType;
    SmartData::Attribute<float> progress;
    unsigned char interrupted;
};
