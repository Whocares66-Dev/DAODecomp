#include <xmmintrin.h>
#include "Quaternion.h"
#include "TwoDimArrayCache.h"
// Isolate the header auxiliary base from the full cache API.
#define TwoDimArrayCache ProjectileCacheHeaderBase
#include "ProjectileCache.h"
#undef TwoDimArrayCache

// Legacy angle helpers use the same vector storage.
namespace Legacy {
namespace Vector3 {
    float Elevation(const ::Vector3* v);
    float ToAngle(const ::Vector3* v);
}
}

extern ProjectileCache g_projectileCache;

struct CProjectile {
    char pad0[0x120];
    __declspec(align(16)) Vec4 sourcePosition;
    char pad1[0x4a4 - 0x130];
    int projectileRow;

    void* GetDestination(void* out);
    float ComputeLaunchAngle();
    Quaternion GetLaunchRotation();
};

// FUNCTION: 0x007E7F20
Quaternion CProjectile::GetLaunchRotation()
{
    __declspec(align(16)) struct { Vec4 dir; Vec4 d; } s;
    void* p = GetDestination(&s.d);
    _mm_store_ps((float*)&s.d, _mm_sub_ps(*(__m128*)p, *(__m128*)&sourcePosition));
    Vector3::Normalized((Vector3*)&s.dir, (const Vector3*)&s.d);
    unsigned int row = projectileRow;
    void* entry = reinterpret_cast<TwoDimArrayCache*>(&g_projectileCache)->GetEntry(row);
    float angle;
    if (*((char*)entry + 0x3a) == 0) {
        angle = Legacy::Vector3::Elevation((const Vector3*)&s.dir);
    } else {
        angle = ComputeLaunchAngle();
    }
    return Quaternion::FromYawPitchRoll(Legacy::Vector3::ToAngle((const Vector3*)&s.dir), angle, 0.0f);
}
