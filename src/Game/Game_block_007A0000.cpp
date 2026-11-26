#include <xmmintrin.h>
#include <math.h>

class EffectHolder {
public:
    virtual void vfn0();
    virtual void vfn1();
    virtual void vfn2();
    virtual void vfn3();
    virtual void vfn4();
    virtual void vfn5();
    virtual void vfn6();
    virtual void vfn7();
    virtual void vfn8();
    virtual void vfn9();
    virtual void vfn10();
    virtual void vfn11();
    virtual void vfn12();
    virtual void vfn13();
    virtual void vfn14();
    virtual void vfn15();
    virtual void vfn16();
    virtual void SetVisualState(int id, unsigned char mode);
    unsigned char unk4;
    unsigned char mode5;
};

struct VisualEffect {
    int pad0[0x1d];
    int visualId;   // +0x74
};

class EffectsManager {
public:
    int RemoveVisualEffect(void* holder, void* effect);
    void SelectTopEffectVisual(void* holder, void* effect, bool flag);
};

class CDataArrays {
public:
    int pad0[8];
    CDataArrays();
    void SetFlag(int index, unsigned char flag);
    void SetFloat(int index, float value);
    void SetVector(int index, void* position);
};

class CCObject {
public:
    int pad0[0x62];
    static int __stdcall AddMoveToLocationSubAction(void* object, void* position, unsigned char flag, float value, int a, int b);
    void AddSubAction(int a, int b, int front, unsigned char c, int d);
};

struct Vec3f {
    float x;
    float y;
    float z;
    Vec3f() : x(0.0f), y(0.0f), z(0.0f) {}
};

struct AnimationPlacementBase {
    bool unk0;
    bool unk1;
    AnimationPlacementBase() : unk0(false), unk1(false) {}
};

class AnimationPlacement : public AnimationPlacementBase {
public:
    AnimationPlacement();
    char pad2[0xE];
    Vec3f pos;
    float unk1C;
    float unk20;
    float unk24;
    bool unk28;
};

__declspec(align(16)) struct Vec4f { float x, y, z, w; };

namespace SubActions {
int WithinBand(const Vec4f* a, const Vec4f* b, float p3, float p4);
}

// From src/Game/0x007A0150_EffectsManager_RemoveVisualEffect.cpp
// FUNCTION: 0x007A0150
int EffectsManager::RemoveVisualEffect(void* holder, void* effect)
{
    if (effect != 0) {
        VisualEffect* e = (VisualEffect*)effect;
        if (e->visualId != -1) {
            EffectHolder* h = (EffectHolder*)holder;
            h->SetVisualState(e->visualId, h->mode5);
            e->visualId = -1;
            SelectTopEffectVisual(holder, effect, false);
        }
    }
    return 1;
}

// From src/Game/0x007A1B00_CCObject_AddMoveToLocationSubAction.cpp
// FUNCTION: 0x007A1B00
int __stdcall CCObject::AddMoveToLocationSubAction(void* object, void* position, unsigned char flag, float value, int a, int b)
{
    if (object != 0) {
        CDataArrays* p = new CDataArrays();
        p->SetFlag(1, flag);
        p->SetFloat(0, value);
        p->SetVector(0, position);
        ((CCObject*)object)->AddSubAction(0xe, (int)p, b, 0, 0);
        return 1;
    }
    return 0;
}

// From src/Game/0x007A23F0_AnimationPlacement_AnimationPlacement.cpp
// FUNCTION: 0x007A23F0
AnimationPlacement::AnimationPlacement()
{
    unk28 = false;
    unk20 = 0.0f;
    unk24 = 1.0f;
}

// From src/Game/0x007A3090_SubActions_WithinBand.cpp
// FUNCTION: 0x007A3090
int SubActions::WithinBand(const Vec4f* a, const Vec4f* b, float p3, float p4)
{
    Vec4f d;
    _mm_store_ps((float*)&d, _mm_sub_ps(_mm_load_ps((const float*)b), _mm_load_ps((const float*)a)));
    float zero = 0.0f;
    float sum = d.y * d.y + d.x * d.x + zero * zero;
    volatile float t = (float)sqrt((double)sum);
    float s = t;
    double band = 0.05000000074505806;
    double lo = p4 - band;
    if (lo < 0.0) {
        lo = 0.0;
    }
    int ok = (lo <= s) ? 1 : 0;
    int res = (s <= p3 + band) ? 1 : 0;
    return res & ok;
}
