#include <xmmintrin.h>

namespace Math {
class Vector4f {
public:
    float x;
    float y;
    float z;
    float w;
    void NormalizeW();
    void* NormalizedW(float* source);
};
}

// FUNCTION: 0x00452EF0
void* Math::Vector4f::NormalizedW(float* source) {
    __declspec(align(16)) Math::Vector4f tmp;
    float a = source[0];
    float b = source[1];
    float c = source[2];
    float d = source[3];
    tmp.x = a;
    tmp.y = b;
    tmp.z = c;
    tmp.w = d;
    tmp.NormalizeW();
    *(__m128*)this = *(__m128*)&tmp;
    return this;
}
