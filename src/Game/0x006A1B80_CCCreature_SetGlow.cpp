namespace SmartData {
class Attribute {
public:
    unsigned char GetByte_0xC();
    int unk0[3];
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

class CCCreature {
public:
    int pad0[0x70 / 4];
    SEffectsHolder effects;
    int pad1[(0x4E8 - 0x74) / 4];
    SmartData::Attribute isHostile;
    void SetGlow(int param_1);
};

// FUNCTION: 0x006A1B80
void CCCreature::SetGlow(int param_1)
{
    static int s_glowColorHostile;
    static int s_glowColorFriendly;
    AnimBase* anim = effects.GetAnimation();
    if (anim != 0) {
        switch (param_1) {
        case 0:
            ((AnimBase1*)anim)->vf24(Vector3::Zero(0));
            return;
        case 1:
            if (isHostile.GetByte_0xC() != 0)
                anim->vf24(&s_glowColorHostile, 0);
            else
                anim->vf24(&s_glowColorFriendly, 0);
            return;
        }
    }
}
