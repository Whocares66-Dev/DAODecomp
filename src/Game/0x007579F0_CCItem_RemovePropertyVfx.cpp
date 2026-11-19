#include <windows.h>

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

namespace std {
template<class T> class vector {
public:
    int pad[4];
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

typedef SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> IntAttr;

class EffectMatcher {
public:
    void (*fn)();
    unsigned int value;
    bool flag;
    static void CreatorIs();
    static void DurationTypeIs();
    static void AbilityIs();
};

class EffectMatcherVector : public std::vector<void*> {
public:
    EffectMatcherVector(unsigned int count);
    void PushBack(const EffectMatcher* m);
};

class C2DASource {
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
    virtual void GetIntByRowId(int rowId, unsigned int column, int* out);
};

class GdaStore {
public:
    C2DASource* FindTable(unsigned int tableId);
};

class CRules {
public:
    int pad0;
    GdaStore* gdaStore;
};
extern CRules* g_rules;

class EffectsHolder {
public:
    int pad0;
    unsigned char notify;
    bool immediate;
    char pad1[2];
    void RemoveMatchingEffects(void* matcherVector, bool includeProtected);
};

namespace ECBase {
template<class T> class ECDynArray {
public:
    int IndexOf(const void* value);
};
}

class Stub {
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
    Stub properties;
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
                m.fn = EffectMatcher::CreatorIs;
                m.value = item->attr4.Get();
                m.flag = false;
                matchers.PushBack(&m);
            }
            {
                EffectMatcher m;
                m.fn = EffectMatcher::DurationTypeIs;
                m.value = 4;
                m.flag = false;
                matchers.PushBack(&m);
            }
            {
                EffectMatcher m;
                m.fn = EffectMatcher::AbilityIs;
                m.value = item->currentVfxPropertyId;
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
