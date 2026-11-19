#include <xmmintrin.h>
#include <math.h>

namespace Math {
class Vector4f {
public:
    float x;
    float y;
    float z;
    float w;
    static float __cdecl Distance(void* a, void* b);
};
}

// FUNCTION: 0x004519D0
float __cdecl Math::Vector4f::Distance(void* a, void* b) {
    __m128 d = _mm_sub_ps(_mm_load_ps((float*)a), _mm_load_ps((float*)b));
    __declspec(align(16)) Vector4f diff;
    _mm_store_ps(&diff.x, d);
    float s = (diff.y * diff.y + diff.x * diff.x) + diff.z * diff.z;
    return sqrtf(s);
}
