#include <xmmintrin.h>

class Vector3 {
public:
    float x, y, z;
    static Vector3* __cdecl Normalized(Vector3* out, const Vector3* in);
};

// FUNCTION: 0x0057BEC0
Vector3* __cdecl Vector3::Normalized(Vector3* out, const Vector3* in)
{
    float len2 = in->x * in->x + in->y * in->y + in->z * in->z;
    float r;
    _mm_store_ss(&r, _mm_rsqrt_ss(_mm_load_ss(&len2)));
    float ty = in->y * r;
    float tz = in->z * r;
    out->x = in->x * r;
    out->y = ty;
    out->z = tz;
    return out;
}
