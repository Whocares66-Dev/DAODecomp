#include "EffectMatcherVector.h"

// FUNCTION: 0x00672E70
void EffectMatcherVector::PushBackMatcher(void *testFunction, int value, bool flag)
{
    EffectMatcher rule;
    rule.fn = testFunction;
    rule.arg = value;
    rule.flag = flag;
    push_back(rule);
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

// Folded in the exe with ECBase::ECDynArray<EffectMatcher>::ECDynArray(unsigned int) (0x00670B20).
EffectMatcherVector::EffectMatcherVector(unsigned int count) : ECBase::ECDynArray<EffectMatcher>(count)
{
}

// Folded in the exe with EffectFilter::EffectFilter (0x006741E0).
EffectMatcherVector::EffectMatcherVector(EffectMatcher::Predicate testFunction, int value, bool flag)
    : ECBase::ECDynArray<EffectMatcher>(0)
{
    push_back(EffectMatcher(testFunction, value, flag));
}
