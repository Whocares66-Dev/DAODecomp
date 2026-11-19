class CDataArrays {
public:
    void SetInteger(int a, int b);
};

class CGameEffect : public CDataArrays {
public:
    CGameEffect(int type);
    void SetCreator(int id);
    char pad0[0x28 - sizeof(CDataArrays)];
    int durationType;
    char pad1[0x7c - 0x2c];
};

class EffectsHolder {
public:
    virtual ~EffectsHolder();
    virtual void vf04();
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
    int AddEffect(void* effect);
};

void* operator new(unsigned int size);
void operator delete(void* p);

// FUNCTION: 0x007A1A40
void SEffectsHolder::ApplyDeathEffect()
{
    CGameEffect* e = new CGameEffect(7);
    unsigned int creator = this->Get();
    e->SetCreator(creator);
    e->durationType = 6;
    e->SetInteger(0, 1);
    AddEffect(e);
}
