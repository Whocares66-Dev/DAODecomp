// Candidate for 0x004EED50 Geometry::NearestPointOnSegment. Check: python tools/daocheck.py <this file>
#include <xmmintrin.h>
#include <intrin.h>

struct Vector3 {
    union {
        struct { float x, y, z, w; };
        __m128 m;
    };
    Vector3(const Vector3& v) : x(v.x), y(v.y), z(v.z) {}
    Vector3() {}
    Vector3(__m128 v) : m(v) {}
    Vector3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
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

static __forceinline float Square(float v) { return v * v; }

static __forceinline float LengthSquared(const Vector3& v)
{
    return Square(v.y) + Square(v.x) + Square(v.z);
}

class Geometry {
public:
    static Vector3 NearestPointOnSegment(const Vector3* a, const Vector3* b, const Vector3* p);
};

static __forceinline float Range(float& t, const double& hi, const double& lo)
{
    if (hi < t)
        t = static_cast<float>(hi);
    if (lo > t)
        t = static_cast<float>(lo);
    return t;
}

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
