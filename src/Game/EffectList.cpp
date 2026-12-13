// The original translation unit of the object 0x00A64620..0x00A650C0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GamePCH.h"
#include "ILodRecycler.h"
#include "EffectList.h"
#include "CGameEffect.h"
#include "CResGFF.h"
#include "EffectMatcherVector.h"
#include "Gff4/BlockRef.h"
#include "EffectsHolder.h"
#include "Gff4/TypeWord.h"
#include "Gff4/Template.h"
#include "EffectsManager.h"
#include <stddef.h>

inline const ECBase::ECDynArray<CGameEffect *> &EffectList::GetEffects()
{
    return effects;
}

// FUNCTION: 0x00AD4D70 `dynamic initializer for 'ECBase::ECDynArray<EffectMatcher>::s_default''
template <> EffectMatcher ECBase::ECDynArray<EffectMatcher>::s_default = EffectMatcher(EffectMatcher());

ILodRecycler *ILodRecycler::s_instance;

// From src/Rendering/0x00A64620_ILodRecycler_ILodRecycler.cpp
// FUNCTION: 0x00A64620
ILodRecycler::ILodRecycler()
{
    s_instance = this;
}

// From src/Game/0x00A64630_EffectsHolder_HasEffectListField.cpp
// FUNCTION: 0x00A64630
bool EffectsHolder::HasEffectListField(Gff4::BlockRef *saveStruct)
{
    return saveStruct->HasField(0x40ef);
}

// the exe folds this trivial body with Stub::ReturnZero (0x004137B0)
EffectList *EffectsHolder::vf04()
{
    return 0;
}

// FUNCTION: 0x00A64640
CGameEffect *EffectList::FindTopAnimationEffect()
{
    CGameEffect *held = 0;
    const int count = effects.InlineSize();
    for (int i = count - 1; i >= 0; --i)
    {
        CGameEffect *e = effects[i];
        if (e && e->GetAnimationPriority() > 0)
        {
            if (!held || e->GetAnimationPriority() > held->GetAnimationPriority())
            {
                held = e;
            }
        }
    }
    return held;
}

// FUNCTION: 0x00A646E0
unsigned int EffectList::GetEffectFlags()
{
    unsigned int flags = 0;
    for (unsigned int i = 0; i < effects.InlineSize(); ++i)
    {
        CGameEffect *e = effects[i];
        if (e != 0 && e->invalid == 0)
            flags |= e->GetFlags();
    }
    return flags;
}

// From src/Game/0x00A64740_EffectsHolder_GetEffectsFlags.cpp
// FUNCTION: 0x00A64740
unsigned int EffectsHolder::GetEffectsFlags()
{
    unsigned int flags = GetDefaultEffectFlags();
    EffectList *list = GetEffectList();
    if (list != 0)
    {
        flags |= list->GetEffectFlags();
    }
    return flags;
}

// FUNCTION: 0x00A64770
bool EffectMatcherVector::MatchesAll(CGameEffect *effect)
{
    for (unsigned int i = 0; i < size(); ++i)
    {
        EffectMatcher::Predicate test = (*this)[i].fn;
        EffectMatcher matcher = (*this)[i];
        if ((this->*test)(effect, matcher.arg) == matcher.flag)
            return false;
    }
    return true;
}

// FUNCTION: 0x00A64840
void EffectList::RemoveEffect(CGameEffect **effect)
{
    if (*effect != 0)
    {
        effects.RemoveValue(*effect);
        if (topAnimationEffect == *effect)
        {
            topAnimationEffect = FindTopAnimationEffect();
        }
        if (*effect != 0)
        {
            delete (*effect);
            *effect = 0;
        }
    }
}

// FUNCTION: 0x00A64880
EffectList::EffectList() : topAnimationEffect(0), effects(0)
{
}

// FUNCTION: 0x00A648A0
EffectList::~EffectList()
{
    effects.DeleteAllVirtual(0);
}

// FUNCTION: 0x00A64900
void EffectList::AddEffect(CGameEffect *effect)
{
    CGameEffect *e = effect;
    if (e != 0)
    {
        effects.push_back(effect);
        int priority = e->GetAnimationPriority();
        if (priority > 0 && e->invalid == 0)
        {
            if (topAnimationEffect == 0 || topAnimationEffect->GetAnimationPriority() <= priority)
            {
                topAnimationEffect = e;
            }
        }
    }
}

// FUNCTION: 0x00A64950
void EffectList::CollectMatchingEffects(ECBase::ECDynArray<CGameEffect *> *outEffects, int type,
                                        unsigned char includeInvalid, int creator, int abilityId, int effectId,
                                        int durationType)
{
    for (unsigned int i = 0; i < effects.InlineSize(); ++i)
    {
        CGameEffect *e = effects[i];
        if (e)
        {
            bool ok = true;
            ok &= includeInvalid == 1 || e->invalid == 0;
            ok &= type == 0 || e->effectType == type;
            ok &= creator == -1 || e->creatorId == creator;
            ok &= abilityId == 0 || e->abilityId == abilityId;
            ok &= effectId == -1 || e->id == effectId;
            ok &= durationType == 0 || e->durationType == durationType;
            if (ok)
                outEffects->push_back(effects[i]);
        }
    }
}

// From src/Game/0x00A64A80_EffectList_CollectEffectsMatchingPattern.cpp
// FUNCTION: 0x00A64A80
void EffectList::CollectEffectsMatchingPattern(ECBase::ECDynArray<CGameEffect *> *outEffects,
                                               EffectMatcherVector *pattern)
{
    for (unsigned int i = 0; i < effects.size(); ++i)
    {
        CGameEffect **elem = effects.GetOrDefault(i);
        if (*elem != 0)
        {
            if (pattern->MatchesAll(*elem))
            {
                outEffects->push_back(*effects.GetOrDefault(i));
            }
        }
    }
}

// FUNCTION: 0x00A64B10
void EffectList::ReadFromSave(CResGFF *resGff, unsigned int *parentStruct, Gff4::BlockRef *blockRef)
{
    CResGFF::ListRef list;
    unsigned elem;
    Gff4::BlockRef emptyBlock;
    CGameEffect *effect;
    if (blockRef->block != 0)
    {
        Gff4::BlockRef listBlock;
        blockRef->GetStructListField(&listBlock, 0x40ef);
        if (listBlock.block != 0)
        {
            unsigned int count = listBlock.GetListCount();
            unsigned int index = 0;
            if (index < count)
            {
                do
                {
                    effect = new CGameEffect(0);
                    if (effect != 0)
                    {
                        Gff4::BlockRef elementBlock;
                        listBlock.GetStructListElement(&elementBlock, index);
                        if (elementBlock.block != 0)
                        {
                            effect->ReadFromSave(0, 0, &elementBlock);
                            AddEffect(effect);
                        }
                        else
                        {
                            delete effect;
                        }
                    }
                    index = index + 1;
                } while (index < count);
            }
        }
    }
    else
    {
        if (resGff->GetList(&list, parentStruct, "EffectList") != 0)
        {
            unsigned int index = 0;
            if (index < resGff->GetListCount(&list))
            {
                do
                {
                    resGff->GetListElement(&elem, &list, index);
                    effect = new CGameEffect(0);
                    emptyBlock.block = 0;
                    emptyBlock.blockOffset = 0;
                    emptyBlock.offset = 0;
                    effect->ReadFromSave(resGff, &elem, &emptyBlock);
                    AddEffect(effect);
                    index = index + 1;
                } while (index < resGff->GetListCount(&list));
            }
        }
    }
}

// From src/Game/0x00A64CE0_EffectsHolder_AddEffectListField.cpp
// FUNCTION: 0x00A64CE0
void __cdecl EffectsHolder::AddEffectListField(Gff4::Template *unused, Gff4::RootedFile *builder)
{
    unsigned int v = CGameEffect::DefineSaveStruct(builder);
    unused->AddField(0x40ef, Gff4::FieldType(v | 0xc0000000));
}

// From src/Game/0x00A64D10_EffectsHolder_CollectMatchingEffects.cpp
// FUNCTION: 0x00A64D10
void EffectsHolder::CollectMatchingEffects(void *output, int type, int creator, int abilityId, int effectId,
                                           int durationType)
{
    EffectList *list = this->GetEffectList();
    if (list != 0)
    {
        ECBase::ECDynArray<CGameEffect *> *outEffects = static_cast<ECBase::ECDynArray<CGameEffect *> *>(output);
        list->CollectMatchingEffects(outEffects, type, 0, creator, abilityId, effectId, durationType);
        for (unsigned int i = 0; i < outEffects->size(); ++i)
        {
            (*outEffects)[i];
        }
    }
}

// From src/Game/0x00A64D80_EffectsHolder_CollectEffects.cpp
// FUNCTION: 0x00A64D80
void EffectsHolder::CollectEffects(ECBase::ECDynArray<CGameEffect *> *outEffects, EffectMatcherVector *matchers,
                                   bool includeAll)
{
    EffectList *list = GetEffectList();
    if (list != 0)
    {
        if (!includeAll)
        {
            EffectMatcher r;
            r.fn = &EffectMatcherVector::DurationTypeIs;
            r.arg = 6;
            r.flag = true;
            matchers->push_back(r);
            r.fn = &EffectMatcherVector::DurationTypeIs;
            r.arg = 5;
            r.flag = true;
            matchers->push_back(r);
            r.fn = &EffectMatcherVector::InvalidWordIs;
            r.arg = 0;
            r.flag = false;
            matchers->push_back(r);
        }
        list->CollectEffectsMatchingPattern(outEffects, matchers);
    }
}

// FUNCTION: 0x00A64E20
void EffectList::WriteToSave(Gff4::BlockRef *saveStruct)
{
    const ECBase::ECDynArray<CGameEffect *> &allEffects = GetEffects();
    const unsigned int total = allEffects.size();
    Gff4::BlockRef list;
    saveStruct->GetStructListField(&list, 0x40ef);
    if (!list.block)
        return;

    ECBase::ECDynArray<CGameEffect *> invalidEffects;
    {
        EffectMatcher invalid;
        EffectMatcherVector pattern(invalid, &EffectMatcherVector::InvalidWordIs, 1, false);
        CollectEffectsMatchingPattern(&invalidEffects, &pattern);
    }

    list.ResizeList(total - invalidEffects.size());
    unsigned int written = 0;
    for (unsigned int i = 0; i < total; ++i)
    {
        CGameEffect *effect = allEffects[i];
        if (effect && effect->invalid != 1 && written < list.GetListCount())
        {
            Gff4::BlockRef element;
            list.GetStructListElement(&element, written++);
            effect->WriteToSave(0, 0, &element);
        }
    }
}

// folded in the exe with Stub::GetDword_0x0 (0x004621C0)
CGameEffect *EffectList::GetTopAnimationEffect()
{
    return topAnimationEffect;
}

// From src/Game/0x00A64FA0_EffectsHolder_GetAbilityEffects.cpp
// FUNCTION: 0x00A64FA0
void EffectsHolder::GetAbilityEffects(ECBase::ECDynArray<CGameEffect *> *outEffects)
{
    EffectMatcher r;
    EffectMatcherVector matchers(r, &EffectMatcherVector::AbilityIs, 0, true);
    r.fn = &EffectMatcherVector::DurationTypeIs;
    r.arg = 1;
    r.flag = true;
    matchers.push_back(r);
    r.fn = &EffectMatcherVector::TypeIs;
    r.arg = 4;
    r.flag = true;
    matchers.push_back(r);
    r.fn = &EffectMatcherVector::TypeIs;
    r.arg = 6;
    r.flag = true;
    matchers.push_back(r);
    r.fn = &EffectMatcherVector::TypeIs;
    r.arg = 10;
    r.flag = true;
    matchers.push_back(r);
    CollectEffects(outEffects, &matchers, false);
}

// Slot 3 of the effects table: the shared "return 0" body (0x004137B0).
unsigned int EffectsHolder::GetDefaultEffectFlags()
{
    return 0;
}

// the exe folds this trivial body with Stub::ReturnZero (0x004137B0)
EffectList *EffectsHolder::GetEffectList()
{
    return 0;
}
