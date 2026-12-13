#pragma once

namespace Math
{
// These operations read only the first three floats of each input.
template <class V> inline const float *VectorComponents(const V *v)
{
    return &v->x;
}

inline const float *VectorComponents(const float *xyz)
{
    return xyz;
}
} // namespace Math
