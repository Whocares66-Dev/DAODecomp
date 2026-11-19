// Candidate for 0x006BC290 CCCreature::RemoveItemStealthEffect.

struct EffectMatcher {
    bool (*pred)(void*);
    int arg;
    unsigned char flag;
    static bool DurationTypeIs(void* effect);
    static bool AbilityIs(void* effect);
};

namespace std {
template<class T>
struct vector {
    void* first; void* last; void* end; int reserved;
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

class EffectMatcherVector : public std::vector<void*> {
public:
    EffectMatcherVector(unsigned int count);
    void PushBack(EffectMatcher* m);
};

class EffectsHolder {
public:
    char pad0[5];
    void RemoveMatchingEffects(EffectMatcherVector* matchers, bool includeProtected);
};

class CCCreature {
public:
    char pad0[0x70];
    EffectsHolder effects;   // 0x070
    unsigned char unk75;     // 0x075
    static void RemoveItemStealthEffect(void* item);
};

// FUNCTION: 0x006BC290
void CCCreature::RemoveItemStealthEffect(void* item)
{
    EffectMatcherVector matchers(0);
    EffectMatcher matcher;
    matcher.pred = &EffectMatcher::DurationTypeIs;
    matcher.arg = 4;
    matcher.flag = 0;
    matchers.PushBack(&matcher);
    matcher.pred = &EffectMatcher::AbilityIs;
    matcher.arg = 0x186eb;
    matcher.flag = 0;
    matchers.PushBack(&matcher);
    CCCreature* c = (CCCreature*)item;
    c->unk75 = 1;
    c->effects.RemoveMatchingEffects(&matchers, true);
    c->unk75 = 0;
}
