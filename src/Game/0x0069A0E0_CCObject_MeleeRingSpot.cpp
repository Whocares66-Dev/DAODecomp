// Candidate for 0x0069A0E0 CCObject::MeleeRingSpot.
#include "Math/Vector4f.h"
#include <xmmintrin.h>

#include "CCObject.h"

// FUNCTION: 0x0069A0E0
unsigned char CCObject::MeleeRingSpot(unsigned int attackerId, Math::Vector4f* out, float space, bool claim, int flag)
{
    __m128 v = *(__m128*)&position;
    out->v = v;
    return 1;
}
