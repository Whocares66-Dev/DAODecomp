#include <stddef.h>
#include <new>
#include "SmartData/PointerArrayMemberIteratorImpl.h"  // verified class header (tools/adopt.py)

void* operator_new(unsigned int size);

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

// FUNCTION: 0x007267A0
template <>
void* SmartData::Attribute<ECBase::ECDynArray<GUI::Ingredient*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::Ingredient*> >* iterator = (SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::Ingredient*> >*)operator_new(sizeof(SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::Ingredient*> >));
    if (iterator) {
        iterator->view = (ECBase::ECDynArray<GUI::Ingredient*>*)((char*)this + 0xc);
        new (iterator) SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::Ingredient*> >;
        iterator->index = 0;
        return iterator;
    }
    return 0;
}
