#pragma once
#include <xmmintrin.h>
#include "Math/Point4f.h"

class AtmosphereConstants
{
  public:
    AtmosphereConstants(void *owner);
    AtmosphereConstants &operator=(const AtmosphereConstants &source);
    float m00, m04, m08, m0c, m10, m14, m18, m1c, m20, m24, m28, m2c, m30, m34, m38, m3c;
    float m40, m44, m48, m4c, m50, m54, m58, m5c, m60, m64, m68, m6c, m70, m74, m78, m7c;
    float m80;
    int dirty;
    float m88;
    int pad8c;
    Math::Point4f v90, va0, vb0, vc0, vd0, ve0, vf0, v100, v110; // (0, 0, 0, 1) each: the constructor 0x00538370
    __m128 v120, v130, v140, v150;
    Math::Point4f v160;
    void *owner;
};
