#include <xmmintrin.h>

struct Vec3 { float x, y, z; };
__declspec(align(16)) struct Vec4 {
    float x, y, z, w;
    Vec4() {}
    Vec4(float ax, float ay, float az, float aw) : x(ax), y(ay), z(az), w(aw) {}
};

class Vector3 {
public:
    float x;
    float y;
    float z;
    float w;
    void* FromHomogeneous(void* v);
};

class CrustNode {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void Transform(Vec4* v);
};

class AnimObj {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual CrustNode* FindCrust(int index);
};

class AnimLink {
public:
    char pad0[4];
    AnimObj* obj;
};

class AnimBase {
public:
    char pad0[0x18];
    AnimLink* link;
};

class SEffectsHolder {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual AnimBase* GetAnimation();
};

class MeleeRing {
public:
    __m128 centre;      // 0x00
    char pad0[0x24 - 0x10];
    float offset;       // 0x24
    char pad1[0x2c - 0x28];
    int index;          // 0x2c
};

class MeleeRings {
public:
    MeleeRing* At(int index);
};

class CCCreature {
public:
    char pad0[0x70];
    SEffectsHolder effects;     // 0x70
    char pad1[0x120 - 0x74];
    Vec3 position;              // 0x120
    float positionW;
    float orientation[4];       // 0x130
    char pad3[0xb44 - 0x140];
    MeleeRings meleeRings;      // 0xb44
    void UpdateMeleeRingCentre(int ringIndex);
};

// FUNCTION: 0x006A3060
void CCCreature::UpdateMeleeRingCentre(int ringIndex)
{
    Vector3 tmp;
    MeleeRing* ring = meleeRings.At(ringIndex);
    Vec4 p;
    p.x = position.x;
    float py = position.y;
    float pz = position.z;
    int node = ring->index;
    p.y = py;
    p.z = pz;
    __m128 base;
    CrustNode* crust = 0;
    if (node != 0) {
        AnimBase* anim = effects.GetAnimation();
        if (anim != 0) {
            AnimObj* obj = anim->link->obj;
            if (obj != 0)
                crust = obj->FindCrust(node);
        }
    }
    if (crust != 0) {
        Vec4 v(0.0f, 0.0f, 0.0f, 1.0f);
        crust->Transform(&v);
        base = *(__m128*)tmp.FromHomogeneous(&v);
    } else {
        base = *(__m128*)&p;
    }
    float off = ring->offset;
    Vec4 d;
    d.x = orientation[0] * off;
    d.y = orientation[1] * off;
    d.z = orientation[2] * off;
    ring->centre = _mm_add_ps(base, *(__m128*)&d);
}
