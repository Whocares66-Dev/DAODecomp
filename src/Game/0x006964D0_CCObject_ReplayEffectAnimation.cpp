// Candidate for 0x006964D0 CCObject::ReplayEffectAnimation.

class EffectsHolder {
public:
    unsigned int GetTopEffectAnimation();
};

class GdaTables {
public:
    static int GetAnimTransitionTo(unsigned int animId);
};

class CCObject {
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
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C();
    virtual void vfA0();
    virtual void vfA4();
    virtual void vfA8();
    virtual void vfAC();
    virtual void Play(int animId, float speed, float blend, unsigned char flag);
    unsigned char IsAnimationLooping(int animId);
    void SetNextAnimation(int animId);
    char pad0[0x70 - 4];
    EffectsHolder fx;
    char pad1[0x440 - 0x71];
    void ReplayEffectAnimation(unsigned char playPause);
};

// FUNCTION: 0x006964D0
void CCObject::ReplayEffectAnimation(unsigned char playPause)
{
    unsigned int animId = fx.GetTopEffectAnimation();
    if (animId != 0) {
        unsigned char looping = IsAnimationLooping(animId);
        for (int i = 5; looping == 0 && i > 0; --i) {
            animId = GdaTables::GetAnimTransitionTo(animId);
            looping = IsAnimationLooping(animId);
        }
        if (animId != 0 && IsAnimationLooping(animId) != 0) {
            Play(animId, 1.0f, -1.0f, 1);
            SetNextAnimation(animId);
        }
        return;
    }
    if (playPause != 0) {
        Play(1, 1.0f, -1.0f, 1);
        SetNextAnimation(1);
    }
}
