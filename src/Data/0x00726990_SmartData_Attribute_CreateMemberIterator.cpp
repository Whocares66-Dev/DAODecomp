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

// FUNCTION: 0x00726990
template <>
void* SmartData::Attribute<ECBase::ECDynArray<GUI::Recipe*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::Recipe*> >* iterator =
        (SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::Recipe*> >*)operator new(sizeof(SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::Recipe*> >));
    if (iterator) {
        iterator->view = (ECBase::ECDynArray<GUI::Recipe*>*)((char*)this + 0xc);
        new (iterator) SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::Recipe*> >;
        iterator->index = 0;
        return iterator;
    }
    return 0;
}


