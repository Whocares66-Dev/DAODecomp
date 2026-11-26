#include "SmartData/ObserverNotification.h"
class ItemLocation {
public:
    int GetItemCount();
};

class Equipment {};

namespace SmartData {
class IndexedPointerMemberLookup {};
class InternalStorage {};


template <class T, class L, class S, class N>
class Attribute {
public:
    int GetMemberCount();
    int unk0[3];
    ItemLocation* itemLocation;
};
}

// FUNCTION: 0x006A4680
template <>
int SmartData::Attribute<Equipment*, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetMemberCount()
{
    ItemLocation* p = itemLocation;
    if (p != 0)
        return p->GetItemCount();
    return 0;
}
