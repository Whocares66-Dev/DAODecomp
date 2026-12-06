#pragma once

namespace Math
{
static const float PI = 3.1415927f;
inline float DegreesToRadians(float degrees)
{
    return degrees * (PI / 180.0f);
}
} // namespace Math
