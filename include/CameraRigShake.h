#pragma once

#include <math.h>
#include <xmmintrin.h>
#include "Math/Vector4f.h"

class CameraRigShake
{
  public:
    void Update(float dt);
    float frequencyX;      // +0x0
    float frequencyY;      // +0x4
    float amplitudeX;      // +0x8
    float amplitudeY;      // +0xC
    float elapsed;         // +0x10
    float length;          // +0x14
    char pad_0018[0x8];    // +0x18 unproven
    Math::Vector4f offset; // +0x20
};
