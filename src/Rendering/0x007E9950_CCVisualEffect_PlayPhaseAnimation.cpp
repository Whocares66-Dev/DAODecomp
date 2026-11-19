// Candidate for 0x007E9950 CCVisualEffect::PlayPhaseAnimation.

class AnimObj {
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
    virtual void PlayPhase(unsigned int animationId, float a, float b, float c, float d, int e, int f);
    virtual void v5C();
    virtual void StopPhase(unsigned int animationId);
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
    virtual AnimObj* GetAnimation();
};

class CCVisualEffect {
public:
    char pad0[0x70];
    EffectsHolderStub holder; // +0x70
    void PlayPhaseAnimation(unsigned short animationId);
};

// FUNCTION: 0x007E9950
void CCVisualEffect::PlayPhaseAnimation(unsigned short animationId)
{
    AnimObj* anim = holder.GetAnimation();
    if (anim != 0) {
        anim->PlayPhase(animationId, 1.0f, 0.0f, 1.0f, 3.0f, 0, 1);
    }
}
