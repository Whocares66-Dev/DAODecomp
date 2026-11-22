#ifndef NOMINMAX
#define NOMINMAX
#endif
#include "Multithreading/ScopedLock.h"  // verified class header (tools/adopt.py)
#ifndef WIN32
#define WIN32
#endif
// Prevent the project stand-in from shadowing the SDK's nested includes.
#define NxMat34 DAOUnusedNxMat34
#include <NxMat34.h>
#undef NxMat34
#include <NxPhysics.h>
#include <xmmintrin.h>
#include <math.h>

namespace Vector3 {
void* __cdecl DivideScalar(void* out, void* v, float s);
}

struct Vec3 { float x, y, z; };
namespace Physics {
NxVec3 __cdecl ToNxVec3(const Vec3& src);


class PhysicsScene {
public:
    char pad0[0x24];
    NxScene* nxScene;
    bool RaycastAnySegment(const float* origin, const float* end, unsigned int hitMask, bool flag);
};

// FUNCTION: 0x00821120
bool PhysicsScene::RaycastAnySegment(const float* origin, const float* end, unsigned int hitMask, bool flag)
{
    Multithreading::ScopedLock lock((char*)this + 4, false);
    lock.Lock(-1);
    __declspec(align(16)) float d[4];
    __m128 a = *(__m128*)origin;
    *(__m128*)d = _mm_sub_ps(*(__m128*)end, a);
    float sq = (d[0] * d[0] + d[1] * d[1]) + d[2] * d[2];
    float s = sqrtf(sq);
    if (s <= 1e-6f) {
        return false;
    }
    float unit[4];
    NxRay nxray(ToNxVec3(*(Vec3*)origin), ToNxVec3(*(Vec3*)Vector3::DivideScalar(unit, d, s)));
    unsigned int hit[4];
    hit[0] = hitMask;
    hit[1] = 0;
    hit[2] = 0;
    hit[3] = 0;
    NxGroupsMask& mask = *(NxGroupsMask*)hit;
    if (flag)
        return nxScene->raycastAnyBounds(nxray, NX_ALL_SHAPES, -1, s, &mask);
    return nxScene->raycastAnyShape(nxray, NX_ALL_SHAPES, -1, s, &mask, 0);
}
}
