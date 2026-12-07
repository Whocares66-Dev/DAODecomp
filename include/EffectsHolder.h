#pragma once
#include "dao_vc8_intrin.h"
class SEffectsHolder;
namespace Gff4 { class BlockRef; }
class EffectIndices;
namespace Gff4 { class Template; }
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
    static unsigned char __cdecl ShouldStartEffectVisual(CGameEffect *, SEffectsHolder *);
    static bool HasEffectListField(Gff4::BlockRef *);
    static bool HasEffectList(Gff4::BlockRef *); // 0x0079F1F0
    unsigned int GetEffectsFlags();
    static void __cdecl AddEffectListField(Gff4::Template *, void *);
    static void __cdecl AddEffectList(Gff4::Template *, void *); // 0x0079F1E0
    void CollectMatchingEffects(EffectIndices *, int, int, int, int, int);
    void CollectEffects(void *, EffectMatcherVector *, bool);
    void GetAbilityEffects(void *);
    unsigned char notify;
    bool immediate;
};
