class EffectList;

class EffectMatcher {
public:
    static void DurationTypeIs();
    static void InvalidWordIs();
};

struct EffectMatchRule {
    void* fn;
    int value;
    bool flag;
};

class EffectMatcherVector {
public:
    void PushBack(EffectMatchRule* rule);
};

class EffectList {
public:
    void CollectEffectsMatchingPattern(void* pattern, void* outEffects);
};

class EffectsHolder {
public:
    virtual ~EffectsHolder();
    virtual void vf04();
    virtual EffectList* vf08();
    virtual int GetDefaultEffectFlags();

    void CollectEffects(void* pattern, EffectMatcherVector* matchers, bool includeAll);
};

// FUNCTION: 0x00A64D80
void EffectsHolder::CollectEffects(void* pattern, EffectMatcherVector* matchers, bool includeAll)
{
    EffectList* list = vf08();
    if (list != 0) {
        if (!includeAll) {
            EffectMatchRule r;
            r.fn = (void*)&EffectMatcher::DurationTypeIs;
            r.value = 6;
            r.flag = true;
            matchers->PushBack(&r);
            r.fn = (void*)&EffectMatcher::DurationTypeIs;
            r.value = 5;
            r.flag = true;
            matchers->PushBack(&r);
            r.fn = (void*)&EffectMatcher::InvalidWordIs;
            r.value = 0;
            r.flag = false;
            matchers->PushBack(&r);
        }
        list->CollectEffectsMatchingPattern(pattern, matchers);
    }
}
