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

// FUNCTION: 0x008220D0
float __stdcall Geometry::AngleToSphereEdgeDegrees(const Math::Vector4f *start, const Math::Vector4f *end,
                                                   const Math::Vector4f *point, float distance)
{
    Math::Vector4f dir;
    const __m128 &vs = *(const __m128 *)start;
    _mm_store_ps(&dir.x, _mm_sub_ps(_mm_load_ps(&end->x), vs));
    double den = (double)dir.x * dir.x + (double)dir.y * dir.y + (double)dir.z * (double)dir.z;
    double num = (point->y - start->y) * dir.y + (point->x - start->x) * dir.x + (point->z - start->z) * dir.z;
    float t = (float)(num / den);
    Math::Vector4f v;
    v.x = t * dir.x;
    v.y = t * dir.y;
    v.z = t * dir.z;
    *(__m128 *)&v = _mm_sub_ps(_mm_add_ps(vs, *(__m128 *)&v), *(const __m128 *)point);
    Math::Vector4f n;
    Vector3 *nn = Vector3::Normalized((Vector3 *)&n, (const Vector3 *)&v);
    __m128 pv = _mm_load_ps(&point->x);
    v.x = nn->x * distance;
    v.y = nn->y * distance;
    v.z = nn->z * distance;
    *(__m128 *)&v = _mm_sub_ps(_mm_add_ps(pv, *(__m128 *)&v), *(const __m128 *)start);
    Vector3 *nd2 = Vector3::Normalized((Vector3 *)&n, (const Vector3 *)&dir);
    return Vector3::AngleBetweenUnitDegrees(Vector3::Normalized((Vector3 *)&dir, (const Vector3 *)&v), nd2);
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
                                         const Math::Vector4f *end, Math::Vector4f *out1, Math::Vector4f *out2)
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
