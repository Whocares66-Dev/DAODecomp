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

// FUNCTION: 0x0068EDE0
template <>
void* SmartData::Attribute<ECBase::ECDynArray<Response*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<Response*> > Iterator;
    Iterator* iterator = (Iterator*)operator new(sizeof(Iterator));
    if (iterator) {
        iterator->view = (ECBase::ECDynArray<Response*>*)((char*)this + 0xc);
        new (iterator) Iterator;
        iterator->index = 0;
        return iterator;
    }
    return 0;
}
