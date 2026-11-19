#include <xmmintrin.h>

namespace Math {
class __declspec(align(16)) Vector4f {
public:
    float x;
    float y;
    float z;
    float w;
    void* Add(void* result, void* other);
};
}

// FUNCTION: 0x00A38A20
void* Math::Vector4f::Add(void* result, void* other) {
    *(__m128*)result = _mm_add_ps(*(__m128*)other, *(__m128*)this);
    return result;
}
