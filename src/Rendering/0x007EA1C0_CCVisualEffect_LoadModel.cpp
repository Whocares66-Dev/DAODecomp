// Candidate for 0x007EA1C0 CCVisualEffect::LoadModel.

class AnimBaseLods {
public:
    int pad0;
    int currentModel; // +4
};

class AnimBase {
public:
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void Unload(); // slot 7 (+0x1C)
    char pad0[0x14];
    AnimBaseLods* lods; // +0x18
};

class AnimBaseVFX {
public:
    bool LoadModel(void* modelName, unsigned int a2, unsigned int a3, int zero, unsigned int crustTarget, bool crustEffect);
};

class SmartAttr {
public:
    unsigned int Get();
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

class CCVisualEffect {
public:
    char pad0[4];
    SmartAttr attr; // +4
    char pad1[0x70 - 8];
    EffectsHolderStub holder; // +0x70
    bool LoadModel(void* modelName, unsigned int crustTarget, bool crustEffect);
};

// FUNCTION: 0x007EA1C0
bool CCVisualEffect::LoadModel(void* modelName, unsigned int crustTarget, bool crustEffect)
{
    AnimBase* anim = holder.GetAnimation();
    if (anim->lods->currentModel != 0) {
        anim->Unload();
    }
    unsigned int b = attr.Get();
    unsigned int a = attr.Get();
    AnimBaseVFX* vfx = (AnimBaseVFX*)anim;
    return vfx->LoadModel(modelName, a, b, 0, crustTarget, crustEffect);
}
