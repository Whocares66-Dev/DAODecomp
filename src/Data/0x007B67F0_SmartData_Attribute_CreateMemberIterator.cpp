#include <new>
#include "SmartData/ArrayMemberIteratorImpl.h"
#include <new>


// FUNCTION: 0x007B67F0
template <>
void* SmartData::Attribute<SmartData::FloatArray, SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    typedef SmartData::ArrayMemberIteratorImpl<SmartData::FloatArray> Iterator;
    Iterator* iterator = (Iterator*)operator new(sizeof(Iterator));
    if (iterator) {
    iterator->container = (SmartData::FloatArray*)((char*)this + 0xc);
    new (iterator) Iterator;
    iterator->index = 0;
    return iterator;
    }
    return 0;
}

