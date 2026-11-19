// Candidate for 0x0069A0E0 CCObject::MeleeRingSpot.
#include <xmmintrin.h>

namespace Math {
struct __declspec(align(16)) Vector4f {
    float x, y, z, w;
};
}

class CCObject {
public:
    int pad0[0x48];
    Math::Vector4f position;
    unsigned char MeleeRingSpot(int a, float* out, int c, int d, int e);
};

// FUNCTION: 0x0069A0E0
unsigned char CCObject::MeleeRingSpot(int a, float* out, int c, int d, int e)
{
    __m128 v = *(__m128*)&position;
    *(__m128*)out = v;
    return 1;
}
