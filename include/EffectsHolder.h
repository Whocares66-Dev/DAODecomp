#pragma once
#include "dao_vc8_intrin.h"
#pragma intrinsic(_ReadWriteBarrier)

class CGameEffect;
class EffectList;
class EffectMatcherVector;

class EffectsHolder
{
  public:
    virtual ~EffectsHolder()
    {
    }
    virtual EffectList *vf04();
    virtual EffectList *GetEffectList();
    virtual unsigned int GetDefaultEffectFlags();

    static bool TryStartEffectAnimation(EffectsHolder *, CGameEffect *);
    unsigned int GetTopEffectAnimation();
    int GetTopEffectAnimationPriority();
    bool HasSimulateDeath(bool);
    void RemoveMatchingEffects(EffectMatcherVector *, bool);
    void RemoveSyncEffects();
    static unsigned char __cdecl ShouldStartEffectVisual(void *, void *);
    static bool HasEffectListField(void *);
    static bool HasEffectList(void *); // 0x0079F1F0
    unsigned int GetEffectsFlags();
    static void __cdecl AddEffectListField(void *, void *);
    static void __cdecl AddEffectList(void *, void *); // 0x0079F1E0
    void CollectMatchingEffects(void *, int, int, int, int, int);
    void CollectEffects(void *, EffectMatcherVector *, bool);
    void GetAbilityEffects(void *);
    unsigned char notify;
    bool immediate;
};
