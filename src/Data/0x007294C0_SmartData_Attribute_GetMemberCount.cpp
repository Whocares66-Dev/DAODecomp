#include "SmartData/ObserverNotification.h"
class FilteredGroupedItemView {
public:
    int GetEntryCount();
};

namespace SmartData {
class IndexedPointerMemberLookup {};
class InternalStorage {};


template <class T, class L, class S, class N>
class Attribute {
public:
    int pad0[3];
    T unk0C;
    unsigned int GetMemberCount();
};
}

// FUNCTION: 0x007294C0
template <>
unsigned int SmartData::Attribute<FilteredGroupedItemView*, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetMemberCount()
{
    if (unk0C != 0)
        return unk0C->GetEntryCount();
    return 0;
}
