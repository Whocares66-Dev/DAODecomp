// Candidate for 0x007E9AB0 CCVisualEffect::AddToScene.

class AnimBase {
public:
    virtual ~AnimBase();
    virtual void AddToScene(void* scene);
};

class SEffectsHolder {
public:
    virtual ~SEffectsHolder();
    virtual void vf04();
    virtual void vf08();
    virtual void GetDefaultEffectFlags();
    virtual void UpdateEffects();
    virtual void ApplyAllEffects();
    virtual void RemoveAllEffects();
    virtual void QueueEffectAnimation();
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

class CCVisualEffect {
public:
    char pad0[0x70];
    SEffectsHolder holder; // +0x70
    void AddToScene(void* scene);
};

// FUNCTION: 0x007E9AB0
void CCVisualEffect::AddToScene(void* scene)
{
    AnimBase* anim = holder.GetAnimation();
    if (anim != 0) {
        anim->AddToScene(scene);
    }
}
