#include "Math/Plane.h"

namespace Math
{
struct __declspec(align(16)) Vector4
{
    float x, y, z, w;
};
struct __declspec(align(16)) Vector3
{
    float x, y, z;
    static Vector4 *Normalized(void *out, const Vector3 *v);
};
struct Vec4
{
    float x, y, z, w;
};
} // namespace Math

using Math::Plane;

using Math::Vector3;

using Math::Vec4;

static __forceinline float Dot(const Vector3 &a, const Vector3 &b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

using namespace Math;

using Math::Vector4;

// From src/Core/0x00451CA0_Math_Plane_Plane.cpp
// FUNCTION: 0x00451CA0
Math::Plane::~Plane()
{
}
