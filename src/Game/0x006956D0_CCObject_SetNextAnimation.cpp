// Candidate for 0x006956D0 CCObject::SetNextAnimation.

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
    virtual void* GetAnimation();
};

class CCObject {
public:
    int pad0[0x1C];
    EffectsSub fx;
    unsigned char IsAnimationLooping(int animId);
    void SetNextAnimation(int animId);
};

// FUNCTION: 0x006956D0
void CCObject::SetNextAnimation(int animId)
{
    if (IsAnimationLooping(animId))
    {
        void* a = fx.GetAnimation();
        if (a != 0)
            ((int*)a)[0x140 / 4] = animId;
    }
}
