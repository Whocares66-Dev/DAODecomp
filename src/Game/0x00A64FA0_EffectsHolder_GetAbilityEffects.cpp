namespace std {
template<class T> class vector {
public:
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    int pad[4];
};
}

class EffectMatcher {
public:
    static void AbilityIs();
    static void DurationTypeIs();
    static void TypeIs();
};

struct EffectMatchRule {
    void* fn;
    int value;
    bool flag;
};

class EffectMatcherVector : public std::vector<void*> {
public:
    EffectMatcherVector(unsigned int count);
    void PushBack(EffectMatchRule* rule);
};

class AbilityMatchers : public EffectMatcherVector {
public:
    __forceinline AbilityMatchers(EffectMatchRule& r) : EffectMatcherVector(0) {
        r.fn = (void*)&EffectMatcher::AbilityIs;
        r.value = 0;
        r.flag = true;
        PushBack(&r);
    }
    ~AbilityMatchers() {}
};

class EffectsHolder {
public:
    virtual ~EffectsHolder();
    virtual void vf04();
    virtual void vf08();
    virtual int GetDefaultEffectFlags();

    void CollectEffects(void* pattern, EffectMatcherVector* matchers, bool includeAll);
    void GetAbilityEffects(void* pattern);
};

// FUNCTION: 0x00A64FA0
void EffectsHolder::GetAbilityEffects(void* pattern)
{
    EffectMatchRule r;
    AbilityMatchers matchers(r);
    r.fn = (void*)&EffectMatcher::DurationTypeIs;
    r.value = 1;
    r.flag = true;
    matchers.PushBack(&r);
    r.fn = (void*)&EffectMatcher::TypeIs;
    r.value = 4;
    r.flag = true;
    matchers.PushBack(&r);
    r.fn = (void*)&EffectMatcher::TypeIs;
    r.value = 6;
    r.flag = true;
    matchers.PushBack(&r);
    r.fn = (void*)&EffectMatcher::TypeIs;
    r.value = 10;
    r.flag = true;
    matchers.PushBack(&r);
    CollectEffects(pattern, &matchers, false);
}
