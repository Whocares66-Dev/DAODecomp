#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
namespace std {
template<class T> class vector {
public:
    int unk0[4];
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

class CGameEffect;
class EffectMatcher {
public:
    typedef bool (__stdcall *Fn)(CGameEffect*, int);
    static bool __stdcall IdIs(CGameEffect*, int);
};

class EffectMatcherVector : public std::vector<void*> {
public:
    EffectMatcherVector(EffectMatcher::Fn, int, bool);
};

class EffectsHolder {
public:
    virtual ~EffectsHolder();
};

class SEffectsHolder : public EffectsHolder {
public:
    void StartHeldVisualEffect(int effectId);
};

class EffectsManager {
public:
    static EffectsManager* Get();
    typedef int (EffectsManager::*Callback)(SEffectsHolder*, CGameEffect*);
    int StartHeldVisualCallback(SEffectsHolder*, CGameEffect*);
    void ForEachMatchingEffect(SEffectsHolder*, const EffectMatcherVector&, Callback);
};

// FUNCTION: 0x0079FD00
void SEffectsHolder::StartHeldVisualEffect(int effectId)
{
EffectsManager* manager = EffectsManager::Get();
if (this) { _ReadWriteBarrier(); } else { _ReadWriteBarrier(); }
if (manager) {
manager->ForEachMatchingEffect(this, EffectMatcherVector(EffectMatcher::IdIs, effectId, false), &EffectsManager::StartHeldVisualCallback);
}
}
