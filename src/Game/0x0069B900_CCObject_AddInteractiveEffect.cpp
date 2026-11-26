#include "CCObject.h"
#include "EffectMatcherVector.h"
#include "EffectList.h"
#include "CGameEffect.h"

template<> bool std::vector<void*>::empty() const;
template<> __forceinline ECBase::ECDynArray<void*>::~ECDynArray() {}

class MatcherPattern : public EffectMatcherVector {
public:
    __forceinline MatcherPattern(EffectMatcher& m, void* f, int a, bool b) : EffectMatcherVector(0)
    {
        m.fn = f;
        m.arg = a;
        m.flag = b;
        PushBack(&m);
    }
};

// FUNCTION: 0x0069B900
void CCObject::AddInteractiveEffect()
{
    if (ShouldShowInteractiveEffect()) {
        EffectMatcher m;
        MatcherPattern matchers(m, (void*)&EffectMatcher::TypeIs, 2, false);
        m.fn = (void*)&EffectMatcher::DurationTypeIs;
        m.arg = 5;
        m.flag = false;
        matchers.PushBack(&m);
        m.fn = (void*)&EffectMatcher::InvalidWordIs;
        m.arg = 0;
        m.flag = false;
        matchers.PushBack(&m);
        EffectList* list = static_cast<SEffectsHolder*>(this)->vf08();
        ECBase::ECDynArray<void*> found(0);
        list->CollectEffectsMatchingPattern(&found, &matchers);
        if (found.empty()) {
            CGameEffect* effect = new CGameEffect(2);
            if (effect != 0) {
                effect->durationType = 5;
                int creatorId = CGameObject_data.Get();
                CGameEffect::SetCreatorFromObjectId(effect, creatorId);
                AddEffect(effect);
            }
        }
    }
}
