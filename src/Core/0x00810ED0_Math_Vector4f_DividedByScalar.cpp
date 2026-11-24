// Candidate for 0x00810ED0 Math::Vector4f::DividedByScalar. Check: python tools/daocheck.py <this file>

// FUNCTION: 0x00810ED0
#include "Math/Vector4f.h"
Math::Vector4f* Math::Vector4f::DividedByScalar(Vector4f* out, float divisor) const {
    float inv = 1.0f / divisor;
    float* o = &out->x;
    o[0] = x * inv;
    o[1] = y * inv;
    o[2] = z * inv;
    o[3] = w * inv;
    return out;
}
