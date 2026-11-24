#include <xmmintrin.h>

__forceinline void Multiply(volatile float& out, const volatile float& a, float b) { out = a * b; }

#include "Math/Vector3.h"

// FUNCTION: 0x004EDE50
Vector3* __cdecl Vector3::NormalizedOrXAxis(Vector3* out, const Vector3* in)
{
    const Vector3* v = (const Vector3*)in;
    Vector3* o = (Vector3*)out;
    float len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    if (len2 <= 1e-06f) {
        const Vector3* u = UnitX();
        o->x = u->x;
        o->y = u->y;
        o->z = u->z;
    } else {
        float r;
        _mm_store_ss(&r, _mm_rsqrt_ss(_mm_load_ss(&len2)));
        float f = (3.0 - r * r * len2) * 0.5 * r;
        float fy = f * v->y;
        float fz;
        Multiply(fz, v->z, f);
        o->x = f * v->x;
        o->y = fy;
        o->z = fz;
    }
    return out;
}

