#pragma once

namespace Math
{
static const float EPSILON = 1e-6f;
inline bool IsZero(float value)
{
    return value >= -EPSILON && value <= EPSILON;
}
} // namespace Math
