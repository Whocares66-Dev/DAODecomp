// Vector3::Length2D (0x00679FB0) and Math::Vector4f::Distance2D (0x0067A000),
// split from src/Game/CProjectileManager.cpp (GOG boundary: immediately after
// CProjectileManager.obj at 0x00679EA0, immediately before CCArea.obj at 0x0067A050).

#include "PCH/GamePCH.h"
#include "Math/Vector3.h"
#include "Math/Vector3f.h"
#include "Math/Vector4f.h"
#include <math.h>
#include <xmmintrin.h>

// FUNCTION: 0x00679FB0
float Vector3::Length2D(const Math::Vector4f *v)
{
    const Vector3f t(v->x, v->y, 0.0f);
    return sqrtf(t.Dot(t));
}

// FUNCTION: 0x0067A000
float Math::Vector4f::Distance2D(const Vector4f *a, const Vector4f *b)
{
    Vector4f d;
    d.v = _mm_sub_ps(a->v, b->v);
    d.z = 0.0f;
    return sqrt(d.x * d.x + d.y * d.y + d.z * d.z);
}
