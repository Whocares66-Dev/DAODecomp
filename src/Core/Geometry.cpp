// The original translation unit of the object 0x004EAE80..0x004EB9F0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/CorePCH.h"
#include "FixedArray.h"
#include "Geometry.h"
#include "Math/MathPi.h"
#include "Math/Vector3Scale.h"
#include <math.h>
#include <xmmintrin.h>

template <> Math::Vector4f FixedArray<Math::Vector4f>::s_default(0.0f, 0.0f, 0.0f, 0.0f);

static inline float LenSq2D(float x, float y)
{
    const Math::Vector4f t(x, y, 0.0f);
    return Geometry::Dot3(t, t.v, t.z);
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
bool Geometry::FootOnSegment(const Math::Vector4f *point, const Math::Vector4f *start, const Math::Vector4f *end,
                             float *outDist2)
{
    const Math::Vector4f segment(_mm_sub_ps(end->v, start->v));
    const Math::Vector4f offset(_mm_sub_ps(point->v, start->v));
    const float lengthSquared = LenSq2D(segment.x, segment.y);
    const float dot = Dot3(offset, segment.v, offset.z);
    const float t = dot / lengthSquared;
    Math::Vector4f projection;
    Vector3::Scale3(&projection, &segment, t);
    Math::Vector4f residual;
    residual.v = _mm_sub_ps(projection.v, offset.v);
    *outDist2 = LenSq2D(residual.x, residual.y);
    return dot >= 0.0 && dot <= lengthSquared;
}

// FUNCTION: 0x004EB010
bool Geometry::PointWithinRadius2D(const Math::Vector4f *a, const Math::Vector4f *b, float r)
{
    Math::Vector4f diff(_mm_sub_ps(a->v, b->v));
    float distanceSquared = LenSq2D(diff.x, diff.y);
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
    if (magnitude < Math::PI)
        return false;
    return true;
}

// FUNCTION: 0x004EB240
bool Geometry::SegmentMeetsCircle(const Math::Vector4f *start, const Math::Vector4f *end, const Math::Vector4f *center,
                                  float radius)
{
    bool result = false;
    const Math::Vector4f *const endpoints[] = {start, end};
    const Math::Vector4f startOffset(_mm_sub_ps(endpoints[0]->v, center->v));
    const Math::Vector4f endOffset(_mm_sub_ps(endpoints[1]->v, center->v));
    const Vector3f endpoint(endOffset.x, endOffset.y, 0.0f);
    const float endDistanceSquared = endpoint.Dot(endpoint);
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
        if (FootOnSegment(center, endpoints[0], endpoints[1], &distanceSquared) == true &&
            distanceSquared <= radius * radius)
        {
            result = true;
        }
    }
    return result;
}

// FUNCTION: 0x004EB340
bool Geometry::WithinRadius2D(const Math::Vector4f *a, float ra, const Math::Vector4f *b, float rb)
{
    Math::Vector4f diff(_mm_sub_ps(a->v, b->v));
    float distanceSquared = LenSq2D(diff.x, diff.y);
    return distanceSquared <= (ra + rb) * (ra + rb);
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

// FUNCTION: 0x004EB3B0
bool Geometry::InCone2D(const Math::Vector4f *point, float radius, const Math::Vector4f *origin,
                        const Math::Vector4f *facing, float angle, float reach)
{
    if (angle >= 0.0f && angle <= 180.0f && WithinRadius2D(point, radius, origin, reach))
    {
        float heading = Vector3::ToAngle(*facing);
        float halfAngle = angle * 0.5f;
        Math::Vector4f leftEnd;
        const Math::Vector4f *leftDirection = Vector3::FromAngle(&leftEnd, halfAngle + heading);
        Math::Vector4f rightEnd;
        Vector3::Scale3(&rightEnd, leftDirection, reach);
        leftEnd.v = _mm_add_ps(origin->v, rightEnd.v);

        Math::Vector4f rightVector;
        const Math::Vector4f *rightDirection = Vector3::FromAngle(&rightVector, heading - halfAngle);
        Vector3::Scale3(&rightEnd, rightDirection, reach);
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

static inline float Interpolate(const float &from, const float &to, float t)
{
    return from * (1.0f - t) + to * t;
}

// FUNCTION: 0x004EB570
bool Geometry::ClipSegmentToAABB(const Math::Vector4f *from, const Math::Vector4f *to, const Math::Vector4f *min,
                                 const Math::Vector4f *max, Math::Vector4f *hitOut, Math::Vector4f *normalOut)
{
    bool hit = false;
    const unsigned char code = ComputeOutcode(from, min, max);
    if (!code)
    {
        if (hitOut)
            hitOut->v = from->v;
        hit = true;
    }
    else if (code & ComputeOutcode(to, min, max))
    {
        hit = false;
    }
    else
    {
        Math::Vector4f delta;
        delta.v = _mm_sub_ps(to->v, from->v);

        float normalX = 0.0f;
        float normalY = 0.0f;
        float normalZ = 0.0f;
        float pointX, pointY, pointZ;

        if (code & AboveMaxX)
        {
            const float t = (max->x - from->x) / delta.x;
            pointY = Interpolate(from->y, to->y, t);
            pointZ = Interpolate(from->z, to->z, t);
            if (pointY >= min->y && pointY <= max->y && pointZ >= min->z && pointZ <= max->z)
            {
                pointX = max->x;
                normalX = 1.0f;
                hit = true;
            }
        }
        else if (code & BelowMinX)
        {
            const float t = (min->x - from->x) / delta.x;
            pointY = Interpolate(from->y, to->y, t);
            pointZ = Interpolate(from->z, to->z, t);
            if (pointY >= min->y && pointY <= max->y && pointZ >= min->z && pointZ <= max->z)
            {
                pointX = min->x;
                normalX = -1.0f;
                hit = true;
            }
        }
        if (!hit)
        {
            if (code & AboveMaxY)
            {
                const float t = (max->y - from->y) / delta.y;
                pointX = Interpolate(from->x, to->x, t);
                pointZ = Interpolate(from->z, to->z, t);
                if (pointX >= min->x && pointX <= max->x && pointZ >= min->z && pointZ <= max->z)
                {
                    pointY = max->y;
                    normalY = 1.0f;
                    hit = true;
                }
            }
            else if (code & BelowMinY)
            {
                const float t = (min->y - from->y) / delta.y;
                pointX = Interpolate(from->x, to->x, t);
                pointZ = Interpolate(from->z, to->z, t);
                if (pointX >= min->x && pointX <= max->x && pointZ >= min->z && pointZ <= max->z)
                {
                    pointY = min->y;
                    normalY = -1.0f;
                    hit = true;
                }
            }
        }
        if (!hit)
        {
            if (code & AboveMaxZ)
            {
                const float t = (max->z - from->z) / delta.z;
                pointX = Interpolate(from->x, to->x, t);
                pointY = Interpolate(from->y, to->y, t);
                if (pointX >= min->x && pointX <= max->x && pointY >= min->y && pointY <= max->y)
                {
                    pointZ = max->z;
                    normalZ = 1.0f;
                    hit = true;
                }
            }
            else if (code & BelowMinZ)
            {
                const float t = (min->z - from->z) / delta.z;
                pointX = Interpolate(from->x, to->x, t);
                pointY = Interpolate(from->y, to->y, t);
                if (pointX >= min->x && pointX <= max->x && pointY >= min->y && pointY <= max->y)
                {
                    pointZ = min->z;
                    normalZ = -1.0f;
                    hit = true;
                }
            }
        }
        if (hit)
        {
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
        }
    }
    return hit;
}
