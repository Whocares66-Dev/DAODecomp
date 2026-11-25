// Candidate for 0x0069A0E0 CCObject::MeleeRingSpot.
#include "Math/Vector4f.h"
#include <xmmintrin.h>

#include "CCObject.h"

// FUNCTION: 0x0069A0E0
unsigned char CCObject::MeleeRingSpot(int a, float* out, int c, int d, int e)
{
    __m128 v = *(__m128*)&position;
    *(__m128*)out = v;
    return 1;
}
