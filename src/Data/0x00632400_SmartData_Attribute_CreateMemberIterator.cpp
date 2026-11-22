#include "SmartData/PointerArrayMemberIteratorImpl.h"  // verified class header (tools/adopt.py)

void* operator_new(unsigned int size);

namespace SmartData {
class InternalStorage {};
class ObserverNotification {};
class IndexedPointerMemberLookup {};

template <class T, class L, class S, class N>
class Attribute {
public:
    void* CreateMemberIterator();
    char pad0[0xc];
};
}

// FUNCTION: 0x00632400
template <>
void* SmartData::Attribute<ECBase::ECDynArray<PartyPickerEntry*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<PartyPickerEntry*> > Iterator;
    Iterator* iterator = (Iterator*)operator_new(sizeof(Iterator));
    if (iterator) {
        iterator->view = (ECBase::ECDynArray<PartyPickerEntry*>*)((char*)this + 0xc);
        iterator->Iterator::PointerArrayMemberIteratorImpl();
        iterator->index = 0;
        return iterator;
    }
    return 0;
}


