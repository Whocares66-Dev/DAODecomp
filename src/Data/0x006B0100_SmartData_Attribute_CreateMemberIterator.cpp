#include <new>
#include "SmartData/ArrayMemberIteratorImpl.h"



// FUNCTION: 0x006B0100
template <>
void* SmartData::Attribute<SmartData::ShortArray, SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    typedef SmartData::ArrayMemberIteratorImpl<SmartData::ShortArray> Iterator;
    Iterator* iterator = (Iterator*)::operator new(sizeof(Iterator));
    if (iterator != 0) {
        iterator->Iterator::ArrayMemberIteratorImpl();
        iterator->container = (SmartData::ShortArray*)((char*)this + 0xc);
        iterator->index = 0;
        return iterator;
    }
    return 0;
}
