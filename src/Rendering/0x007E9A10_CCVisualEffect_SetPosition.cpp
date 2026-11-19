#include <xmmintrin.h>

namespace Math {
struct __declspec(align(16)) Vector4f {
    float x, y, z, w;
};
}

class CCObject {
public:
    void SetPosition(const void* position, bool force);
};

class AnimBase {
public:
    bool SetPosition(const void* position3);
};

class EffectsHolderStub {
public:
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3C();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4C();
    virtual void v50();
    virtual void v54();
    virtual void v58();
    virtual void v5C();
    virtual AnimBase* GetAnimation();
};

class CCVisualEffect : public CCObject {
public:
    void SetPosition(const void* pos);
    char pad0[0x70];
    EffectsHolderStub holder; // +0x70
    char pad1[0x120 - 0x74];
    Math::Vector4f position;  // +0x120
    char pad2[0x444 - 0x130];
    int phase;                // +0x444
};

// FUNCTION: 0x007E9A10
void CCVisualEffect::SetPosition(const void* pos)
{
    if (phase != 0) {
        CCObject::SetPosition(pos, false);
        AnimBase* anim = holder.GetAnimation();
        if (anim != 0) {
            anim->SetPosition(pos);
        }
    } else {
        const __m128* s = (const __m128*)pos;
        __m128* d = (__m128*)&position;
        *d = *s;
    }
}
