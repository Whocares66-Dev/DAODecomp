#include "CRules.h"  // verified class header (tools/adopt.py)
// CreatorIs is another static matcher predicate, not yet declared in the
// shared header. Supply its declaration locally without changing the layout.
#define DurationTypeIs(effect, arg) DurationTypeIs(effect, arg); static bool __stdcall CreatorIs(effect, arg)
#include "EffectMatcherVector.h"
#include "EffectsHolder.h"  // verified class header (tools/adopt.py)
#undef DurationTypeIs

namespace SmartData {
class NoMemberLookup {};
class InternalStorage {};
class ObserverNotification {};
template<class T, class L, class S, class N>
class Attribute {
public:
    Attribute(int* p) throw();
    ~Attribute() throw();
    unsigned int Get();
    int pad[4];
};
}

typedef SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> IntAttr;

extern CRules* g_rules;

namespace ECBase {
template<class T> class ECDynArray {
public:
    int IndexOf(const void* value);
};
}

class ItemProperties {
public:
    char pad[0x1c];
    void* GetAddress_0xC();
};

class CCItem {
public:
    int pad0;
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr4;
    char pad1[0x70 - 0x14];
    EffectsHolder effects;
    char pad2[0x680 - 0x78];
    ItemProperties properties;
    char pad3[0x6D8 - 0x69C];
    int currentVfxPropertyId;
    unsigned int currentVfxPower;
    void SetPropertyVfxId(unsigned int index, int vfxId);
    void RemovePropertyVfx(CCItem* item);
};

// FUNCTION: 0x007579F0
void CCItem::RemovePropertyVfx(CCItem* item)
{
    if (item->currentVfxPropertyId != 200000) {
        C2DASource* table = g_rules->gdaStore->FindTable(0x6b);
        int dummy = 0;
        table->GetIntByRowId(item->currentVfxPropertyId, 0x4fe5e973, &dummy);
        void* found = 0;
        table->GetIntByRowId(item->currentVfxPropertyId, 0x9512145e, (int*)&found);
        if (found) {
            EffectMatcherVector matchers(0);
            {
                EffectMatcher m;
                m.fn = (void*)EffectMatcher::CreatorIs;
                m.arg = item->attr4.Get();
                m.flag = false;
                matchers.PushBack(&m);
            }
            {
                EffectMatcher m;
                m.fn = (void*)EffectMatcher::DurationTypeIs;
                m.arg = 4;
                m.flag = false;
                matchers.PushBack(&m);
            }
            {
                EffectMatcher m;
                m.fn = (void*)EffectMatcher::AbilityIs;
                m.arg = item->currentVfxPropertyId;
                m.flag = false;
                matchers.PushBack(&m);
            }
            item->effects.immediate = 1;
            item->effects.RemoveMatchingEffects(&matchers, true);
            item->effects.immediate = 0;
            int index;
            {
                int tmpRaw[4];
                IntAttr* tmp = (IntAttr*)tmpRaw;
                tmp->SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(&this->currentVfxPropertyId);
                index = ((ECBase::ECDynArray<unsigned int>*)this->properties.GetAddress_0xC())->IndexOf(tmp);
                tmp->SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::~Attribute();
            }
            if (index >= 0) {
                this->SetPropertyVfxId(index, -1);
            }
            item->currentVfxPropertyId = 200000;
            item->currentVfxPower = 0;
        }
    }
}
