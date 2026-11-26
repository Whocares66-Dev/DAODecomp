#include <xmmintrin.h>

namespace Animation {
void __stdcall AddScaledVector3(void* dest, void* vec, float scale);
}

struct Vec4 {
    __declspec(align(16)) float v[4];
};

// FUNCTION: 0x008110F0
void __stdcall Animation::AddScaledVector3(void* dest, void* vec, float scale)
{
    Vec4 t;
    float* s = (float*)vec;
    float* d = (float*)dest;
    t.v[0] = scale * s[0];
    t.v[1] = s[1] * scale;
    t.v[2] = scale * s[2];
    _mm_store_ps(d, _mm_add_ps(_mm_load_ps(d), _mm_load_ps(t.v)));
}
