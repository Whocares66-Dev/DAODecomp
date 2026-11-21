// Candidate for 0x007A1410 EffectsManager::RemoveDeathEffectHandler.

class CGameEffect;
class EffectHolder;

class EffectMatcher {
public:
    typedef bool (__stdcall *Fn)(CGameEffect*, int);
    static bool __stdcall DurationTypeIs(CGameEffect* effect, int durationType);
    static bool __stdcall TypeIs(CGameEffect* effect, int type);
    static bool __stdcall InvalidWordIs(CGameEffect* effect, int invalidWord);

    Fn fn;
    int value;
    bool flag;
    ~EffectMatcher() {}
};

namespace std {
template<class T> class vector {
public:
    // Storage is initialized by the out-of-line EffectMatcherVector constructor.
    vector(unsigned int) {}
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    int pad0[4];
};
}

class EffectMatcherVector : public std::vector<void*> {
public:
    EffectMatcherVector(unsigned int count);

    // VC8-compatible constructor delegation: initialize the storage before
    // beginning base cleanup protection, then append the initial matcher.
    __forceinline EffectMatcherVector(EffectMatcher& matcher, EffectMatcher::Fn fn,
                                     int value, bool flag)
        : std::vector<void*>((this->EffectMatcherVector::EffectMatcherVector(0), 0))
    {
        matcher.fn = fn;
        matcher.value = value;
        matcher.flag = flag;
        PushBack(&matcher);
    }

    void PushBack(EffectMatcher* matcher);
};

class EffectsManager {
public:
    typedef int (EffectsManager::*EffectHandler)(EffectHolder*, CGameEffect*);
    int ApplyEffect(EffectHolder* holder, CGameEffect* effect);
    void RaiseRemoveEffect(EffectHolder* holder, void* effect);
    void ForEachMatchingEffect(EffectHolder* holder, EffectMatcherVector* filter,
                               EffectHandler callback);
    int RemoveDeathEffectHandler(EffectHolder* holder, CGameEffect* effect);
};

// FUNCTION: 0x007A1410
int EffectsManager::RemoveDeathEffectHandler(EffectHolder* holder, CGameEffect* effect)
{
    RaiseRemoveEffect(holder, effect);
    EffectMatcher matcher;
    EffectMatcherVector matchers(matcher, &EffectMatcher::DurationTypeIs, 5, false);
    matcher.fn = &EffectMatcher::TypeIs;
    matcher.value = 4;
    matcher.flag = false;
    matchers.PushBack(&matcher);
    matcher.fn = &EffectMatcher::InvalidWordIs;
    matcher.value = 0;
    matcher.flag = false;
    matchers.PushBack(&matcher);
    ForEachMatchingEffect(holder, &matchers, &EffectsManager::ApplyEffect);
    return 1;
}
