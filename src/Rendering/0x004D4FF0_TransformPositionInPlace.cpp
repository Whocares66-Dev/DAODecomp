// Candidate for 0x004D4FF0 TransformPositionInPlace.
#include <xmmintrin.h>
#include "Math/Matrix4x4f.h"

namespace Homogeneous {
struct __declspec(align(16)) Vector4f : Math::Vector4f {
    void NormalizeW();
};
}

class Transformable {
public:
    char pad0[0x10];
    __declspec(align(16)) Math::Vector4f position;
    void TransformPositionInPlace(float* matrix);
};

// FUNCTION: 0x004D4FF0
void Transformable::TransformPositionInPlace(float* matrix)
{
    Homogeneous::Vector4f v;
    v.x = position.x;
    v.y = position.y;
    v.z = position.z;
    v.w = 1.0f;
    Homogeneous::Vector4f out;
    float* r = ((float* (__cdecl *)(float*, float*, float*))Math::Matrix4x4f::MultiplyVector4)((float*)&out, matrix, (float*)&v);
    Homogeneous::Vector4f res;
    res.x = r[0];
    res.y = r[1];
    res.z = r[2];
    res.w = r[3];
    res.NormalizeW();
    *(__m128*)&position = *(__m128*)&res;
}


