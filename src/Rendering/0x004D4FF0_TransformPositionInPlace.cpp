// Candidate for 0x004D4FF0 TransformPositionInPlace.
#include <xmmintrin.h>

namespace Math {
struct Vector4f {
    union {
        __m128 vec;
        struct {
            float x, y, z, w;
        };
    };
    void NormalizeW();
};
struct Matrix4x4f {
    static float* MultiplyVector4(float* out, float* matrix, float* v);
};
}

class Transformable {
public:
    char pad0[0x10];
    Math::Vector4f position;
    void TransformPositionInPlace(float* matrix);
};

// FUNCTION: 0x004D4FF0
void Transformable::TransformPositionInPlace(float* matrix)
{
    Math::Vector4f v;
    v.x = position.x;
    v.y = position.y;
    v.z = position.z;
    v.w = 1.0f;
    Math::Vector4f out;
    float* r = Math::Matrix4x4f::MultiplyVector4((float*)&out, matrix, (float*)&v);
    Math::Vector4f res;
    res.x = r[0];
    res.y = r[1];
    res.z = r[2];
    res.w = r[3];
    res.NormalizeW();
    position.vec = res.vec;
}
