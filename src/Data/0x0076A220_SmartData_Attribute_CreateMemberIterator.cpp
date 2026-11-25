#include <new>
#include "SmartData/ArrayMemberIteratorImpl.h"
inline void* operator new(unsigned int size, SmartData::UIntArray* c) throw() {
    SmartData::ArrayMemberIteratorImpl<SmartData::UIntArray>* p =
        (SmartData::ArrayMemberIteratorImpl<SmartData::UIntArray>*)::operator new(size);
    if (p) p->container = c;
    return p;
}


// FUNCTION: 0x0076A220
template <>
void* SmartData::Attribute<SmartData::UIntArray, SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    SmartData::ArrayMemberIteratorImpl<SmartData::UIntArray>* p =
        new ((SmartData::UIntArray*)((char*)this + 0xc)) SmartData::ArrayMemberIteratorImpl<SmartData::UIntArray>;
    if (p) {


        p->index = 0;
    }
    return p;
}


