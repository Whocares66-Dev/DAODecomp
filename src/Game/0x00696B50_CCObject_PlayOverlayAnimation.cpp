// Candidate for 0x00696B50 CCObject::PlayOverlayAnimation.

class AnimBase {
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
    virtual void PlayAnimationById(int animId, float a, float b, float c, float blend, void* name, bool flag);
    int GetAnimationState(int animId);
    float GetWeightById(int animId, void* treeName);
};

class CCObject {
public:
    int pad0[0x55];
    AnimBase* animBase;
    void PlayOverlayAnimation(int animId, unsigned char force, float blend);
};

// FUNCTION: 0x00696B50
void CCObject::PlayOverlayAnimation(int animId, unsigned char force, float blend)
{
    AnimBase* ab = animBase;
    if (ab->GetAnimationState(animId) != 1 && ab->GetAnimationState(animId) != 2)
        return;
    if (force == 0 && animBase->GetWeightById(animId, 0) != 0.0f)
        return;
    animBase->PlayAnimationById(animId, 1.0f, 0.0f, 1.0f, blend, 0, false);
}
