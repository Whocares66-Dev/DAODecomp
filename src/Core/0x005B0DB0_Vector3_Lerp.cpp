#include <xmmintrin.h>

class Vector3 {
public:
    float x;
    float y;
    float z;
    static float* Lerp(float* out, float* a, float* b, float t);
};

// FUNCTION: 0x005B0DB0
float* __cdecl Vector3::Lerp(float* out, float* a, float* b, float t)
{
    __declspec(align(16)) float s1[4];
    __declspec(align(16)) float s2[4];
    s1[0] = b[0] * t;
    s1[1] = b[1] * t;
    s1[2] = b[2] * t;
    float omt = 1.0f - t;
    s2[0] = a[0] * omt;
    s2[1] = a[1] * omt;
    s2[2] = a[2] * omt;
    __m128 r = _mm_add_ps(_mm_load_ps(s2), _mm_load_ps(s1));
    _mm_store_ps(out, r);
    return out;
}
