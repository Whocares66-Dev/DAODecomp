#include "ECBase/ECStaticArray.h"
#include "Math/Vector3f.h"
#include <math.h>

#include "Geometry.h"
#include "Math/Vector3.h"

static __forceinline float LenSq2D(const __m128& v)
{
    float dz = 0.0f;
    return v.m128_f32[0] * v.m128_f32[0] + v.m128_f32[1] * v.m128_f32[1] + dz * dz;
}

// FUNCTION: 0x004EB100
bool Geometry::PointInPolygon2D(float* point, void* polygon)
{
    ECBase::ECStaticArray<Math::Vector4f>* poly = static_cast<ECBase::ECStaticArray<Math::Vector4f>*>(polygon);
    unsigned n = poly->count;
    if (n < 3) {
        return false;
    }
    {
        float sum = 0.0f;
        unsigned i = 0;
        Vector3f a;
        Vector3f b;
        if (i < n) {
            int off = 0;
            do {
                unsigned cnt = poly->count;
                a.x = ((i >= cnt)
                    ? &ECBase::ECStaticArray<Math::Vector4f>::s_default
                    : reinterpret_cast<Math::Vector4f*>(static_cast<char*>(poly->data) + off))->x - point[0];
                a.y = ((i >= cnt)
                    ? &ECBase::ECStaticArray<Math::Vector4f>::s_default
                    : reinterpret_cast<Math::Vector4f*>(static_cast<char*>(poly->data) + off))->y - point[1];
                unsigned j = (i + 1) % n;
                b.x = ((j >= cnt)
                    ? &ECBase::ECStaticArray<Math::Vector4f>::s_default
                    : &static_cast<Math::Vector4f*>(poly->data)[j])->x - point[0];
                b.y = ((j >= cnt)
                    ? &ECBase::ECStaticArray<Math::Vector4f>::s_default
                    : &static_cast<Math::Vector4f*>(poly->data)[j])->y - point[1];
                sum = Vector3::AngleBetweenRadians(&a, &b) + sum;
                off += 0x10;
                ++i;
            } while (i < n);
        }
        float s = fabs(sum);
        if (s < 3.1415927410125732) {
            return false;
        }
        return true;
    }
    return false;
}

// FUNCTION: 0x004EB240
bool Geometry::SegmentMeetsCircle(const Math::Vector4f* a, const Math::Vector4f* b, const Math::Vector4f* c, float r)
{
    bool result = false;
    __m128 d1 = _mm_sub_ps(_mm_load_ps(&a->x), _mm_load_ps(&c->x));
    __m128 d2 = _mm_sub_ps(_mm_load_ps(&b->x), _mm_load_ps(&c->x));
    float dist2 = LenSq2D(d2);
    double y = ((const volatile __m128&)d1).m128_f32[1];
    double x = ((const volatile __m128&)d1).m128_f32[0];
    float rr = r * r;
    float zero = 0;
    float dist1 = (float)(x*x + y*y + zero*zero);
    bool inA = dist1 < rr;
    bool inB = dist2 < rr;
    if ((inA == 1 && (inB == inA || !inB)) || (!inA && inB == 1)) {
        result = true;
    } else {
        float t = 0.0f;
        if (static_cast<unsigned char>(FootOnSegment(c, a, b, &t)) == true && t <= r * r) {
            result = true;
        }
    }
    return result;
}

// FUNCTION: 0x008220D0
float __stdcall Geometry::AngleToSphereEdgeDegrees(const Math::Vector4f* start, const Math::Vector4f* end, const Math::Vector4f* point, float distance)
{
    Math::Vector4f dir;
    const __m128& vs = *(const __m128*)start;
    _mm_store_ps(&dir.x, _mm_sub_ps(_mm_load_ps(&end->x), vs));
    double den = (double)dir.x * dir.x + (double)dir.y * dir.y + (double)dir.z * (double)dir.z;
    double num = (point->y - start->y) * dir.y + (point->x - start->x) * dir.x + (point->z - start->z) * dir.z;
    float t = (float)(num / den);
    Math::Vector4f v;
    v.x = t * dir.x;
    v.y = t * dir.y;
    v.z = t * dir.z;
    *(__m128*)&v = _mm_sub_ps(_mm_add_ps(vs, *(__m128*)&v), *(const __m128*)point);
    Math::Vector4f n;
    Vector3* nn = Vector3::Normalized((Vector3*)&n, (const Vector3*)&v);
    __m128 pv = _mm_load_ps(&point->x);
    v.x = nn->x * distance;
    v.y = nn->y * distance;
    v.z = nn->z * distance;
    *(__m128*)&v = _mm_sub_ps(_mm_add_ps(pv, *(__m128*)&v), *(const __m128*)start);
    Vector3* nd2 = Vector3::Normalized((Vector3*)&n, (const Vector3*)&dir);
    return Vector3::AngleBetweenUnitDegrees(Vector3::Normalized((Vector3*)&dir, (const Vector3*)&v), nd2);
}
