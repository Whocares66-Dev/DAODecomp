#include "EffectMatcherVector.h"
#include "EffectsHolder.h"

class CCObject {
public:
    int pad0[0x1c];
    EffectsHolder fx;
    void RemoveInteractiveEffect();
};

// FUNCTION: 0x0069B830
void CCObject::RemoveInteractiveEffect()
{
    EffectMatcherVector v(0);
    EffectMatcher m;
    m.fn = (void*)&EffectMatcher::TypeIs;
    m.arg = 2;
    m.flag = 0;
    v.PushBack(&m);
    m.fn = (void*)&EffectMatcher::DurationTypeIs;
    m.arg = 5;
    m.flag = 0;
    v.PushBack(&m);
    m.fn = (void*)&EffectMatcher::InvalidWordIs;
    m.arg = 0;
    m.flag = 0;
    v.PushBack(&m);
    fx.RemoveMatchingEffects(&v, true);
}
