#include "SmartData/Attribute.h"
#include "CGameObject.h"
// Supplement the header's matcher declarations with the predicate used here.
// This adds only a static member declaration; the verified layout is unchanged.
#define AbilityIs() AbilityIs(); static bool CreatorIs(void* e)
#include "EffectMatcherVector.h"
#include "EffectsHolder.h"
#undef AbilityIs

class CCItem;
class CClientExoApp {
public:
    CCItem* GetItemById(unsigned int id);
};

namespace ECBase {
template<class T> class ECDynArray {
public:
    int unk0;
    T* begin;
    T* end;
    T* capacity;
    static T s_default;
    __forceinline unsigned size() const {
        unsigned count = 0;
        T* first = begin;
        if (first) count = (unsigned)(end - first);
        return count;
    }
    __forceinline T* data() const { return begin; }
};
}
namespace SmartData {
template<> class Attribute<ECBase::ECDynArray<unsigned int>, NoMemberLookup, InternalStorage, ObserverNotification> {
public:
    int unk0[3];
    ECBase::ECDynArray<unsigned int> value;
    __declspec(noinline) ECBase::ECDynArray<unsigned int>& Get() { return value; }
};
}

extern CClientExoApp* g_clientExoApp;

class CCObject : public CGameObject {
public:
    char pad18[0x70-0x18];
    EffectsHolder effects;
    char pad78[0x440-0x78];
};
class CCItem : public CCObject {
public:
    char pad440[0x4bc-0x440];
    SmartData::Attribute<ECBase::ECDynArray<unsigned int>, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> runeSlots;
    void RemoveCreatedEffects(CCObject* wearer, unsigned int creatorId);
    void RemovePropertyVfx(CCItem* item);
    void ClearPropertyEffectIds();
};

// FUNCTION: 0x00757B90
void CCItem::RemoveCreatedEffects(CCObject* wearer, unsigned int creatorId)
{
    if (creatorId == 0xffffffff)
        creatorId = CGameObject_data.Get();
    EffectMatcher m;
    EffectMatcherVector matchers(0);
    m.fn = (void*)&EffectMatcher::CreatorIs;
    m.arg = creatorId;
    m.flag = false;
    matchers.PushBack(&m);
    m.fn = (void*)&EffectMatcher::DurationTypeIs;
    m.arg = 4;
    m.flag = false;
    matchers.PushBack(&m);
    wearer->effects.RemoveMatchingEffects(&matchers, true);
    effects.immediate = 1;
    effects.RemoveMatchingEffects(&matchers, true);
    effects.immediate = 0;
    RemovePropertyVfx(this);
    ClearPropertyEffectIds();
    unsigned i = 0;
    ECBase::ECDynArray<unsigned>& slots = runeSlots.Get();
    for (; i < slots.size(); ++i) {
        unsigned* runeId;
        if (i < runeSlots.Get().size()) {
            runeId = &runeSlots.Get().data()[i];
        } else {
            runeId = &ECBase::ECDynArray<unsigned>::s_default;
        }
        CCItem* item = g_clientExoApp->GetItemById(*runeId);
        if (item) item->RemoveCreatedEffects(wearer, creatorId);
    }
    this->vf64();
}
