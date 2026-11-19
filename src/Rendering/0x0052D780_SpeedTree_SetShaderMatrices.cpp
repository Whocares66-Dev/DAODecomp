// Candidate for 0x0052D780 SpeedTree::SetShaderMatrices. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include <xmmintrin.h>

namespace SpeedTree {
extern __m128 s_lightProbeIrradiance;
}
extern __m128 DAT_00c31750;
extern __m128 DAT_00c31760;
extern __m128 DAT_00c31770;
extern __m128 DAT_00c31780;
extern __m128 DAT_00c31790;
extern __m128 DAT_00c317a0;
extern __m128 DAT_00c317b0;
extern __m128 DAT_00c317c0;
extern __m128 DAT_00c317d0;
extern __m128 DAT_00c317e0;
extern __m128 DAT_00c317f0;

// FUNCTION: 0x0052D780
namespace SpeedTree {
void __cdecl SetShaderMatrices(void* matrixA, void* matrixB, void* matrixC)
{
    __m128* a = (__m128*)matrixA;
    __m128* b = (__m128*)matrixB;
    __m128* c = (__m128*)matrixC;
    s_lightProbeIrradiance = a[0];
    DAT_00c31750 = a[1];
    DAT_00c31760 = a[2];
    DAT_00c31770 = a[3];
    DAT_00c31780 = b[0];
    DAT_00c31790 = b[1];
    DAT_00c317a0 = b[2];
    DAT_00c317b0 = b[3];
    DAT_00c317c0 = c[0];
    DAT_00c317d0 = c[1];
    DAT_00c317e0 = c[2];
    DAT_00c317f0 = c[3];
}
}
