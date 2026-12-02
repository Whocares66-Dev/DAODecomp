// The original translation unit of the object 0x004EAE80..0x004EB9F0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#define DAO_VECTOR3_EQUALS_VECTOR3F // HACK(0x004EED50): opt-in int view of Vector3::Equals (dev/hack-matches.tsv)
#include "ECBase/ECStaticArray.h"
#include "Math/Vector3f.h"
#include <fvec.h>
#include <math.h>
#include <string.h>
#include "Geometry.h"
#include "Math/Vector3.h"

static __forceinline float LenSq2D(const __m128 &v)
{
    float dz = 0.0f;
    return v.m128_f32[0] * v.m128_f32[0] + v.m128_f32[1] * v.m128_f32[1] + dz * dz;
}

#include <xmmintrin.h>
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

// ClipSegmentToAABB relies on VC8 seeing which registers ComputeOutcode
// preserves.
// FUNCTION: 0x004EAE80
unsigned char Geometry::ComputeOutcode(const Math::Vector4f *point, const Math::Vector4f *boxMax,
                                       const Math::Vector4f *boxMin)
{
    unsigned char r = 0;
    if (point->x > boxMin->x)
    {
        r = 1;
    }
    else if (point->x < boxMax->x)
    {
        r = 2;
    }
    if (point->y > boxMin->y)
    {
        r = r | 4;
    }
    else if (point->y < boxMax->y)
    {
        r = r | 8;
    }
    if (point->z > boxMin->z)
    {
        r = r | 0x10;
    }
    else if (point->z < boxMax->z)
    {
        r = r | 0x20;
    }
    return r;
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

// FUNCTION: 0x004EB100
bool Geometry::PointInPolygon2D(float *point, void *polygon)
{
    ECBase::ECStaticArray<Math::Vector4f> *poly = static_cast<ECBase::ECStaticArray<Math::Vector4f> *>(polygon);
    unsigned n = poly->count;
    if (n < 3)
    {
        return false;
    }
    {
        float sum = 0.0f;
        unsigned i = 0;
        Vector3f a;
        Vector3f b;
        if (i < n)
        {
            int off = 0;
            do
            {
                unsigned cnt = poly->count;
                a.x = ((i >= cnt) ? &ECBase::ECStaticArray<Math::Vector4f>::s_default
                                  : reinterpret_cast<Math::Vector4f *>(static_cast<char *>(poly->data) + off))
                          ->x -
                      point[0];
                a.y = ((i >= cnt) ? &ECBase::ECStaticArray<Math::Vector4f>::s_default
                                  : reinterpret_cast<Math::Vector4f *>(static_cast<char *>(poly->data) + off))
                          ->y -
                      point[1];
                unsigned j = (i + 1) % n;
                b.x = ((j >= cnt) ? &ECBase::ECStaticArray<Math::Vector4f>::s_default
                                  : &static_cast<Math::Vector4f *>(poly->data)[j])
                          ->x -
                      point[0];
                b.y = ((j >= cnt) ? &ECBase::ECStaticArray<Math::Vector4f>::s_default
                                  : &static_cast<Math::Vector4f *>(poly->data)[j])
                          ->y -
                      point[1];
                sum = Vector3::AngleBetweenRadians(&a, &b) + sum;
                off += 0x10;
                ++i;
            } while (i < n);
        }
        float s = fabs(sum);
        if (s < 3.1415927410125732)
        {
            return false;
        }
        return true;
    }
    return false;
}

// FUNCTION: 0x004EB240
bool Geometry::SegmentMeetsCircle(const Math::Vector4f *a, const Math::Vector4f *b, const Math::Vector4f *c, float r)
{
    bool result = false;
    __m128 d1 = _mm_sub_ps(_mm_load_ps(&a->x), _mm_load_ps(&c->x));
    __m128 d2 = _mm_sub_ps(_mm_load_ps(&b->x), _mm_load_ps(&c->x));
    float dist2 = LenSq2D(d2);
    double y = ((const volatile __m128 &)d1).m128_f32[1];
    double x = ((const volatile __m128 &)d1).m128_f32[0];
    float rr = r * r;
    float zero = 0;
    float dist1 = (float)(x * x + y * y + zero * zero);
    bool inA = dist1 < rr;
    bool inB = dist2 < rr;
    if ((inA == 1 && (inB == inA || !inB)) || (!inA && inB == 1))
    {
        result = true;
    }
    else
    {
        float t = 0.0f;
        if (static_cast<unsigned char>(FootOnSegment(c, a, b, &t)) == true && t <= r * r)
        {
            result = true;
        }
    }
    return result;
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

// FUNCTION: 0x004EB570
bool Geometry::ClipSegmentToAABB(const Math::Vector4f *from, const Math::Vector4f *to, const Math::Vector4f *min,
                                 const Math::Vector4f *max, Math::Vector4f *hitOut, Math::Vector4f *normalOut)
{
    volatile bool result = false;
    unsigned char code = ComputeOutcode(from, min, max);
    if (!code)
    {
        if (hitOut)
            _mm_store_ps(&hitOut->x, _mm_load_ps(&from->x));
        result = true;
        return result;
    }
    if (code & ComputeOutcode(to, min, max))
    {
        result = false;
        return result;
    }

    __declspec(align(16)) Math::Vector4f delta;
    _mm_store_ps(&delta.x, _mm_sub_ps(_mm_load_ps(&to->x), _mm_load_ps(&from->x)));

    struct
    {
        float z, x, y;
    } normal;
    normal.x = 0;
    normal.y = 0;
    normal.z = 0;
    struct
    {
        float z, x, y;
    } point;

    if (code & 1)
    {
        point.z = (max->x - from->x) / delta.x;
        point.y = from->y * (1.0f - point.z) + to->y * point.z;
        point.z = from->z * (1.0f - point.z) + to->z * point.z;
        if (point.y >= min->y && point.y <= max->y && point.z >= min->z && point.z <= max->z)
        {
            point.x = max->x;
            normal.x = 1;
            goto hit;
        }
    }
    else if (code & 2)
    {
        point.z = (min->x - from->x) / delta.x;
        point.y = from->y * (1.0f - point.z) + to->y * point.z;
        point.z = from->z * (1.0f - point.z) + to->z * point.z;
        if (point.y >= min->y && point.y <= max->y && point.z >= min->z && point.z <= max->z)
        {
            point.x = min->x;
            normal.x = -1;
            goto hit;
        }
    }
    if (code & 4)
    {
        point.z = (max->y - from->y) / delta.y;
        point.x = from->x * (1.0f - point.z) + to->x * point.z;
        point.z = from->z * (1.0f - point.z) + to->z * point.z;
        if (point.x >= min->x && point.x <= max->x && point.z >= min->z && point.z <= max->z)
        {
            point.y = max->y;
            normal.y = 1;
            goto hit;
        }
    }
    else if (code & 8)
    {
        point.z = (min->y - from->y) / delta.y;
        point.x = from->x * (1.0f - point.z) + to->x * point.z;
        point.z = from->z * (1.0f - point.z) + to->z * point.z;
        if (point.x >= min->x && point.x <= max->x && point.z >= min->z && point.z <= max->z)
        {
            point.y = min->y;
            normal.y = -1;
            goto hit;
        }
    }
    if (code & 16)
    {
        normal.z = (max->z - from->z) / delta.z;
        point.x = from->x * (1.0f - normal.z) + to->x * normal.z;
        point.y = from->y * (1.0f - normal.z) + to->y * normal.z;
        if (point.x >= min->x && point.x <= max->x && point.y >= min->y && point.y <= max->y)
        {
            point.z = max->z;
            normal.z = 1;
            goto hit;
        }
    }
    else if (code & 32)
    {
        normal.z = (min->z - from->z) / delta.z;
        point.x = from->x * (1.0f - normal.z) + to->x * normal.z;
        point.y = from->y * (1.0f - normal.z) + to->y * normal.z;
        if (point.x >= min->x && point.x <= max->x && point.y >= min->y && point.y <= max->y)
        {
            point.z = min->z;
            normal.z = -1;
            goto hit;
        }
    }
    return result;

hit:
    result = true;
    if (hitOut)
    {
        hitOut->x = point.x;
        hitOut->y = point.y;
        hitOut->z = point.z;
    }
    if (normalOut)
    {
        normalOut->x = normal.x;
        normalOut->y = normal.y;
        normalOut->z = normal.z;
    }
    return result;
}

static __forceinline Math::Vector4f LineSum(const Math::Vector4f &a, const Math::Vector4f &b)
{
    return Math::Vector4f(_mm_add_ps(a.v, b.v));
}

static __forceinline Math::Vector4f LineDifference(const Math::Vector4f &a, const Math::Vector4f &b)
{
    return Math::Vector4f(_mm_sub_ps(a.v, b.v));
}

static __forceinline float SquareLineComponent(float value)
{
    return value * value;
}

static __forceinline float LineDot(const Math::Vector4f &a, const Math::Vector4f &b)
{
    return a.y * b.y + a.x * b.x + a.z * b.z;
}

static __forceinline float LineLengthSquared(const Math::Vector4f &v)
{
    return SquareLineComponent(v.y) + SquareLineComponent(v.x) + SquareLineComponent(v.z);
}
