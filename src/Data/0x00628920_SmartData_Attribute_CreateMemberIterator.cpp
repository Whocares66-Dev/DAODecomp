#include <new>
#include "SmartData/PointerArrayMemberIteratorImpl.h"  // verified class header (tools/adopt.py)
namespace SmartData {
class IndexedPointerMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template <class T, class L, class S, class N>
class Attribute {
public:
    virtual void vf00();
    void* CreateMemberIterator();
    int unk04[2];
    int value0C;
};
}

// FUNCTION: 0x00628920
template <>
void* SmartData::Attribute<ECBase::ECDynArray<Alert*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<Alert*> >* iterator = static_cast<SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<Alert*> >*>(operator new(sizeof(SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<Alert*> >)));
    if (iterator) {
    iterator->view = reinterpret_cast<ECBase::ECDynArray<Alert*>*>(&value0C);
    new (iterator) SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<Alert*> >;
    iterator->index = 0;
    return iterator;
    }
    return 0;
}



