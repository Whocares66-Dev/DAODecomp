#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)

class CGameEffect;

struct EffectMatcher {
    typedef bool (__stdcall *Predicate)(CGameEffect*, int);
    static bool __stdcall DurationTypeIs(CGameEffect*, int);

    Predicate predicate;
    int durationType;
    bool negate;

    EffectMatcher(Predicate test, int type, bool inverted)
        : predicate(test), durationType(type), negate(inverted) {}
};

class EffectMatcherVector {
public:
    void PushBack(const EffectMatcher& matcher);
};

class EffectsHolder;

class EffectsManager {
public:
    static EffectsManager* Get();
    int EndMatchingEffects(EffectsHolder* holder, EffectMatcherVector* effect);
};

class EffectsHolder {
public:
    void RemoveMatchingEffects(EffectMatcherVector* matcherVector, bool includeProtected);
};

// FUNCTION: 0x007A0C90
void EffectsHolder::RemoveMatchingEffects(EffectMatcherVector* matcherVector, bool includeProtected)
{
    EffectsManager* mgr = EffectsManager::Get();
    if (this) {
        _ReadWriteBarrier();
    } else {
        _ReadWriteBarrier();
    }
    if (mgr) {
        if (!includeProtected) {
            matcherVector->PushBack(EffectMatcher(EffectMatcher::DurationTypeIs, 6, true));
            matcherVector->PushBack(EffectMatcher(EffectMatcher::DurationTypeIs, 5, true));
            matcherVector->PushBack(EffectMatcher(EffectMatcher::DurationTypeIs, 4, true));
        }
        mgr->EndMatchingEffects(this, matcherVector);
    }
}
