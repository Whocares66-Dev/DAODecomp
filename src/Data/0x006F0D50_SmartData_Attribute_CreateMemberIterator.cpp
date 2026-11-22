#include <windows.h>
#include "SmartData/ArrayMemberIteratorImpl.h"

void* operator_new(unsigned int size);

__forceinline void* operator new(unsigned int, void* p) { return p; }

namespace SmartData {
class IndexedMemberLookup;

template <>
class Attribute<TlkArray, IndexedMemberLookup, InternalStorage, ObserverNotification> {
public:
    void* CreateMemberIterator();
    char pad0[0x0c];
};
}

// FUNCTION: 0x006F0D50
void* SmartData::Attribute<SmartData::TlkArray, SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    void* p = operator_new(12);
    if (p != 0) {
        ((ArrayMemberIteratorImpl<TlkArray>*)p)->container = (TlkArray*)((char*)this + 0x0c);
        ArrayMemberIteratorImpl<TlkArray>* iterator = new (p) ArrayMemberIteratorImpl<TlkArray>;
        iterator->index = 0;
        return iterator;
    }
    return 0;
}


