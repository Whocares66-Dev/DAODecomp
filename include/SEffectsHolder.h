#pragma once
#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
class CDataArrays { public: int GetFlag(unsigned int); void SetInteger(int, int); };
class CGameEffect : public CDataArrays { public:
 CGameEffect(int); void SetCreator(int);
 char pad0[0x28 - sizeof(CDataArrays)]; int durationType; char pad1[0x1c]; int invalid; char pad2[8]; CDataArrays arrays; char pad3[0x7c - 0x55];
};
class Stub { public: bool flag; float value; bool IsFloatAt0x4_NotNegative(); CGameEffect* GetDword_0x0(); };
class EffectList : public Stub { public: void WriteToSave(void*); void ReadFromSave(void*,void*,void*); void CollectEffectsMatchingPattern(void*,void*); };
namespace std { template<class T> class vector { public:
 vector() {}
 vector(unsigned int); void _Tidy() throw(); ~vector() throw() { _Tidy(); }
 int unk00; T* first; T* last; T* end;
}; }
class EffectMatcher { public:
 typedef bool (__stdcall *Fn)(CGameEffect*, int);
 static bool __stdcall IdIs(CGameEffect*, int);
 static bool __stdcall DurationTypeIs(CGameEffect*, int);
 static int TypeIs(void*, int);
 static void InvalidWordIs();
 void* fn; int arg; bool flag;
 EffectMatcher() {}
 EffectMatcher(void* f, int t, unsigned char b): fn(f), arg(t), flag(b) {}
 EffectMatcher(int id): fn((void*)&IdIs), arg(id), flag(false) {}
};
struct EffectMatcherDesc { void* fn; int durationType; unsigned char flag; };
class EffectMatcherVector : public std::vector<void*> { public:
 EffectMatcherVector(unsigned int); EffectMatcherVector(EffectMatcher::Fn,int,bool);
 void PushBack(const EffectMatcher&); void PushBack(EffectMatcherDesc*);
};
class EffectsHolder { public:
 virtual ~EffectsHolder(); virtual EffectList* vf04(); virtual EffectList* vf08(); virtual unsigned int GetDefaultEffectFlags();
 unsigned int GetEffectsFlags();
 void RemoveMatchingEffects(EffectMatcherVector*, bool);
 unsigned char notify; unsigned char immediate;
};
class SEffectsHolder : public EffectsHolder {
public:
    virtual void UpdateEffects();  // new slot 4, matched, 0x007A1800
    virtual void ApplyAllEffects(unsigned char param_1);  // new slot 5, matched, 0x007A17D0
    virtual void RemoveAllEffects();  // new slot 6, matched, 0x007A1710
    virtual void QueueEffectAnimation(CGameEffect* param_2);  /* new slot 7, not yet matched, named after CCObject::QueueEffectAnimation */
    virtual unsigned int Get() = 0;
    virtual unsigned char GetObjectType() = 0;
    virtual void RunEventScript(int event_id) = 0;
    virtual void* GetObjectTimer() = 0;
    virtual void PlayAnimation(unsigned int animId);  /* new slot 12, not yet matched, named after CCObject::PlayAnimation */
    virtual void MarkEffectsDirty();  /* new slot 13, not yet matched, named after CCCreature::MarkEffectsDirty */
    virtual /*?*/ void SetControllerInteractionCount(/* signature not read: see the disassembly */);  /* new slot 14, not yet matched, named after CCCreature::SetControllerInteractionCount */
    virtual int CreateVisualForEffect(void* effect);  /* new slot 15, not yet matched, named after CCArea::CreateVisualForEffect */
    virtual int CreateVisual(int a0, int a1, int a2, int a3, int a4);  // new slot 16, matched, 0x00689AA0
    virtual void RemoveVfx(int handle, int immediate);  /* new slot 17, not yet matched, named after CCObject::RemoveVfx */
    virtual void ApplyCameraShake(void* effect);  /* new slot 18, not yet matched, named after CCObject::ApplyCameraShake */
    virtual void SetAnimationPaused(unsigned char paused);  /* new slot 19, not yet matched, named after CCObject::SetAnimationPaused */
    virtual void ApplyDeathEffect();  // new slot 20, matched, 0x007A1A40
    virtual void RemoveDeathEffects();  // new slot 21, matched, 0x007A0D30
    virtual void SetMovementSpeedMultiplier(float value);  /* new slot 22, not yet matched, named after CCCreature::SetMovementSpeedMultiplier */
    virtual void SetFadeScale(float value);  /* new slot 23, not yet matched, named after CCObject::SetFadeScale */
    virtual int GetAnimation();  /* new slot 24, not yet matched, named after CCObject::GetAnimation */
    virtual int GetModelLodLevel();  /* new slot 25, not yet matched, named after CCObject::GetModelLodLevel */
    virtual unsigned char IsNotDeathblowing();  /* new slot 26, not yet matched, named after CCObject::IsNotDeathblowing */
    virtual int IsActive();  /* new slot 27, not yet matched, named after CCObject::IsActive */
    virtual void SEffectsHolder_OnSyncEffectApplied(CGameEffect* effect);  /* new slot 28, not yet matched, named after CCCreature::SEffectsHolder_OnSyncEffectApplied */
    virtual void SEffectsHolder_OnSyncEffectRemoved(void* effect);  /* new slot 29, not yet matched, named after CCCreature::SEffectsHolder_OnSyncEffectRemoved */
    virtual void SEffectsHolder_OnDeath();  /* new slot 30, not yet matched, named after CCCreature::SEffectsHolder_OnDeath */
    virtual void SEffectsHolder_OnRevive();  /* new slot 31, not yet matched, named after CCCreature::SEffectsHolder_OnRevive */
    virtual void SEffectsHolder_SetAbilityUpkeepCost(float value);  /* new slot 32, not yet matched, named after CCCreature::SEffectsHolder_SetAbilityUpkeepCost */
    virtual void ReadFromSave(void* a, void* b, void* c);  // new slot 33, matched, 0x0079F220
    virtual ~SEffectsHolder();


    void WriteToSave(void* saveStruct);
    SEffectsHolder();
    bool HasTopDeathEffect(bool requireFlag3);
    bool HasEffectOfType(int type);
    void StartHeldVisualEffect(int effectId);
    void StopAllEffectVisuals();
    void StopEffectVisualsMatching(EffectMatcherVector* filter);
    void RemoveAllEffectsAndDropQuiet();
    void RemoveEffectById(int effectId);
    int AddEffect(void* effect);
};

