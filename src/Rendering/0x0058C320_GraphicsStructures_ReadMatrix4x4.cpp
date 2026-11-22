#include <windows.h>
#include <string.h>
#include <xmmintrin.h>
#include "Math/Matrix4x4f.h"  // verified class header (tools/adopt.py)

extern "C" void _ReadWriteBarrier(void);

namespace Math {

}

namespace GraphicsStructures {

__declspec(align(16)) struct Mat16 {
    float m[16];
};

__forceinline void CopyRows(float* d, const void* s)
{
    __m128* o = (__m128*)d;
    const __m128* p = (const __m128*)s;
    o[0] = p[0];
    o[1] = p[1];
    o[2] = p[2];
    o[3] = p[3];
}

// FUNCTION: 0x0058C320
void* __cdecl ReadMatrix4x4(float* __restrict dst, const void* base, int offset)
{
    if (offset != -1) {
        Mat16 tmp;
        _ReadWriteBarrier();
        memcpy(&tmp, (const char*)base + offset, 64);
        *(__m128*)(dst + 0) = *(__m128*)(tmp.m + 0);
        *(__m128*)(dst + 4) = *(__m128*)(tmp.m + 4);
        *(__m128*)(dst + 8) = *(__m128*)(tmp.m + 8);
        *(__m128*)(dst + 12) = *(__m128*)(tmp.m + 12);
        return dst;
    }
    CopyRows(dst, Math::Matrix4x4f::GetIdentity());
    return dst;
}

}
