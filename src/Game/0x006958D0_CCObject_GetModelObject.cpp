// Candidate for 0x006958D0 CCObject::GetModelObject.

class AnimModelLods {
public:
    int pad0;
    void* currentModel;
};

class AnimBase {
public:
    int pad0[6];
    AnimModelLods* models;
};

class EffectsSub {
public:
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
    virtual AnimBase* GetAnimation();
};

class CCObject {
public:
    int pad0[0x1C];
    EffectsSub fx;
    void* GetModelObject();
};

// FUNCTION: 0x006958D0
void* CCObject::GetModelObject()
{
    AnimBase* anim = fx.GetAnimation();
    if (anim != 0) {
        return anim->models->currentModel;
    }
    return 0;
}
