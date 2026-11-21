#include <xmmintrin.h>

class Animation {
public:
    static void __stdcall AccumulateWeightedVector3(void* accum, void* sample, float* totalWeight, float weight);
};

struct __declspec(align(16)) Vec4f {
    float x;
    float y;
    float z;
    float w;
};

__forceinline void scaleVec(Vec4f& r, const Vec4f& a, float f) {
    r.x = a.x * f;
    r.y = a.y * f;
    r.z = a.z * f;
}
// FUNCTION: 0x00811030
void __stdcall Animation::AccumulateWeightedVector3(void* accum, void* sample, float* totalWeight, float weight)
{
    Vec4f* a = (Vec4f*)accum;
    float* pw = totalWeight;
    Vec4f* s = (Vec4f*)sample;
    float tw = *pw;
    Vec4f t;
    t.x = a->x * tw;
    t.y = a->y * tw;
    t.z = a->z * tw;
    *(__m128*)a = *(__m128*)&t;
    float sum = *pw + weight;
    *pw = sum;
    Vec4f t2;
    scaleVec(t2, *s, weight);
    __m128 acc = _mm_add_ps(*(__m128*)a, *(__m128*)&t2);
    Vec4f t3;
    *(__m128*)&t3 = acc;
    float r = 1.0f / sum;
    Vec4f u;
    scaleVec(u, t3, r);
    *(__m128*)a = *(__m128*)&u;
}
