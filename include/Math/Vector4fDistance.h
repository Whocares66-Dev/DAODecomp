#pragma once
#include "Math/Vector4f.h"

inline float Math::Vector4f::DistanceSquared(const Vector4f *a, const Vector4f *b)
{
    Math::Vector4f diff;
    diff.v = _mm_sub_ps(a->v, b->v);
    return (diff.y * diff.y + diff.x * diff.x) + diff.z * diff.z;
}
