// The original translation unit of the object 0x004EE610..0x004EEED0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/CorePCH.h"
#include "FixedArray.h"
#include "Math/Vector3f.h"
#include <fvec.h>
#include <math.h>
#include <string.h>
#include "Geometry.h"
#include "Math/Vector3.h"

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

#include <xmmintrin.h>
#include "dao_vc8_intrin.h"

static __forceinline float Dot3(const Vector3f &a, const Vector3f &b, float offsetZ)
{
    return a.y * b.y + b.x * a.x + offsetZ * b.z;
}

static __forceinline float Dot3(const Math::Vector4f &offset, const __m128 &direction, float offsetZ)
{
    return offset.y * direction.m128_f32[1] + offset.x * direction.m128_f32[0] + offsetZ * direction.m128_f32[2];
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

// FUNCTION: 0x004EE610
Math::Vector4f Geometry::ProjectOnLine(const Math::Vector4f *a, const Math::Vector4f *b, const Math::Vector4f *p)
{
    static Math::Vector4f s_lineDir(0.0f, 0.0f, 0.0f);
    s_lineDir.v = LineDifference(*b, *a).v;
    float len2 = LineLengthSquared(s_lineDir);
    if (len2 != 0.0f)
    {
        len2 = LineDot(LineDifference(*p, *a), s_lineDir) / len2;
    }
    return LineSum(*a, Math::Vector4f(len2 * s_lineDir.x, len2 * s_lineDir.y, len2 * s_lineDir.z));
}

// FUNCTION: 0x004EE730
int Geometry::SegmentSphereIntersections(const Math::Vector4f *center, float radius, const Math::Vector4f *start,
                                         const Math::Vector4f *end, Math::Vector4f *out1, Math::Vector4f *out2, int)
{
    Math::Vector4f direction(_mm_sub_ps(_mm_load_ps(&end->x), start->v));
    Math::Vector4f offset;
    offset.v = _mm_sub_ps(start->v, center->v);
    Math::Vector4f startOrScaled;
    startOrScaled.v = start->v;

    float a = direction.x * direction.x + direction.y * direction.y + direction.z * direction.z;
    float b = offset.y * direction.y + offset.x * direction.x + offset.z * direction.z;
    b = b + b;
    float c = offset.y * offset.y + offset.x * offset.x + offset.z * offset.z;
    c = c - radius * radius;
    float discriminant = b * b - a * c * 4.0;

    const float zero = 0.0f;
    const float one = 1.0f;

    if (discriminant == zero)
    {
        float t = -b / (2.0f * a);
        if (t >= zero && t <= one)
        {
            offset.x = direction.x * t;
            offset.y = direction.y * t;
            offset.z = direction.z * t;
            out1->v = _mm_add_ps(startOrScaled.v, offset.v);
            return 1;
        }
        return 0;
    }

    if (discriminant > zero)
    {
        int hitCount = 2;
        struct
        {
            float parameter;
        } roots;
        const float squareRoot = static_cast<float>(sqrt(static_cast<double>(discriminant)));
        roots.parameter = (squareRoot - b) / (2.0f * a);
        if (!(roots.parameter >= zero && roots.parameter <= one))
        {
            hitCount = 1;
        }
        else
        {
            Vector3f product;
            const F32vec4 base = _mm_load_ps(&startOrScaled.x);
            const volatile Math::Vector4f &step = direction;
            product.x = step.x * roots.parameter;
            product.y = step.y * roots.parameter;
            product.z = direction.z * roots.parameter;
            out1->v = _mm_add_ps(base, product.simd);
        }
        roots.parameter = (-b - squareRoot) / (2.0f * a);
        if (roots.parameter >= zero && roots.parameter <= one)
        {
            if (hitCount == 2)
            {
                Math::Vector4f *scaled =
                    static_cast<Math::Vector4f *>(Vector3::Scale3(&startOrScaled, &direction.x, roots.parameter));
                out2->v = _mm_add_ps(_mm_load_ps(&start->x), scaled->v);
            }
            else
            {
                Math::Vector4f *scaled =
                    static_cast<Math::Vector4f *>(Vector3::Scale3(&startOrScaled, &direction.x, roots.parameter));
                out1->v = _mm_add_ps(_mm_load_ps(&scaled->x), start->v);
            }
        }
        else
        {
            --hitCount;
        }
        return hitCount;
    }
    return 0;
}

// FUNCTION: 0x004EE9B0
int Geometry::SegmentIntersectsPolygon(const Math::Vector4f *verts, int count, const Math::Vector4f *a,
                                       const Math::Vector4f *b, Math::Vector4f *outPoint, Math::Vector4f *outNormal)
{
    float startDistance;
    float endDistance;
    Vector3 edgeCross;
    float startWeight;
    float endWeight;
    Math::Vector4f scale;
    const float *origin = &verts->x;
    const float *bEnd = &b->x;
    Math::Vector4f normal(0.0f, 0.0f, 0.0f);
    edgeCross.x = 0.0f;
    edgeCross.y = 0.0f;
    edgeCross.z = 0.0f;
    float length;
    int trianglesLeft = count - 2;
    Math::Vector4f *normalOutput = outNormal;

    if (trianglesLeft > 0)
    {
        Vector3 firstEdge;
        Vector3 secondEdge;
        const Math::Vector4f *vertex = verts;
        do
        {
            const Math::Vector4f &middle = vertex[1];
            firstEdge.x = middle.x - vertex[0].x;
            firstEdge.y = middle.y - vertex[0].y;
            firstEdge.z = middle.z - vertex[0].z;
            const Math::Vector4f &last = vertex[2];
            secondEdge.x = last.x - vertex[0].x;
            secondEdge.y = last.y - vertex[0].y;
            secondEdge.z = last.z - vertex[0].z;
            ++vertex;
            --trianglesLeft;
            normal.x = (firstEdge.y * secondEdge.z - firstEdge.z * secondEdge.y) + normal.x;
            normal.y = normal.y + (secondEdge.x * firstEdge.z - firstEdge.x * secondEdge.z);
            normal.z = (secondEdge.y * firstEdge.x - firstEdge.y * secondEdge.x) + normal.z;
        } while (trianglesLeft != 0);
    }

    double ny = normal.y;
    double nx = normal.x;
    double nz = normal.z;
    float squared = nx * nx + ny * ny + nz * nz;
    length = sqrtf(squared);
    float tolerance = 1e-08f;
    if (!(length < tolerance))
    {
        float inverseLength = (float)(1.0 / length);
        scale.x = inverseLength;
        scale.y = inverseLength;
        scale.z = inverseLength;
        normal.v = _mm_mul_ps(normal.v, scale.v);
        double dotY = origin[1] * static_cast<double>(normal.y);
        double dotX = origin[0] * static_cast<double>(normal.x);
        float dot = dotX + dotY + static_cast<double>(normal.z) * origin[2];
        float planeOffset = -dot;
        float startDot = a->x * normal.x + a->y * normal.y + a->z * normal.z;
        startDistance = startDot + planeOffset;
        float endDot = bEnd[0] * normal.x + bEnd[1] * normal.y + bEnd[2] * normal.z;
        endDistance = endDot + planeOffset;
        float zero = 0.0f;
        if (!(startDistance < zero) && !(endDistance > zero) && startDistance != endDistance)
        {
            int edgeIndex = 0;
            endWeight = startDistance / (startDistance - endDistance);
            startWeight = 1.0f - endWeight;
            Math::Vector4f point;
            point.x = a->x * startWeight + b->x * endWeight;
            double endFactor = endWeight;
            double startFactor = startWeight;
            point.y = b->y * endFactor + a->y * startFactor;
            point.z = a->z * startFactor + b->z * endFactor;

            Vector3 edge;
            Vector3 toPoint;
            const Math::Vector4f *current = verts;
            unsigned char inside = 1;
            for (; inside; ++edgeIndex)
            {
                if (edgeIndex >= count)
                    break;
                const int nextIndex = (edgeIndex + 1) % count;
                edge.x = verts[nextIndex].x - current->x;
                edge.y = verts[nextIndex].y - current->y;
                edge.z = verts[nextIndex].z - current->z;
                toPoint.x = point.x - current->x;
                toPoint.y = point.y - current->y;
                toPoint.z = point.z - current->z;
                const double yzProduct = static_cast<double>(edge.y) * toPoint.z;
                edgeCross.x = yzProduct - edge.z * toPoint.y;
                edgeCross.y = toPoint.x * edge.z - edge.x * toPoint.z;
                edgeCross.z = toPoint.y * edge.x - edge.y * toPoint.x;
                inside = 0.0 <= normal.x * edgeCross.x + normal.y * edgeCross.y + normal.z * edgeCross.z;
                ++current;
            }
            if (inside)
            {
                if (normalOutput)
                    normalOutput->v = normal.v;
                if (outPoint)
                    memcpy(outPoint, &point, sizeof(point));
            }
            return inside != 0;
        }
    }
    return false;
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
