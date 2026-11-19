#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>
namespace Physics { NxMat34 __cdecl ToNxMat34(const float* src); }
// FUNCTION: 0x00837AE0
NxMat34 __cdecl Physics::ToNxMat34(const float* src) {
    NxMat34 dest;
    dest.M.setRowMajorStride4(src);
    dest.t = NxVec3(src[3], src[7], src[11]);
    return dest;
}
