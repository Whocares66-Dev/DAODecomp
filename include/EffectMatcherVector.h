#pragma once
#include "ECBase/ECDynArray.h"
#include "EffectVectorStorage.h"

class CGameEffect;
// The predicates are __thiscall members of the vector (MatchesAll calls them with the vector in ecx; none reads it).
// EffectMatcher keeps the member pointer in a 4-byte slot, so the class is declared single-inheritance first.
class __single_inheritance EffectMatcherVector;
class EffectMatcher
{
  public:
    typedef bool (EffectMatcherVector::*Predicate)(CGameEffect *, int);
    Predicate fn;
    int arg;
    bool flag;
    EffectMatcher()
    {
    }
    EffectMatcher(int id);
    EffectMatcher(Predicate test, int type, bool inverted) : fn(test), arg(type), flag(inverted)
    {
    }
};
class EffectMatcherVector : public ECBase::ECDynArray<EffectMatcher>
{
  public:
    bool MatchesAll(CGameEffect *effect); // 0x00A64770
    bool DurationTypeIs(CGameEffect *, int); // 0x00695400
    bool IdIs(CGameEffect *, int);           // 0x006517B0
    bool CreatorIs(CGameEffect *, int);      // 0x006517D0: ret 8, compares the effect's +0x40 with the argument
    bool InvalidWordIs(CGameEffect *, int);  // 0x006953E0
    bool IsSync(CGameEffect *, int);         // 0x0079F2C0
    bool EngineFlagIs(CGameEffect *, int);   // 0x0079F2E0
    bool IgnoreDeathIs(CGameEffect *, int);  // 0x00651830
    bool AbilityIsInjury(CGameEffect *, int); // 0x00651850
    bool TypeIs(CGameEffect *, int);         // 0x00651810
    bool AbilityIs(CGameEffect *, int);      // 0x006517F0
    bool VfxIs(CGameEffect *, int);          // 0x00742D10
    using std::vector<EffectMatcher>::_Tidy;
    __forceinline EffectMatcherVector(unsigned int count) : ECBase::ECDynArray<EffectMatcher>(count)
    {
    }
    __forceinline EffectMatcherVector(EffectMatcher &matcher, EffectMatcher::Predicate predicate, int value,
                                      bool inverted)
        : ECBase::ECDynArray<EffectMatcher>(0)
    {
        matcher.fn = predicate;
        matcher.arg = value;
        matcher.flag = inverted;
        push_back(matcher);
    }
    EffectMatcherVector(EffectMatcher::Predicate, int, bool);       // 0x006741E0
    void PushBackMatcher(EffectMatcher::Predicate testFunction, int value, bool flag); // 0x00672E70
    void Clear(bool release); // 0x00756700 (12-byte elements; CCItem::RemovePropertyEffects 0x00757DB4)
};

inline EffectMatcher::EffectMatcher(int id) : fn(&EffectMatcherVector::IdIs), arg(id), flag(false)
{
}

struct IdMatchers : public EffectMatcherVector
{
    __forceinline IdMatchers(int effectId) : EffectMatcherVector(0)
    {
        push_back(EffectMatcher(effectId));
    }
};

struct DeathEffectMatchers
{
    EffectMatcherVector matchers;
    __forceinline DeathEffectMatchers() : matchers(0)
    {
        EffectMatcher desc;
        desc.fn = &EffectMatcherVector::DurationTypeIs;
        desc.arg = 6;
        desc.flag = 0;
        matchers.push_back(desc);
    }
    ~DeathEffectMatchers() throw()
    {
    }
};

struct VisualEffectMatchers
{
    EffectMatcherVector matchers;
    __forceinline VisualEffectMatchers() : matchers(0)
    {
        EffectMatcher matcher;
        matcher.fn = &EffectMatcherVector::InvalidWordIs;
        matcher.arg = 0;
        matcher.flag = false;
        matchers.push_back(matcher);
    }
    ~VisualEffectMatchers()
    {
    }
};
