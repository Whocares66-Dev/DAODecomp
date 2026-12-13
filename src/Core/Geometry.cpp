// The original translation unit of the object 0x004EAE80..0x004EB9F0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/CorePCH.h"
#include "FixedArray.h"
#include "Geometry.h"
#include "Math/Vector3.h"
#include <math.h>
#include <xmmintrin.h>

template <> Math::Vector4f FixedArray<Math::Vector4f>::s_default(0.0f, 0.0f, 0.0f, 0.0f);

static inline float LenSq2D(const __m128 &v)
{
    const float dz = 0.0f;
    return v.m128_f32[0] * v.m128_f32[0] + v.m128_f32[1] * v.m128_f32[1] + dz * dz;
}

namespace
{
enum Outcode
{
    AboveMaxX = 1,
    BelowMinX = 2,
    AboveMaxY = 4,
    BelowMinY = 8,
    AboveMaxZ = 0x10,
    BelowMinZ = 0x20
};
} // namespace

// ClipSegmentToAABB relies on VC8 seeing which registers ComputeOutcode
// preserves.
// FUNCTION: 0x004EAE80
unsigned char Geometry::ComputeOutcode(const Math::Vector4f *point, const Math::Vector4f *boxMin,
                                       const Math::Vector4f *boxMax)
{
    unsigned char code = 0;
    if (point->x > boxMax->x)
    {
        code = AboveMaxX;
    }
    else if (point->x < boxMin->x)
    {
        code = BelowMinX;
    }
    if (point->y > boxMax->y)
    {
        code |= AboveMaxY;
    }
    else if (point->y < boxMin->y)
    {
        code |= BelowMinY;
    }
    if (point->z > boxMax->z)
    {
        code |= AboveMaxZ;
    }
    else if (point->z < boxMin->z)
    {
        code |= BelowMinZ;
    }
    return code;
}

// FUNCTION: 0x004EAF10
int Geometry::FootOnSegment(const Math::Vector4f *point, const Math::Vector4f *start, const Math::Vector4f *end,
                            float *outDist2)
{
    const Math::Vector4f segment(_mm_sub_ps(end->v, start->v));
    const Math::Vector4f offset(_mm_sub_ps(point->v, start->v));
    const float lengthSquared = LenSq2D(segment.v);
    const float dot = Dot3(offset, segment.v, offset.z);
    const float t = dot / lengthSquared;
    Math::Vector4f projection;
    projection.x = t * segment.x;
    projection.y = t * segment.y;
    projection.z = t * segment.z;
    Math::Vector4f residual;
    _mm_store_ps(&residual.x, _mm_sub_ps(projection.v, offset.v));
    *outDist2 = LenSq2D(residual.v);
    return dot >= 0.0 && dot <= lengthSquared;
}

// FUNCTION: 0x004EB010
int Geometry::PointWithinRadius2D(const Math::Vector4f *a, const Math::Vector4f *b, float r)
{
    Math::Vector4f diff;
    _mm_store_ps(&diff.x, _mm_sub_ps(a->v, b->v));
    const float dz = 0.0f;
    float distanceSquared = diff.y * diff.y + diff.x * diff.x + dz * dz;
    return distanceSquared <= r * r;
}

// FUNCTION: 0x004EB070
bool Geometry::PointInTriangle(Math::Vector4f *p, Math::Vector4f *a, Math::Vector4f *b, Math::Vector4f *c)
{
    const double by = b->y;
    if (0.0f > (p->x - a->x) * (by - a->y) - (b->x - a->x) * (p->y - a->y))
    {
        return false;
    }
    if ((c->y - b->y) * (p->x - b->x) - (c->x - b->x) * (p->y - b->y) < 0.0f)
    {
        return false;
    }
    const double pointX = p->x - c->x;
    if (pointX * (a->y - c->y) - (a->x - c->x) * (p->y - c->y) < 0.0f)
        return false;
    return true;
}

// FUNCTION: 0x004EB100
bool Geometry::PointInPolygon2D(float *point, FixedArray<Math::Vector4f> *polygon)
{
    const unsigned n = polygon->Size();
    if (n < 3)
        return false;

    float sum = 0.0f;
    Math::Vector4f a(0.0f, 0.0f, 0.0f);
    Math::Vector4f b(0.0f, 0.0f, 0.0f);
    for (unsigned i = 0; i < n; ++i)
    {
        a.x = (*polygon)[i].x - point[0];
        a.y = (*polygon)[i].y - point[1];
        const unsigned j = (i + 1) % n;
        b.x = (*polygon)[j].x - point[0];
        b.y = (*polygon)[j].y - point[1];
        sum += Vector3::AngleBetweenRadians(&a, &b);
    }
    const float magnitude = fabs(sum);
    if (magnitude < 3.1415927410125732f)
        return false;
    return true;
}

// FUNCTION: 0x004EB240
bool Geometry::SegmentMeetsCircle(const Math::Vector4f *start, const Math::Vector4f *end, const Math::Vector4f *center,
                                  float radius)
{
    bool result = false;
    const Math::Vector4f startOffset(_mm_sub_ps(start->v, center->v));
    const Math::Vector4f endOffset(_mm_sub_ps(end->v, center->v));
    const float endDistanceSquared = LenSq2D(endOffset.v);
    const double y = startOffset.y;
    const double x = startOffset.x;
    const float radiusSquared = radius * radius;
    const float dz = 0.0f;
    const float startDistanceSquared = static_cast<float>(x * x + y * y + dz * dz);
    const bool startInside = startDistanceSquared < radiusSquared;
    const bool endInside = endDistanceSquared < radiusSquared;
    // The original checks both endpoints inside, then each endpoint alone.
    if ((startInside == true && endInside == true) || (startInside == true && !endInside) ||
        (!startInside && endInside == true))
    {
        result = true;
    }
    else
    {
        float distanceSquared = 0.0f;
        if (static_cast<unsigned char>(FootOnSegment(center, start, end, &distanceSquared)) == 1 &&
            distanceSquared <= radius * radius)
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
    _mm_store_ps(&diff.x, _mm_sub_ps(a->v, b->v));
    const float dz = 0.0f;
    float distanceSquared = diff.y * diff.y + diff.x * diff.x + dz * dz;
    return distanceSquared <= (ra + rb) * (ra + rb);
}

static inline void ScaleDirection(Math::Vector4f &result, const Math::Vector4f *direction, float reach)
{
    result.x = direction->x * reach;
    result.y = direction->y * reach;
    result.z = direction->z * reach;
}

// Which side of the edge start->end the point lies on (2D cross product).
static inline double SideOfEdge(const Math::Vector4f &point, const Math::Vector4f &start, const Math::Vector4f &end)
{
    double first = end.y - start.y;
    first *= point.x - start.x;
    const double bx = end.x;
    double second = bx - start.x;
    const double ay = point.y;
    second *= ay - start.y;
    return first - second;
}

// NONMATCHING: 39 bytes differ; canonical const Math::Vector4f* parameters home esi/edi at prologue (+0x14/+0x18) instead of after the angle range check (+0x36/+0x39)
// FUNCTION: 0x004EB3B0
bool Geometry::InCone2D(const Math::Vector4f *point, float radius, const Math::Vector4f *origin,
                        const Math::Vector4f *facing, float angle, float reach)
{
    if (angle >= 0.0f && angle <= 180.0f && static_cast<unsigned char>(WithinRadius2D(point, radius, origin, reach)))
    {
        float heading = Vector3::ToAngle(*facing);
        float halfAngle = angle * 0.5f;
        Math::Vector4f leftEnd;
        const Math::Vector4f *leftDirection = Vector3::FromAngle(&leftEnd, halfAngle + heading);
        Math::Vector4f rightEnd;
        ScaleDirection(rightEnd, leftDirection, reach);
        leftEnd.v = _mm_add_ps(origin->v, rightEnd.v);

        Math::Vector4f rightVector;
        const Math::Vector4f *rightDirection = Vector3::FromAngle(&rightVector, heading - halfAngle);
        ScaleDirection(rightEnd, rightDirection, reach);
        rightEnd.v = _mm_add_ps(origin->v, rightEnd.v);

        if (0.0 < SideOfEdge(*point, rightEnd, *origin))
        {
            double e1 = point->x - origin->x;
            e1 *= leftEnd.y - origin->y;
            double e2 = point->y - origin->y;
            e2 *= leftEnd.x - origin->x;
            if (0.0 < e1 - e2)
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
            hitOut->v = from->v;
        result = true;
        return result;
    }
    if (code & ComputeOutcode(to, min, max))
    {
        result = false;
        return result;
    }

    Math::Vector4f delta;
    delta.v = _mm_sub_ps(to->v, from->v);

    float normalX = 0;
    float normalY = 0;
    float normalZ = 0;
    float pointX, pointY, pointZ;

    if (code & AboveMaxX)
    {
        float t = (max->x - from->x) / delta.x;
        pointY = from->y * (1.0f - t) + to->y * t;
        pointZ = from->z * (1.0f - t) + to->z * t;
        if (pointY >= min->y && pointY <= max->y && pointZ >= min->z && pointZ <= max->z)
        {
            pointX = max->x;
            normalX = 1;
            goto hit;
        }
    }
    else if (code & BelowMinX)
    {
        float t = (min->x - from->x) / delta.x;
        pointY = from->y * (1.0f - t) + to->y * t;
        pointZ = from->z * (1.0f - t) + to->z * t;
        if (pointY >= min->y && pointY <= max->y && pointZ >= min->z && pointZ <= max->z)
        {
            pointX = min->x;
            normalX = -1;
            goto hit;
        }
    }
    if (code & AboveMaxY)
    {
        float t = (max->y - from->y) / delta.y;
        pointX = from->x * (1.0f - t) + to->x * t;
        pointZ = from->z * (1.0f - t) + to->z * t;
        if (pointX >= min->x && pointX <= max->x && pointZ >= min->z && pointZ <= max->z)
        {
            pointY = max->y;
            normalY = 1;
            goto hit;
        }
    }
    else if (code & BelowMinY)
    {
        float t = (min->y - from->y) / delta.y;
        pointX = from->x * (1.0f - t) + to->x * t;
        pointZ = from->z * (1.0f - t) + to->z * t;
        if (pointX >= min->x && pointX <= max->x && pointZ >= min->z && pointZ <= max->z)
        {
            pointY = min->y;
            normalY = -1;
            goto hit;
        }
    }
    if (code & AboveMaxZ)
    {
        float t = (max->z - from->z) / delta.z;
        pointX = from->x * (1.0f - t) + to->x * t;
        pointY = from->y * (1.0f - t) + to->y * t;
        if (pointX >= min->x && pointX <= max->x && pointY >= min->y && pointY <= max->y)
        {
            pointZ = max->z;
            normalZ = 1;
            goto hit;
        }
    }
    else if (code & BelowMinZ)
    {
        float t = (min->z - from->z) / delta.z;
        pointX = from->x * (1.0f - t) + to->x * t;
        pointY = from->y * (1.0f - t) + to->y * t;
        if (pointX >= min->x && pointX <= max->x && pointY >= min->y && pointY <= max->y)
        {
            pointZ = min->z;
            normalZ = -1;
            goto hit;
        }
    }
    return result;

hit:
    result = true;
    if (hitOut)
    {
        hitOut->x = pointX;
        hitOut->y = pointY;
        hitOut->z = pointZ;
    }
    if (normalOut)
    {
        normalOut->x = normalX;
        normalOut->y = normalY;
        normalOut->z = normalZ;
    }
    return result;
}
