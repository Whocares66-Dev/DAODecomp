#include <xmmintrin.h>

struct Vec4 {
    float x, y, z, w;
};

struct CClientExoApp {
    int GetObjectById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

struct CProjectile {
    char pad0[0x4bc];
    unsigned int casterId;
    char pad1[0x4d0 - 0x4c0];
    Vec4 sourcePosition;

    void* GetSourcePosition(void* out);
};

// FUNCTION: 0x007E6EA0
void* CProjectile::GetSourcePosition(void* out)
{
    Vec4* __restrict o = (Vec4*)out;
    o->x = sourcePosition.x;
    o->y = sourcePosition.y;
    o->z = sourcePosition.z;
    char* obj;
    if (casterId != 0xffffffff && (obj = (char*)g_clientExoApp->GetObjectById(casterId)) != 0) {
        *(__m128*)out = *(__m128*)(obj + 0x120);
    }
    return out;
}
