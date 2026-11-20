#include <xmmintrin.h>

struct __declspec(align(16)) Vector3 {
    union {
        struct { float x, y, z; };
        __m128 v;
    };

    inline Vector3() {}
    inline Vector3(float _x, float _y, float _z) : x(_x), y(_y), z(_z) {}
    inline Vector3(__m128 _v) : v(_v) {}

    inline Vector3 operator*(float s) const {
        return Vector3(x * s, y * s, z * s);
    }

    inline Vector3 operator+(const Vector3& rhs) const {
        return Vector3(_mm_add_ps(v, rhs.v));
    }
};

class AnimClip {
public:
    static Vector3 InterpolateVectorKeys(float t0, float t1, float x, const Vector3& v0, const Vector3& v1);
};

// FUNCTION: 0x00A38C60
Vector3 AnimClip::InterpolateVectorKeys(float t0, float t1, float x, const Vector3& v0, const Vector3& v1)
{
    return (v1 * (x - t0) + v0 * (t1 - x)) * (1.0f / (t1 - t0));
}
