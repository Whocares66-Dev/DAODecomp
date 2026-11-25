#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#include <new>
#include "SmartData/ArrayMemberIteratorImpl.h"  // verified class header (tools/adopt.py)


// FUNCTION: 0x005E0010
template <>
void* SmartData::Attribute<SmartData::StringArray, SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    typedef SmartData::ArrayMemberIteratorImpl<SmartData::StringArray> Impl;
    Impl* p = (Impl*)::operator new(0xc);
    if (p != 0) {
        p->Impl::ArrayMemberIteratorImpl();
        p->container = (SmartData::StringArray*)((char*)this + 0xc);
        p->index = 0;
        return p;
    }
    return 0;
}
