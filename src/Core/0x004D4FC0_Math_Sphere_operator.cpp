#include <xmmintrin.h>

namespace Math {
struct Vector4f {
    float x;
    float y;
    float z;
    float w;
    Vector4f() : x(0.0f), y(0.0f), z(0.0f) {}
};
class Sphere {
public:
    virtual ~Sphere() {}
    char pad0[0x10 - 4];
    Vector4f center;
    float radius;
    Sphere& operator=(const Sphere& other);
};
}

// FUNCTION: 0x004D4FC0
Math::Sphere& Math::Sphere::operator=(const Sphere& other)
{
    if (&other != this) {
        radius = other.radius;
        _mm_store_ps(&center.x, _mm_load_ps(&other.center.x));
    }
    return *this;
}
