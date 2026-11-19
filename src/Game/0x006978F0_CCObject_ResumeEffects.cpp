// Candidate for 0x006978F0 CCObject::ResumeEffects.

class SEffectsHolderStub {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void ApplyAllEffects(int flag);
};

class Stub {
public:
    void* GetDword_0x0();
};

class EffectList;

class CCObject {
public:
    int pad0[0x1C];
    SEffectsHolderStub effects;   // +0x70
    int pad1[(0x158 - 0x74) / 4];
    EffectList* effectList;       // +0x158
    void ReplayEffectAnimation(unsigned char playPause);
    void QueueExecuteEffect(void* effect);
    void ResumeEffects();
};

// FUNCTION: 0x006978F0
void CCObject::ResumeEffects()
{
    effects.ApplyAllEffects(0);
    ReplayEffectAnimation(0);
    if (effectList != 0) {
        Stub* s = (Stub*)effectList;
        void* pCVar1 = s->GetDword_0x0();
        if (pCVar1 != 0) {
            QueueExecuteEffect(pCVar1);
        }
    }
}
