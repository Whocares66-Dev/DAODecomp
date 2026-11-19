#include <xmmintrin.h>

class Quaternion {
public:
    static float* RotateVector(float* out, const Quaternion* q, float* v);
};

class CCAreaOfEffectObject {
public:
    static void CornerFromLocal(__m128* base, const Quaternion* q, float x, float y, __m128* out);
};

// FUNCTION: 0x007E4730
void CCAreaOfEffectObject::CornerFromLocal(__m128* base, const Quaternion* q, float x, float y, __m128* out)
{
    float v[4];
    __declspec(align(16)) float r[4];
    v[0] = x;
    v[1] = y;
    v[2] = 0.0f;
    float* rot = Quaternion::RotateVector(r, q, v);
    __m128 sum = _mm_add_ps(*base, *(__m128*)rot);
    *out = sum;
}
