#pragma once
#include "SmartData/Attribute.h"
#include <stddef.h>

class PortraitSettings
{
  public:
    void CopyFrom(PortraitSettings *source); // 0x007B2730

    char pad_0000[0x58];                      // +0x0 nothing proves a field here
    float lookUpDown;                         // +0x58
    float turnLeftRight;                      // +0x5C
    float cameraDistance;                     // +0x60
    float moveLeftRight;                      // +0x64
    float moveUpDown;                         // +0x68
    SmartData::Attribute<float> portraitTint; // +0x6C
    float expressionTime;                     // +0x7C
    char pad_0080[0x518];                     // +0x80 nothing proves a field here
    char dummy[4];                            // +0x598, type SmartData::Attribute* not declarable here
};
