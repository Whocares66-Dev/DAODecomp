// Candidate for 0x0079F4A0 SEffectsHolder::HasTopDeathEffect.

class CDataArrays {
public:
    int GetFlag(unsigned int index);
};

class CGameEffect {
public:
    char pad0[0x28];
    int durationType;   // +0x28
    char pad1[0x1C];
    int invalid;        // +0x48
    char pad2[0x08];
    CDataArrays arrays; // +0x54
};

class Stub {
public:
    CGameEffect* GetDword_0x0();
};

class EffectsHolder {
public:
    virtual ~EffectsHolder();
    virtual void* vf04();
    virtual void vf08();
    virtual int GetDefaultEffectFlags();
};

class SEffectsHolder : public EffectsHolder {
public:
    virtual void UpdateEffects();
    virtual void ApplyAllEffects(unsigned char param_1);
    virtual void RemoveAllEffects();
    virtual void QueueEffectAnimation();
    virtual unsigned int Get() = 0;
    virtual unsigned char GetObjectType() = 0;
    virtual void RunEventScript(int event_id) = 0;
    virtual void* GetObjectTimer() = 0;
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
    virtual void GetAnimation();
    virtual int GetModelLodLevel();
    virtual unsigned char IsNotDeathblowing();
    virtual unsigned char IsActive();
    virtual void SEffectsHolder_OnSyncEffectApplied(void* effect);
    virtual void SEffectsHolder_OnSyncEffectRemoved(void* effect);
    virtual void SEffectsHolder_OnDeath();
    virtual void SEffectsHolder_OnRevive();
    virtual void SEffectsHolder_SetAbilityUpkeepCost(float value);
    virtual void ReadFromSave(void* a, void* b, void* c);
    bool HasTopDeathEffect(bool requireFlag3);
};

// FUNCTION: 0x0079F4A0
bool SEffectsHolder::HasTopDeathEffect(bool requireFlag3)
{
    CGameEffect* e = ((Stub*)vf04())->GetDword_0x0();
    bool result = false;
    if (e != 0) {
        result = (e->durationType == 6 && e->invalid == 0);
        if (result && requireFlag3) {
            result = (e->arrays.GetFlag(3) == 1);
        }
    }
    return result;
}
