#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#include "SmartData/ArrayMemberIteratorImpl.h"  // verified class header (tools/adopt.py)
void* operator_new(unsigned int size);

namespace SmartData {
class IndexedMemberLookup;
template <>
class Attribute<StringArray, IndexedMemberLookup, InternalStorage, ObserverNotification> {
public:
    char pad0[0xc];
    void* CreateMemberIterator();
};
}

// FUNCTION: 0x005E0010
void* SmartData::Attribute<SmartData::StringArray, SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    typedef SmartData::ArrayMemberIteratorImpl<SmartData::StringArray> Impl;
    Impl* p = (Impl*)operator_new(0xc);
    if (p != 0) {
        p->Impl::ArrayMemberIteratorImpl();
        p->container = (SmartData::StringArray*)((char*)this + 0xc);
        p->index = 0;
        return p;
    }
    return 0;
}
