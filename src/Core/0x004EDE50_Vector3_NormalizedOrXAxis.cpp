#include <xmmintrin.h>

__forceinline void Multiply(volatile float& out, const volatile float& a, float b) { out = a * b; }

class Vector3 {
public:
    float x;
    float y;
    float z;
    static __forceinline float* UnitX()
    {
        static Vector3 s_vector;
        static unsigned s_guard;
        if ((s_guard & 1) == 0) {
            s_guard = s_guard | 1;
            s_vector.x = 1.0f;
            s_vector.y = 0.0f;
            s_vector.z = 0.0f;
        }
        return &s_vector.x;
    }
    static Vector3* NormalizedOrXAxis(Vector3* out, const Vector3* in);
};

// FUNCTION: 0x004EDE50
Vector3* __cdecl Vector3::NormalizedOrXAxis(Vector3* out, const Vector3* in)
{
    const Vector3* v = (const Vector3*)in;
    Vector3* o = (Vector3*)out;
    float len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    if (len2 <= 1e-06f) {
        float* u = UnitX();
        o->x = u[0];
        o->y = u[1];
        o->z = u[2];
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

