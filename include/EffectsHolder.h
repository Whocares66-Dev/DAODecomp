#pragma once
#include "dao_vc8_intrin.h"
#include "ECBase/ECDynArray.h"
namespace Gff4
{
class RootedFile;
}
class SEffectsHolder;
class EffectsManager;
namespace Gff4
{
class BlockRef;
}
class EffectIndices;
namespace Gff4
{
class Template;
}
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

    EffectsManager *GetEffectsManager(); // 0x0079F480
    static bool TryStartEffectAnimation(SEffectsHolder *, CGameEffect *);
    unsigned int GetTopEffectAnimation();
    int GetTopEffectAnimationPriority();
    bool HasSimulateDeath(bool);
    void RemoveMatchingEffects(EffectMatcherVector *, bool);
    void RemoveSyncEffects();
    static unsigned char __cdecl ShouldStartEffectVisual(CGameEffect *, SEffectsHolder *);
    static bool HasEffectListField(Gff4::BlockRef *);
    static bool HasEffectList(Gff4::BlockRef *); // 0x0079F1F0
    unsigned int GetEffectsFlags();
    static void __cdecl AddEffectListField(Gff4::Template *, Gff4::RootedFile *);
    static void __cdecl AddEffectList(Gff4::Template *, Gff4::RootedFile *); // 0x0079F1E0
    void CollectMatchingEffects(void *, int, int, int, int, int);
    void CollectEffects(ECBase::ECDynArray<CGameEffect *> *, EffectMatcherVector *, bool); // 0x00A64D80
    void GetAbilityEffects(ECBase::ECDynArray<CGameEffect *> *);                           // 0x00A64FA0
    unsigned char notify;
    bool immediate;
};
