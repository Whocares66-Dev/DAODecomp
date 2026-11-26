#include <xmmintrin.h>
#include "Math/Vector4f.h"
#include <intrin.h>

struct __declspec(align(16)) Vec4f {
    float x, y, z, w;
};

namespace Geometry
{
unsigned char ComputeOutcode(const Vec4f* point, const Vec4f* boxMax, const Vec4f* boxMin);
}

namespace Geometry
{
bool PointInTriangle(Math::Vector4f* p, Math::Vector4f* a, Math::Vector4f* b, Math::Vector4f* c);
}

struct Vector3 {
    union {
        struct {
            float x, y, z, w;
        };
        __m128 m;
    };
    Vector3(const Vector3& v)
        : x(v.x)
        , y(v.y)
        , z(v.z)
    {
    }
    Vector3() { }
    Vector3(__m128 v)
        : m(v)
    {
    }
    Vector3(float ax, float ay, float az)
        : x(ax)
        , y(ay)
        , z(az)
    {
    }
    static int __cdecl Equals(const Vector3* a, const Vector3* b);
};

static __forceinline Vector3 operator-(const Vector3& a, const Vector3& b)
{
    return Vector3(_mm_sub_ps(a.m, b.m));
}

static __forceinline Vector3 operator+(const Vector3& a, const Vector3& b)
{
    return Vector3(_mm_add_ps(a.m, b.m));
}

static __forceinline float Dot3(const Vector3& a, const Vector3& b, float offsetZ)
{
    return a.y * b.y + a.x * b.x + offsetZ * b.z;
}

static __forceinline float Square(float v)
{
    return v * v;
}

static __forceinline float LengthSquared(const Vector3& v)
{
    return Square(v.y) + Square(v.x) + Square(v.z);
}

namespace Geometry
{
Vector3 NearestPointOnSegment(const Vector3* a, const Vector3* b, const Vector3* p);
}

static __forceinline float Range(float& t, const double& hi, const double& lo)
{
    if (hi < t)
        t = static_cast<float>(hi);
    if (lo > t)
        t = static_cast<float>(lo);
    return t;
}

struct Vec2f {
    float x, y;
};

namespace Geometry
{
bool SegmentIntersection2D(const Vec2f* p0, const Vec2f* p1, const Vec2f* q0, const Vec2f* q1, Vec2f* out);
}

// From src/Core/0x004EAE80_Geometry_ComputeOutcode.cpp
// FUNCTION: 0x004EAE80
unsigned char Geometry::ComputeOutcode(const Vec4f* point, const Vec4f* boxMax, const Vec4f* boxMin)
{
    unsigned char r = 0;
    if (point->x > boxMin->x) {
        r = 1;
    } else if (point->x < boxMax->x) {
        r = 2;
    }
    if (point->y > boxMin->y) {
        r = r | 4;
    } else if (point->y < boxMax->y) {
        r = r | 8;
    }
    if (point->z > boxMin->z) {
        r = r | 0x10;
    } else if (point->z < boxMax->z) {
        r = r | 0x20;
    }
    return r;
}

// From src/Core/0x004EB070_Geometry_PointInTriangle.cpp
// FUNCTION: 0x004EB070
bool Geometry::PointInTriangle(Math::Vector4f* p, Math::Vector4f* a, Math::Vector4f* b, Math::Vector4f* c)
{
    float* pp = (float*)p;
    float* pa = (float*)a;
    float* pb = (float*)b;
    float* pc = (float*)c;
    if (0.0f > (pp[0] - pa[0]) * (pb[1] - pa[1]) - (pb[0] - pa[0]) * (pp[1] - pa[1])) {
        return false;
    }
    if ((pc[1] - pb[1]) * (pp[0] - pb[0]) - (pc[0] - pb[0]) * (pp[1] - pb[1]) < 0.0f) {
        return false;
    }
    const double pointX = (pp[0] - pc[0]);
    _ReadBarrier();
    if (!(pointX * (pa[1] - pc[1]) - (pa[0] - pc[0]) * (pp[1] - pc[1]) < 0.0f))
        return true;
    return false;
}

// From src/Core/0x004EED50_Geometry_NearestPointOnSegment.cpp
// FUNCTION: 0x004EED50
Vector3 Geometry::NearestPointOnSegment(const Vector3* a, const Vector3* b, const Vector3* p)
{
    if (Vector3::Equals(a, b))
        return *a;

    static Vector3 s_segmentDir(0.0f, 0.0f, 0.0f);
    s_segmentDir.m = _mm_sub_ps(b->m, a->m);

    float d = LengthSquared(s_segmentDir);
    if (d != 0.0f) {
        const Vector3 offset = *p - *a;
        d = Dot3(offset, s_segmentDir, offset.z) / d;
    }
    float t = Range(d, 1.0, 0.0);
    return *a + Vector3(t * s_segmentDir.x, t * s_segmentDir.y, t * s_segmentDir.z);
}

// From src/Core/0x0074BBC0_Geometry_SegmentIntersection2D.cpp
// FUNCTION: 0x0074BBC0
bool Geometry::SegmentIntersection2D(const Vec2f* p0, const Vec2f* p1, const Vec2f* q0, const Vec2f* q1, Vec2f* out)
{
    double qy = q1->y - q0->y;
    double px = p1->x - p0->x;
    double py = p1->y - p0->y;
    double qx = q1->x - q0->x;
    float den = px * qy - qx * py;
    if (den == 0.0f) {
        return false;
    }
    double dy = p0->y - q0->y;
    double dx = p0->x - q0->x;
    float numT = dy * qx - dx * qy;
    float t = numT / den;
    float numU = dy * px - dx * py;
    float u = numU / den;
    if (t < 0.0f || t > 1.0f || u < 0.0f || u > 1.0f) {
        return false;
    }
    out->x = p0->x + t * px;
    out->y = p0->y + t * (p1->y - p0->y);
    return true;
}
