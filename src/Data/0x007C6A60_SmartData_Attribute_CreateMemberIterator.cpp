#include "SmartData/PointerArrayMemberIteratorImpl.h"
#include <new>

namespace SmartData {
class IndexedPointerMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template <class T, class L, class S, class N>
class Attribute {
public:
    char pad0[0xc];
    void* CreateMemberIterator();
};
}

// FUNCTION: 0x007C6A60
template <>
void* SmartData::Attribute<ECBase::ECDynArray<MapTravelPoint*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<MapTravelPoint*> > Iterator;
    Iterator* iterator = (Iterator*)operator new(sizeof(Iterator));
    if (iterator) {
        iterator->view = (ECBase::ECDynArray<MapTravelPoint*>*)((char*)this + 0xc);
        new (iterator) Iterator;
        iterator->index = 0;
        return iterator;
    }
    return 0;
}
