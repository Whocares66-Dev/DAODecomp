// Candidate for 0x007E9C10 CCVisualEffect::UnloadModel.

class AnimSub {
public:
    int pad0;
    int flag; // +0x4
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
    virtual void Unload(); // +0x1C
    int pad0[5];
    AnimSub* sub; // +0x18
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
    int pad0[0x70 / 4];
    EffectsHolderStub holder; // +0x70
    void UnloadModel();
};

// FUNCTION: 0x007E9C10
void CCVisualEffect::UnloadModel()
{
    AnimBase* anim = holder.GetAnimation();
    if (anim != 0 && anim->sub->flag != 0) {
        anim->Unload();
    }
}
