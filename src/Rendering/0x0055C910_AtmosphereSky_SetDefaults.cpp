// Candidate for 0x0055C910 AtmosphereSky::SetDefaults.
#include <xmmintrin.h>
#include "Math/Matrix4x4f.h"  // verified class header (tools/adopt.py)

namespace Math {

}

class AtmosphereSky {
public:
    void SetDefaults(int preset);
    void Recompute(void* owner, float a, float b, float c, float d);
};

struct Vec3 { float x, y, z; };
struct __declspec(align(16)) Vec4 { float x, y, z, w; };

__forceinline float& SkyF(void* self, int off) { return *(float*)((char*)self + off); }

// FUNCTION: 0x0055C910
void AtmosphereSky::SetDefaults(int preset)
{
    SkyF(this, 0x30) = 1.0f;
    SkyF(this, 0x2c) = 1.0f;
    SkyF(this, 0x28) = 1.0f;
    SkyF(this, 0x34) = 2.0f;
    SkyF(this, 0x38) = 1.0f;
    SkyF(this, 0x3c) = 1.0f;
    SkyF(this, 0x40) = 1.0f;
    SkyF(this, 0x44) = 1.0f;
    SkyF(this, 0x48) = 1.0f;
    SkyF(this, 0x4c) = 1.0f;
    SkyF(this, 0x50) = -0.5f;
    SkyF(this, 0x70) = 1.0f;
    SkyF(this, 0x6c) = 1.0f;
    SkyF(this, 0x68) = 1.0f;
    SkyF(this, 0x54) = 1.0f;
    SkyF(this, 0x58) = 0.2f;
    SkyF(this, 0x5c) = -120.0f;
    SkyF(this, 0x60) = 2.0f;
    SkyF(this, 0x64) = 2.0f;
    SkyF(this, 0x08) = 1.0f;
    SkyF(this, 0x04) = 1.0f;
    SkyF(this, 0x00) = 1.0f;
    SkyF(this, 0x1c) = 0.0f;
    SkyF(this, 0x0c) = 0.0f;
    SkyF(this, 0x14) = 0.0f;
    SkyF(this, 0x10) = 1.0f;
    SkyF(this, 0x20) = 1.0f;
    SkyF(this, 0x18) = 1.0f;
    SkyF(this, 0x24) = 0.2f;

    __m128* id = (__m128*)Math::Matrix4x4f::GetIdentity();
    Vec4 up;
    _mm_store_ps((float*)((char*)this + 0x120), _mm_load_ps((float*)&id[0]));
    up.x = 0.0f;
    up.y = 1.0f;
    _mm_store_ps((float*)((char*)this + 0x130), _mm_load_ps((float*)&id[1]));
    up.z = 0.0f;
    _mm_store_ps((float*)((char*)this + 0x140), _mm_load_ps((float*)&id[2]));
    _mm_store_ps((float*)((char*)this + 0x150), _mm_load_ps((float*)&id[3]));
    *(Vec3*)((char*)this + 0x160) = *(Vec3*)&up;
    SkyF(this, 0x16c) = 1.0f;
    (*(volatile float*)((char*)this + 0x74)) = 10.0f;
    SkyF(this, 0x78) = 0.0f;
    SkyF(this, 0x78) = 0.0f;
    SkyF(this, 0x80) = 0.0f;
    SkyF(this, 0x7c) = 0.0f;

    switch (preset) {
    case 3:
        SkyF(this, 0x34) = 7.0f;
        SkyF(this, 0x40) = 20.0f;
        break;
    case 1:
        SkyF(this, 0x34) = 1.0f;
        break;
    case 0:
        SkyF(this, 0x4c) = 0.0f;
        break;
    case 2:
        SkyF(this, 0x34) = 7.0f;
        SkyF(this, 0x3c) = 2.0f;
        break;
    default:
        SkyF(this, 0x34) = 2.0f;
        break;
    }

    SkyF(this, 0x88) = 0.0f;
    *(int*)((char*)this + 0x84) = 1;
    Recompute(0, 0.0f, 1.0003000497817993f, 2.544999973274718e+25f, 0.0035000001080334187f);
    *(int*)((char*)this + 0x84) = 1;
}

