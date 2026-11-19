// Candidate for 0x005BDEA0 EclipsePrivate::CContent::Set3DVelocity. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include <xmmintrin.h>

namespace EclipsePrivate {
class CContent {
public:
    int pad0[24];
    __m128 velocity;
    void Set3DVelocity(const float* v);
};
}

// FUNCTION: 0x005BDEA0
void EclipsePrivate::CContent::Set3DVelocity(const float* v)
{
    velocity = _mm_load_ps(v);
}
