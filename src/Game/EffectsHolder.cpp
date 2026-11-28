#include "Gff4/BlockRef.h"
#include "EffectsHolder.h"
#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
#include "EffectList.h"
#include "CGameEffect.h"
#include "Stub.h"
#include "EffectMatcherVector.h"
template <> std::vector<unsigned>::vector(size_type);
template <> __declspec(nothrow) void std::vector<unsigned>::_Tidy();

template <> std::vector<void *>::vector(size_type);
template <> __declspec(nothrow) void std::vector<void *>::_Tidy();
#include "Gff4/TypeWord.h"
namespace Gff4
{
class Template
{
  public:
    void AddField(unsigned int, TypeWord);
};
} // namespace Gff4

template <> bool std::vector<void *>::empty() const;
template <> std::vector<unsigned>::size_type std::vector<unsigned>::size() const;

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
        PushBack(&m);
    }
};

class EffectsManager
{
  public:
    static EffectsManager *Get();
    int EndMatchingEffects(EffectsHolder *holder, EffectMatcherVector *effect);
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

class EffectObject
{
  public:
    int pad0[10];
    int state; // +0x28
};

namespace Gff4
{
}

class AbilityMatchers : public EffectMatcherVector
{
  public:
    __forceinline AbilityMatchers(EffectMatchRule &r) : EffectMatcherVector(0)
    {
        r.fn = (void *)&EffectMatcher::AbilityIs;
        r.value = 0;
        r.flag = true;
        PushBack(&r);
    }
    ~AbilityMatchers()
    {
    }
};

#include <stddef.h>
namespace
{
typedef EffectsHolder StdLayoutClass0;
typedef char StdOffset0_notify[offsetof(StdLayoutClass0, notify) == 0x4 ? 1 : -1];
typedef char StdOffset0_immediate[offsetof(StdLayoutClass0, immediate) == 0x5 ? 1 : -1];
} // namespace

// From src/Game/0x0067A3B0_EffectsHolder_EffectsHolder.cpp
// FUNCTION: 0x0067A3B0
EffectsHolder::~EffectsHolder()
{
}

// From src/Game/0x0079F180_EffectsHolder_TryStartEffectAnimation.cpp
// FUNCTION: 0x0079F180
bool EffectsHolder::TryStartEffectAnimation(EffectsHolder *holder, CGameEffect *effect)
{
    bool result = false;
    EffectList *s = holder->vf04();
    if (s)
    {
        CGameEffect *top = s->GetDword_0x0();
        if (!top || top->GetAnimationPriority() <= effect->GetAnimationPriority())
        {
            if (effect->IsSync())
                result = ((EffectTarget *)holder)->vf68();
        }
    }
    return result;
}

// From src/Game/0x0079F240_EffectsHolder_GetTopEffectAnimation.cpp
// FUNCTION: 0x0079F240
unsigned int EffectsHolder::GetTopEffectAnimation()
{
    unsigned int r = 0;
    EffectList *p = vf04();
    if (p != 0)
    {
        CGameEffect *q = p->GetDword_0x0();
        if (q != 0)
        {
            r = reinterpret_cast<Stub *>(q)->GetDword_0x34();
        }
    }
    return r;
}

// From src/Game/0x0079F270_EffectsHolder_GetTopEffectAnimationPriority.cpp
// FUNCTION: 0x0079F270
int EffectsHolder::GetTopEffectAnimationPriority()
{
    int prio = 0;
    EffectList *p = this->vf04();
    if (p)
    {
        CGameEffect *e = p->GetDword_0x0();
        if (e)
        {
            prio = e->GetAnimationPriority();
        }
    }
    return prio;
}

// From src/Game/0x0079FD80_EffectsHolder_HasSimulateDeath.cpp
// FUNCTION: 0x0079FD80
bool EffectsHolder::HasSimulateDeath(bool param_1)
{
    EffectMatcher t;
    MatcherPattern matchers(t, (void *)&EffectMatcher::TypeIs, 0x415, false);
    if (param_1)
    {
        t.fn = (void *)&EffectMatcher::EngineFlagIs;
        t.arg = 4;
        t.flag = false;
        matchers.PushBack(&t);
    }
    t.fn = (void *)&EffectMatcher::InvalidWordIs;
    t.arg = 0;
    t.flag = false;
    matchers.PushBack(&t);
    EffectList *list = vf04();
    std::vector<void *> result(0);
    list->CollectEffectsMatchingPattern(&result, &matchers);
    bool empty = result.empty();
    return !empty;
}

// From src/Game/0x007A0C90_EffectsHolder_RemoveMatchingEffects.cpp
// FUNCTION: 0x007A0C90
void EffectsHolder::RemoveMatchingEffects(EffectMatcherVector *matcherVector, bool includeProtected)
{
    EffectsManager *mgr = EffectsManager::Get();
    if (this)
    {
        _ReadWriteBarrier();
    }
    else
    {
        _ReadWriteBarrier();
    }
    if (mgr)
    {
        if (!includeProtected)
        {
            matcherVector->PushBack(EffectMatcher(EffectMatcher::DurationTypeIs, 6, true));
            matcherVector->PushBack(EffectMatcher(EffectMatcher::DurationTypeIs, 5, true));
            matcherVector->PushBack(EffectMatcher(EffectMatcher::DurationTypeIs, 4, true));
        }
        mgr->EndMatchingEffects(this, matcherVector);
    }
}

// From src/Game/0x007A0DC0_EffectsHolder_RemoveSyncEffects.cpp
// FUNCTION: 0x007A0DC0
void EffectsHolder::RemoveSyncEffects()
{
    EffectMatcherVector filter(EffectMatcher::IsSync, 0, false);
    RemoveMatchingEffects(&filter, false);
}

// From src/Game/0x007C4A60_EffectsHolder_ShouldStartEffectVisual.cpp
// FUNCTION: 0x007C4A60
unsigned char __cdecl EffectsHolder::ShouldStartEffectVisual(void *effect, void *target)
{
    if (((EffectObject *)effect)->state == 1)
    {
        int r = ((EffectTarget *)target)->GetTargetState();
        if (r > 2)
        {
            return 0;
        }
    }
    return 1;
}

// From src/Game/0x00A64630_EffectsHolder_HasEffectListField.cpp
// FUNCTION: 0x00A64630
bool EffectsHolder::HasEffectListField(void *saveStruct)
{
    return ((Gff4::BlockRef *)saveStruct)->HasField(0x40ef);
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

// From src/Game/0x00A64CE0_EffectsHolder_AddEffectListField.cpp
// FUNCTION: 0x00A64CE0
void __cdecl EffectsHolder::AddEffectListField(void *unused, void *builder)
{
    unsigned int v = CGameEffect::DefineSaveStruct(builder);
    ((Gff4::Template *)unused)->AddField(0x40ef, Gff4::TypeWord(v | 0xc0000000));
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
            EffectMatchRule r;
            r.fn = (void *)&EffectMatcher::DurationTypeIs;
            r.value = 6;
            r.flag = true;
            matchers->PushBack(&r);
            r.fn = (void *)&EffectMatcher::DurationTypeIs;
            r.value = 5;
            r.flag = true;
            matchers->PushBack(&r);
            r.fn = (void *)&EffectMatcher::InvalidWordIs;
            r.value = 0;
            r.flag = false;
            matchers->PushBack(&r);
        }
        list->CollectEffectsMatchingPattern(pattern, matchers);
    }
}

// From src/Game/0x00A64FA0_EffectsHolder_GetAbilityEffects.cpp
// FUNCTION: 0x00A64FA0
void EffectsHolder::GetAbilityEffects(void *pattern)
{
    EffectMatchRule r;
    AbilityMatchers matchers(r);
    r.fn = (void *)&EffectMatcher::DurationTypeIs;
    r.value = 1;
    r.flag = true;
    matchers.PushBack(&r);
    r.fn = (void *)&EffectMatcher::TypeIs;
    r.value = 4;
    r.flag = true;
    matchers.PushBack(&r);
    r.fn = (void *)&EffectMatcher::TypeIs;
    r.value = 6;
    r.flag = true;
    matchers.PushBack(&r);
    r.fn = (void *)&EffectMatcher::TypeIs;
    r.value = 10;
    r.flag = true;
    matchers.PushBack(&r);
    CollectEffects(pattern, &matchers, false);
}
