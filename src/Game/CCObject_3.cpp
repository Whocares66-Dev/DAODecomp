#include "CCObject.h"
#include "CCArea.h"
#include "VisualEffectParams.h"
#include "EffectMatcherVector.h"
#include "EffectList.h"
#include "CGameEffect.h"

class AnimBase {
public:
    char pad0[0xC0];
    int unkC0;
};

class EffectsSub {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual AnimBase* GetAnimation();
};

class VfxManager {
public:
    static VfxManager* Get();
    int Place(void* a, int id, int b, int c, int d, int e);
};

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

// From src/Game/0x00695670_CCObject_IsRootMotionClipHeld.cpp
// FUNCTION: 0x00695670
unsigned char CCObject::IsRootMotionClipHeld()
{
    AnimBase* anim = GetAnimation();
    if (anim != 0) {
        return anim->unkC0 != 0 ? 1 : 0;
    }
    return 0;
}

// From src/Game/0x00697830_CCObject_CreateVisual.cpp
// FUNCTION: 0x00697830
int CCObject::CreateVisual(int a0, int a1, int a2, int a3, int a4)
{
    int result = a1;
    CCArea* area = GetArea();
    bool ok = HasAnimationModel() || vf14() != 0;
    if (area != 0 && area->loadedFromSave == 0 && ok) {
        VisualEffectParams* params = (VisualEffectParams*)a0;
        params->owner = CGameObject_data.Get();
        result = VfxManager::Get()->Place(params, a1, a2, 0, 0, 0);
    }
    return result;
}

// From src/Game/0x0069B900_CCObject_AddInteractiveEffect.cpp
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
        EffectList* list = static_cast<SEffectsHolder*>(this)->GetEffectList();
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
