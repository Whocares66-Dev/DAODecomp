#pragma once
#include "ECBase/ECDynArray.h"
#include "EffectVectorStorage.h"

class CGameEffect;
class EffectMatcher
{
  public:
    typedef bool(__stdcall *Predicate)(CGameEffect *, int);
    static bool __stdcall DurationTypeIs(CGameEffect *, int); // 0x00695400
    static bool __stdcall IdIs(CGameEffect *, int);           // 0x006517B0
    static bool __stdcall CreatorIs(CGameEffect *,
                                    int); // 0x006517D0: ret 8, compares the effect's +0x40 with the argument
    static bool __stdcall InvalidWordIs(CGameEffect *, int);  // 0x006953E0
    static bool __stdcall IsSync(CGameEffect *, int);         // 0x0079F2C0
    static bool __stdcall EngineFlagIs(CGameEffect *, int);   // 0x0079F2E0
    static bool __stdcall IgnoreDeathIs(CGameEffect *, int);  // 0x00651830
    static int __stdcall AbilityIsInjury(CGameEffect *, int); // 0x00651850
    static bool __stdcall TypeIs(CGameEffect *, int);         // 0x00651810
    static bool __stdcall AbilityIs(CGameEffect *, int);      // 0x006517F0
    static bool __stdcall VfxIs(CGameEffect *, int);          // 0x00742D10
    void *fn;
    int arg;
    bool flag;
    EffectMatcher()
    {
    }
    EffectMatcher(void *f, int t, unsigned char b) : fn(f), arg(t), flag(b)
    {
    }
    EffectMatcher(int id) : fn((void *)&IdIs), arg(id), flag(false)
    {
    }
    EffectMatcher(Predicate test, int type, bool inverted) : fn((void *)test), arg(type), flag(inverted)
    {
    }
};
class EffectMatcherVector : public ECBase::ECDynArray<EffectMatcher>
{
  public:
    bool MatchesAll(CGameEffect *effect); // 0x00A64770
    using std::vector<EffectMatcher>::_Tidy;
    EffectMatcherVector(unsigned int);
    EffectMatcherVector(EffectMatcher::Predicate, int, bool);       // 0x006741E0
    void PushBackMatcher(void *testFunction, int value, bool flag); // 0x00672E70
    void Clear(bool release); // 0x00756700 (12-byte elements; CCItem::RemovePropertyEffects 0x00757DB4)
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
        desc.fn = (void *)EffectMatcher::DurationTypeIs;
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
        matcher.fn = (void *)EffectMatcher::InvalidWordIs;
        matcher.arg = 0;
        matcher.flag = false;
        matchers.push_back(matcher);
    }
    ~VisualEffectMatchers()
    {
    }
};
