#include "SmartData/PointerArrayMemberIteratorImpl.h"
#include <new>

namespace SmartData {
class IndexedPointerMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template <class T, class L, class S, class N>
class Attribute {
public:
    void* CreateMemberIterator();
};
}

// FUNCTION: 0x00631C50
template <>
void* SmartData::Attribute<ECBase::ECDynArray<CCCreature*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<CCCreature*> >* iterator = (SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<CCCreature*> >*)operator new(sizeof(SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<CCCreature*> >));
    if (iterator) {
        iterator->view = (ECBase::ECDynArray<CCCreature*>*)((char*)this + 0xc);
        iterator = new (iterator) SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<CCCreature*> >;
        iterator->index = 0;
        return iterator;
    }
    return 0;
}



