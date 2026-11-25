#include "EffectGUIInfo.h"
#define DAO_VDUMMY_21 \
    virtual void vf00() {} virtual void vf01() {} virtual void vf02() {} virtual void vf03() {} \
    virtual void vf04() {} virtual void vf05() {} virtual void vf06() {} virtual void vf07() {} \
    virtual void vf08() {} virtual void vf09() {} virtual void vf0A() {} virtual void vf0B() {} \
    virtual void vf0C() {} virtual void vf0D() {} virtual void vf0E() {} virtual void vf0F() {} \
    virtual void vf10() {} virtual void vf11() {} virtual void vf12() {} virtual void vf13() {} \
    virtual void vf14() {}

#include "CGameEffect.h"

struct AttrInt {
    DAO_VDUMMY_21
    virtual void Set(int v);
    int pad[3];
};

struct AttrFloat {
    DAO_VDUMMY_21
    virtual void Set(float v);
    int pad[3];
};

struct AttrBool {
    DAO_VDUMMY_21
    virtual void Set(bool v);
    int pad[3];
};


static __forceinline float RemainingFraction(CGameEffect* e)
{
    if (e->duration == 0)
        return 0.0f;
    return (float)(e->duration - e->elapsed) / (float)e->duration;
}

// FUNCTION: 0x006A4360
void EffectGUIInfo::SyncFromEffect(void* effect)
{
    CGameEffect* e = (CGameEffect*)effect;
    a58.Set(e->abilityId);
    if (e->duration == 0) {
        a68.Set(0.0f);
    } else {
        a68.Set((float)(e->duration - e->elapsed) / (float)e->duration);
    }
    a78.Set(e->duration - e->elapsed);
    a88.Set(e->ConsidersHostile());
}
