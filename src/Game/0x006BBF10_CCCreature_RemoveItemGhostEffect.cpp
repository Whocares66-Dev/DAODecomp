// Candidate for 0x006BBF10 CCCreature::RemoveItemGhostEffect.

namespace std {
template<class T>
struct vector {
    int pad[4];
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

struct EffectMatcher {
    void (*fn)();
    int value;
    unsigned char flag;
    static void DurationTypeIs();
    static void AbilityIs();
};

class EffectMatcherVector : public std::vector<void*> {
public:
    EffectMatcherVector(unsigned int count);
    void PushBack(EffectMatcher* m);
};

class EffectsHolder {
public:
    char pad0[5];
    unsigned char unk75;
    void RemoveMatchingEffects(void* matcherVector, bool includeProtected);
};

class CCCreature {
public:
    char pad0[0x70];
    EffectsHolder effects;   // 0x70
    static void RemoveItemGhostEffect(void* item);
};

// FUNCTION: 0x006BBF10
void CCCreature::RemoveItemGhostEffect(void* item)
{
    CCCreature* self = (CCCreature*)item;
    EffectMatcherVector matchers(0);
    EffectMatcher m;
    m.fn = &EffectMatcher::DurationTypeIs;
    m.value = 4;
    m.flag = 0;
    matchers.PushBack(&m);
    m.fn = &EffectMatcher::AbilityIs;
    m.value = 0x249f4;
    m.flag = 0;
    matchers.PushBack(&m);
    self->effects.unk75 = 1;
    self->effects.RemoveMatchingEffects(&matchers, true);
    self->effects.unk75 = 0;
}
