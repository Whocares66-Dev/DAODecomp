#include "EffectList.h"
#include "CGameEffect.h"
#include "CResGFF.h"
#include "EffectMatcherVector.h"
#include "Gff4/BlockRef.h"
#include "Stub.h"

// the exe calls these out of line: push_back 0x006F1340, the vector's _Tidy
// 0x0046C760 (the array's destructor is empty)
template <> void std::vector<CGameEffect *>::push_back(CGameEffect *const &value);
template <> __declspec(nothrow) void std::vector<CGameEffect *>::_Tidy();
template <> __forceinline ECBase::ECDynArray<CGameEffect *>::~ECDynArray()
{
}

__forceinline const ECBase::ECDynArray<CGameEffect *> &EffectList::GetEffects()
{
    return *reinterpret_cast<const ECBase::ECDynArray<CGameEffect *> *>(effects);
}

// the array at +4, as the header keeps it as bytes
static __forceinline ECBase::ECDynArray<CGameEffect *> &EffectArray(EffectList *list)
{
    return *reinterpret_cast<ECBase::ECDynArray<CGameEffect *> *>(list->effects);
}

template <> ECBase::ECDynArray<CGameEffect *>::ECDynArray(unsigned int);

// FUNCTION: 0x00A64640
CGameEffect *EffectList::FindTopAnimationEffect()
{
    CGameEffect *held = 0;
    for (int i = (int)EffectArray(this).InlineSize() - 1; i >= 0; --i)
    {
        CGameEffect *e = EffectArray(this)[i];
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
    for (unsigned int i = 0; i < EffectArray(this).InlineSize(); ++i)
    {
        CGameEffect *e = EffectArray(this)[i];
        if (e != 0 && e->invalid == 0)
            flags |= reinterpret_cast<Stub *>(e)->GetDword_0x3C();
    }
    return flags;
}

// FUNCTION: 0x00A64840
void EffectList::RemoveEffect(void **effect)
{
    if (*effect != 0)
    {
        EffectArray(this).RemoveValue(*(CGameEffect **)effect);
        if (topAnimationEffect == *effect)
        {
            topAnimationEffect = FindTopAnimationEffect();
        }
        if (*effect != 0)
        {
            delete (CGameEffect *)*effect;
            *effect = 0;
        }
    }
}

// FUNCTION: 0x00A64880
EffectList::EffectList() : topAnimationEffect(0)
{
    typedef ECBase::ECDynArray<CGameEffect *> Effects;
    EffectArray(this).Effects::ECDynArray(0);
}

namespace
{
// The array lives in EffectList's storage and must be destroyed if effect
// deletion unwinds.
struct EffectArrayCleanup
{
    EffectList *list;

    __forceinline ~EffectArrayCleanup()
    {
        typedef ECBase::ECDynArray<CGameEffect *> Array;
        EffectArray(list).~Array();
    }
};
} // namespace

// FUNCTION: 0x00A648A0
EffectList::~EffectList()
{
    EffectArrayCleanup cleanup = {this};
    EffectArray(this).DeleteAllVirtual(0);
}

// FUNCTION: 0x00A64900
void EffectList::AddEffect(CGameEffect *effect)
{
    CGameEffect *e = effect;
    if (e != 0)
    {
        EffectArray(this).push_back(effect);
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
void EffectList::CollectMatchingEffects(void *out, int type, unsigned char includeInvalid, int creator, int abilityId,
                                        int effectId, int durationType)
{
    std::vector<CGameEffect *> *outEffects = static_cast<std::vector<CGameEffect *> *>(out);
    for (unsigned int i = 0; i < EffectArray(this).InlineSize(); ++i)
    {
        CGameEffect *e = EffectArray(this)[i];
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
                outEffects->push_back(EffectArray(this)[i]);
        }
    }
}

// From src/Game/0x00A64A80_EffectList_CollectEffectsMatchingPattern.cpp
// FUNCTION: 0x00A64A80
void EffectList::CollectEffectsMatchingPattern(void *out, void *patternArg)
{
    std::vector<CGameEffect *> *outEffects = static_cast<std::vector<CGameEffect *> *>(out);
    EffectMatcherVector *pattern = static_cast<EffectMatcherVector *>(patternArg);
    for (unsigned int i = 0; i < EffectArray(this).size(); ++i)
    {
        CGameEffect **elem = EffectArray(this).GetOrDefault(i);
        if (*elem != 0)
        {
            if (pattern->MatchesAll(*elem))
            {
                outEffects->push_back(*EffectArray(this).GetOrDefault(i));
            }
        }
    }
}

// FUNCTION: 0x00A64B10
void EffectList::ReadFromSave(void *resGffArg, void *parentStructArg, void *blockRefArg)
{
    CResGFF *resGff = (CResGFF *)resGffArg;
    unsigned int *parentStruct = (unsigned int *)parentStructArg;
    Gff4::BlockRef *blockRef = (Gff4::BlockRef *)blockRefArg;
    char list[20];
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
        if (resGff->GetList(list, parentStruct, "EffectList") != 0)
        {
            unsigned int index = 0;
            if (index < resGff->GetListCount(list))
            {
                do
                {
                    resGff->GetListElement(&elem, list, index);
                    effect = new CGameEffect(0);
                    emptyBlock.block = 0;
                    emptyBlock.blockOffset = 0;
                    emptyBlock.offset = 0;
                    effect->ReadFromSave(resGff, (unsigned int)&elem, &emptyBlock);
                    AddEffect(effect);
                    index = index + 1;
                } while (index < resGff->GetListCount(list));
            }
        }
    }
}

// FUNCTION: 0x00A64E20
void EffectList::WriteToSave(void *saveStruct)
{
    const ECBase::ECDynArray<CGameEffect *> &allEffects = GetEffects();
    const unsigned int total = allEffects.size();
    Gff4::BlockRef list;
    static_cast<Gff4::BlockRef *>(saveStruct)->GetStructListField(&list, 0x40ef);
    if (!list.block)
        return;

    ECBase::ECDynArray<CGameEffect *> invalidEffects;
    {
        struct InvalidEffectPattern
        {
            EffectMatcherVector matchers;
            __forceinline InvalidEffectPattern(EffectMatcher &rule) : matchers(0)
            {
                rule.fn = reinterpret_cast<void *>(&EffectMatcher::InvalidWordIs);
                rule.arg = 1;
                rule.flag = false;
                matchers.PushBack(&rule);
            }
        };
        EffectMatcher invalid;
        InvalidEffectPattern pattern(invalid);
        CollectEffectsMatchingPattern(&invalidEffects, &pattern.matchers);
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
