#pragma once

#include "SmartData/Attribute.h"

// GetOrCreateSubActionProgress (0x006AB440) allocates 0x18 bytes.
class SubActionProgress
{
  public:
    SubActionProgress();        // 0x006A9640
    void SetValue(float value); // 0x0069F8D0

    int subActionType;                    // +0x0
    SmartData::Attribute<float> progress; // +0x4
    bool interrupted;                     // +0x14
};
