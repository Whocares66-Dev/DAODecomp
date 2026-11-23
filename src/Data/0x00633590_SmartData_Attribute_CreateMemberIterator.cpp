#include "ECBase/ECDynArray.h"
#include "SmartData/ArrayMemberIteratorImpl.h"

namespace SmartData {
class IndexedMemberLookup;

template<class T>
class Attribute<ECBase::ECDynArray<T>, IndexedMemberLookup, InternalStorage, ObserverNotification> {
public:
    int unk0[3];
    ECBase::ECDynArray<T> value;
    MemberIteratorImpl* CreateMemberIterator();
};
}

void* operator_new(unsigned int size);
__forceinline void* operator new(unsigned int, void* p) { return p; }

// FUNCTION: 0x00633590
template <>
SmartData::MemberIteratorImpl* SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> >, SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    typedef SmartData::ArrayMemberIteratorImpl<SmartData::BoolArray> Impl;
    Impl* p = (Impl*)operator_new(12);
    if (p != 0) {
        new (p) Impl;
        p->container = &value;
        p->index = 0;
        return p;
    }
    return 0;
}
