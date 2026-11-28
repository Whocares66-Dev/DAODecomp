#include "SEffectsHolder.h"
#include "EffectList.h"
#include "ECBase/ECDynArray.h"

template <> CGameEffect *ECBase::ECDynArray<CGameEffect *>::s_default = 0;

template <> void std::vector<CGameEffect *>::_Tidy() throw();

template <> __forceinline ECBase::ECDynArray<CGameEffect *>::~ECDynArray()
{
}

class EffectMatcherVector
{
  public:
    bool MatchesAll(CGameEffect *effect);
};

class EffectsManager
{
  public:
    void ForEachMatchingEffect(SEffectsHolder *holder, EffectMatcherVector *filter,
                               int (EffectsManager::*callback)(SEffectsHolder *, CGameEffect *));
};

// FUNCTION: 0x0079F5D0
void EffectsManager::ForEachMatchingEffect(SEffectsHolder *holder, EffectMatcherVector *filter,
                                           int (EffectsManager::*callback)(SEffectsHolder *, CGameEffect *))
{
    EffectList *list = holder->GetEffectList();
    if (list == 0)
    {
        return;
    }

    bool changed = false;
    ECBase::ECDynArray<CGameEffect *> effects(list->GetEffects());
    for (unsigned i = 0; i < effects.size(); i++)
    {
        CGameEffect *effect = effects[i];
        if (effect != 0 && filter->MatchesAll(effect) && (this->*callback)(holder, effect) == 1)
        {
            list->RemoveEffect(reinterpret_cast<void **>(&effect));
            changed = true;
        }
    }
    if (changed)
    {
        holder->MarkEffectsDirty();
    }
}
