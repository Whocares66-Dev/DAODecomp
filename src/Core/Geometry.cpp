#define DAO_VECTOR3_EQUALS_VECTOR3F // HACK(0x004EED50): opt-in int view of Vector3::Equals (dev/hack-matches.tsv)
#include <xmmintrin.h>
#include "Geometry.h"
#include "Math/Vector3.h"
#include <intrin.h>

static __forceinline float Dot3(const Vector3f &a, const Vector3f &b, float offsetZ)
{
    return a.y * b.y + a.x * b.x + offsetZ * b.z;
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
bool SegmentIntersection2D(const Vec2f *p0, const Vec2f *p1, const Vec2f *q0, const Vec2f *q1, Vec2f *out);
}

static __forceinline float Dot3(const Math::Vector4f &offset, const __m128 &direction, float offsetZ)
{
    return offset.y * direction.m128_f32[1] + offset.x * direction.m128_f32[0] + offsetZ * direction.m128_f32[2];
}

// FUNCTION: 0x004EAF10
int Geometry::FootOnSegment(const Math::Vector4f *a, const Math::Vector4f *b, const Math::Vector4f *c, float *outDist2)
{
    __m128 vb = _mm_load_ps(&b->x);
    __m128 cb = _mm_sub_ps(_mm_load_ps(&c->x), vb);
    __m128 vab = _mm_sub_ps(_mm_load_ps(&a->x), vb);
    Math::Vector4f ab;
    _mm_store_ps(&ab.x, vab);
    float dz = 0.0f;
    float len2 = cb.m128_f32[0] * cb.m128_f32[0] + cb.m128_f32[1] * cb.m128_f32[1] + dz * dz;
    float dot = Dot3(ab, cb, ab.z);
    float t = dot / len2;
    Math::Vector4f pr;
    pr.x = t * cb.m128_f32[0];
    pr.y = t * cb.m128_f32[1];
    pr.z = t * cb.m128_f32[2];
    Math::Vector4f diff;
    _mm_store_ps(&diff.x, _mm_sub_ps(_mm_load_ps(&pr.x), vab));
    float d2 = diff.x * diff.x + diff.y * diff.y + dz * dz;
    *outDist2 = d2;
    if (dot >= 0.0 && dot <= len2)
    {
        return 1;
    }
    return 0;
}

// FUNCTION: 0x004EB010
int Geometry::PointWithinRadius2D(const Math::Vector4f *a, const Math::Vector4f *b, float r)
{
    Math::Vector4f diff;
    _mm_store_ps(&diff.x, _mm_sub_ps(_mm_load_ps(&a->x), _mm_load_ps(&b->x)));
    float dz = 0.0f;
    float d = diff.y * diff.y + diff.x * diff.x + dz * dz;
    if (d <= r * r)
    {
        return 1;
    }
    return 0;
}

// From src/Core/0x004EB070_Geometry_PointInTriangle.cpp
// FUNCTION: 0x004EB070
bool Geometry::PointInTriangle(Math::Vector4f *p, Math::Vector4f *a, Math::Vector4f *b, Math::Vector4f *c)
{
    float *pp = (float *)p;
    float *pa = (float *)a;
    float *pb = (float *)b;
    float *pc = (float *)c;
    if (0.0f > (pp[0] - pa[0]) * (pb[1] - pa[1]) - (pb[0] - pa[0]) * (pp[1] - pa[1]))
    {
        return false;
    }
    if ((pc[1] - pb[1]) * (pp[0] - pb[0]) - (pc[0] - pb[0]) * (pp[1] - pb[1]) < 0.0f)
    {
        return false;
    }
    const double pointX = (pp[0] - pc[0]);
    _ReadBarrier();
    if (!(pointX * (pa[1] - pc[1]) - (pa[0] - pc[0]) * (pp[1] - pc[1]) < 0.0f))
        return true;
    return false;
}

// FUNCTION: 0x004EB340
int Geometry::WithinRadius2D(const Math::Vector4f *a, float ra, const Math::Vector4f *b, float rb)
{
    Math::Vector4f diff;
    __m128 va = _mm_load_ps(&a->x);
    va = _mm_sub_ps(va, _mm_load_ps(&b->x));
    _mm_store_ps(&diff.x, va);
    float dz = 0.0f;
    float d = diff.y * diff.y + diff.x * diff.x + dz * dz;
    if (d <= (ra + rb) * (ra + rb))
    {
        return 1;
    }
    return 0;
}

// The two positions arrive as one pointer each, in a class passed by value
// and read through its inline conversion: InCone2D loads them only after the
// angle test, where plain pointer or reference parameters load at entry.
struct Vector4fPtr
{
    const Math::Vector4f *p;
    operator const Math::Vector4f *() const
    {
        return p;
    }
};

namespace Geometry
{
bool SegmentMeetsCircle(const Math::Vector4f *a, const Math::Vector4f *b, const Math::Vector4f *c,
                        float r); // 0x004EB240
bool InCone2D(Vector4fPtr pointPosition, float radius, Vector4fPtr coneOrigin, const Math::Vector4f &coneDirection,
              float angle, float reach);
} // namespace Geometry

// Which side of the edge start->end the point lies on (2D cross product).
static __forceinline double SideOfEdge(const Math::Vector4f &point, const Math::Vector4f &start,
                                       const Math::Vector4f &end)
{
    double first = end.y - start.y;
    first *= point.x - start.x;
    const double bx = end.x;
    double second = bx - start.x;
    const double ay = point.y;
    second *= ay - start.y;
    return first - second;
}

// FUNCTION: 0x004EB3B0
bool Geometry::InCone2D(Vector4fPtr pointPosition, float radius, Vector4fPtr coneOrigin,
                        const Math::Vector4f &coneDirection, float angle, float reach)
{
    const Math::Vector4f *point = pointPosition;
    const Math::Vector4f *origin = coneOrigin;
    const Math::Vector4f *facing = &coneDirection;
    float zero = 0.0f;
    if (angle >= zero && angle <= 180.0f &&
        (char)WithinRadius2D((const Math::Vector4f *)point, radius, (const Math::Vector4f *)origin, reach))
    {
        float heading = Vector3::ToAngle(*facing);
        float halfAngle = (float)(angle * 0.5);
        Math::Vector4f leftEnd;
        float *leftDirection = Vector3::FromAngle(&leftEnd.x, halfAngle + heading);
        Math::Vector4f rightEnd;
        const __m128 base1 = *reinterpret_cast<const __m128 *>(origin);
        rightEnd.x = leftDirection[0] * reach;
        rightEnd.y = leftDirection[1] * reach;
        rightEnd.z = leftDirection[2] * reach;
        _mm_store_ps(&leftEnd.x, _mm_add_ps(base1, *reinterpret_cast<const __m128 *>(&rightEnd)));
        Math::Vector4f rightVector;
        float *rightDirection = Vector3::FromAngle(&rightVector.x, heading - halfAngle);

        __m128 base2 = _mm_load_ps(&origin->x);
        rightEnd.x = rightDirection[0] * reach;
        rightEnd.y = rightDirection[1] * reach;
        rightEnd.z = rightDirection[2] * reach;
        _mm_store_ps(&rightEnd.x, _mm_add_ps(base2, *reinterpret_cast<const __m128 *>(&rightEnd)));

        if (0.0 < SideOfEdge(*point, rightEnd, *origin))
        {
            if (0.0 <
                (point->x - origin->x) * (leftEnd.y - origin->y) - (point->y - origin->y) * (leftEnd.x - origin->x))
            {
                return true;
            }
        }
        if (SegmentMeetsCircle(origin, &leftEnd, point, radius))
        {
            return true;
        }
        if (SegmentMeetsCircle(origin, &rightEnd, point, radius))
        {
            return true;
        }
    }
    return false;
}

// From src/Core/0x004EED50_Geometry_NearestPointOnSegment.cpp
// FUNCTION: 0x004EED50
Vector3f Geometry::NearestPointOnSegment(const Vector3f *a, const Vector3f *b, const Vector3f *p)
{
    if (Vector3::Equals(a, b))
        return *a;

    static Vector3f s_segmentDir(0.0f, 0.0f, 0.0f);
    s_segmentDir.simd = _mm_sub_ps(b->simd, a->simd);

    float d = LengthSquared(s_segmentDir);
    if (d != 0.0f)
    {
        const Vector3f offset = *p - *a;
        d = Dot3(offset, s_segmentDir, offset.z) / d;
    }
    float t = Range(d, 1.0, 0.0);
    return Sum(*a, Vector3f(t * s_segmentDir.x, t * s_segmentDir.y, t * s_segmentDir.z));
}

// From src/Core/0x0074BBC0_Geometry_SegmentIntersection2D.cpp
// FUNCTION: 0x0074BBC0
bool Geometry::SegmentIntersection2D(const Vec2f *p0, const Vec2f *p1, const Vec2f *q0, const Vec2f *q1, Vec2f *out)
{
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
