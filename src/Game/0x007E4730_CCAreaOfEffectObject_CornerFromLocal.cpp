#include <xmmintrin.h>
#include "Quaternion.h"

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
    Vector3* rot = Quaternion::RotateVector(reinterpret_cast<Vector3*>(r), q, reinterpret_cast<const Vector3*>(v));
    __m128 sum = _mm_add_ps(*base, *(__m128*)rot);
    *out = sum;
}
