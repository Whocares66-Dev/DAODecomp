class FilteredGroupedItemView {
public:
    int GetEntryCount();
};

#include "SmartData/Attribute.h"

// FUNCTION: 0x007294A0
template <>
int SmartData::Attribute<FilteredGroupedItemView*, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::HasMember(unsigned int key)
{
    FilteredGroupedItemView* p = Get();
    if (p != 0) {
        return key < (unsigned int)p->GetEntryCount();
    }
    return 0;
}
