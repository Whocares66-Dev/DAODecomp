// The original translation unit of the object 0x00A64640..0x00A650C0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "EffectList.h"
#include "CGameEffect.h"
#include "CResGFF.h"
#include "EffectMatcherVector.h"
#include "Gff4/BlockRef.h"

__forceinline const ECBase::ECDynArray<CGameEffect *> &EffectList::GetEffects()
{
    return *reinterpret_cast<const ECBase::ECDynArray<CGameEffect *> *>(effects);
}

// the array at +4, as the header keeps it as bytes
static __forceinline ECBase::ECDynArray<CGameEffect *> &EffectArray(EffectList *list)
{
    return *reinterpret_cast<ECBase::ECDynArray<CGameEffect *> *>(list->effects);
}

#include "EffectsHolder.h"
#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
#include "Gff4/TypeWord.h"
#include "Gff4/Template.h"
#include "EffectsManager.h"
#include <stddef.h>

template __declspec(noinline) bool std::vector<void *>::empty() const;

template __declspec(noinline) std::vector<unsigned>::size_type std::vector<unsigned>::size() const;

class EffectIndices : public std::vector<unsigned>
{
  public:
    __forceinline unsigned &operator[](unsigned i)
    {
        unsigned count = _Myfirst ? unsigned(_Mylast - _Myfirst) : 0;
        if (i < count)
            _ReadWriteBarrier();
        else
            _ReadWriteBarrier();
        return _Myfirst[i];
    }
};

class MatcherPattern : public EffectMatcherVector
{
  public:
    __forceinline MatcherPattern(EffectMatcher &m, void *f, int a, bool b) : EffectMatcherVector(0)
    {
        m.fn = f;
        m.arg = a;
        m.flag = b;
        push_back(m);
    }
};

class EffectTarget
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual int GetTargetState();
    virtual bool vf68();
};

class AbilityMatchers : public EffectMatcherVector
{
  public:
    __forceinline AbilityMatchers(EffectMatcher &r) : EffectMatcherVector(0)
    {
        r.fn = (void *)&EffectMatcher::AbilityIs;
        r.arg = 0;
        r.flag = true;
        push_back(r);
    }
    ~AbilityMatchers()
    {
    }
};

namespace
{
typedef EffectsHolder StdLayoutClass0;

typedef char StdOffset0_notify[offsetof(StdLayoutClass0, notify) == 0x4 ? 1 : -1];

typedef char StdOffset0_immediate[offsetof(StdLayoutClass0, immediate) == 0x5 ? 1 : -1];

} // namespace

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
    typedef bool(__thiscall * Predicate)(EffectMatcherVector *, CGameEffect *, int);
    for (unsigned int i = 0; i < size(); ++i)
    {
        Predicate test = reinterpret_cast<Predicate>((*this)[i].fn);
        EffectMatcher matcher = (*this)[i];
        if (test(this, effect, matcher.arg) == matcher.flag)
            return false;
    }
    return true;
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

// From src/Game/0x00A64CE0_EffectsHolder_AddEffectListField.cpp
// FUNCTION: 0x00A64CE0
void __cdecl EffectsHolder::AddEffectListField(void *unused, void *builder)
{
    unsigned int v = CGameEffect::DefineSaveStruct(builder);
    ((Gff4::Template *)unused)->AddField(0x40ef, Gff4::FieldType(v | 0xc0000000));
}

// From src/Game/0x00A64D10_EffectsHolder_CollectMatchingEffects.cpp
// FUNCTION: 0x00A64D10
void EffectsHolder::CollectMatchingEffects(void *outEffects, int type, int creator, int field44, int effectId,
                                           int durationType)
{
    EffectList *list = this->GetEffectList();
    if (list != 0)
    {
        list->CollectMatchingEffects(outEffects, type, 0, creator, field44, effectId, durationType);
        EffectIndices *v = static_cast<EffectIndices *>(outEffects);
        unsigned int i = 0;
        if (v->size() > 0)
        {
            do
            {
                (*v)[i];
                ++i;
            } while (i < v->size());
        }
    }
}

// From src/Game/0x00A64D80_EffectsHolder_CollectEffects.cpp
// FUNCTION: 0x00A64D80
void EffectsHolder::CollectEffects(void *pattern, EffectMatcherVector *matchers, bool includeAll)
{
    EffectList *list = GetEffectList();
    if (list != 0)
    {
        if (!includeAll)
        {
            EffectMatcher r;
            r.fn = (void *)&EffectMatcher::DurationTypeIs;
            r.arg = 6;
            r.flag = true;
            matchers->push_back(r);
            r.fn = (void *)&EffectMatcher::DurationTypeIs;
            r.arg = 5;
            r.flag = true;
            matchers->push_back(r);
            r.fn = (void *)&EffectMatcher::InvalidWordIs;
            r.arg = 0;
            r.flag = false;
            matchers->push_back(r);
        }
        list->CollectEffectsMatchingPattern(pattern, matchers);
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
                matchers.push_back(rule);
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

// folded in the exe with Stub::GetDword_0x0 (0x004621C0)
CGameEffect *EffectList::GetDword_0x0()
{
    return topAnimationEffect;
}

// From src/Game/0x00A64FA0_EffectsHolder_GetAbilityEffects.cpp
// FUNCTION: 0x00A64FA0
void EffectsHolder::GetAbilityEffects(void *pattern)
{
    EffectMatcher r;
    AbilityMatchers matchers(r);
    r.fn = (void *)&EffectMatcher::DurationTypeIs;
    r.arg = 1;
    r.flag = true;
    matchers.push_back(r);
    r.fn = (void *)&EffectMatcher::TypeIs;
    r.arg = 4;
    r.flag = true;
    matchers.push_back(r);
    r.fn = (void *)&EffectMatcher::TypeIs;
    r.arg = 6;
    r.flag = true;
    matchers.push_back(r);
    r.fn = (void *)&EffectMatcher::TypeIs;
    r.arg = 10;
    r.flag = true;
    matchers.push_back(r);
    CollectEffects(pattern, &matchers, false);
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
