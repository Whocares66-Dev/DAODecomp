namespace SmartData {
class Attribute {
public:
    void* Get();
    int unk0;
};
}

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
    virtual void vf24(void* colorData, int flag);
};

class AnimBase1 {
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
    virtual void vf24(void* p);
};

class Vector3 {
public:
    static void* __stdcall Zero(int);
};

class SEffectsHolder {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual unsigned int Get();
    virtual unsigned char GetObjectType();
    virtual void RunEventScript(int event_id);
    virtual void* GetObjectTimer();
    virtual void PlayAnimation(unsigned int animId);
    virtual void MarkEffectsDirty();
    virtual void SetControllerInteractionCount();
    virtual int CreateVisualForEffect(void* effect);
    virtual void CreateVisual();
    virtual void RemoveVfx(int handle, int immediate);
    virtual void ApplyCameraShake(void* effect);
    virtual void SetAnimationPaused();
    virtual void ApplyDeathEffect();
    virtual void RemoveDeathEffects();
    virtual void SetMovementSpeedMultiplier(float value);
    virtual void SetFadeScale(float value);
    virtual AnimBase* GetAnimation();
};

// keeps its own CCPlaceable: C2621 member 'CCPlaceable::effects' of union 'CCPlaceable::<unnamed-tag>' has copy constructor
class CCPlaceable {
public:
    int pad0[0x70 / 4];
    SEffectsHolder effects;
    int pad1[(0x120 - 0x74) / 4];
    void SetGlow(int param_1);
};

// FUNCTION: 0x0074BD00
void CCPlaceable::SetGlow(int param_1)
{
    static int s_glowColorMode1;
    static int s_glowColorMode2;
    AnimBase* anim = effects.GetAnimation();
    if (anim != 0) {
        switch (param_1) {
        case 0:
            ((AnimBase1*)anim)->vf24(Vector3::Zero(0));
            return;
        case 1:
            anim->vf24(&s_glowColorMode1, 0);
            return;
        case 2:
            anim->vf24(&s_glowColorMode2, 0);
            return;
        }
    }
}
