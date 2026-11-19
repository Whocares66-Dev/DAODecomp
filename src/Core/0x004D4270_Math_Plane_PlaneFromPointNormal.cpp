#include <xmmintrin.h>

namespace Math {
struct Vector3 {
    float x, y, z;
    static float* Normalized(void* out, const void* v);
};
struct Vec4 {
    float x, y, z, w;
};
struct N3 {
    float v[3];
    N3() { v[0] = 0; v[1] = 0; v[2] = 0; }
};
class Plane {
public:
    virtual ~Plane();
    int pad0[3];
    N3 n;
    float distance;
    Plane(const Vector3* point, const Vector3* normal);
};
}

using Math::Plane;
using Math::Vector3;
using Math::Vec4;

static __forceinline float Dot(const Vector3& a, const Vector3& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

// FUNCTION: 0x004D4270
Plane::Plane(const Vector3* point, const Vector3* normal) {
    Vec4 buf;
    float* r = Vector3::Normalized(&buf, normal);
    *(__m128*)n.v = *(__m128*)r;
    distance = Dot(*(const Vector3*)n.v, *point);
}
