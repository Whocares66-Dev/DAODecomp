#include "ECBase/ECString.h"
#include "SmartData/ArrayMemberIteratorImpl.h"

namespace SmartData {
class IndexedMemberLookup;
template<class T, class S, class N>
class Attribute<ECBase::ECDynArray<T>, IndexedMemberLookup, S, N> {
public:
    int unk0[4];
    void* CreateMemberIterator();
};
}

// FUNCTION: 0x005E0730
template <>
void* SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> >, SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    typedef SmartData::ArrayMemberIteratorImpl<SmartData::IntArray> Impl;
    Impl* p = (Impl*)::operator new(12);
    if (p != 0) {
        new (p) Impl;
        p->container = (SmartData::IntArray*)((char*)this + 0xc);
        p->index = 0;
        return p;
    }
    return 0;
}
