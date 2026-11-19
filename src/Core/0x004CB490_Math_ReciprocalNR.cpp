#include <xmmintrin.h>

namespace Math {
float __cdecl ReciprocalNR(float x);
}

// FUNCTION: 0x004CB490
float __cdecl Math::ReciprocalNR(float x)
{
    float r;
    _mm_store_ss(&r, _mm_rcp_ss(_mm_load_ss(&x)));
    r = (float)((2.0 - r * x) * r);
    return r;
}
