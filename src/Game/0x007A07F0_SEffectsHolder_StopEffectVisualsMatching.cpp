#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)

class CGameEffect;

class EffectMatcher {
public:
    typedef bool (__stdcall *Fn)(CGameEffect*, int);
    Fn fn;
    int value;
    bool flag;
    static bool __stdcall InvalidWordIs(CGameEffect*, int);
};

class EffectMatcherVector {
public:
    void PushBack(const EffectMatcher& m);
};

class EffectsHolder {
public:
    virtual ~EffectsHolder();
};

class EffectsManager {
public:
    static EffectsManager* Get();
    int RemoveVisualEffectKeep(EffectsHolder*, CGameEffect*);
    void ForEachMatchingEffect(EffectsHolder* holder, EffectMatcherVector* filter, int (EffectsManager::*callback)(EffectsHolder*, CGameEffect*));
};

class SEffectsHolder : public EffectsHolder {
public:
    unsigned char notify;
    unsigned char immediate;
    void StopEffectVisualsMatching(EffectMatcherVector* filter);
};

// FUNCTION: 0x007A07F0
void SEffectsHolder::StopEffectVisualsMatching(EffectMatcherVector* filter)
{
    EffectsManager* mgr = EffectsManager::Get();
    // VC8 merges the two compiler barriers while keeping this in ESI across Get().
    if (this) {
        _ReadWriteBarrier();
    } else {
        _ReadWriteBarrier();
    }
    if (mgr != 0) {
        EffectMatcherVector* matchers = filter;
        EffectMatcher matcher = { EffectMatcher::InvalidWordIs, 0, false };
        matchers->PushBack(matcher);
        mgr->ForEachMatchingEffect(this, matchers, &EffectsManager::RemoveVisualEffectKeep);
    }
}
