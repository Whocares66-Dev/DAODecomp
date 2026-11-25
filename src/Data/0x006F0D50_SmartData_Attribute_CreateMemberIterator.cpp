#include <windows.h>
#include <new>
#include "SmartData/ArrayMemberIteratorImpl.h"




// FUNCTION: 0x006F0D50
template <>
void* SmartData::Attribute<SmartData::TlkArray, SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    void* p = ::operator new(12);
    if (p != 0) {
        ((ArrayMemberIteratorImpl<TlkArray>*)p)->container = (TlkArray*)((char*)this + 0x0c);
        ArrayMemberIteratorImpl<TlkArray>* iterator = new (p) ArrayMemberIteratorImpl<TlkArray>;
        iterator->index = 0;
        return iterator;
    }
    return 0;
}


