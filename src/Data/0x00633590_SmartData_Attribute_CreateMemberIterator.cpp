#include <new>
#include "ECBase/ECDynArray.h"
#include "SmartData/ArrayMemberIteratorImpl.h"



// FUNCTION: 0x00633590
template <>
void* SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> >, SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    typedef SmartData::ArrayMemberIteratorImpl<SmartData::BoolArray> Impl;
    Impl* p = (Impl*)::operator new(12);
    if (p != 0) {
        new (p) Impl;
        p->container = &value;
        p->index = 0;
        return p;
    }
    return 0;
}
