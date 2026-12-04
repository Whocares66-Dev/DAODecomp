#include <xmmintrin.h>
#include "Geometry.h"
#include "Math/Vector3.h"
#include <intrin.h>

static __forceinline float Dot3(const Vector3f &a, const Vector3f &b, float offsetZ)
{
    return a.y * b.y + b.x * a.x + offsetZ * b.z;
}

// A free add: the member operator+ changes the order NearestPointOnSegment loads its two subtractions in.
static __forceinline Vector3f Sum(const Vector3f &a, const Vector3f &b)
{
    return Vector3f(_mm_add_ps(a.simd, b.simd));
}

static __forceinline float Square(float v)
{
    return v * v;
}

static __forceinline float LengthSquared(const Vector3f &v)
{
    return Square(v.y) + Square(v.x) + Square(v.z);
}

static __forceinline float Range(float &t, const double &hi, const double &lo)
{
    if (hi < t)
        t = static_cast<float>(hi);
    if (lo > t)
        t = static_cast<float>(lo);
    return t;
}

struct Vec2f
{
    float x, y;
};

namespace Geometry
{
bool SegmentIntersection2D(const float *p0, const float *p1, const float *q0, const float *q1, float *out);
}

static __forceinline float Dot3(const Math::Vector4f &offset, const __m128 &direction, float offsetZ)
{
    return offset.y * direction.m128_f32[1] + offset.x * direction.m128_f32[0] + offsetZ * direction.m128_f32[2];
}

// From src/Core/0x0074BBC0_Geometry_SegmentIntersection2D.cpp
// FUNCTION: 0x0074BBC0
bool Geometry::SegmentIntersection2D(const float *p0f, const float *p1f, const float *q0f, const float *q1f,
                                     float *outf)
{
    const Vec2f *p0 = reinterpret_cast<const Vec2f *>(p0f);
    const Vec2f *p1 = reinterpret_cast<const Vec2f *>(p1f);
    const Vec2f *q0 = reinterpret_cast<const Vec2f *>(q0f);
    const Vec2f *q1 = reinterpret_cast<const Vec2f *>(q1f);
    Vec2f *out = reinterpret_cast<Vec2f *>(outf);
    double qy = q1->y - q0->y;
    double px = p1->x - p0->x;
    double py = p1->y - p0->y;
    double qx = q1->x - q0->x;
    float den = px * qy - qx * py;
    if (den == 0.0f)
    {
        return false;
    }
    double dy = p0->y - q0->y;
    double dx = p0->x - q0->x;
    float numT = dy * qx - dx * qy;
    float t = numT / den;
    float numU = dy * px - dx * py;
    float u = numU / den;
    if (t < 0.0f || t > 1.0f || u < 0.0f || u > 1.0f)
    {
        return false;
    }
    out->x = p0->x + t * px;
    out->y = p0->y + t * (p1->y - p0->y);
    return true;
}
