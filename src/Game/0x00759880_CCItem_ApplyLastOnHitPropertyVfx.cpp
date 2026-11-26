#include "SmartData/ObserverNotification.h"
extern "C" void __cdecl _invalid_parameter_noinfo();

#include "CRules.h"
extern CRules* g_rules;

namespace SmartData {
struct NoMemberLookup {};
struct InternalStorage {};

template<class T, class L = NoMemberLookup, class S = InternalStorage, class N = ObserverNotification> class Attribute {
public:
    int unk0[4];
    int Get();
};
}
typedef SmartData::Attribute<int> IntAttr;
namespace ECBase {
template<class T> class ECDynArray {
public:
    int unk0;
    T* first;
    T* last;
    T* end;
    static T s_default;
    __forceinline unsigned int size() const {
        if (first == 0)
            return 0;
        return static_cast<unsigned int>(last - first);
    }

    __forceinline T& Checked(unsigned int n) {
        if (!(n < size()))
            _invalid_parameter_noinfo();
        return first[n];
    }
    __forceinline T& At(unsigned int n) {
        if (n < size())
            return Checked(n);
        return s_default;
    }
};
}

namespace SmartData {
template<class T> class Attribute<ECBase::ECDynArray<T>,NoMemberLookup,InternalStorage,ObserverNotification> {
public:
    int unk0[7];
    ECBase::ECDynArray<T>* GetAddress_0xC();
};
}
class CCItem;
class CClientExoApp {
public:
    CCItem* GetItemById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;

class CCItem {
public:
    int pad0[0x4BC / 4];
    SmartData::Attribute<ECBase::ECDynArray<unsigned int> > runeSlots;
    int pad1[(0x680 - 0x4BC - 0x1C) / 4];
    SmartData::Attribute<ECBase::ECDynArray<IntAttr> > properties;
    SmartData::Attribute<ECBase::ECDynArray<IntAttr> > propertyPowers;
    void ApplyPropertyVfx(CCItem* outer, unsigned int index, unsigned int propertyId, int power);
    bool ApplyLastOnHitPropertyVfx(CCItem* outer_item);
};

// FUNCTION: 0x00759880
bool CCItem::ApplyLastOnHitPropertyVfx(CCItem* outer_item)
{
    ECBase::ECDynArray<IntAttr>* propertyArray;
    C2DASource* table;
    bool applied;

    int propertyType;
    table = g_rules->gdaStore->FindTable(0x6b);
    propertyArray = properties.GetAddress_0xC();
    ECBase::ECDynArray<IntAttr>* savedProperties = propertyArray;
    int propertyCount = propertyArray->size();
    applied = false;
    unsigned int index = propertyCount - 1;
    if ((int)index >= 0) {

        while ((int)index >= 0) {
            if (applied)
                break;
            propertyType = 0;
            unsigned int propertyId = propertyArray->At(index).Get();
            table->GetIntByRowId(propertyId, 0x4fe5e973, &propertyType);
            switch (propertyType) {
            case 2: {
                propertyArray = propertyPowers.GetAddress_0xC();
                int power = propertyArray->At(index).Get();
                ApplyPropertyVfx(outer_item, index, propertyId, power);
                applied = true;
                propertyArray = savedProperties;
                break;
            }
            }

            --index;
        }
    }
    if (!applied) {
        ECBase::ECDynArray<unsigned int>* runeArray = runeSlots.GetAddress_0xC();
        int runeCount = runeArray->size();
        unsigned int runeIndex = 0;
        for (; (int)runeIndex < runeCount && !applied;) {
            unsigned int* slot = &runeArray->At(runeIndex);
            CCItem* rune = g_clientExoApp->GetItemById(*slot);
            if (rune != 0)
                applied = rune->ApplyLastOnHitPropertyVfx(outer_item);
            ++runeIndex;
        }
    }
    return applied;
}
