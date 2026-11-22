#include "SmartData/ArrayMemberIteratorImpl.h"

void* __cdecl operator_new(unsigned int size);

namespace SmartData {
class IndexedMemberLookup;

template <>
class Attribute<ShortArray, IndexedMemberLookup, InternalStorage, ObserverNotification> {
public:
    int unk00[3];
    void* CreateMemberIterator();
};
}

// FUNCTION: 0x006B0100
void* SmartData::Attribute<SmartData::ShortArray, SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    typedef SmartData::ArrayMemberIteratorImpl<SmartData::ShortArray> Iterator;
    Iterator* iterator = (Iterator*)operator_new(sizeof(Iterator));
    if (iterator != 0) {
        iterator->Iterator::ArrayMemberIteratorImpl();
        iterator->container = (SmartData::ShortArray*)((char*)this + 0xc);
        iterator->index = 0;
        return iterator;
    }
    return 0;
}
