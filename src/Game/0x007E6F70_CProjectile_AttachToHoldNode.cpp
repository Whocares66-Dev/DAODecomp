#include "EffectsHolder.h"  // verified class header (tools/adopt.py)

struct Vec4 { float x, y, z, w; };

namespace Math {
struct Vector4f {
    static float* __cdecl ScaledXYZ(float* out, float* v, float s);
    static void* UnitZW();
};
}

namespace SmartData {
struct Attribute {
    int pad[4];
    unsigned int Get();
};
}

struct VfxManager {
    static VfxManager* __cdecl Get();
    int Place(void* a, int id, int b, int c, int d, int e);
};

// VFX placement parameters, unrelated to the effect-list Stub.
struct VfxPlacementParams {
    int value;
    unsigned int attr;
    float scale;
    int unk;
    void FreeBuffer_0xC();
    __forceinline VfxPlacementParams() : scale(1.0f), unk(0) {}
    ~VfxPlacementParams() { FreeBuffer_0xC(); }
};

// Target object (the animation's target): slot 19 and slot 60 are used
struct Target {
    virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3();
    virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7();
    virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11();
    virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15();
    virtual void d16(); virtual void d17(); virtual void d18();
    virtual int f4C();
    virtual void d20(); virtual void d21(); virtual void d22(); virtual void d23();
    virtual void d24(); virtual void d25(); virtual void d26(); virtual void d27();
    virtual void d28(); virtual void d29(); virtual void d30(); virtual void d31();
    virtual void d32(); virtual void d33(); virtual void d34(); virtual void d35();
    virtual void d36(); virtual void d37(); virtual void d38(); virtual void d39();
    virtual void d40(); virtual void d41(); virtual void d42(); virtual void d43();
    virtual void d44(); virtual void d45(); virtual void d46(); virtual void d47();
    virtual void d48(); virtual void d49(); virtual void d50(); virtual void d51();
    virtual void d52(); virtual void d53(); virtual void d54(); virtual void d55();
    virtual void d56(); virtual void d57(); virtual void d58(); virtual void d59();
    virtual unsigned char f0F0(int a, void* b, unsigned int c, void* offset, int d);
};

// Hold node: slot 10 used
struct HoldNode {
    virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3();
    virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7();
    virtual void d8(); virtual void d9();
    virtual unsigned int vf28();
};

// Animation interface at +0x70 of a CCObject (not an EffectsHolder).
// Slot 24 is GetAnimation.
struct ObjectAnimationInterface {
    virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3();
    virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7();
    virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11();
    virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15();
    virtual void d16(); virtual void d17(); virtual void d18(); virtual void d19();
    virtual void d20(); virtual void d21(); virtual void d22(); virtual void d23();
    virtual void* GetAnimation();
};

struct AnimInner {
    int pad0;
    Target* target;
};

struct Anim {
    char pad0[0x18];
    AnimInner* inner;
};

struct CClientExoApp {
    int GetObjectById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;

struct CCObject {
    char pad0[4];
    SmartData::Attribute field4;
    char pad1[0x70 - 4 - 0x10];
    ObjectAnimationInterface fx;

    void SetPosition(void* pos, bool force);
};

struct CProjectile : CCObject {
    char pad2[0x448 - 0x74];
    int state;
    char pad3[0x480 - 0x44c];
    int attachedVfxHandle;
    char pad4[0x4ac - 0x484];
    int attachedVfxRow;
    char pad5[0x4bc - 0x4b0];
    unsigned int casterId;
    char pad6[0x4d0 - 0x4c0];
    Vec4 sourcePosition;
    char pad7[0x4f0 - 0x4e0];
    float holdOffset;

    HoldNode* GetCasterHoldNode();
    void AttachToHoldNode();
};

// FUNCTION: 0x007E6F70
void CProjectile::AttachToHoldNode()
{
    CCObject* obj = (CCObject*)g_clientExoApp->GetObjectById(casterId);
    if (obj != 0) {
        Anim* a = (Anim*)obj->fx.GetAnimation();
        if (a != 0) {
            Target* t = a->inner->target;
            if (t != 0) {
                int iVar4 = t->f4C();
                if (iVar4 != 0) {
                    Anim* a2 = (Anim*)fx.GetAnimation();
                    Target* piVar1 = a2->inner->target;
                    HoldNode* piVar6 = GetCasterHoldNode();
                    if (piVar1 != 0 && piVar6 != 0) {
                        __declspec(align(16)) Vec4 afStack;
                        Math::Vector4f::ScaledXYZ((float*)&afStack, (float*)Math::Vector4f::UnitZW(), holdOffset);
                        // vf28 takes no arguments; offset and zero belong to the outer five-argument call.
                        if (piVar1->f0F0(iVar4, piVar6, piVar6->vf28(), &afStack, 0)) {
                            goto LAB_skip;
                        }
                    }
                }
            }
        }
    }
    SetPosition(&sourcePosition, false);
LAB_skip:
    if (attachedVfxRow != 0) {
        VfxPlacementParams s;
        s.value = attachedVfxRow;
        s.attr = field4.Get();
        attachedVfxHandle = VfxManager::Get()->Place(&s, -1, 0, 0, 0, 0);
    }
    if (state == 0) {
        state = 1;
    }
}




