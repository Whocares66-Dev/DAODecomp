#include "EffectsHolder.h"

class SEffectsHolder : public EffectsHolder {
public:
    void StopAllEffectVisuals();
};

class EffectsManager {
public:
    static EffectsManager* Get();
    typedef int (EffectsManager::*Callback)(EffectsHolder*, CGameEffect*);
    int RemoveVisualEffectKeep(EffectsHolder*, CGameEffect*);
    void ForEachMatchingEffect(EffectsHolder*, EffectMatcherVector*, Callback);
};

struct VisualEffectMatchers {
    EffectMatcherVector matchers;
    __forceinline VisualEffectMatchers() : matchers(0) {
        EffectMatcher matcher;
        matcher.fn = (void*)EffectMatcher::InvalidWordIs;
        matcher.arg = 0;
        matcher.flag = false;
        matchers.PushBack(matcher);
    }
    ~VisualEffectMatchers() {}
};

// FUNCTION: 0x007A0750
void SEffectsHolder::StopAllEffectVisuals()
{
    EffectsManager* mgr = EffectsManager::Get();
    if (this) { _ReadWriteBarrier(); } else { _ReadWriteBarrier(); }
    if (mgr) {
        VisualEffectMatchers filter;
        mgr->ForEachMatchingEffect(this, &filter.matchers, &EffectsManager::RemoveVisualEffectKeep);
    }
}

