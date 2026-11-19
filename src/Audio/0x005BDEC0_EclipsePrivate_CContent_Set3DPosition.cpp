// Candidate for 0x005BDEC0 EclipsePrivate::CContent::Set3DPosition. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include <xmmintrin.h>

namespace EclipsePrivate {
class CContent {
public:
    int pad0[16];
    __m128 position;
    void Set3DPosition(const float* pos);
};
}

// FUNCTION: 0x005BDEC0
void EclipsePrivate::CContent::Set3DPosition(const float* pos)
{
    position = *(const __m128*)pos;
}
