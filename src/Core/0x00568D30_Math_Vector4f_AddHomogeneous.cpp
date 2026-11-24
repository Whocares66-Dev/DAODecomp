#include "Math/Vector4f.h"
#include <xmmintrin.h>

// FUNCTION: 0x00568D30
Math::Vector4f* Math::Vector4f::AddHomogeneous(const Vector4f* other) {
    Math::Vector4f tmp(other->x, other->y, other->z, other->w);
    this->NormalizeW();
    tmp.NormalizeW();
    float keepW = this->w;
    _mm_store_ps((float*)this, _mm_add_ps(_mm_load_ps((float*)this), _mm_load_ps(&tmp.x)));
    this->w = keepW;
    return this;
}
