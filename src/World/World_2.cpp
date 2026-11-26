#include "Math/CollisionOutputParameter.h"  // verified class header (tools/adopt.py)
#include <xmmintrin.h>

namespace World {
class __declspec(align(16)) HitResult {
    public:
        float unk0, unk4, unk8;
        int unkC, unk10, unk14;
        char unk18;
        int unk1C;
        int unk20[4];
        HitResult();
    };
void __stdcall ClassifyHit(HitResult*, Math::CollisionOutputParameter*);
}
__forceinline bool bit(unsigned int f, unsigned int n) { return ((f >> n) & 1) ? true : false; }

class Scene {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void CollectHits(void* outHits, void* from, void* to, unsigned int mask, unsigned int zero, unsigned int flag);
};

namespace World {
Scene* CurrentScene();
void __stdcall CollectRayHits(void* outHits, void* from, void* to, unsigned int mask, unsigned int flag);
}

__declspec(align(16)) struct Vec4 {
    float x;
    float y;
    float z;
};

inline float DistSq(const Vec4& p, const Vec4& q) {
    Vec4 d;
    *(__m128*)&d = _mm_sub_ps(*(__m128*)&p, *(__m128*)&q);
    return d.y * d.y + d.x * d.x + d.z * d.z;
}

class CameraSource {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38(float* out);
};

class Stub {
public:
    CameraSource* GetDword_0xC0();
};

class GraphicsDevice {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void* vf24();
};

extern GraphicsDevice* g_graphics;

namespace World {
int CompareHitsByCameraDistance(Vec4* a, Vec4* b);
}

// From src/World/0x00648B70_World_ClassifyHit.cpp
// FUNCTION: 0x00648B70
void __stdcall World::ClassifyHit(HitResult* out, Math::CollisionOutputParameter* hit)
{
    unsigned int f = hit->i20;
    if (!(f & 3) && !(f & 0x20000) && !bit(f, 2)) {
        if (bit(f, 5) || bit(f, 3)) out->unk10 = 1;
    } else if (hit->i28 != -1) {
        out->unk10 = 2;
        out->unk14 = hit->i28;
    }
}

// From src/World/0x00648BD0_World_CollectRayHits.cpp
// FUNCTION: 0x00648BD0
void __stdcall World::CollectRayHits(void* outHits, void* from, void* to, unsigned int mask, unsigned int flag)
{
    Scene* scene = CurrentScene();
    if (scene != 0) {
        scene->CollectHits(outHits, from, to, mask, 0, flag);
    }
}

// From src/World/0x0070B1A0_World_CompareHitsByCameraDistance.cpp
// FUNCTION: 0x0070B1A0
int World::CompareHitsByCameraDistance(Vec4* a, Vec4* b)
{
    void* g = g_graphics->vf24();
    CameraSource* src = reinterpret_cast<Stub*>(g)->GetDword_0xC0();
    if (src != 0) {
        Vec4 cam = { 0.0f, 0.0f, 0.0f };
        src->vf38(&cam.x);
        float d1 = DistSq(*a, cam);
        float d2 = DistSq(*b, cam);
        if (d1 < d2) {
            return -1;
        }
        if (d2 < d1) {
            return 1;
        }
    }
    return 0;
}
