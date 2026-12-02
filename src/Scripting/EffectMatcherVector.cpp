#include "EffectMatcherVector.h"

// FUNCTION: 0x00672E70
void EffectMatcherVector::PushBackMatcher(void *testFunction, int value, bool flag)
{
    EffectMatchRule rule;
    rule.fn = testFunction;
    rule.value = value;
    rule.flag = flag;
    PushBack(&rule);
}

// The loop uses the out-of-line vector size and inline ECDynArray indexing.
template <> std::vector<EffectMatcher>::size_type std::vector<EffectMatcher>::size() const;

// FUNCTION: 0x00A64770
bool EffectMatcherVector::MatchesAll(CGameEffect *effect)
{
    typedef bool (__thiscall *Predicate)(EffectMatcherVector *, CGameEffect *, int);
    for (unsigned int i = 0; i < size(); ++i)
    {
        Predicate test = reinterpret_cast<Predicate>((*this)[i].fn);
        EffectMatcher matcher = (*this)[i];
        if (test(this, effect, matcher.arg) == matcher.flag)
            return false;
    }
    return true;
}
