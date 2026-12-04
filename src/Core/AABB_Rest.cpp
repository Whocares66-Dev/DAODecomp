#include "Math/Vector3.h"
#include "Math/AABB.h"
#include <limits>

// From src/Core/0x00451C10_Math_AABB_AABB.cpp
// Emit the shared inline constructor for independent byte verification.
// FUNCTION: 0x00451C10 Math::AABB::AABB
#pragma inline_depth(0)
void ConstructAABB(Math::AABB *out)
{
    out->Math::AABB::AABB();
}
#pragma inline_depth()

// From src/Core/0x00452F40_Math_AABB_operator.cpp
// FUNCTION: 0x00452F40
inline __declspec(noinline) Math::AABB &Math::AABB::operator=(const Math::AABB &source)
{
    const Math::AABB *s = &source;
    CollisionObject::operator=(source);
    *(__m128 *)&min = *(__m128 *)&s->min;
    *(__m128 *)&max = *(__m128 *)&s->max;
    *(__m128 *)&center = *(__m128 *)&s->center;
    return *this;
}

extern __declspec(selectany) Math::AABB &(Math::AABB::*const g_emit_AABB_assign)(const Math::AABB &) =
    &Math::AABB::operator=;

float Math::AABB::s_infinity = std::numeric_limits<float>::infinity();
