#include <math.h>
#include <xmmintrin.h>

class Scene {
public:
    virtual void unk00();
    virtual void unk04();
    virtual void unk08();
    virtual void unk0C();
    virtual void unk10();
    virtual void unk14();
    virtual void unk18();
    virtual void unk1C();
    virtual void unk20();
    virtual void unk24();
    virtual void unk28();
    virtual void unk2C();
    virtual void unk30(void* outHits, void* centre, float radius, unsigned int mask, int extra);
};

namespace World {
Scene* CurrentScene();
void __stdcall OverlapSphere(void* outHits, void* centre, float radius, unsigned int mask);
}

class GraphicsDevice {
public:
    virtual void unk0();
    virtual void unk1();
    virtual void unk2();
    virtual void unk3();
    virtual void unk4();
    virtual void unk5();
    virtual void unk6();
    virtual void unk7();
    virtual void unk8();
    virtual void* GetCamera();
};

__declspec(align(16)) struct Vec4 {
    float x, y, z, w;
    Vec4 operator-(const Vec4& b) const
    {
        Vec4 r;
        _mm_store_ps(&r.x, _mm_sub_ps(_mm_load_ps(&x), _mm_load_ps(&b.x)));
        return r;
    }
};

class CameraNode {
public:
    virtual void unk0();
    virtual void unk1();
    virtual void unk2();
    virtual void unk3();
    virtual void unk4();
    virtual void unk5();
    virtual void unk6();
    virtual void unk7();
    virtual void unk8();
    virtual void unk9();
    virtual void unk10();
    virtual void unk11();
    virtual void unk12();
    virtual void unk13();
    virtual void GetPosition(Vec4* out);
};

namespace Stub {
    class Holder {
    public:
        CameraNode* GetDword_0xC0();
    };
}

extern GraphicsDevice* g_graphics;

struct WorldObject {
    int pad0[0x120/4];
    __m128 pos;
};

static __forceinline Vec4 Sub(const Vec4& a, const Vec4& b)
{
    Vec4 r;
    _mm_store_ps(&r.x, _mm_sub_ps(_mm_load_ps(&a.x), _mm_load_ps(&b.x)));
    return r;
}

namespace World {
float __cdecl DistanceToCamera(WorldObject* object, ...);
}

// From src/World/0x00648C00_World_OverlapSphere.cpp
// FUNCTION: 0x00648C00
void __stdcall World::OverlapSphere(void* outHits, void* centre, float radius, unsigned int mask)
{
    Scene* scene = CurrentScene();
    if (scene != 0) {
        scene->unk30(outHits, centre, radius, mask, 0);
    }
}

// From src/World/0x007C4E20_World_DistanceToCamera.cpp
// FUNCTION: 0x007C4E20
float __cdecl World::DistanceToCamera(WorldObject* object, ...)
{
    CameraNode* cam = ((Stub::Holder*)g_graphics->GetCamera())->GetDword_0xC0();
    Vec4 p;
    p.x = 0.0f;
    p.y = 0.0f;
    p.z = 0.0f;
    cam->GetPosition(&p);
    Vec4 d; *(__m128*)&d = _mm_sub_ps(object->pos, *(__m128*)&p); float s = d.y*d.y + d.x*d.x + d.z*d.z; return sqrtf(s);
}
