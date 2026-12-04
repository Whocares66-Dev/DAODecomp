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
} // namespace Math

using Math::Plane;

using Math::Vector3;

using namespace Math;

// From src/Core/0x00451CA0_Math_Plane_Plane.cpp
// FUNCTION: 0x00451CA0
inline __declspec(noinline) Math::Plane::~Plane()
{
}

void dao_emit_Plane_dtor(Math::Plane *p)
{
    p->Math::Plane::~Plane();
}
