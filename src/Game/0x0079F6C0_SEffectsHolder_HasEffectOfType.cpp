#include <windows.h>

namespace std {
template<class T> class vector {
public:
    vector(unsigned int count);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    int unk00;
    T* first;
    T* last;
    T* end;
};
}

struct EffectMatcher {
    void* fn;
    int type;
    unsigned char flag;
    EffectMatcher(void* f, int t, unsigned char b) : fn(f), type(t), flag(b) {}
    static int TypeIs(void* effect, int type);
};

class EffectMatcherVector : public std::vector<void*> {
public:
    EffectMatcherVector(unsigned int count);
    void PushBack(const EffectMatcher& m);
};

class EffectList {
public:
    void CollectEffectsMatchingPattern(void* pattern, void* outEffects);
};

class SEffectsHolder {
public:
    virtual ~SEffectsHolder();
    virtual void vf04();
    virtual void* vf08();
    virtual int GetDefaultEffectFlags();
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
    bool HasEffectOfType(int type);
};

// FUNCTION: 0x0079F6C0
bool SEffectsHolder::HasEffectOfType(int type)
{
    EffectMatcherVector matchers(0);
    matchers.PushBack(EffectMatcher(EffectMatcher::TypeIs, type, 0));
    std::vector<void*> pattern(0);
    if (this->vf08() != 0) {
        ((EffectList*)this->vf08())->CollectEffectsMatchingPattern(&pattern, &matchers);
    }
    unsigned int n;
    if (pattern.first == 0) {
        n = 0;
    } else {
        n = ((char*)pattern.last - (char*)pattern.first) >> 2;
    }
    return n > 0;
}
