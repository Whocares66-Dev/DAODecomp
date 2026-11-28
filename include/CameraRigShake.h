#pragma once

#include <math.h>
#include <xmmintrin.h>
#include "Math/Vector4f.h"

class CameraRigShake
{
  public:
    void Update(float dt);
    float frequencyX;      // +0x0 own, 2 files [type?]; also: float frequencyX
                           // (structs.csv, 1 files)
    float frequencyY;      // +0x4 own, 2 files
    float amplitudeX;      // +0x8 own, 2 files
    float amplitudeY;      // +0xC own, 2 files
    float elapsed;         // +0x10 own, 2 files
    float length;          // +0x14 own, 2 files
    char pad_0018[0x8];    // +0x18 unproven
    Math::Vector4f offset; // +0x20 own, 1 files; also: int offset (used, 1
                           // files), Math::Vector4f offset (structs.csv, 1 files)
};
