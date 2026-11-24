#include "Math/Vector4f.h"
#include <xmmintrin.h>

// FUNCTION: 0x00452EF0
Math::Vector4f* Math::Vector4f::NormalizedW(const float* source) {
    Math::Vector4f tmp(source[0], source[1], source[2], source[3]);
    tmp.NormalizeW();
    v = tmp.v;
    return this;
}
