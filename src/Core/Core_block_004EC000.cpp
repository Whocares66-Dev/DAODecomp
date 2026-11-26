#include <xmmintrin.h>

namespace Angle {
float Wrap(float angle, float lo, float hi);
}

class Vector3 {
public:
    float x;
    float y;
    float z;
    static void* UnitY();
};

struct Vec4f {
    union {
        struct { float x, y, z, w; };
        __m128 m;
    };
    Vec4f() {}
    Vec4f(__m128 v) : m(v) {}
    Vec4f(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

inline Vec4f operator-(const Vec4f& a, const Vec4f& b) { return Vec4f(_mm_sub_ps(a.m, b.m)); }
inline Vec4f operator+(const Vec4f& a, const Vec4f& b) { return Vec4f(_mm_add_ps(a.m, b.m)); }
inline float Dot3(const Vec4f& a, const Vec4f& b) { return a.y * b.y + a.x * b.x + a.z * b.z; }
inline float Sq(float v) { return v * v; }
inline float LengthSq3(const Vec4f& v) { return Sq(v.y) + Sq(v.x) + Sq(v.z); }

namespace Geometry {
Vec4f ProjectOnLine( const Vec4f* a, const Vec4f* b, const Vec4f* p);
}

// From src/Core/0x004EDD70_Angle_Wrap.cpp
// FUNCTION: 0x004EDD70
float Angle::Wrap(float angle, float lo, float hi)
{
    float a = angle;
    while (a < lo) {
        a = (float)(a + 360.0);
    }
    while (hi < a) {
        a = (float)(a - 360.0);
    }
    return a;
}

// From src/Core/0x004EDE20_Vector3_UnitY.cpp
// FUNCTION: 0x004EDE20
void* Vector3::UnitY()
{
    static unsigned s_guard;
    static Vector3 s_vector;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        s_vector.x = 0.0f;
        s_vector.y = 1.0f;
        s_vector.z = 0.0f;
    }
    return &s_vector;
}

// From src/Core/0x004EE610_Geometry_ProjectOnLine.cpp
// FUNCTION: 0x004EE610
Vec4f Geometry::ProjectOnLine( const Vec4f* a, const Vec4f* b, const Vec4f* p)
{
    static Vec4f s_lineDir(0.0f, 0.0f, 0.0f);
    s_lineDir = *b - *a;
    float len2 = LengthSq3(s_lineDir);
    if (len2 != 0.0f) {
        len2 = Dot3(*p - *a, s_lineDir) / len2;
    }
    return *a + Vec4f(len2 * s_lineDir.x, len2 * s_lineDir.y, len2 * s_lineDir.z);

}
