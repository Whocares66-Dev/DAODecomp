#pragma once

#include "SmartData/Attribute.h"

class SubActionProgress
{
  public:
    SubActionProgress();
    int subActionType;                    // +0x0
    SmartData::Attribute<float> progress; // +0x4
    unsigned char interrupted;            // +0x14
    char pad_0015[0x3];                   // +0x15 to the end, unproven
};
