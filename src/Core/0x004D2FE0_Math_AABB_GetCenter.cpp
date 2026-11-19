#include <xmmintrin.h>

namespace Math {

class __declspec(align(16)) AABB {
public:
    char pad0[0x130];
    __m128 center;
    void GetCenter(void* out);
};

}

// FUNCTION: 0x004D2FE0
void Math::AABB::GetCenter(void* out)
{
    *(__m128*)out = center;
}
