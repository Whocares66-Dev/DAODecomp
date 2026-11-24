#include "Math/Vector4f.h"
#include <xmmintrin.h>

// FUNCTION: 0x00A38A20
Math::Vector4f* Math::Vector4f::Add(Vector4f* result, const Vector4f* other) const {
    result->v = _mm_add_ps(other->v, v);
    return result;
}
