#include <new>
#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"
#include "SmartData/IndexedPointerMemberLookup.h"
#include "SmartData/PointerArrayMemberIteratorImpl.h"  // verified class header (tools/adopt.py)

// FUNCTION: 0x00628920
template <>
void* SmartData::Attribute<ECBase::ECDynArray<Alert*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<Alert*> >* iterator = static_cast<SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<Alert*> >*>(operator new(sizeof(SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<Alert*> >)));
    if (iterator) {
    iterator->view = reinterpret_cast<ECBase::ECDynArray<Alert*>*>(&value);
    new (iterator) SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<Alert*> >;
    iterator->index = 0;
    return iterator;
    }
    return 0;
}



