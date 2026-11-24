#include <new>
#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"
#include "SmartData/IndexedPointerMemberLookup.h"
#include "SmartData/PointerArrayMemberIteratorImpl.h"  // verified class header (tools/adopt.py)



// FUNCTION: 0x007C3E80
template <>
void* SmartData::Attribute<ECBase::ECDynArray<CCWayPoint*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    void* p = ::operator new(12);
    if (p != 0) {
        typedef PointerArrayMemberIteratorImpl<ECBase::ECDynArray<CCWayPoint*> > Iterator;
        Iterator* iterator = (Iterator*)p;
        iterator->view = (ECBase::ECDynArray<CCWayPoint*>*)((char*)this + 0xc);
        new (iterator) Iterator;
        iterator->index = 0;
        return iterator;
    }
    return 0;
}
