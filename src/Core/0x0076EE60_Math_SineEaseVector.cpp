#include <xmmintrin.h>
#include <math.h>

class Math {
public:
    static void* __stdcall SineEaseVector(void* out, void* from, void* to, float t);
};

// FUNCTION: 0x0076EE60
void* __stdcall Math::SineEaseVector(void* out, void* from, void* to, float t)
{
    __declspec(align(16)) struct Vec4 { float x, y, z, w; };
    float arg = t * 3.1415927410125732 - 1.5707963705062866;
    float s = sinf(arg);
    float f = (float)((s + 1.0) * 0.5);
    __m128 fr = _mm_load_ps((float*)from);
    __m128 d = _mm_sub_ps(_mm_load_ps((float*)to), fr);
    Vec4 dv;
    _mm_store_ps(&dv.x, d);
    Vec4 v;
    v.x = dv.x * f;
    v.y = dv.y * f;
    v.z = dv.z * f;
    __m128 r = _mm_add_ps(_mm_load_ps((float*)from), *(__m128*)&v.x);
    _mm_store_ps((float*)out, r);
    return out;
}
