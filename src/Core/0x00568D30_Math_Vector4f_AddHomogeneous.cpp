#include <xmmintrin.h>

namespace Math {
class Vector4f {
public:
    float x;
    float y;
    float z;
    float w;
    void NormalizeW();
    void* AddHomogeneous(void* other);
};
}

// FUNCTION: 0x00568D30
void* Math::Vector4f::AddHomogeneous(void* other) {
    float* o = (float*)other;
    __declspec(align(16)) Math::Vector4f tmp;
    tmp.x = o[0];
    tmp.y = o[1];
    tmp.z = o[2];
    tmp.w = o[3];
    this->NormalizeW();
    tmp.NormalizeW();
    float keepW = this->w;
    _mm_store_ps((float*)this, _mm_add_ps(_mm_load_ps((float*)this), _mm_load_ps(&tmp.x)));
    this->w = keepW;
    return this;
}
