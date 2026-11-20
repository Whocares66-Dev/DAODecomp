#define DAO_VDUMMY_21 \
    virtual void vf00() {} virtual void vf01() {} virtual void vf02() {} virtual void vf03() {} \
    virtual void vf04() {} virtual void vf05() {} virtual void vf06() {} virtual void vf07() {} \
    virtual void vf08() {} virtual void vf09() {} virtual void vf0A() {} virtual void vf0B() {} \
    virtual void vf0C() {} virtual void vf0D() {} virtual void vf0E() {} virtual void vf0F() {} \
    virtual void vf10() {} virtual void vf11() {} virtual void vf12() {} virtual void vf13() {} \
    virtual void vf14() {}

struct CGameEffect {
    char pad0[0x2c];
    int duration;
    int elapsed;
    char pad1[0x44 - 0x34];
    int abilityId;
    bool ConsidersHostile();
};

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

class EffectGUIInfo {
public:
    char pad0[0x58];
    AttrInt attrAbility;      // +0x58
    AttrFloat attrPercent;    // +0x68
    AttrInt attrRemaining;    // +0x78
    AttrBool attrHostile;     // +0x88
    void SyncFromEffect(void* effect);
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
    attrAbility.Set(e->abilityId);
    if (e->duration == 0) {
        attrPercent.Set(0.0f);
    } else {
        attrPercent.Set((float)(e->duration - e->elapsed) / (float)e->duration);
    }
    attrRemaining.Set(e->duration - e->elapsed);
    attrHostile.Set(e->ConsidersHostile());
}
