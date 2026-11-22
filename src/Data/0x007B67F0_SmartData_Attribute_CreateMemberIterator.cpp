#include "SmartData/ArrayMemberIteratorImpl.h"
#include <new>

namespace SmartData {
class IndexedMemberLookup;
template <>
class Attribute<FloatArray, IndexedMemberLookup, InternalStorage, ObserverNotification> {
public:
    int unk0[4];
    void* CreateMemberIterator();
};
}

// FUNCTION: 0x007B67F0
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

