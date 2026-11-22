#include "SmartData/ArrayMemberIteratorImpl.h"

__forceinline void* operator new(unsigned int, void* p) { return p; }

namespace SmartData {
class IndexedMemberLookup;

template <class T>
class Attribute<T, IndexedMemberLookup, InternalStorage, ObserverNotification> {
public:
    char pad0[0xc];
    void* CreateMemberIterator();
};
}

// FUNCTION: 0x0062BB60
template <>
void* SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<AbilityInstance*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> >, SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    typedef SmartData::ArrayMemberIteratorImpl<SmartData::AbilityArray> Iterator;
    Iterator* iterator = (Iterator*)operator new(sizeof(Iterator));
    if (iterator) {
        iterator->container = (SmartData::AbilityArray*)((char*)this + 0xc);
        new (iterator) Iterator;
        iterator->index = 0;
        return iterator;
    }
    return 0;
}

