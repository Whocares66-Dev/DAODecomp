#include <xmmintrin.h>

namespace Math {
__declspec(align(16)) struct Vector4 { float x, y, z, w; };
struct Vector3 {
    float x, y, z;
    static Vector4* Normalized(void* out, const Vector3* v);
};
class Plane {
public:
    char pad0[0x10];
    Vector3 normal;
    float distance;
    void SetFromPointNormal(const Vector3* point, const Vector3* src);
};
}

using Math::Plane;
using Math::Vector3;
using Math::Vector4;

static __forceinline float Dot(const Vector3& a, const Vector3& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

// FUNCTION: 0x004D4450
void Plane::SetFromPointNormal(const Vector3* point, const Vector3* src) {
    Vector4 buf;
    Vector4* r = Vector3::Normalized(&buf, src);
    *(__m128*)&normal = *(__m128*)r;
    distance = Dot(normal, *point);
}
