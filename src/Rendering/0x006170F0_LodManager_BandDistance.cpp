#include <xmmintrin.h>

class AnimBase {
public:
    void* GetPosition(void* outPosition);
};

namespace Math {
class Vector4f {
public:
    static float __cdecl Distance(void* a, void* b);
};
}

__declspec(align(16)) struct Vec4 {
    float x, y, z, w;
};

class CAppearance {
public:
    char pad0[0x68];
    float sizeExtent;
};

class CCCreature {
public:
    virtual void vf00(); virtual void vf01(); virtual void vf02(); virtual void vf03();
    virtual void vf04(); virtual void vf05(); virtual void vf06(); virtual void vf07();
    virtual void vf08(); virtual void vf09(); virtual void vf0A(); virtual void vf0B();
    virtual void vf0C(); virtual void vf0D(); virtual void vf0E(); virtual void vf0F();
    virtual void vf10(); virtual void vf11(); virtual void vf12(); virtual void vf13();
    virtual void vf14(); virtual void vf15(); virtual void vf16(); virtual void vf17();
    virtual void vf18(); virtual void vf19(); virtual void vf1A(); virtual void vf1B();
    virtual void vf1C(); virtual void vf1D(); virtual void vf1E(); virtual void vf1F();
    virtual void vf20(); virtual void vf21(); virtual void vf22(); virtual void vf23();
    virtual void vf24(); virtual void vf25(); virtual void vf26(); virtual void vf27();
    virtual void vf28(); virtual void vf29(); virtual void vf2A(); virtual void vf2B();
    virtual void vf2C(); virtual void vf2D(); virtual void vf2E(); virtual void vf2F();
    virtual void vf30(); virtual void vf31(); virtual void vf32(); virtual void vf33();
    virtual void vf34(); virtual void vf35(); virtual void vf36(); virtual void vf37();
    virtual void vf38(); virtual void vf39(); virtual void vf3A(); virtual void vf3B();
    virtual void vf3C(); virtual void vf3D(); virtual void vf3E(); virtual void vf3F();
    virtual void vf40(); virtual void vf41(); virtual void vf42(); virtual void vf43();
    virtual void vf44(); virtual void vf45(); virtual void vf46(); virtual void vf47();
    virtual void vf48(); virtual void vf49(); virtual void vf4A(); virtual void vf4B();
    virtual void vf4C(); virtual void vf4D(); virtual void vf4E(); virtual void vf4F();
    virtual void vf50(); virtual void vf51(); virtual void vf52(); virtual void vf53();
    virtual void vf54(); virtual void vf55(); virtual void vf56(); virtual void vf57();
    virtual void vf58(); virtual void vf59(); virtual void vf5A(); virtual void vf5B();
    virtual void vf5C(); virtual void vf5D(); virtual void vf5E(); virtual void vf5F();
    virtual void vf60(); virtual void vf61(); virtual void vf62(); virtual void vf63();
    virtual void vf64(); virtual void vf65(); virtual void vf66(); virtual void vf67();
    virtual void vf68(); virtual void vf69(); virtual void vf6A(); virtual void vf6B();
    virtual void vf6C(); virtual void vf6D(); virtual void vf6E(); virtual void vf6F();
    virtual void vf70(); virtual void vf71(); virtual void vf72(); virtual void vf73();
    virtual int IsDead();
    bool IsActivePartyMember();
    char pad0[0x638 - 4];
    char unk638;
    char pad1[0x7b0 - 0x639];
    CAppearance* appearance;
};

class CCPlayer {
public:
    unsigned int GetControlledCreatureAreaId();
};

class CClientExoApp {
public:
    char pad0[0xd0];
    CCPlayer* player;
};

extern CClientExoApp* g_clientExoApp;

class LodComponent {
public:
    virtual void vf00(); virtual void vf01(); virtual void vf02(); virtual void vf03();
    virtual void vf04(); virtual void vf05(); virtual void vf06(); virtual void vf07();
    virtual void vf08(); virtual void vf09(); virtual void vf0A(); virtual void vf0B();
    virtual void vf0C(); virtual void vf0D(); virtual void vf0E(); virtual void vf0F();
    virtual void vf10(); virtual void vf11(); virtual void vf12(); virtual void vf13();
    virtual void vf14(); virtual void vf15(); virtual void vf16(); virtual void vf17();
    virtual AnimBase* GetAnim();
};

class LodOwner {
public:
    virtual void vf00(); virtual void vf01(); virtual void vf02(); virtual void vf03();
    virtual CCCreature* GetCreature();
    virtual void vf05(); virtual void vf06(); virtual void vf07(); virtual void vf08();
    virtual CCCreature* GetTarget();
    char pad0[0x70 - 4];
    LodComponent comp70;
    char pad1[0x254 - 0x74];
    unsigned int areaId;
};

class LodManager {
public:
    char pad0[0x10];
    __m128 origin;
    float unk20;
    char pad1[5];
    bool skipDistanceScale;
    float BandDistance(LodOwner* obj, bool flag);
};

// FUNCTION: 0x006170F0
float LodManager::BandDistance(LodOwner* obj, bool flag)
{
    static float s_sizeDivisor;
    float result = 1000.0f;
    unsigned int areaId = obj->areaId;
    CCPlayer* p;
    if (flag || (areaId != 0xffffffff && (p = g_clientExoApp->player) != 0 &&
                 p->GetControlledCreatureAreaId() == areaId)) {
        AnimBase* anim = obj->comp70.GetAnim();
        if (anim != 0) {
            Vec4 pos;
            void* b = anim->GetPosition(&pos);
            result = Math::Vector4f::Distance(&origin, b);
            if (!skipDistanceScale) {
                result = unk20 * result;
            }
            CCCreature* c = obj->GetCreature();
            if (c != 0) {
                CAppearance* ap = c->appearance;
                float s = 0.0f;
                if (ap != 0) s = ap->sizeExtent;
                if (ap != 0 && s > 1e-6f) {
                    s = s / s_sizeDivisor;
                    if (s < 0.7f) {
                        result = result * 1.5;
                    } else if (s > 2.0f) {
                        result = result * 0.5;
                    }
                }
                int dead = c->IsDead();
                if (dead && !c->IsActivePartyMember()) {
                    result = result * 1.2000000476837158;
                }
            }
            CCCreature* t = obj->GetTarget();
            if (t != 0 && t->unk638 == 1) {
                result = result * 0.5;
            }
        }
    }
    return result;
}
