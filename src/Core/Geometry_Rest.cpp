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

// From src/Core/0x004EED50_Geometry_NearestPointOnSegment.cpp
// NONMATCHING: 1 bytes differ; canonical bool Vector3::Equals emits test al, al instead of test eax, eax (callee returns 0/1 in full eax)
// FUNCTION: 0x004EED50
Math::Vector4f *Geometry::NearestPointOnSegment(Math::Vector4f *out, const Math::Vector4f *a_, const Math::Vector4f *b_,
                                                const Math::Vector4f *p_)
{
    const Vector3f *a = reinterpret_cast<const Vector3f *>(a_);
    const Vector3f *b = reinterpret_cast<const Vector3f *>(b_);
    const Vector3f *p = reinterpret_cast<const Vector3f *>(p_);
    if (Vector3::Equals(reinterpret_cast<const Vector3 *>(a), reinterpret_cast<const Vector3 *>(b)))
    {
        out->x = a->x;
        out->y = a->y;
        out->z = a->z;
        return out;
    }

    static Vector3f s_segmentDir(0.0f, 0.0f, 0.0f);
    __m128 bSimd = b->simd;
    __m128 aSimd = a->simd;
    s_segmentDir.simd = _mm_sub_ps(bSimd, aSimd);

    float d = LengthSquared(s_segmentDir);
    if (d != 0.0f)
    {
        const Vector3f offset = *p - *a;
        d = Dot3(offset, s_segmentDir, offset.z) / d;
    }
    float t = Range(d, 1.0, 0.0);
    *reinterpret_cast<Vector3f *>(out) = Sum(*a, Vector3f(t * s_segmentDir.x, t * s_segmentDir.y, t * s_segmentDir.z));
    return out;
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
