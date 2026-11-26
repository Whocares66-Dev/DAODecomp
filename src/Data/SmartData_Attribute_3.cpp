#include <vector>
#include "Messages/Observable.h"
#include "SmartData/IAttribute.h"
#include "SmartData/Attribute.h"
#include "SmartData/ObserverNotification.h"
#include "Stub.h"

inline SmartData::IAttribute::~IAttribute() {}
namespace Messages {

}

class FilteredGroupedItemView {
public:
    int GetEntryCount();
    void* GetEntry(unsigned int index);
};

namespace SmartData {
extern int g_nullAttribute;

}

// From src/Data/0x004781D0_SmartData_Attribute_Attribute.cpp
// FUNCTION: 0x004781D0
template<>
SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::~Attribute()
{
}

// From src/Data/0x00498550_SmartData_Attribute_Attribute.cpp
// FUNCTION: 0x00498550
template<>
SmartData::Attribute<short, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::~Attribute()
{
}

// From src/Data/0x006F6B70_SmartData_Attribute_Attribute.cpp
// FUNCTION: 0x006F6B70
template <>
SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(const Attribute& other) : InternalStorage<int>(other.value) {}

// From src/Data/0x00729AC0_SmartData_Attribute_FindMember.cpp
// FUNCTION: 0x00729AC0
template <>
void* SmartData::Attribute<FilteredGroupedItemView*, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::FindMember(unsigned int key)
{
    FilteredGroupedItemView** pp = (FilteredGroupedItemView**)((Stub*)this)->GetAddress_0xC();
    FilteredGroupedItemView* view = *pp;
    if (view != 0)
    {
        if (key < (unsigned int)view->GetEntryCount())
        {
            return view->GetEntry(key);
        }
    }
    return &SmartData::g_nullAttribute;
}
