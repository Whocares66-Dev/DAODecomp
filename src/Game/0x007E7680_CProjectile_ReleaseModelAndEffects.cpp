// Candidate for 0x007E7680 CProjectile::ReleaseModelAndEffects. Check: python tools/daocheck.py <this file>

namespace SmartData {
struct Attribute {
    int unk0;
    unsigned int Get();
};
}

struct VfxManager {
    static VfxManager* Get();
    void RemoveEffectsOfObject(unsigned int objectId, bool stopGracefully);
};

struct Anim {
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual int Release();
};

struct Base70 {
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
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual Anim* GetAnimation();
};

struct CProjectile {
    virtual ~CProjectile();
    SmartData::Attribute attr;
    char pad1[0x70 - 8];
    Base70 sub70;
    char pad2[0x441 - 0x74];
    bool stuckInTarget;
    int DetachFromTarget();
    int ReleaseModelAndEffects();
};

// FUNCTION: 0x007E7680
int CProjectile::ReleaseModelAndEffects()
{
    if (stuckInTarget == true) {
        DetachFromTarget();
    }
    unsigned int objectId = attr.Get();
    VfxManager::Get()->RemoveEffectsOfObject(objectId, false);
    Anim* anim = sub70.GetAnimation();
    int result = (int)anim;
    if (anim != 0) {
        result = anim->Release();
    }
    return result;
}
