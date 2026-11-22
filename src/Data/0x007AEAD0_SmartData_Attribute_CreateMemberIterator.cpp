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

// FUNCTION: 0x007AEAD0
template <>
void* SmartData::Attribute<ECBase::ECDynArray<PartyTacticEntry*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<PartyTacticEntry*> > Iterator;
    Iterator* iterator = static_cast<Iterator*>(::operator new(sizeof(Iterator)));
    if (iterator) {
        iterator->view = reinterpret_cast<ECBase::ECDynArray<PartyTacticEntry*>*>((char*)this + 0x0c);
        iterator = new (iterator) Iterator;
        iterator->index = 0;
        return iterator;
    }
    return 0;
}



